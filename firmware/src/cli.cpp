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
#include "modbus_task.hpp"
#include "modbus_motor.hpp"  // 添加 modbus_motor 头文件
#include "linear_motor.hpp"
#include "express_cabinet.hpp"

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

class MotorCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "motor"; }

    void execute(os::shell::BaseChannelWrapper& ios, int argc, char** argv) override
    {
        // 创建电机控制器实例，设备ID为1
        // static modbus_motor::ModbusMotorController motor_cli(6, 0x05, modbus_task1);
        
        if (argc < 2)
        {
            ios.print("motor [ info | status | enable | disable | multi_enable | multi_disable | stop | reset | set_position <0-3> | get_encoder | monitor | set_id <0-255> | linear_motor <0-1> ]\n");
        }
        else
        {
            if (std::strcmp(argv[1], "info") == 0)
            {
				// motor_cli.updateEnableStatus();
				// motor_cli.getMultiPositionStatus();
				// motor_cli.getEmergencyStatus();
				// motor_cli.updatePositionStatus();
				// motor_cli.getEncoder();
                // motor_cli.getVoltage();
				
                // ios.print("Modbus Motor Controller Information:\n");
                // ios.print("  Protocol: Modbus RTU\n");
                // ios.print("  Device ID: %d\n", motor_cli._device_id);
                // ios.print("  Baudrate: 115200\n");
                // ios.print("  Position Points: 0-3 (4 positions)\n");
                // ios.print("  Registers:\n");
                // ios.print("    Enable: %s\n", motor_cli._enable_motor.current ? "Enabled" : "Disabled");
                // ios.print("    Multi Position: %s\n", motor_cli._multi_position.current ? "Enabled" : "Disabled");
                // ios.print("    Position: %d\n", motor_cli._position.current);
                // ios.print("    Emergency: %s\n", motor_cli._emergency_stop.current ? "Enabled" : "Disabled");
                // ios.print("    Encoder: %ld\n", motor_cli._encoder.current);
                // ios.print("    Voltage: %d\n", motor_cli._voltage.current);

                motor_cli.printState();
            }
            else if (std::strcmp(argv[1], "enable") == 0)
            {
                bool result = motor_cli.enableMotor(true);
                // ios.print("Motor enabled\n");
                ios.print("Motor enabled, result: %s\n", result ? "success" : "failed");
            }
            else if (std::strcmp(argv[1], "disable") == 0)
            {
                motor_cli.enableMotor(false);
                ios.print("Motor disabled\n");
            }
            else if (std::strcmp(argv[1], "multi_enable") == 0)
            {
                motor_cli.enableMultiPosition(true);
                ios.print("Multi position mode enabled\n");
            }
            else if (std::strcmp(argv[1], "multi_disable") == 0)
            {
                motor_cli.enableMultiPosition(false);
                ios.print("Multi position mode disabled\n");
            }
            else if (std::strcmp(argv[1], "stop") == 0)
            {
                motor_cli.emergencyStop(true);
                ios.print("Emergency stop activated\n");
            }
            else if (std::strcmp(argv[1], "reset") == 0)
            {
                motor_cli.emergencyStop(false);
                ios.print("Emergency stop reset\n");
            }
            else if (std::strcmp(argv[1], "set_position") == 0)
            {
                if (argc < 3)
                {
                    ios.print("Usage: motor set_position <0-3>\n");
                    ios.print("  Set motor to specific position (0-3)\n");
                }
                else
                {
                    int position = std::atoi(argv[2]);
                    if (position >= 0 && position <= 3)
                    {
                        motor_cli.setPosition(static_cast<uint8_t>(position));
                        // ios.print("Motor position set to %d\n", position);
                    }
                    else
                    {
                        ios.print("Invalid position. Must be 0-3\n");
                    }
                }
            }
            else if (std::strcmp(argv[1], "get_encoder") == 0)
            {
                ios.print("Encoder value: %ld\n", motor_cli.getEncoder());
            }
			else if (std::strcmp(argv[1], "monitor") == 0)
			{
				motor_cli.updateState();
			}
            else if (std::strcmp(argv[1], "set_id") == 0)
            {
                if (argc < 3)
                {
                    ios.print("Usage: motor set_id <0-255>\n");
                }
                else
                {
                    uint8_t id = std::atoi(argv[2]);
                    motor_cli.setID(id);
                    ios.print("Motor ID set to %d\n", id);
                }
            }
            else if (std::strcmp(argv[1], "linear_motor") == 0)
            {
                if (argc < 4)
                {
                    ios.print("Usage: motor linear_motor <16-21> <16-21> <0-1>\n");
                }
                else
                {
                    uint16_t p = std::atoi(argv[2]);
                    uint16_t n = std::atoi(argv[3]);
                    uint16_t position = std::atoi(argv[4]);

                    linear_motor_cli.setPN(p, n);
                    linear_motor_cli.setPosition(position);
                    ios.print("[Linear motor %u %u] set position to %d\n", p, n, position);
                }
            }
            else if (std::strcmp(argv[1], "switch") == 0)
            {
                if (argc < 3)
                {
                    ios.print("Usage: motor switch port: <0-20> state: <0-1>\n");
                }
                else 
                {
                    uint16_t switch_motor_port = std::atoi(argv[2]);
                    uint16_t switch_motor_state = std::atoi(argv[3]);
                    switch_motor_cli.setPort(switch_motor_port);
                    switch_motor_cli.setState(static_cast<linear_motor::SwitchMotor_State>(switch_motor_state));
                    // ios.print("[cli]switch_motor %d %d\n", switch_motor_port, switch_motor_state);
                }
            }
            else if (std::strcmp(argv[1], "switch_time") == 0)
            {
                if (argc < 4)
                {
                    ios.print("Usage: motor switch_time port: <0-20> state: <0-1>\n");
                }
                else 
                {
                    uint16_t switch_motor_port = std::atoi(argv[2]);
                    uint16_t switch_motor_state = std::atoi(argv[3]);
                    door_motor_cli.setPort(switch_motor_port);
                    door_motor_cli.setState(static_cast<linear_motor::SwitchMotor_State>(switch_motor_state));
                    // ios.print("[cli]switch_motor %d %d\n", switch_motor_port, switch_motor_state);
                }
            }
            else
            {
                ios.print("Unknown command. Use 'motor' for help.\n");
            }
        }
    }
} static cmd_motor;

class ExpressCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "express"; }

    void execute(os::shell::BaseChannelWrapper& ios, int argc, char** argv) override
    {
        if (argc < 2)
        {
            ios.print("Usage: express [ pull | push | stop | start | home | switch | mode | state | release_box | clamp_box | start_pull ]\n");
        }
        else if (std::strcmp(argv[1], "pull") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express pull <0-10>\n");
            }
            else
            {
                express_cabinet::cli_express_pull = std::atoi(argv[2]);
                ios.print("[cli]express pull %d\n", express_cabinet::cli_express_pull);
            }
        }
        else if (std::strcmp(argv[1], "push") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express push <0-10>\n");
            }
            else
            {
                express_cabinet::cli_express_push = std::atoi(argv[2]);
                ios.print("[cli]express push %d\n", express_cabinet::cli_express_push);
            }
        }
        else if (std::strcmp(argv[1], "stop") == 0)
        {
            if (argc<3)
            {
                ios.print("Usage: express stop <0-2>");
            }
            else {
                express_cabinet::cli_express_stop = std::atoi(argv[2]);
                ios.print("[cli]express push %d\n", express_cabinet::cli_express_push);
            }
        }
        else if (std::strcmp(argv[1], "start") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express start <0-10>\n");
            }
            else
            {
                express_cabinet::cli_express_start = std::atoi(argv[2]);
                ios.print("[cli]express start %d\n", express_cabinet::cli_express_start);
            }
            ios.print("[cli]express start\n");
        }
        else if (std::strcmp(argv[1], "home") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express home <0-10>\n");
            }
            else
            {
                express_cabinet::cli_express_home = std::atoi(argv[2]);
                ios.print("[cli]express home %d\n", express_cabinet::cli_express_home);
            }
        }
        else if (std::strcmp(argv[1], "switch") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express switch <0-20> <0-1>\n");
            }
            else
            {
                uint16_t switch_motor_num = std::atoi(argv[2]);
                uint16_t switch_motor_state = std::atoi(argv[3]);
                switch_motor_cli.setState(static_cast<linear_motor::SwitchMotor_State>(switch_motor_state));
                // ios.print("[cli]express switch_motor %d %d\n", switch_motor_num, switch_motor_state);
            }
        }
        else if (std::strcmp(argv[1], "switch_time") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express switch_time <0-20> <0-1>\n");
            }
            else
            {
                uint16_t switch_motor_num = std::atoi(argv[2]);
                uint16_t switch_motor_state = std::atoi(argv[3]);
                door_motor_cli.setState(static_cast<linear_motor::SwitchMotor_State>(switch_motor_state));
                // ios.print("[cli]express switch_motor %d %d\n", switch_motor_num, switch_motor_state);
            }
        }
        else if (std::strcmp(argv[1], "mode") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express mode <0-1>\n");
            }
            else
            {
                express_cabinet::cli_express_mode = std::atoi(argv[2]);
                express_cabinet::cli_express_state_change = true;
                ios.print("[cli]express mode %d\n", express_cabinet::cli_express_mode);
            }
        }
        else if (std::strcmp(argv[1], "state") == 0)
        {
            if (argc < 4)
            {
                ios.print("Usage: express mode <0-3> state <0-1> x <1-3>\n");
            }
            else
            {
                express_cabinet::cli_express_mode = std::atoi(argv[2]);
                express_cabinet::cli_express_state = std::atoi(argv[3]);
                express_cabinet::cli_express_x = std::atoi(argv[4]);
                express_cabinet::cli_express_state_change = true;
                ios.print("[cli]express mode %d, state %d, x %d\n", 
                    express_cabinet::cli_express_mode, express_cabinet::cli_express_state, express_cabinet::cli_express_x);
            }
        }
        else if (std::strcmp(argv[1], "release_box") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express release_box <0-1>\n");
            }
            else 
            {
                express_cabinet::cli_express_box_release = std::atoi(argv[2]);
                ios.print("[cli]express release_box %d\n", express_cabinet::cli_express_box_release);
            }
        }
        else if (std::strcmp(argv[1], "clamp_box") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express clamp_box <0-1>\n");
            }
            else 
            {
                express_cabinet::cli_express_box_clamp = std::atoi(argv[2]);
                ios.print("[cli]express clamp_box %d\n", express_cabinet::cli_express_box_clamp);
            }
        }
        else if (std::strcmp(argv[1], "start_pull") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express start_pull <0-1>\n");
            }
            else 
            {
                express_cabinet::cli_express_start_pull = std::atoi(argv[2]);
                ios.print("[cli]express start_pull %d\n", express_cabinet::cli_express_start_pull);
            }
        }
        else if (std::strcmp(argv[1], "drone_clamp") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express drone_clamp <0-1>\n");
            }
            else {
                express_cabinet::cli_express_drone_clamp = std::atoi(argv[2]);
                ios.print("[cli]express drone_clamp %d\n", express_cabinet::cli_express_drone_clamp);
            }
        }
        else if (std::strcmp(argv[1], "drone_release") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express drone_release <0-1>\n");
            }
            else {
                express_cabinet::cli_express_drone_release = std::atoi(argv[2]);
                ios.print("[cli]express drone_release %d\n", express_cabinet::cli_express_drone_release);
            }
        }
        else if (std::strcmp(argv[1], "return_push") == 0)
        {
            if (argc < 3)
            {
                ios.print("Usage: express return_push <0-1>\n");
            }
            else {
                express_cabinet::cli_express_return_push = std::atoi(argv[2]);
                ios.print("[cli]express return_push %d\n", express_cabinet::cli_express_return_push);
            }
        }
        else
        {
            ios.print("Unknown command. Use 'express ' for help.\n");
        }
    }
} static cmd_express;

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
        shell_.addCommandHandler(&cmd_motor);  // 添加电机命令处理器
        shell_.addCommandHandler(&cmd_express);  // 添加快递柜命令处理器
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
