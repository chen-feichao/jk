/*
 * Copyright (C) 2016  Zubax Robotics  <info@zubax.com>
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

#include "cli.hpp"
#include <board/board.hpp>
//#include <board/usb_cdc_acm.hpp>
#include <unistd.h>
#include <cstdio>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/util/base64.hpp>
#include <zubax_chibios/util/shell.hpp>
#include <ch.hpp>
#include <hal.h>
#include "board/ublox.hpp"
#include "node.hpp"
#include "drone_task.hpp"
#include "drone_motor.hpp"  // 添加 drone_motor 头文件

namespace cli
{
namespace
{

//class BaroCommand : public os::shell::ICommandHandler
//{
//    const char* getName() const override { return "baro"; }
//
//    void execute(os::shell::BaseChannelWrapper& ios, int argc, char** argv) override
//	{
//		if (argc < 2)
//		{
//			ios.print("baro [ info ]\n");
//		}
//		else
//		{
//			if (std::strcmp(argv[1], "info") == 0)
//			{
//				baro::printBaroInfo();
//			}
//		}
//	}
//} static cmd_baro;

class GnssCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "gnss"; }

    void execute(os::shell::BaseChannelWrapper& ios, int argc, char** argv) override
	{
		if (argc < 2)
		{
			ios.print("gnss [ info ]\n");
		}
		else
		{
			if (std::strcmp(argv[1], "info") == 0)
			{
//				gnss::printUbloxInfo();
			}
		}
	}
} static cmd_gnss;

class CfgCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "cfg"; }

    void execute(os::shell::BaseChannelWrapper&, int argc, char** argv) override
	{
    	argc--;
    	argv++;

    	os::config::executeCLICommand(argc, argv);
	}
} static cmd_cfg;

class SysCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "sys"; }

    void execute(os::shell::BaseChannelWrapper& ios, int argc, char** argv) override
	{
    	bool help = false;

    	if (argc < 2)
		{
    		help = true;
		}
		else
		{
			if (std::strcmp(argv[1], "info") == 0)
			{
				ios.print("product_id: '%s'\n", PRODUCT_ID_STRING);
				ios.print("product_name: '%s'\n", PRODUCT_NAME_STRING);
				ios.print("mode: bootloader\n");

				ios.print("fw_version: '%u.%u'\n", FW_VERSION_MAJOR, FW_VERSION_MINOR);
				ios.print("fw_vcs_commit: %x\n", GIT_HASH); // print lower-case hex
				ios.print("fw_build_date: %s\n", __DATE__);

				{
					auto hw_version = board::detectHardwareVersion();
					ios.print("hw_version: '%u.%u'\n", hw_version.major, hw_version.minor);
				}

				{
					char base64_buf[os::base64::predictEncodedDataLength(std::tuple_size<board::DeviceSignature>::value) + 1];
					board::UniqueID uid;
					board::readUniqueID(uid);
					ios.print("hw_unique_id: '%s'\n", os::base64::encode(uid, base64_buf));

					board::DeviceSignature signature;
					if (board::tryReadDeviceSignature(signature))
					{
						ios.print("hw_signature: '%s'\n", os::base64::encode(signature, base64_buf));
					}
				}
			}
			else if (std::strcmp(argv[1], "reboot") == 0)
			{
				os::requestReboot();
			}
			else if (std::strcmp(argv[1], "time") == 0)
			{
				ios.print("MonotonicTime: %lld UtcTime: %lld\n",
				    	        node::getNode().getMonotonicTime().toUSec(), node::getNode().getUtcTime().toUSec());
			}
			else
			{
				help = true;
			}
		}

    	if(help)
    	{
    		ios.print("sys [ info | reboot | time ]\n");
    	}
	}
} static cmd_sys;

class CLIThread : public chibios_rt::BaseStaticThread<2048>
{
    os::shell::Shell<> shell_;

    void main() override
    {
        //const auto usb_port = board::usb_cdc_acm::getSerialUSBDriver();
        const auto uart_port = &STDOUT_SD;

        while (!os::isRebootRequested())
        {
        	/*
            const bool using_usb = os::getStdIOStream() == reinterpret_cast<::BaseChannel*>(usb_port);
            const bool usb_connected = board::usb_cdc_acm::getState() == board::usb_cdc_acm::State::Connected;

            if (using_usb != usb_connected)
            {
                DEBUG_LOG("Switching to %s\n", usb_connected ? "USB" : "UART");
                os::setStdIOStream(usb_connected ?
                                   reinterpret_cast<::BaseChannel*>(usb_port) :
                                   reinterpret_cast<::BaseChannel*>(uart_port));
                shell_.reset();
            }
            */
        	//os::setStdIOStream(reinterpret_cast<::BaseChannel*>(uart_port));
        	//shell_.reset();

            os::shell::BaseChannelWrapper wrapper(os::getStdIOStream());
            shell_.runFor(wrapper, 100);
        }

        //DEBUG_LOG("Disconnecting USB\n");
        os::setStdIOStream(reinterpret_cast<::BaseChannel*>(uart_port));
        //usbDisconnectBus(board::usb_cdc_acm::getSerialUSBDriver()->config->usbp);
    }

    static os::shell::Shell<>::Prompt renderPrompt()
    {
    	return os::heapless::concatenate(PRODUCT_ID_STRING, "> ");
    }

public:
    CLIThread() :
        shell_(&CLIThread::renderPrompt)
    {
    	shell_.addCommandHandler(&cmd_sys);
        shell_.addCommandHandler(&cmd_cfg);
        shell_.addCommandHandler(&cmd_gnss);
        // 旧的 motor/express 命令已移除
//        shell_.addCommandHandler(&cmd_baro);
    }

    virtual ~CLIThread() { }
} cli_thread;

} // namespace

void init()
{
    cli_thread.start(LOWPRIO + 1);
}

}
