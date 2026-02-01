/*
 * Copyright (C) 2014-2015  Zubax Robotics  <info@zubax.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Author: Pavel Kirienko <pavel.kirienko@zubax.com>
 */

#include "control.hpp"
#include "node.hpp"

#include "../../UA_UAVCAN/config.h"
#include <uavcan/protocol/debug/KeyValue.hpp> // uavcan.protocol.debug.KeyValue

#include <ch.hpp>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/util/helpers.hpp>
#include <unistd.h>

namespace NP_control
{
	
# define true 1
# define false 0

os::config::Param<unsigned> param_top_target_temp("top_target_temperature",
                                                55,
                                                0,
                                                100);
os::config::Param<unsigned> param_bot_target_temp("bot_target_temperature",
                                                70,
                                                0,
                                                100);
os::config::Param<float> param_ctl_top_p("ctl_top_p",
                                                0.1,
                                                0,
                                                1);
os::config::Param<float> param_ctl_top_i("ctl_top_i",
                                                0.02,
                                                0,
                                                1);
os::config::Param<float> param_ctl_bot_p("ctl_bot_p",
                                                0.1,
                                                0,
                                                1);
os::config::Param<float> param_ctl_bot_i("ctl_bot_i",
                                                0.02,
                                                0,
                                                1);

uint16_t rmp_period_topfan, rmp_period_botfan;
uint64_t timestamp_update_cbtop = 0;
uint64_t timestamp_update_cbbot = 0;
static void cb_topfan(ICUDriver *icup) {
	icucnt_t period = icuGetPeriodX(icup);
	rmp_period_topfan = 30 * 1e5  / period;
	timestamp_update_cbtop = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
}

static void cb_botfan(ICUDriver *icup) {
	icucnt_t period = icuGetPeriodX(icup);
	rmp_period_botfan = 30 * 1e5  / period;
	timestamp_update_cbbot = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
}

static const ADCConversionGroup adc1grpcfg = {
  FALSE,
  1,
  NULL,
  NULL,
  0,                        /* CR1 */
  ADC_CR2_SWSTART,          /* CR2 */
  ADC_SMPR1_SMP_AN11(ADC_SAMPLE_3),
  0,                        /* SMPR2 */
  ADC_SQR1_NUM_CH(1),
  0,                        /* SQR2 */
  ADC_SQR3_SQ1_N(ADC_CHANNEL_IN10)
};

static ICUConfig icu2ch1cfg = {
  ICU_INPUT_ACTIVE_HIGH,
  100000,                                    /* 100kHz ICU clock frequency.   */
  NULL,
  cb_topfan,
  NULL,
  ICU_CHANNEL_1,
  0
};

static ICUConfig icu2ch2cfg = {
  ICU_INPUT_ACTIVE_HIGH,
  100000,                                    /* 100kHz ICU clock frequency.   */
  NULL,
  cb_botfan,
  NULL,
  ICU_CHANNEL_2,
  0
};

void icucap_fanrpm(uint8_t channel)
{
	icuStop(&ICUD2);
	if(channel == 0)
	{
		icuStart(&ICUD2, &icu2ch1cfg);
	}
	else
	{
		icuStart(&ICUD2, &icu2ch2cfg);
	}
	icuStartCapture(&ICUD2);
	icuEnableNotifications(&ICUD2);

}

class CControlThread : public chibios_rt::BaseStaticThread<3000>
{
    bool _keep_going = true;
    bool _commoncmd_send_once = false;
    float _top_fan_output = 0;
    float _bot_fan_output = 0;
    float _zero_voltage = 0;
    uint64_t _last_get_fanrmp = 0;
    uint64_t _set_fanspeed_timestamp = 0;
    uint64_t _time_power_secure = 0;
    uint64_t _button_pressing_timestamp = 0;
    uint64_t _button_release_timestamp = 0;
    uint64_t _lastClickTime = 0;
    mutable os::watchdog::Timer watchdog_;

    bool shouldKeepGoing() const
    {
        return _keep_going && !os::isRebootRequested();
    }

    void pauseOneSec() const
    {
        watchdog_.reset();
        ::usleep(500000);
        watchdog_.reset();
        ::usleep(500000);
        watchdog_.reset();
    }

    bool function_fan_control(os::watchdog::Timer& wdt)
    {
    	static float top_fan_integral = 0;
    	static float bot_fan_integral = 0;
    	wdt.reset();
    	icpcap_fanrpm();
    	uint64_t now = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
    	if((now - _set_fanspeed_timestamp) > 1000*1000)
    	{
        	if(temperature_top == 0)
        	{
        		_top_fan_output = DEFAULT_FAN_SPEED;
        	}
        	else
        	{
        		top_fan_integral += (temperature_top - (int)param_top_target_temp.get()) * param_ctl_top_i.get();
        		top_fan_integral = constrain(top_fan_integral, MIN_FAN_SPEED, MAX_FAN_SPEED);
        		_top_fan_output = (temperature_top - (int)param_top_target_temp.get()) * param_ctl_top_p.get() + top_fan_integral;
        	}
        	if(temperature_bot == 0)
        	{
        		_bot_fan_output = DEFAULT_FAN_SPEED;
        	}
        	else
        	{
        		bot_fan_integral += (temperature_bot - (int)param_bot_target_temp.get()) * param_ctl_bot_i.get();
        		bot_fan_integral = constrain(bot_fan_integral, MIN_FAN_SPEED, MAX_FAN_SPEED);
        		_bot_fan_output = (temperature_bot - (int)param_bot_target_temp.get()) * param_ctl_bot_p.get() + bot_fan_integral;

        	}
        	_top_fan_output = constrain(_top_fan_output, MIN_FAN_SPEED, MAX_FAN_SPEED);
        	_bot_fan_output = constrain(_bot_fan_output, MIN_FAN_SPEED, MAX_FAN_SPEED);
        	topfan_speed_set(_top_fan_output);
        	botfan_speed_set(_bot_fan_output);
        	_set_fanspeed_timestamp = now;
//        	os::lowsyslog("%lld, %lld\n", now, _set_fanspeed_timestamp);
    	}

    	return true;
    }
    void icpcap_fanrpm(void)
    {
    	static uint8_t switch_count = 0;
    	uint64_t now = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
    	if((now - _last_get_fanrmp) > 50*1000)
    	{
    		icucap_fanrpm((switch_count++) % 2);
    		_last_get_fanrmp = now;
    	}
    	if((now - timestamp_update_cbtop) > 500*1000)
    	{
    		rmp_period_topfan = 0;
    	}
    	if((now - timestamp_update_cbbot) > 500*1000)
    	{
    		rmp_period_botfan = 0;
    	}
//    	os::lowsyslog("rpm cap %d, %d\n", (uint16_t)rmp_period_topfan, (uint16_t)rmp_period_botfan);
    }

    float adcRead()
    {
    	float samplesSum = 0.f;
    	adcsample_t samples[ADC1_GRP_BUF_DEPTH];
        adcConvert(&ADCD1, &adc1grpcfg, samples, ADC1_GRP_BUF_DEPTH);
    	for(uint8_t i = 0; i < ADC1_GRP_BUF_DEPTH; i++)
    	{
    		samplesSum += (float)samples[i];
    	}
    	samplesSum = (float)samplesSum / ADC1_GRP_BUF_DEPTH;
    	return ((float)samplesSum/ 4096.0f) * 3.3f;
    }

    uint8_t read_button(void)
    {
    	static uint8_t buttonState = 1;
    	uint8_t currentState = palReadPad(GPIOC, 2);
    	if(currentState!=buttonState)
    	{
    		::usleep(20000);
    		currentState = palReadPad(GPIOC, 2);
    		if(currentState != buttonState)
    		{
    			buttonState = currentState;
    		}
    	}
    	return buttonState;
    }
    void function_button(uavcan::ServiceClient<ua::CommonCMD>& client)
    {
    	static uavcan::Logger logger(node::getNode());
    	logger.setLevel(uavcan::protocol::debug::LogLevel::INFO);
    	uint64_t now = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
    	static uint8_t last_state = 1;
    	uint8_t current_state = read_button();
    	if(last_state != current_state)
    	{
    		_commoncmd_send_once = false;
        	if(current_state == 0)
        	{
        		_button_pressing_timestamp = now;
        	}
        	else
        	{
        		logger.logInfo("but","release");
        		_button_release_timestamp = now;
        		uint32_t pressDuration = _button_release_timestamp - _button_pressing_timestamp;
        		if(pressDuration < 1000*1000)
        		{
        			logger.logInfo("tof","once short click");
        		}
//        		else if (pressDuration > 5000*1000)
//        		{
//    				ua::CommonCMD::Request request;
//    				request.cmd = ua::CommonCMD::Request::CMD_TYPE_DATALINK_PAIR;
//    				client.call(UA_NODEID_AC, request);
//    				force_led_linkpair = true;
//    				pair_start_timestamp = now;
//    				logger.logInfo("butt","5s long press datalink pair\n");
//        		}

                if (buttonClickCounter == 1 && (_button_release_timestamp - _lastClickTime) < 300*1000)
                {
                	logger.logInfo("tof","double click");
                }


                buttonClickCounter = (_button_release_timestamp - _lastClickTime) < 500*1000 ? buttonClickCounter + 1 : 1;
                _lastClickTime = _button_release_timestamp;

        	}
        	last_state = current_state;
    	}

    	if(buttonClickCounter == 2)
    	{
    		led_force_red();
    	}
    	else if(buttonClickCounter == 3)
    	{
    		led_force_white();
    	}
    	else if(buttonClickCounter == 4)
    	{
    		led_force_yellow();
    	}

    	if((_button_pressing_timestamp > _button_release_timestamp))
    	{
    		if((buttonClickCounter <= 1) && ((now - _button_pressing_timestamp) > 5*1000*1000))
    		{
    			if(pair_start_timestamp == 0)
    			{
    				ua::CommonCMD::Request request;
    				request.cmd = ua::CommonCMD::Request::CMD_TYPE_DATALINK_PAIR;
    				client.call(UA_NODEID_AC, request);
    				force_led_linkpair = true;
    				pair_start_timestamp = now;
    	   			logger.logInfo("but","long press 5s");
    			}
    		}

//    		if((buttonClickCounter == 2) && ((now - _button_pressing_timestamp) > 3*1000*1000))
//    		{
//				ua::CommonCMD::Request request;
//				request.cmd = ua::CommonCMD::Request::CMD_TYPE_POWEROFF_REQUEST;
//				client.call(UA_NODEID_AC, request);
//	   			buttonClickCounter = 1;
////	   			logger.logInfo("tof","long press a");
//    		}
    		if((buttonClickCounter == 3) && ((now - _button_pressing_timestamp) > 3*1000*1000))
    		{
    			force_nx_recover = true;
    			buttonClickCounter = 1;
    			logger.logInfo("nx","force_nx_recover = true;");
    		}
//    		else if((buttonClickCounter == 4) && ((now - _button_pressing_timestamp) > 3*1000*1000))
//    		{
//    			pair_start_timestamp = now;
//    			buttonClickCounter = 1;
////    			logger.logInfo("tof","long press c");logger.logInfo("tof","long press b");
//    		}

//			sprintf(str, "time %lld, %lld", (_button_pressing_timestamp - _button_release_timestamp), (now - _button_pressing_timestamp));
//			logger.logInfo("but", str);
    		if(((_button_pressing_timestamp - _button_release_timestamp) < 500*1000) && ((now - _button_pressing_timestamp) > 3*1000*1000))
    		{
    			if(!_commoncmd_send_once)
    			{
    				ua::CommonCMD::Request request;
    				request.cmd = ua::CommonCMD::Request::CMD_TYPE_POWEROFF_REQUEST;
    				client.call(UA_NODEID_AC, request);
    				_commoncmd_send_once = true;
    				logger.logInfo("tof","3s long press after short click");
    			}


    		}
    	}

        //datalink pair todo delete
    	if(pair_start_timestamp != 0)
    	{
    		if((now - pair_start_timestamp) > 15*1000*1000)
    		{
//    			pair_start_timestamp = 0;
    			if(!link_lost)	//after 2s  check connected
    			{
    				pair_start_timestamp = 0;
    				force_led_linkpair = false;	//restore led state
    			}
    		}
    	}

    }

    void function_offboard(os::watchdog::Timer& wdt)
    {
    	static uavcan::Logger logger(node::getNode());
    	logger.setLevel(uavcan::protocol::debug::LogLevel::INFO);
    	if(force_nx_recover)
    	{
    		palWritePad(GPIO_PORT_NX_EN, GPIO_PIN_NX_EN, false);			//power off nx
    		palWritePad(GPIO_PORT_NX_REVOVER, GPIO_PIN_NX_REVOVER, false);	//set recover pin = 0
    		logger.logInfo("nx","EN=0, REVOVER=0 1s");
//    		os::lowsyslog("EN=0, REVOVER=0 1s\n");
    		chThdSleepMilliseconds(1000);									//wait 1000ms power off complete
    		wdt.reset();
    		palWritePad(GPIO_PORT_NX_EN, GPIO_PIN_NX_EN, true);				//power on nx
    		logger.logInfo("nx","EN=1 2s");
//    		os::lowsyslog("EN=1 2s\n");
    		chThdSleepMilliseconds(2000);									//wait 2000ms until in recovery mode
    		wdt.reset();
//    		os::lowsyslog("REVOVER=1\n");
    		logger.logInfo("nx","REVOVER=1");
    		palWritePad(GPIO_PORT_NX_REVOVER, GPIO_PIN_NX_REVOVER, true);	//set recover pin = 1
    		force_nx_recover = false;
    	}
    	if(force_nx_restart)
    	{
    		palWritePad(GPIO_PORT_NX_EN, GPIO_PIN_NX_EN, false);			//power off nx
    		palWritePad(GPIO_PORT_NX_REVOVER, GPIO_PIN_NX_REVOVER, true);	//set recover pin = 1
    		logger.logInfo("nx","EN=0, REVOVER=1 1s");
//    		os::lowsyslog("EN=0, REVOVER=0 1s\n");
    		chThdSleepMilliseconds(1000);									//wait 1000ms power off complete
    		wdt.reset();
    		palWritePad(GPIO_PORT_NX_EN, GPIO_PIN_NX_EN, true);				//power on nx
    		logger.logInfo("nx","EN=1 2s");
//    		os::lowsyslog("EN=1 2s\n");
    		chThdSleepMilliseconds(2000);									//wait 2000ms until in recovery mode
    		wdt.reset();
//    		os::lowsyslog("REVOVER=1\n");
    		logger.logInfo("nx","REVOVER=1");
    		palWritePad(GPIO_PORT_NX_REVOVER, GPIO_PIN_NX_REVOVER, true);	//keep recover pin = 1
    		force_nx_restart = false;
    	}
    }

    void power_board_detect()
    {
    	float current = (adcRead() - _zero_voltage) / 0.066f;
    	uint64_t now = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
    	if(current < max_current_limit)
    	{
    		_time_power_secure = now;
    	}
    	if((now - _time_power_secure) > overload_time)
    	{
    		palWritePad(GPIO_PORT_POWERBOARD_EN, GPIO_PIN_POWERBOARD_EN, false);
    	}
    	else
    	{
    		palWritePad(GPIO_PORT_POWERBOARD_EN, GPIO_PIN_POWERBOARD_EN, true);
    	}
    }

    void hub_reset()
    {
		palWritePad(GPIO_PORT_HUB_RESET, GPIO_PIN_HUB_RESET, false);
		chThdSleepMilliseconds(100);
		palWritePad(GPIO_PORT_HUB_RESET, GPIO_PIN_HUB_RESET, true);
    }

    void rpm_range_detect(os::watchdog::Timer& wdt)
    {
    	uint16_t sum_rmp_topfan = 0;
    	uint16_t sum_rmp_botfan = 0;
    	//set min speed
    	topfan_speed_set(MIN_FAN_SPEED);
    	botfan_speed_set(MIN_FAN_SPEED);
    	//wait 3s until speed stable
    	pauseOneSec();
    	pauseOneSec();
    	pauseOneSec();
    	//calculate average minimum speed
    	for(uint8_t i=0;i<5;i++)
    	{
    		icucap_fanrpm(0);
    		chThdSleepMilliseconds(50);
    		icucap_fanrpm(1);
    		chThdSleepMilliseconds(50);
    		wdt.reset();
            sum_rmp_topfan += rmp_period_topfan;
            sum_rmp_botfan += rmp_period_botfan;
            rpm_topfan_range[0] = sum_rmp_topfan / 5;
            rpm_botfan_range[0] = sum_rmp_botfan / 5;
    	}
    	topfan_speed_set(MAX_FAN_SPEED);
    	botfan_speed_set(MAX_FAN_SPEED);
    	pauseOneSec();
    	pauseOneSec();
    	pauseOneSec();
    	sum_rmp_topfan = 0;
    	sum_rmp_botfan = 0;
    	//calculate average max speed
    	for(uint8_t i=0;i<5;i++)
    	{
    		icucap_fanrpm(0);
    		chThdSleepMilliseconds(50);
    		icucap_fanrpm(1);
    		chThdSleepMilliseconds(50);
    		wdt.reset();
            sum_rmp_topfan += rmp_period_topfan;
            sum_rmp_botfan += rmp_period_botfan;
            rpm_topfan_range[1] = sum_rmp_topfan / 5;
            rpm_botfan_range[1] = sum_rmp_botfan / 5;
    	}
//        pwmEnableChannel(&PWMD12, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, 5000));
//        pwmEnableChannel(&PWMD12, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, 5000));
        os::lowsyslog("rpm range %d, %d, %d, %d\n", rpm_topfan_range[0], rpm_topfan_range[1], rpm_topfan_range[0], rpm_botfan_range[1]);
		finish_check = true;
    }

    void publish_vboard_state()
    {
    	ua::VboardState msg;

    	msg.devid = 0; /* to do */
    	float func_rpm = constrain(((float)(rmp_period_topfan - rpm_topfan_range[0]) / (rpm_topfan_range[1] - rpm_topfan_range[0])), 0.0f, 1.0f);
    	msg.func_rpm[0] = func_rpm * 0xff;
    	func_rpm = constrain(((float)(rmp_period_botfan - rpm_botfan_range[0]) / (rpm_botfan_range[1] - rpm_botfan_range[0])), 0.0f, 1.0f);
    	msg.func_rpm[1] = func_rpm * 0xff;;
    	msg.battery_check = palReadPad(GPIO_PORT_HALL, GPIO_PIN_HALL);
//    	msg.mount_current = current;
    	for(uint8_t i=0;i<msg.brightness.size();i++)
    	{
    		msg.brightness[i] = brightness[i];
    	}


    	node::Lock locker;
    	static uavcan::Publisher<ua::VboardState> pub(node::getNode());

    	EXECUTE_ONCE_NON_THREAD_SAFE
    	{
    		pub.setPriority(10);
    	}

    	(void)pub.broadcast(msg);
    }

    void tryInit()
    {
    	do
    	{
            _zero_voltage = adcRead();
//            hub_reset();
            palWritePad(GPIO_PORT_POWERBOARD_EN, GPIO_PIN_POWERBOARD_EN, true);	//finish zero bias detect ,enable power board
    		rpm_range_detect(watchdog_);
    	}
    	while(!finish_check);

    }

    void tryRun()
    {
		uavcan::ServiceClient<ua::CommonCMD> commom_cmd_client(node::getNode());
		const int client_init_res = commom_cmd_client.init();
		if (client_init_res < 0)
		{
			os::lowsyslog("Failed to init the commom_cmd_client; error");
		}

		commom_cmd_client.setCallback([this](const uavcan::ServiceCallResult<ua::CommonCMD>& call_result)
			{
				if (call_result.isSuccessful())
				{
					if(call_result.getResponse().res_cmd == ua::CommonCMD::Request::CMD_TYPE_DATALINK_PAIR)
						{
//							this->force_led_linkpair = false;
						}

					os::lowsyslog("success :%d\n", call_result.getResponse().res_cmd);
				}
				else
				{
					os::lowsyslog("fail\n");
				}
			});
		commom_cmd_client.setRequestTimeout(uavcan::MonotonicDuration::fromMSec(500));
		commom_cmd_client.setPriority(uavcan::TransferPriority::Default);

        do
        {

            watchdog_.reset();
            function_fan_control(watchdog_);
            power_board_detect();
            function_button(commom_cmd_client);
            function_offboard(watchdog_);

			if(board::extWait_Timer_Publish(board::EVT_MASK_TIMER_1S,MS2ST(2)) == board::EVT_MASK_TIMER_1S)
			{
				publish_vboard_state();
//				os::lowsyslog("state :%d \n", (bool)palReadPad(GPIOC, 2));
//				os::lowsyslog("%lld, \n", uavcan_stm32::SystemClock::instance().getMonotonic().toUSec());
				if(true)
				{
					node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_OK);
				}
				else
				{
					node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_ERROR);
				}
			}

			watchdog_.reset();
        }
        while (shouldKeepGoing());
    }

public:
    virtual ~CControlThread() { }
    int8_t temperature_top = 0;	//current temperature of vehicle top
    int8_t temperature_bot = 0;	//current temperature of vehicle bottom
    float brightness[6];	//target brightness from vehicle
    uint16_t rpm_topfan_range[2] = {0, 0xFFFF};
    uint16_t rpm_botfan_range[2] = {0, 0xFFFF};
    bool finish_check = false;
    bool force_nx_recover = false;
    bool force_nx_restart = false;
    bool force_led_linkpair = false;
    uint64_t pair_start_timestamp = 0;
    bool link_lost= true;
    uint8_t buttonClickCounter = 0;
    void main() override
    {
        watchdog_.startMSec(1000);
        setName("fanledadcctrl");

        pauseOneSec();  // Waiting for the receiver to boot

        node::markComponentInitialized(node::ComponentID::Gnss);

        while (shouldKeepGoing())
        {
            pauseOneSec();
            os::lowsyslog("fanledadcctrl init...\n");
            tryInit();
            tryRun();
            node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_ERROR);
        }

        os::lowsyslog("fanledadcctrl driver terminated\n");
        while (true)
        {
            pauseOneSec();   // We don't exit the thread because GNSS driver termination is not fatal
        }
    }

    void stop() override
    {
        _keep_going = false;
    }
} Control_Thread;



void init()
{
    (void)Control_Thread.start(HIGHPRIO-7);
//VehicleState1Hz
    static uavcan::Subscriber<ua::VehicleState1Hz> fanledadcctrl_sub(node::getNode());
    	const int fan_sub_start_res = fanledadcctrl_sub.start(
    	   [&](const uavcan::ReceivedDataStructure<ua::VehicleState1Hz>& msg)
    	   {
				Control_Thread.temperature_top = msg.tempratue[0];
				Control_Thread.temperature_bot = msg.tempratue[1];
				Control_Thread.link_lost = msg.rc_lost;
				for(uint8_t i=0;i<msg.brightness.size();i++)
				{
					Control_Thread.brightness[i] = (float)msg.brightness[i] / 0xff;
				}
				fill_led_left_set(Control_Thread.brightness[LEFT]);
				fill_led_right_set(Control_Thread.brightness[RIGHT]);
				fill_led_top_set(Control_Thread.brightness[TOP]);
				fill_led_bot_set(Control_Thread.brightness[BOTTOM]);
    	   });

    	if (fan_sub_start_res < 0)
    	{
    		os::lowsyslog("fan sub fail\n");
    	}
//LightsCommand
    	static uavcan::Subscriber<uavcan::equipment::indication::LightsCommand> ledctrl_sub(node::getNode());
    	const int led_sub_start_res = ledctrl_sub.start(
    	   [&](const uavcan::ReceivedDataStructure<uavcan::equipment::indication::LightsCommand>& cmd)
    	   {
			for(uint8_t i = 0; i < cmd.commands.size(); i++)
			{
//				palWritePad(GPIOA, 5, false);  /* LED_GPIO1 PA5 front R */
//				palWritePad(GPIOA, 4, false);  /* LED_GPIO2 PA4 front G */
//				palWritePad(GPIOC, 9, true);  /* LED_GPIO3 PC9 front B */
				if(Control_Thread.force_led_linkpair)
				{
					state_led_back_r(255);
					state_led_back_g(0);
					state_led_back_b(0);
				}
				else if((cmd.commands[i].light_id == 0) && (Control_Thread.buttonClickCounter < 2))
				{
					state_led_back_r(cmd.commands[i].color.red);
					state_led_back_g(cmd.commands[i].color.green);
					state_led_back_b(cmd.commands[i].color.blue);
				}


//				os::lowsyslog("cmd:%d, %d, %d, %d, %d\n", i, cmd.commands[i].light_id, cmd.commands[i].color.red, cmd.commands[i].color.green, cmd.commands[i].color.blue);
			}

    	   });

    	if (led_sub_start_res < 0)
    	{
    		os::lowsyslog("led sub fail\n");
    	}

        static uavcan::ServiceServer<ua::CommonCMD> cmd_sw(node::getNode());

        const int cmd_sw_start_res = cmd_sw.start(
            [&](const uavcan::ReceivedDataStructure<ua::CommonCMD::Request> &req, ua::CommonCMD::Response &rsp) {
                switch (req.cmd)
                {
                case ua::CommonCMD::Request::CMD_TYPE_ARM_LIGHT_CTL: {
                    break;
                }
                case ua::CommonCMD::Request::CMD_TYPE_BLINK_LIGHT_CTL:
                {
                    if (req.param1 != 0)
                    {
                    	blink_freq = req.param2;
                    }
                    else
					{
                    	blink_freq = 0;
					}

                    os::lowsyslog("blink_freq:%d\n", blink_freq);
                    break;
                }
//                case ua::CommonCMD::Request::CMD_TYPE_DATALINK_PAIR: {
//                	Control_Thread.pair_start_timestamp = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
//                    break;
//                }
                case ua::CommonCMD::Request::CMD_TYPE_OFFBOARD_UPGRADE :
                {
                	Control_Thread.force_nx_recover = true;
                	break;
                }
                case ua::CommonCMD::Request::CMD_TYPE_RESTART_OFFBOARD_COMPUTER :
                {
                	Control_Thread.force_nx_restart = true;
                	break;
                }
                case ua::CommonCMD::Request::CMD_TYPE_FAN_DETECTION :
                {

                    	//rpm_topfan_range[0], rpm_topfan_range[1], rpm_topfan_range[0], rpm_botfan_range[1]
                		rsp.param3 = Control_Thread.finish_check;
                    	rsp.param1 = Control_Thread.rpm_topfan_range[1];
                    	rsp.param2 = Control_Thread.rpm_botfan_range[1];
                    	rsp.param4 = Control_Thread.rpm_topfan_range[0];
                    	rsp.param5 = Control_Thread.rpm_botfan_range[0];

                }
                }
                rsp.res_cmd = req.cmd;
            });
        if (cmd_sw_start_res < 0)
        {
            os::lowsyslog("led start fail\n");
        }
}

void stop()
{
	Control_Thread.stop();
}

}
