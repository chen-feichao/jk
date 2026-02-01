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

//#if UART5_USE_KUAGNSHI
//
//#elif UART5_USE_CJS
//
//#endif

#include "sdk.hpp"
#include "node.hpp"

#include "../UA_UAVCAN/dsdl/generated/ua/SdkTunnel.hpp"
#include "../../UA_UAVCAN/config.h"
#include <uavcan/protocol/debug/KeyValue.hpp> // uavcan.protocol.debug.KeyValue

#include <ch.hpp>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/util/helpers.hpp>
#include <unistd.h>

namespace NP_sdk
{

NP_uart::DeviceId device_id;

uavcan::MonotonicTime Ahrs_send_time{};
bool arm_height_flag = false;
bool heigth_record_flag = false;
int arm_height = 0;
uint16_t seq =0;
uint8_t uart_num =4;
bool uart_init_success = false;

namespace
{
SerialDriver* const serial_port2 = &SD2;
SerialDriver* const serial_port3 = &SD3;
SerialDriver* const serial_port4 = &SD4;
SerialDriver* const serial_port5 = &SD5;
SerialDriver* const serial_port6 = &SD6;


os::config::Param<unsigned> param_uart5_prio("uavcan.prio-uart5",
                                                16,
                                                uavcan::TransferPriority::NumericallyMin,
                                                uavcan::TransferPriority::NumericallyMax);

os::config::Param<unsigned> param_uav_id_set("uav_id_set",1,1,6);
os::config::Param<unsigned> param_uav_ip_set("uav_ip_set",0,0,255);
os::config::Param<unsigned> param_uavstatus_uart_set("uavstatus_uart_set",4,1,4);//3.4.5.6

class Platform_uart : public NP_uart::IPlatform
{
	SerialDriver* _serial_port;
public:
	Platform_uart(SerialDriver* serial_port) : _serial_port(serial_port) {}
    void portWrite(const std::uint8_t* data, unsigned len) override
    {
        sdWrite(_serial_port, data, len);
    }

    unsigned portRead(std::uint8_t* out_data, unsigned max_len, unsigned timeout_ms) override
    {
        return sdReadTimeout(_serial_port, out_data, max_len, MS2ST(timeout_ms));
    }

    void portSetBaudRate(unsigned new_baudrate) override
    {
        static SerialConfig serial_cfg;
        serial_cfg = SerialConfig();
        serial_cfg.speed = new_baudrate;
        serial_cfg.cr2 = USART_CR2_STOP1_BITS;

        sdStop(_serial_port);
        sdStart(_serial_port, &serial_cfg);
    }

    std::uint64_t getMonotonicUSec() const override
    {
        return uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
    }

    std::uint64_t getRealUSec() const override
    {
        return uavcan_stm32::SystemClock::instance().getUtc().toUSec();
    }
};


class GnssThread : public chibios_rt::BaseStaticThread<3000>
{
    bool keep_going_ = true;

    unsigned warn_min_fix_dimensions_ = 0;
    unsigned warn_min_sats_used_ = 0;
    bool use_old_fix_message_ = true;

    mutable os::watchdog::Timer watchdog_;

    mutable Platform_uart platform_uart2 = Platform_uart(serial_port2);
    mutable NP_uart::Driver driver_uart2 = NP_uart::Driver(platform_uart2);

    mutable Platform_uart platform_uart3 = Platform_uart(serial_port3);
    mutable NP_uart::Driver driver_uart3 = NP_uart::Driver(platform_uart3);

    mutable Platform_uart platform_uart4 = Platform_uart(serial_port4);
    mutable NP_uart::Driver driver_uart4 = NP_uart::Driver(platform_uart4);

    mutable Platform_uart platform_uart5 = Platform_uart(serial_port5);
    mutable NP_uart::Driver driver_uart5 = NP_uart::Driver(platform_uart5);

    mutable Platform_uart platform_uart6 = Platform_uart(serial_port6);
    mutable NP_uart::Driver driver_uart6 = NP_uart::Driver(platform_uart6);

    std::array<NP_uart::Driver*, 5> driver_uarts = {&driver_uart2, &driver_uart3, &driver_uart4, &driver_uart5, &driver_uart6};
    std::array<Platform_uart*, 5> platform_uart = {&platform_uart2, &platform_uart3, &platform_uart4, &platform_uart5, &platform_uart6};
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
    	uart_num = param_uavstatus_uart_set.get();
    	std::array<const char*, 5> uart_names = {"uart2", "uart3", "uart4", "uart5", "uart6"};
		while (!driver_uarts[uart_num]->configure(watchdog_)) {
			platform_uart[uart_num]->portSetBaudRate(115200);
			os::lowsyslog("%s init failed\n", uart_names[uart_num]);
			pauseOneSec();
		}
		os::lowsyslog("%s init success\n", uart_names[uart_num]);
		uart_init_success = true;
    }

    void tryRun() const
    {
    	uint8_t uart_num = param_uavstatus_uart_set.get();
        do
        {
			watchdog_.reset();
			driver_uarts[uart_num]->spin(1);
        }
        while (shouldKeepGoing());
    }

    void TransToAC(const NP_uart::Send_data& fix) const
    {
//    	os::lowsyslog("TransToAC...%d\n", fix.len);
    	if(fix.len > 0)
    	{
    		platform_uart2.portWrite(&fix.buffer[0], fix.len);
    	}

    }
    void TransToSDK(const NP_uart::Send_data& fix) const
    {
    	if(fix.len > 0)
    	{
        	for(int i = 1; i < 5; ++i)
        	{
        		platform_uart[i]->portWrite(fix.buffer, fix.len);
        	}
    	}
    }

public:
    virtual ~GnssThread() { }

    void send_direct(const ua::Ahrs& msg)
    {
    	uint8_t send_buf[36] = {};
    	uint8_t check_sum = 0;

    	if(arm_height_flag == 1)
    	{
    		arm_height = msg.height_ellipsoid_cm;
    		arm_height_flag = 0;
    		heigth_record_flag = 1;
    	}
    	if(arm_height_flag == 0 && heigth_record_flag ==0)
    	{
    		arm_height = msg.height_ellipsoid_cm;
    	}

    	send_buf[0] = 0xF5;
    	send_buf[1] = 0xD5;
    	send_buf[2] = 0X01;
    	send_buf[3] = 0x24;
    	seq++;
    	send_buf[4] = (seq & 0xff);
    	send_buf[5] = (seq & 0xff00) >> 8;

    	uint8_t uav_id = param_uav_id_set.get();
    	send_buf[6] = uav_id;

    	uint8_t uav_ip = param_uav_ip_set.get();
    	send_buf[7] = uav_ip;
    	send_buf[8] = 144;
    	send_buf[9] = 168;
    	send_buf[10] = 192;

    	//lon
		int lon = msg.longitude_deg_1e7;
		send_buf[11] = (lon & 0xff);
		send_buf[12] = (lon & 0xff00) >> 8;
		send_buf[13] = (lon & 0xff0000) >> 16;
		send_buf[14] = (lon & 0xff000000) >> 24;

		//lat
		int lat = msg.latitude_deg_1e7;
		send_buf[15] = (lat & 0xff);
		send_buf[16] = (lat & 0xff00) >> 8;
		send_buf[17] = (lat & 0xff0000) >> 16;
		send_buf[18] = (lat & 0xff000000) >> 24;

    	int alt = (msg.height_ellipsoid_cm - arm_height)/20;
    	send_buf[19] = (alt & 0xff);
    	send_buf[20] = (alt & 0xff00) >> 8;

    	int alt_ellipsoid = msg.height_ellipsoid_cm/20;
    	send_buf[21] = (alt_ellipsoid & 0xff);
    	send_buf[22] = (alt_ellipsoid & 0xff00) >> 8;

    	int16_t yaw = msg.yaw;
    	send_buf[23] = (yaw & 0xff);
    	send_buf[24] = (yaw & 0xff00) >> 8;

    	int16_t pitch = msg.pitch;
		send_buf[25] = (pitch & 0xff);
		send_buf[26] = (pitch & 0xff00) >> 8;

		int16_t roll = msg.roll;
		send_buf[27] = (roll & 0xff);
		send_buf[28] = (roll & 0xff00) >> 8;

    	send_buf[29] = 0;
    	send_buf[30] = 0;
		send_buf[31] = 0;
		send_buf[32] = 0;
		send_buf[33] = 0;
		send_buf[34] = 0;

    	for(uint8_t i=0;i<35;i++)
    	{
    	  check_sum += send_buf[i];
    	}
    	send_buf[35] =  check_sum & 0x7F;

    	platform_uart[uart_num]->portWrite(send_buf, sizeof(send_buf));
    }

    void main() override
    {
        watchdog_.startMSec(1000);
        setName("gnss");
//        driver_uart2.on_fix = std::bind(&GnssThread::TransToSDK, this, std::placeholders::_1);
//    	for (int i = 1; i < 5; ++i)
//    	{
//    		driver_uarts[i]->on_fix = std::bind(&GnssThread::TransToAC, this, std::placeholders::_1);
//    	}

        pauseOneSec();  // Waiting for the receiver to boot

        node::markComponentInitialized(node::ComponentID::Gnss);

        while (shouldKeepGoing())
        {
            pauseOneSec();
            os::lowsyslog("Black init...\n");
            tryInit();
            tryRun();
            node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_ERROR);
        }

        os::lowsyslog("Black driver terminated\n");
        while (true)
        {
            pauseOneSec();   // We don't exit the thread because GNSS driver termination is not fatal
        }
    }

    void stop() override
    {
        keep_going_ = false;
    }

    void printUbloxInfo()
	{
		return driver_uart3.printUbloxBasicInfo();
	}
} gnss_thread;

}

void init()
{
    (void)gnss_thread.start(HIGHPRIO - 5);
	static uavcan::Subscriber<ua::Ahrs> ahrs_sub(node::getNode());
	const int ahrs_sub_start_res = ahrs_sub.start(
	   [&](const uavcan::ReceivedDataStructure<ua::Ahrs>& msg)
	   {
		 const auto ts = uavcan_stm32::clock::getMonotonic();
		 if ((ts - Ahrs_send_time).toMSec() > 1*50 && uart_init_success == true)
		 {
			gnss_thread.send_direct(msg);
		 }
	   });

	if (ahrs_sub_start_res < 0)
	{
		os::lowsyslog("sub fail\n");
	}

	static uavcan::Subscriber<ua::VehicleState1Hz> VehicleState_sub(node::getNode());
	const int VehicleState_sub_start_res = VehicleState_sub.start(
	   [&](const uavcan::ReceivedDataStructure<ua::VehicleState1Hz>& msg)
	   {
			if(arm_height_flag ==0 &&  msg.arm==1 &&  heigth_record_flag ==0)
			{
				arm_height_flag =1;
			}
	   });

	if (VehicleState_sub_start_res < 0)
	{
		os::lowsyslog("sub fail\n");
	}
}

void stop()
{
    gnss_thread.stop();
}

void printUbloxInfo()
{
	return gnss_thread.printUbloxInfo();
}
}
