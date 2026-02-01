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

#include "tfminis.hpp"
#include "node.hpp"

#include "../../UA_UAVCAN/config.h"
#include <uavcan/protocol/debug/KeyValue.hpp> // uavcan.protocol.debug.KeyValue

#include <ch.hpp>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/util/helpers.hpp>
#include <unistd.h>

namespace tfminis
{
namespace
{
static auto& I2CD = I2CD1;

os::config::Param<unsigned> param_gnss_fix_prio("uavcan.prio-tfminis",
                                                15,
                                                uavcan::TransferPriority::NumericallyMin,
                                                uavcan::TransferPriority::NumericallyMax);

#if ENABLE_TOF_CONFIG_TOOL
os::config::Param<unsigned> param_tof_target_address("tof_target_address",
                                                10,
                                                uavcan::TransferPriority::NumericallyMin,
                                                127);
os::config::Param<bool> param_tof_force_uart("tof_force_uart", false);
os::config::Param<bool> param_tof_config("tof_config", false);
os::config::Param<bool> param_tof_ignore_bot("tof_ignore_bot", false);
os::config::Param<unsigned> param_tof_ignore_address("tof_ignore_address",
                                                15,
                                                11,
                                                16);
#endif

const unsigned defaultAddress = 0x10;
const unsigned maxAddress = 127;
const uint8_t TOF_MAX_NUM = 6;
const uint8_t i2c_address_default[6] = {0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10};

uint64_t _trans_success_timestamp = 0;


const uint8_t CMD_FW_VERSION[4] =         { 0x5A, 0x04, 0x01, 0x5F};
const uint8_t CMD_SYSTEM_RESET[4] =       { 0x5A, 0x04, 0x02, 0x60};
const uint8_t CMD_SYSRESET_SUCCESS[5] =   { 0x5A, 0x05, 0x02, 0x00, 0X60};
const uint8_t CMD_OUTPUT_FORMAT_CM[5] =   { 0x5A, 0x05, 0x05, 0x01, 0x65};
const uint8_t CMD_ENABLE_DATA_OUTPUT[5] = { 0x5A, 0x05, 0x07, 0x01, 0x67};
const uint8_t CMD_FRAME_RATE_250HZ[6] =   { 0x5A, 0x06, 0x03, 0xFA, 0x00, 0x5D};
const uint8_t CMD_SAVE_SETTINGS[4] =      { 0x5A, 0x04, 0x11, 0x6F};
const uint8_t CMD_SAVE_SUCCESS[5] =      { 0x5A, 0x05, 0x11, 0x00, 0X70};
const uint8_t CMD_GET_MEASURE[5] = 		  {0x5A, 0x05, 0x00, 0x01, 0x60};
const uint8_t CMD_IO_50M[5] = 		  {0x5A, 0x05, 0x5A, 0x02, 0xBB};
const uint8_t CMD_IO_2M[5] = 		  {0x5A, 0x05, 0x5A, 0x00, 0xB9};



bool tof_i2c_transfer(const unsigned Address, const uint8_t *txbuf, size_t txbytes, uint8_t *rxbuf, size_t rxbytes, systime_t timeout, bool waiflag)
{
    i2cAcquireBus(&I2CD);
    msg_t status = i2cMasterTransmitTimeout(&I2CD, Address, txbuf, txbytes, NULL, 0, timeout);
    if (status != MSG_OK)
    {
    	return false;
//        os::lowsyslog("i2c cfg %d err %u\n", int(status), unsigned(i2cGetErrors(&I2CD)));
    }


    if(waiflag)
    {
    	chThdSleepMilliseconds(100);
    }
    chThdSleepMilliseconds(1);
    if(rxbytes > 0)
    {
		status = i2cMasterReceiveTimeout(&I2CD, Address, rxbuf, rxbytes, timeout);
		if (status != MSG_OK)
		{
			chThdSleepMilliseconds(1);
//			os::lowsyslog("i2c recv %d err %u\n", int(status), unsigned(i2cGetErrors(&I2CD)));
			return false;
		}
    }
    i2cReleaseBus(&I2CD);
    return status == MSG_OK;
}

const uint8_t cmd_set_address[5] = {0x5A, 0X05, 0X0B, 0X10, 0X00};
const uint8_t cmd_save_config[4] = {0x5A, 0X04, 0X11, 0X6F};
#if ENABLE_TOF_CONFIG_TOOL
uint8_t cmd_set_uart[5] = {0x5A, 0X05, 0X0A, 0X00, 0x00};


//const uint8_t *cmds[] = {
//    CMD_OUTPUT_FORMAT_CM,
//    CMD_FRAME_RATE_250HZ,
//    CMD_ENABLE_DATA_OUTPUT,
//	CMD_IO_50M
//};

void MinipI2cScanBus(os::watchdog::Timer& wdt)
{
	uint8_t dummy = 0x55;
	static uavcan::Logger logger(node::getNode());
	logger.setLevel(uavcan::protocol::debug::LogLevel::INFO);
	char str[20];
	uint8_t i =0;
	for(uint8_t n = 1; n <= maxAddress; n++)
	{
		if(param_tof_ignore_bot.get())
		{
			if(n==param_tof_ignore_address.get()) continue;
		}

	    wdt.reset();
//		os::lowsyslog("detect i2c address %x : ", n);
		if(MSG_OK == i2cMasterTransmitTimeout(&I2CD, n, &dummy, 1, NULL, 0, MS2ST(2)))
		{

			sprintf(str, "i2c address is :0x%x", n);
			logger.logInfo("tof", str);

			if(param_tof_force_uart.get())
			{
				for(i=0;i<(sizeof(cmd_set_uart)- 1);i++)
				{
					cmd_set_uart[4] += cmd_set_uart[i] & 0xff;
				}
				if(MSG_OK == i2cMasterTransmitTimeout(&I2CD, n, cmd_set_uart, sizeof(cmd_set_uart), NULL, 0, MS2ST(2)))
				{
					i2cMasterTransmitTimeout(&I2CD, n, cmd_save_config, sizeof(cmd_save_config), NULL, 0, MS2ST(2));
					logger.logInfo("tof", "config uart mode");
				}
			}

			if((param_tof_target_address.get() != n))
			{
				cmd_set_address[3] = param_tof_target_address.get();

				for(uint8_t i=0;i<4;i++)
				{
					cmd_set_address[4] += cmd_set_address[i] & 0xff;
				}

				if(tof_i2c_transfer(n, cmd_set_address, sizeof(cmd_set_address), NULL, 0, MS2ST(2), true))	//change address
				{
					while(i2cMasterTransmitTimeout(&I2CD, cmd_set_address[3], &dummy, 1, NULL, 0, MS2ST(2)) != MSG_OK);

//					for (i = 0; i < 3; i++)
//					{
//						if(tof_i2c_transfer(cmd_set_address[3], cmds[i],  sizeof(cmds[i]), nullptr, 0, MS2ST(2), true) != true)
//						{
//							logger.logInfo("tof", "config wrong :%d", i);
//						}
//					}
//					if(tof_i2c_transfer(cmd_set_address[3], cmd_save_config, sizeof(cmd_save_config), NULL, 0, MS2ST(2), true) == true) //save config
//					{
//						logger.logInfo("tof", "address has changed");
//					}
//					else
//					{
//						logger.logInfo("tof", "address config fail");
//					}
				}
			}
		}
	}
}
#endif


void publish_dist(uint16_t * dis_hor, uint16_t * dis_ver)
{
	uint8_t count = 0;

	ua::Distance msg;

	msg.bitmask_hor = 0;
	msg.bitmask_hor_ver = 0;

	for(count = 0; count < 8; count++)
	{
		msg.dis_hor[count] = dis_hor[count];

		if((dis_hor[count] > ua::Distance::min_distance) && (dis_hor[count] < ua::Distance::max_distance))
		{
			msg.bitmask_hor |= (1<<count);
		}
	}

	for(count = 0; count < 2; count++)
	{
		msg.dis_ver[count] = dis_ver[count];

		if((dis_ver[count] > ua::Distance::min_distance) && (dis_ver[count] < ua::Distance::max_distance))
		{
			msg.bitmask_hor_ver |= (1<<count);
		}
	}

	node::Lock locker;
	static uavcan::Publisher<ua::Distance> pub(node::getNode());

	EXECUTE_ONCE_NON_THREAD_SAFE
	{
		pub.setPriority(param_gnss_fix_prio.get());
	}

	(void)pub.broadcast(msg);
}




bool tofInit(os::watchdog::Timer& wdt)
{
	 wdt.reset();
#if ENABLE_TOF_CONFIG_TOOL
    while(param_tof_config.get())
    {
    	MinipI2cScanBus(wdt);
    	chThdSleepMilliseconds(500);
    }
#else
#endif
	static uavcan::Logger logger(node::getNode());
	logger.setLevel(uavcan::protocol::debug::LogLevel::INFO);
	uint8_t back_buf[5],back_buf2[5];
    for(uint8_t j=0; j<6; j++)
    {
			memset(back_buf, 0, sizeof(back_buf));
			memset(back_buf2, 0, sizeof(back_buf2));

    		logger.logInfo("tof", "config ::0x%x", i2c_address_default[j]);

    		if((tof_i2c_transfer(i2c_address_default[j], CMD_IO_50M,  sizeof(CMD_IO_50M), back_buf, sizeof(back_buf), MS2ST(2), false) != true)
    			|| memcmp(back_buf, CMD_IO_50M, sizeof(back_buf))!=0)//config and check
    		{
    			logger.logInfo("tof", "config wrong :0x%x, back_buf:%x,%x,%x,%x,%x", i2c_address_default[j],back_buf[0],back_buf[1],back_buf[2],back_buf[3],back_buf[4]);
    		}

			if((tof_i2c_transfer(i2c_address_default[j], CMD_SAVE_SETTINGS, sizeof(CMD_SAVE_SETTINGS), back_buf2, sizeof(back_buf2), MS2ST(2), true) == true)
			   && memcmp(back_buf2, CMD_SAVE_SUCCESS, sizeof(back_buf))==0) //save and check
			{
				logger.logInfo("tof", "cmd_save_config");
			}
			else
			{
				logger.logInfo("tof", "cmd_save_config fail");
			}
    }

    return true;
}


static const I2CConfig I2CCfg =
{
    OPMODE_I2C,
	100000,
	STD_DUTY_CYCLE,
};

bool tofRead()
{
    MinipDataStruct data{};
	uint8_t measure[11];

	uint16_t dis_hor[8] = {ua::Distance::max_distance}; /* clockwise 0 45 90 135 180 225 270 315 */
	uint16_t dis_ver[2] = {ua::Distance::max_distance}; /* up down */
	std::fill(dis_hor, dis_hor + 8, ua::Distance::max_distance);
	std::fill(dis_ver, dis_ver + 2, ua::Distance::max_distance);
	uint64_t now = uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
	for(uint8_t num = 0; num < TOF_MAX_NUM; num++)
	{
		if(tof_i2c_transfer(i2c_address_default[num], CMD_GET_MEASURE, sizeof(CMD_GET_MEASURE), measure, sizeof(measure), MS2ST(2), false))
		{
			data.dist = (uint16_t)measure[2] + (((uint16_t)measure[3]) << 8);
			data.amp  = (uint16_t)measure[4] + (((uint16_t)measure[5]) << 8);
			data.tick_ms = (uint32_t)measure[6] + (((uint32_t)measure[7]) << 8) + (((uint32_t)measure[8]) << 16) + (((uint32_t)measure[9]) << 24);
 			if(num < 4)
 			{
 				dis_hor[num* 2] = data.dist;
 			}
 			else
 			{
 				dis_ver[num - 4] = data.dist;
 			}
 			_trans_success_timestamp = now;
// 			os::lowsyslog("%x, %d\n", i2c_address_default[num], data.dist);
		}
		else
		{
			if((now - _trans_success_timestamp) > 1 * 1000 *1000)
			{
				i2cStop(&I2CD1);
				i2cStart(&I2CD1, &I2CCfg);
				_trans_success_timestamp = now;
				os::lowsyslog("i2cStart\n");
			}
		}
	}



	publish_dist(dis_hor, dis_ver);

	return true;
}


class TfminisThread : public chibios_rt::BaseStaticThread<3000>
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
        while (shouldKeepGoing() && !tofInit(watchdog_))
        {
            os::lowsyslog("Tfminis driver init failed\n");
            pauseOneSec();
        }
    }

    void tryRun() const
    {
        do
        {
            watchdog_.reset();
            tofRead();
            chThdSleepMilliseconds(50);
        }
        while (shouldKeepGoing());
    }

public:
    virtual ~TfminisThread() { }
//    uavcan::Logger _logger(node::getNode().a);
    void main() override
    {
        watchdog_.startMSec(1000);
        setName("Tfminis");

        pauseOneSec();  // Waiting for the receiver to boot

        node::markComponentInitialized(node::ComponentID::Gnss);

        while (shouldKeepGoing())
        {
            pauseOneSec();
            os::lowsyslog("Tfminis init...\n");
            tryInit();
            tryRun();
            node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_ERROR);
        }

        os::lowsyslog("Tfminis driver terminated\n");
        while (true)
        {
            pauseOneSec();   // We don't exit the thread because GNSS driver termination is not fatal
        }
    }

    void stop() override
    {
        keep_going_ = false;
    }
} Tfminis_Thread;

}

void init()
{
//	if (logger.init() < 0) {
//		 os::lowsyslog("Failed to init the logger\n");
//	}
//	logger.setLevel(uavcan::protocol::debug::LogLevel::INFO);

    (void)Tfminis_Thread.start(HIGHPRIO - 5);
}

void stop()
{
	Tfminis_Thread.stop();
}

}
