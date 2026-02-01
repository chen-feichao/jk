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

#include "fanledadcctrl.hpp"
#include "node.hpp"

#include "../../UA_UAVCAN/config.h"
#include <uavcan/protocol/debug/KeyValue.hpp> // uavcan.protocol.debug.KeyValue

#include <ch.hpp>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/util/helpers.hpp>
#include <unistd.h>

namespace fanledadcctrl
{
namespace
{

#define true 1
#define false 0

os::config::Param<unsigned> param_gnss_fix_prio("uavcan.prio-fan-led-adc-ctrl",
                                                16,
                                                uavcan::TransferPriority::NumericallyMin,
                                                uavcan::TransferPriority::NumericallyMax);

/* icu cap capture */
icucnt_t last_period1, cur_period1;
icucnt_t last_period2, cur_period2;

/* FAN1 PWM(TIM12 ch2 PB15) FG(TIM2 ch1 PA0)  FAN2 PWM(TIM12 ch2 PB14) FG(TIM2 ch2 PA1) */
static uint8_t targetSpeedFan1U8Last = MIN_SPEED_FAN1_U8;
static uint8_t targetSpeedFan2U8Last = MIN_SPEED_FAN2_U8;
static uint8_t targetSpeedFan1U8 = MIN_SPEED_FAN1_U8;
static uint8_t targetSpeedFan2U8 = MIN_SPEED_FAN2_U8;
static uint16_t targetSpeedFan1 = MIN_SPEED_FAN1;
static uint16_t targetSpeedFan2 = MIN_SPEED_FAN2;
static uint32_t targetPercentage1 = 500;
static uint32_t targetPercentage2 = 500;
static uint16_t maxSpeedFan1 = MAX_SPEED_FAN1;
static uint16_t maxSpeedFan2 = MAX_SPEED_FAN2;
static uint16_t maxSpeedFan = 0;
static uint16_t curSpeedFan = 0;

static uint16_t detectSpeed1 = 0;
static uint16_t detectSpeed2 = 0;
static uint8_t detectSpeed1U8 = 0;
static uint8_t detectSpeed2U8 = 0;
static int8_t tempratue1 = 0;
static int8_t tempratue2 = 0;

static bool pwm_ctrl_exposure = true;
static bool en = true;

static bool capIntUpdate1 = false;
static bool capIntUpdate2 = false;
static bool cap1timeout = false;
static bool cap2timeout = false;

static uint32_t cap1timeoutNum = 0;
static uint32_t cap2timeoutNum = 0;

static uint32_t cap1NoZeroNum = 0;
static uint32_t cap2NoZeroNum = 0;

static uint32_t base_capture1_time = 0;
static uint32_t base_capture2_time = 0;

static bool batteryState = false;

/* aircraft arm lights */
static bool ledFrSwitch = false;
static bool ledFgSwitch = false;
static bool ledFbSwitch = true;

static bool ledBrSwitch = false;
static bool ledBgSwitch = false;
static bool ledBbSwitch = false;

/* Fill light  TIM3 ch1-PB4 ch2-PA7 ch3-PB0 ch4-PB1 */
static uint8_t targetBrightness = 1;
static uint8_t targetBrightnessLast = 0;
static uint16_t targetPercentage = 1000;
static uint16_t fillLightIPperiod = 1; /* 1ms */

/* Exposure light TIM8 ch13-PC8  TIM13 ch1-PA6 */
static uint16_t targetBrightness5 = 20;
static uint16_t targetBrightness6 = 20;
static uint16_t targetPercentage5 = 1000;
static uint16_t targetPercentage6 = 1000;
static bool exposureLightEnable = false;
static bool exposureLightEnableLast = false;
static uint16_t exposureLightIPeriod = 2000; /* ms */
static uint16_t exposureLightIPeriodLast = 0; /* ms */
static float exposureLightIFreq = 0.5f; /* Hz */

static uint16_t exposureLightH = 100; /* ms */
static uint32_t base_time = 0;
static uint32_t exposure_times = 0;
static uint32_t exposure_times_last = 0;

static uint32_t runLoops = 0;
static bool autoChangeSpeed = false;
static bool subFlag = false;

/* ADC PC0 */
static float voltage = 0.0f;
static float zero_cur_voltage = 2.78f;
static float thr_voltage = 3.23f;
static float current = 0.0f;
static adcsample_t samples1[ADC_GRP1_NUM_CHANNELS * ADC_GRP1_BUF_DEPTH];

static void power_en_on(void *arg) {

  (void)arg;
  palWritePad(GPIOC, 5, true);
}

/* Triggered when the button is pressed or released. The LED5 is set to ON.*/
static void extcb1(EXTDriver *extp, expchannel_t channel) {
  static virtual_timer_t vt4;

  (void)extp;
  (void)channel;

  palWritePad(GPIOC, 4, false); /* reovery */
  palWritePad(GPIOC, 5, false); /* power_en */
  chSysLockFromISR();
  chVTResetI(&vt4);

  /* LED4 set to OFF after 1000mS.*/
  chVTSetI(&vt4, MS2ST(1000), power_en_on, NULL);
  chSysUnlockFromISR();
}

static const EXTConfig extcfg = {
  {
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_FALLING_EDGE | EXT_CH_MODE_AUTOSTART | EXT_MODE_GPIOC, extcb1},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL},
    {EXT_CH_MODE_DISABLED, NULL}
  }
};

/*
 * ADC conversion group.
 * Mode:        Linear buffer, 8 samples of 1 channel, SW triggered.
 * Channels:    IN10.
 */
static const ADCConversionGroup adcgrpcfg1 = {
  FALSE,
  ADC_GRP1_NUM_CHANNELS,
  NULL,
  NULL,
  0,                        /* CR1 */
  ADC_CR2_SWSTART,          /* CR2 */
  ADC_SMPR1_SMP_AN11(ADC_SAMPLE_15),
  0,                        /* SMPR2 */
  ADC_SQR1_NUM_CH(ADC_GRP1_NUM_CHANNELS),
  0,                        /* SQR2 */
  ADC_SQR3_SQ1_N(ADC_CHANNEL_IN10)
};

static void icuperiodcb1(ICUDriver *icup) {
	last_period1 = cur_period1;
	cur_period1 = icuGetPeriodX(icup);
	capIntUpdate1 = true;
}

static void icuperiodcb2(ICUDriver *icup) {
	last_period2 = cur_period2;
	cur_period2 = icuGetPeriodX(icup);
	capIntUpdate2 = true;
}

static ICUConfig icu2ch1cfg = {
  ICU_INPUT_ACTIVE_HIGH,
  100000,                                    /* 100kHz ICU clock frequency.   */
  NULL,
  icuperiodcb1,
  NULL,
  ICU_CHANNEL_1,
  0
};

static ICUConfig icu2ch2cfg = {
  ICU_INPUT_ACTIVE_HIGH,
  100000,                                    /* 100kHz ICU clock frequency.   */
  NULL,
  icuperiodcb2,
  NULL,
  ICU_CHANNEL_2,
  0
};

static PWMConfig pwm3cfg = {
  10000,                                   /* 10kHz PWM clock frequency.  */
  100,                                      /* PWM period is 100 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},         /* PB5 */
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},         /* PB0 */
   {PWM_OUTPUT_ACTIVE_HIGH, NULL}          /* PB1 */
  },
  /* HW dependent part.*/
  0,  //cr2
  0,  //bdtr
  0   //dier
};

static PWMConfig pwm8cfg = {
  1000000,                                   /* 100kHz PWM clock frequency.  */
  40,                                      /* PWM period is 40 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},       /* PC8 */
   {PWM_OUTPUT_DISABLED, NULL}
  },
  /* HW dependent part.*/
  0,
  0,
  0
};

static const PWMConfig pwm12cfg = {
  1000000,                                   /* 100kHz PWM clock frequency.  */
  40,                                      /* PWM period is 40 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},       /* PB14 */
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},       /* PB15 */
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL}
  },
  /* HW dependent part.*/
  0,
  0,
  0
};

static PWMConfig pwm13cfg = {
  100000,                                   /* 100kHz PWM clock frequency.  */
  99999,                                    /* PWM period is 99999 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL}
  },
  /* HW dependent part.*/
  0,
  0,
  0
};

static PWMConfig pwm14cfg = {
  10000,                                   /* 10kHz PWM clock frequency.  */
  100,                                      /* PWM period is 100 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},      /* PA7 */
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL}
  },
  /* HW dependent part.*/
  0,  //cr2
  0,  //bdtr
  0   //dier
};

void icu_cap1()
{
	icuStop(&ICUD2);
	icuStart(&ICUD2, &icu2ch1cfg);
	icuStartCapture(&ICUD2);
	icuEnableNotifications(&ICUD2);
}

void icu_cap2()
{
	icuStop(&ICUD2);
	icuStart(&ICUD2, &icu2ch2cfg);
	icuStartCapture(&ICUD2);
	icuEnableNotifications(&ICUD2);
}

static void pcnt_set()
{
	palWritePad(GPIOC, 13, true);
}

static void pcnt_clr()
{
	palWritePad(GPIOC, 13, false);
}

static void exposureLight1_set()
{
	palWritePad(GPIOB, 1, true);
}

static void exposureLight1_clr()
{
	palWritePad(GPIOB, 1, false);
}

static void exposureLight2_set()
{
	palWritePad(GPIOB, 14, true);
}

static void exposureLight2_clr()
{
	palWritePad(GPIOB, 14, false);
}

void setUavArmLed()
{
	palWritePad(GPIOA, 5, ledFrSwitch ? 1 : 0);  /* LED_GPIO1 PA5 front R */
	palWritePad(GPIOA, 4, ledFgSwitch ? 1 : 0);  /* LED_GPIO2 PA4 front R */
	palWritePad(GPIOC, 9, ledFbSwitch ? 1 : 0);  /* LED_GPIO3 PC9 front B */
}

void setUavStateLed()
{
	palWritePad(GPIOB, 2, ledBrSwitch ? 1 : 0);  /* LED_GPIO4 PB2 back R */
	palWritePad(GPIOA, 15, ledBgSwitch ? 1 : 0);  /* LED_GPIO5 PA15  back G */
	palWritePad(GPIOB, 3, ledBbSwitch ? 1 : 0);   /* LED_GPIO6 PB3  back B */
}

uint32_t calc_target_fan_percentage(uint8_t targetSpeedFanU8)
{
	float ratef = (float)targetSpeedFanU8 / (float)255;
	uint32_t rate = (uint32_t) (ratef * 10000.0f);
	return rate;
}

uint32_t calc_target_brightness_percentage(uint8_t targetBrightness, uint8_t maxBrightness)
{
	float ratef = (float)targetBrightness / (float)maxBrightness;
	uint32_t rate = (uint32_t) (ratef * 10000.0f);

	return rate;
}

void setFillLight(uint32_t period, uint8_t tBrightness)
{
	uint32_t clockFreq = period * 1000000;
	uint32_t period1 = period * 50;

	pwm3cfg = {
	  clockFreq,
	  period1,
	  NULL,
	  {
	   {PWM_OUTPUT_DISABLED, NULL},
	   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PB5 */
	   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PB0 */
	   {PWM_OUTPUT_ACTIVE_HIGH, NULL}    /* PB1 */
	  },
	  /* HW dependent part.*/
	  0,  //cr2
	  0,  //bdtr
	  0   //dier
	};

	pwm14cfg = {
	  clockFreq,
	  period1,
	  NULL,
	  {
	   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PA7 */
	   {PWM_OUTPUT_DISABLED, NULL},
	   {PWM_OUTPUT_DISABLED, NULL},
	   {PWM_OUTPUT_DISABLED, NULL}
	  },
	  /* HW dependent part.*/
	  0,  //cr2
	  0,  //bdtr
	  0   //dier
	};

	targetPercentage = calc_target_brightness_percentage(tBrightness, MAX_BRIGHTNESS_LED);

	pwmStop(&PWMD3);
    pwmStart(&PWMD3, &pwm3cfg);
    pwmEnableChannel(&PWMD3, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, targetPercentage));   /* PB5 */
    pwmEnableChannel(&PWMD3, 2, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, targetPercentage));   /* PB0 */
    pwmEnableChannel(&PWMD3, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, targetPercentage));   /* PB1 */

	pwmStop(&PWMD14);
    pwmStart(&PWMD14, &pwm14cfg);
    pwmEnableChannel(&PWMD14, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD14, targetPercentage)); /* PA7 */
}

void setPwmExposureLight(bool enable, uint32_t period)
{
	uint32_t clockFreq = period * 10;

	if(enable)
	{
		targetPercentage5 = calc_target_brightness_percentage(targetBrightness5, MAX_BRIGHTNESS_LED5);
		targetPercentage6 = calc_target_brightness_percentage(targetBrightness6, MAX_BRIGHTNESS_LED6);

		pwm8cfg = {
		  clockFreq,
		  clockFreq-1,
		  NULL,
		  {
		   {PWM_OUTPUT_DISABLED, NULL},
		   {PWM_OUTPUT_DISABLED, NULL},
		   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PC8 */
		   {PWM_OUTPUT_DISABLED, NULL}
		  },
		  /* HW dependent part.*/
		  0,
		  0,
		  0
		};

		pwm13cfg = {
		  clockFreq,
		  clockFreq-1,
		  NULL,
		  {
		   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PA6 */
		   {PWM_OUTPUT_DISABLED, NULL},
		   {PWM_OUTPUT_DISABLED, NULL},
		   {PWM_OUTPUT_DISABLED, NULL}
		  },
		  /* HW dependent part.*/
		  0,
		  0,
		  0
		};

		pwmStop(&PWMD8);
		pwmStart(&PWMD8, &pwm8cfg);
		pwmEnableChannel(&PWMD8, 2, PWM_PERCENTAGE_TO_WIDTH(&PWMD8, targetPercentage5));

		pwmStop(&PWMD13);
		pwmStart(&PWMD13, &pwm13cfg);
		pwmEnableChannel(&PWMD13, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD13, targetPercentage6));
	}
	else
	{
		pwmStop(&PWMD8);
		pwmStop(&PWMD13);
	}
}

void setGpioExposureLight(bool enable, uint32_t period)
{
	uint32_t now = 0;
	uint32_t elapse = 0;

	if(enable)
	{
		now = uavcan_stm32::SystemClock::instance().getMonotonic().toMSec();

		if(!exposureLightEnableLast)
		{
			exposure_times = 0;
			base_time = now;
		}
		else
		{
			if(exposure_times > exposure_times_last)
			{
				base_time = now;
				exposure_times_last = exposure_times;
			}
		}

		elapse = now - base_time;
		exposureLightH = period / 10;

		if (elapse < exposureLightH)
		{
			exposureLight1_set();
			exposureLight2_set();
		}
		else if ((elapse >= exposureLightH) && (elapse < exposureLightIPeriod))
		{
			exposureLight1_clr();
			exposureLight2_clr();
		}
		else
		{
			exposure_times_last = exposure_times;
			exposure_times++;
		}
	}
	else
	{
		exposure_times_last = 0;
		exposure_times = 0;
		exposureLight1_clr();
		exposureLight2_clr();
	}
}

void autoSetParam()
{
	if(targetSpeedFan1U8 >= MIN_SPEED_FAN1_U8)
	{
		if(subFlag)
		{
			targetSpeedFan1U8 -= 1;
			targetSpeedFan2U8 -= 1;
		}
		else
		{
			targetSpeedFan1U8 += 1;
			targetSpeedFan2U8 += 1;
		}
	}

	if(MIN_SPEED_FAN1_U8 == targetSpeedFan1U8)
	{
		subFlag = false;
	}
	if(MAX_SPEED_FAN1_U8 == targetSpeedFan1U8)
	{
		subFlag = true;
	}

	if(targetBrightness >= 10)
	{
		if(subFlag)
		{
			targetBrightness -= 10;
		}
		else
		{
			targetBrightness += 10;
		}
	}

	if(10 == targetBrightness)
	{
		subFlag = false;
	}
	if(MAX_BRIGHTNESS_LED5 == targetBrightness)
	{
		subFlag = true;
	}
}

void setFanSpeed()
{
	targetPercentage1 = calc_target_fan_percentage(targetSpeedFan1U8);
	targetPercentage2 = calc_target_fan_percentage(targetSpeedFan2U8);

	targetSpeedFan1 = targetSpeedFan1U8 * maxSpeedFan1 / 255;
	targetSpeedFan2 = targetSpeedFan2U8 * maxSpeedFan2 / 255;


	pwmStop(&PWMD12);
    pwmStart(&PWMD12, &pwm12cfg);
    pwmEnableChannel(&PWMD12, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, targetPercentage2));
    pwmEnableChannel(&PWMD12, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, targetPercentage1));
}

void getMaxFanSpeed(os::watchdog::Timer& wdt)
{
	uint8_t count = 0;

	wdt.reset();
	icu_cap1();
	chThdSleepMilliseconds(200);

	for(count = 0; count < 8; count++)
	{
		wdt.reset();
		chThdSleepMilliseconds(100);
		if((1 != cur_period1) && (1 != last_period1) && (0 != cur_period1) && (0 != last_period1))
		{
			curSpeedFan = 6000000 / (last_period1 + cur_period1);
			maxSpeedFan += curSpeedFan;
		}
	}
	maxSpeedFan1 = (maxSpeedFan>>3);
	maxSpeedFan = 0;

	wdt.reset();
	icu_cap2();
	chThdSleepMilliseconds(200);

	for(count = 0; count < 8; count++)
	{
		wdt.reset();
		chThdSleepMilliseconds(100);
		if((1 != cur_period2) && (1 != last_period2) && (0 != cur_period2) && (0 != last_period2))
		{
			curSpeedFan = 6000000 / (last_period2 + cur_period2);
			maxSpeedFan += curSpeedFan;
		}
	}
	maxSpeedFan2 = (maxSpeedFan>>3);

	if((1 != cur_period2) && (1 != last_period2) && (0 != cur_period2) && (0 != last_period2))
	{
		maxSpeedFan2 = 6000000 / (last_period2 + cur_period2);
	}
}

void getZeroBiasVoltage()
{
	uint8_t count = 0;
	float samplesSum = 0.f;

    adcConvert(&ADCD1, &adcgrpcfg1, samples1, ADC_GRP1_BUF_DEPTH);

	for(count = 0; count < ADC_GRP1_BUF_DEPTH; count++)
		samplesSum += (float)samples1[count];

	samplesSum = (float)samplesSum / (float)ADC_GRP1_BUF_DEPTH;

	zero_cur_voltage = ((float)samplesSum/ 4096.0f) * 3.3f;
	thr_voltage = zero_cur_voltage + 0.45f;
}

bool fanLedAdcCtrlInit(os::watchdog::Timer& wdt)
{
    wdt.reset();

    pwmStart(&PWMD3, &pwm3cfg);
    pwmEnableChannel(&PWMD3, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, 0));
    pwmEnableChannel(&PWMD3, 2, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, 0));
    pwmEnableChannel(&PWMD3, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, 0));

    wdt.reset();
	pwmStop(&PWMD8);
	pwmStart(&PWMD8, &pwm8cfg);
	pwmEnableChannel(&PWMD8, 2, PWM_PERCENTAGE_TO_WIDTH(&PWMD8, 0));

	pwmStop(&PWMD12);
    pwmStart(&PWMD12, &pwm12cfg);
    pwmEnableChannel(&PWMD12, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, 10000));
    pwmEnableChannel(&PWMD12, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, 10000));


	pwmStop(&PWMD13);
	pwmStart(&PWMD13, &pwm13cfg);
	pwmEnableChannel(&PWMD13, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD13, 0));

	pwmStop(&PWMD14);
	pwmStart(&PWMD14, &pwm14cfg);
	pwmEnableChannel(&PWMD14, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD14, 0));

	extStart(&EXTD1, &extcfg);

    extChannelEnable(&EXTD1, 3);

    getMaxFanSpeed(wdt);

    wdt.reset();
	pcnt_set();
	adcStart(&ADCD1, NULL);
	chThdSleepMilliseconds(10);
	getZeroBiasVoltage();

    static uavcan::Subscriber<ua::VehicleState1Hz> fanledadcctrl_sub(node::getNode());
	const int fan_sub_start_res = fanledadcctrl_sub.start(
	   [&](const uavcan::ReceivedDataStructure<ua::VehicleState1Hz>& msg)
	   {
			tempratue1 = msg.tempratue[0];
			tempratue2 = msg.tempratue[1];
			targetSpeedFan1U8 = msg.fan_rpm[0];
			targetSpeedFan2U8 = msg.fan_rpm[1];
//			targetBrightness = msg.brightness;
	   });

	if (fan_sub_start_res < 0)
	{
		os::lowsyslog("fan sub fail\n");
	}

	static uavcan::Subscriber<uavcan::equipment::indication::LightsCommand> ledctrl_sub(node::getNode());
	const int led_sub_start_res = ledctrl_sub.start(
	   [&](const uavcan::ReceivedDataStructure<uavcan::equipment::indication::LightsCommand>& cmd)
	   {
			uint8_t redBrightness = 0;
			uint8_t greenBrightness = 0;
			uint8_t blueBrightness = 0;

			uint8_t i = 0;

			for(i = 0; i < cmd.commands.size(); i++)
			{
				if(0 == cmd.commands[i].light_id) /* back arm led */
				{
					redBrightness = (cmd.commands[0].color.red << 3);
					greenBrightness = (cmd.commands[0].color.green << 2);
					blueBrightness = (cmd.commands[0].color.blue << 3);

					if(redBrightness < THR_BRIGHTNESS_OFF)
					{
						ledBrSwitch = false;
					}
					else if(redBrightness > THR_BRIGHTNESS_ON)
					{
						ledBrSwitch = true;
					}

					if(greenBrightness < THR_BRIGHTNESS_OFF)
					{
						ledBgSwitch = false;
					}
					else if(greenBrightness > THR_BRIGHTNESS_ON)
					{
						ledBgSwitch = true;
					}

					if(blueBrightness < THR_BRIGHTNESS_OFF)
					{
						ledBbSwitch = false;
					}
					else if(blueBrightness > THR_BRIGHTNESS_ON)
					{
						ledBbSwitch = true;
					}

					setUavStateLed();
				}
			}
	   });

	if (led_sub_start_res < 0)
	{
		os::lowsyslog("led sub fail\n");
	}

    static uavcan::ServiceServer<ua::CommonCMD> cmd_sw(node::getNode());

   	const int cmd_sw_start_res = cmd_sw.start(
   	[&](const uavcan::ReceivedDataStructure<ua::CommonCMD::Request>& req, ua::CommonCMD::Response& rsp)
   	{
   		if(ua::CommonCMD::Request::CMD_TYPE_ARM_LIGHT_CTL == req.cmd) /* aircraft arm lights */
   		{
   			if(1 == req.param1)
   			{
				ledFrSwitch = false;
				ledFgSwitch = false;
				ledFbSwitch = true;
				setUavArmLed();
   			}
   	   		else if(0 == req.param1)
   			{
				ledFrSwitch = false;
				ledFgSwitch = false;
				ledFbSwitch = false;
				setUavStateLed();
   			}
   		}
   		else if(ua::CommonCMD::Request::CMD_TYPE_BLINK_LIGHT_CTL == req.cmd)  /* burst flash light */
   		{
   			if(1 == req.param1)
   			{
   				exposureLightEnable = true;
   			}
   			else if(0 == req.param1)
   			{
   				exposureLightEnable = false;
   			}

   			exposureLightIFreq = req.param4;  /* support decimal numbers Hz  to do */

   			if(exposureLightIFreq > 0)
   			{
   	   			exposureLightIPeriod = floor(1000.f/exposureLightIFreq);
   			}
   		}

   		rsp.res_cmd = req.cmd;  /* to do */
   		rsp.param1 = req.param1;
   		rsp.param2 = req.param2;
   		rsp.param3 = req.param3;
   		rsp.param4 = req.param4;
   		rsp.param5 = req.param5;
   		rsp.param6 = req.param6;
   		rsp.param7 = req.param7;
   	});
   	if (cmd_sw_start_res < 0)
   	{
   		os::lowsyslog("led start fail\n");
   	}

    return true;
}

static bool checkHall()
{
	return palReadPad(GPIOC, 14);
}

void publish_fan_battery_state()
{
	ua::VboardState msg;

	msg.devid = 0; /* to do */
	msg.func_rpm[0] = detectSpeed1U8;
	msg.func_rpm[1] = detectSpeed2U8;
	msg.battery_check = batteryState;
	msg.mount_current = current;
//	msg.brightness = targetBrightness;

	node::Lock locker;
	static uavcan::Publisher<ua::VboardState> pub(node::getNode());

	EXECUTE_ONCE_NON_THREAD_SAFE
	{
		pub.setPriority(param_gnss_fix_prio.get());
	}

	(void)pub.broadcast(msg);
}

void adcRead()
{
	uint8_t count = 0;
	float samplesSum = 0.f;

    adcConvert(&ADCD1, &adcgrpcfg1, samples1, ADC_GRP1_BUF_DEPTH);

	for(count = 0; count < ADC_GRP1_BUF_DEPTH; count++)
		samplesSum += (float)samples1[count];

	samplesSum = (float)samplesSum / (float)ADC_GRP1_BUF_DEPTH;

    voltage = ((float)samplesSum/ 4096.0f) * 3.3f;
    current = (voltage - zero_cur_voltage) * 10.f;

    if(voltage > thr_voltage)
    {
		pcnt_clr();     //PC13
    }
    else
    {
    	pcnt_set();
    }
}

void getCurFanSpeed(os::watchdog::Timer& wdt)
{
	uint32_t now = 0;
	uint32_t elapse1 = 0;
	uint32_t elapse2 = 0;

	uint8_t wait_times = 0;
	now = uavcan_stm32::SystemClock::instance().getMonotonic().toMSec();

	if(0 == targetSpeedFan1U8)
	{
		cap1NoZeroNum = 0;
	}
	else
	{
		cap1NoZeroNum++;
	}

	if(0 == targetSpeedFan2U8)
	{
		cap2NoZeroNum = 0;
	}
	else
	{
		cap2NoZeroNum++;
	}

    if(!cap1timeout && !cap2timeout)
    {
    	if(capIntUpdate2)
    	{
    		icu_cap1();
    	}
    	else if(capIntUpdate1)
    	{
    		icu_cap2();
    	}
    }
    else if(!cap1timeout && cap2timeout)
    {
		if(capIntUpdate1)
    	{
			if(targetSpeedFan2U8 > 0)
			{
				icu_cap2();
				wait_times = 0;
			    wdt.reset();
				while(!capIntUpdate2 && wait_times < 50)
				{
					wait_times++;
					::usleep(1000);
				}
			}
			else
			{
        		icu_cap1();
    		}
    	}
    }
    else if(cap1timeout && !cap2timeout)
    {
		if(capIntUpdate2)
		{
			if(targetSpeedFan1U8 > 0)
			{
				icu_cap1();
				wait_times = 0;
			    wdt.reset();
				while(!capIntUpdate1 && wait_times < 50)
				{
					wait_times++;
					::usleep(1000);
				}
			}
			else
			{
				icu_cap2();
			}
		}
    }
    else if(cap1timeout && cap2timeout)
    {
    	if(en)
    	{
    		if(targetSpeedFan1U8 > 0)
    		{
        		icu_cap1();
				wait_times = 0;
			    wdt.reset();
				while(!capIntUpdate1 && wait_times < 50)
				{
					wait_times++;
					::usleep(1000);
				}
    		}
    	}
    	else
    	{
    		if(targetSpeedFan2U8 > 0)
    		{
        		icu_cap2();
				wait_times = 0;
			    wdt.reset();
				while(!capIntUpdate2 && wait_times < 50)
				{
					wait_times++;
					::usleep(1000);
				}
    		}
    	}
    }

    en = !en;

    if(capIntUpdate1)
    {
    	base_capture1_time = now;
    	capIntUpdate1 = false;
    	cap1timeout = false;
    	cap1timeoutNum = 0;
    }
    if(capIntUpdate2)
    {
    	base_capture2_time = now;
    	capIntUpdate2 = false;
    	cap2timeout = false;
    	cap2timeoutNum = 0;
    }

	elapse1 = now - base_capture1_time;
	elapse2 = now - base_capture2_time;

	if (elapse1 > 200) /* 200ms no capture*/
	{
		cap1timeout = true;

		cap1timeoutNum++;
		if(1 == cap1timeoutNum)
		{
    		icu_cap2();
		}

		if(cap1NoZeroNum < 40)
		{
			last_period1 = 0;
			cur_period1 = 0;
			detectSpeed1 = 0;
			detectSpeed1U8 = 0;
		}
	}
	else
    {
		if((1 != cur_period1) && (1 != last_period1) && (0 != cur_period1) && (0 != last_period1))
		{
			detectSpeed1 = 6000000 / (last_period1 + cur_period1);

			if(detectSpeed1 > maxSpeedFan1) /* limiting */
			{
				detectSpeed1 = maxSpeedFan1;
			}
			detectSpeed1U8 = detectSpeed1 * 255 / maxSpeedFan1;
		}
    }

	if (elapse2 > 200) /* 200ms no capture*/
	{
		cap2timeout = true;

		cap2timeoutNum++;
		if(1 == cap2timeoutNum)
		{
    		icu_cap1();
		}

		if(cap2NoZeroNum < 40)
		{
			last_period2 = 0;
			cur_period2 = 0;
			detectSpeed2 = 0;
			detectSpeed2U8 = 0;
		}
	}
	else
    {
    	if((1 != cur_period2) && (1 != last_period2) && (0 != cur_period2) && (0 != last_period2))
    	{
    		detectSpeed2 = 6000000 / (last_period2 + cur_period2);

			if(detectSpeed2 > maxSpeedFan2)  /* limiting */
			{
				detectSpeed2 = maxSpeedFan2;
			}
    		detectSpeed2U8 = detectSpeed2 * 255 / maxSpeedFan2;
    	}
    }
}

bool fanLedCtrlProc(os::watchdog::Timer& wdt)
{
	/***************************************************************************/
    getCurFanSpeed(wdt);

    batteryState = !checkHall();

    if(autoChangeSpeed)
    {
		if(0 == (runLoops & 0x7))
		{
			autoSetParam();
		}
    }

    if((targetSpeedFan1U8 != targetSpeedFan1U8Last) || (targetSpeedFan2U8 != targetSpeedFan2U8Last))
    {
    	setFanSpeed();
    	targetSpeedFan1U8Last = targetSpeedFan1U8;
    	targetSpeedFan2U8Last = targetSpeedFan2U8;
    }

    if(targetBrightness != targetBrightnessLast)
    {
		setFillLight(fillLightIPperiod, targetBrightness);
		targetBrightnessLast = targetBrightness;
    }

	if(pwm_ctrl_exposure)
	{
		if((exposureLightEnable != exposureLightEnableLast) || (exposureLightIPeriod != exposureLightIPeriodLast))
		{
			setPwmExposureLight(exposureLightEnable, exposureLightIPeriod);
		}
	}
	else /* cpio_ctrl_exposure */
	{
		setGpioExposureLight(exposureLightEnable, exposureLightIPeriod);
	}

	exposureLightEnableLast = exposureLightEnable;
	exposureLightIPeriodLast = exposureLightIPeriod;

    adcRead();

	return true;
}


class fanledadcctrlThread : public chibios_rt::BaseStaticThread<3000>
{
    bool keep_going_ = true;

    mutable os::watchdog::Timer watchdog_;

    bool shouldKeepGoing() const
    {
        return keep_going_ && !os::isRebootRequested();
    }

    void pauseOneSec() const
    {
        watchdog_.reset();
        ::usleep(500000);
        watchdog_.reset();
        ::usleep(500000);
        watchdog_.reset();
    }

    void tryInit() const
    {
        while (shouldKeepGoing() && !fanLedAdcCtrlInit(watchdog_))
        {
            os::lowsyslog("fanledadcctrl driver init failed\n");
            pauseOneSec();
        }
    }

    void tryRun() const
    {
        do
        {
            watchdog_.reset();
            fanLedCtrlProc(watchdog_);

			if(board::extWait_Timer_Publish(board::EVT_MASK_TIMER_1S,MS2ST(2)) == board::EVT_MASK_TIMER_1S)
			{
				publish_fan_battery_state();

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
    virtual ~fanledadcctrlThread() { }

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
        keep_going_ = false;
    }
} fanledadcctrl_Thread;

}

void init()
{
    (void)fanledadcctrl_Thread.start(HIGHPRIO-7);
}

void stop()
{
	fanledadcctrl_Thread.stop();
}

}
