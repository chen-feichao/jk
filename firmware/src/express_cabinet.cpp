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

#include "express_cabinet.hpp"

#include "linear_motor.hpp"
#include <uavcan/uavcan.hpp>
#include <zubax_chibios/os.hpp>
#include <unistd.h>
#include <cstring>
#include "node.hpp"
#include "../UA_UAVCAN/dsdl/generated/ua/RcChannelsOverride.hpp"
#include <ctime>
#include <uavcan/equipment/range_sensor/Measurement.hpp>
#include "../../UA_UAVCAN/config.h"
#include "sys/unistd.h"
#include "zubax_chibios/sys/sys.hpp"
#include <uavcan/protocol/debug/KeyValue.hpp>
#include <zubax_chibios/util/helpers.hpp>
// #include "ecef_gnss.hpp"

using namespace time_literals;

modbus_task::ModbusTask modbus_task1{6, 115200, 50, 20};  // 定义
modbus_task::ModbusTask modbus_task2{3, 38400, 10, 20};  // 定义

// 创建电机控制器实例，设备ID为1
modbus_motor::ModbusMotorController motor_cli("motor_cli", 6, 0x01, modbus_task1);
modbus_motor::ModbusMotorController m3_x_test("m3_x_test", 6, 0x03, modbus_task1);  // X axis motor for testing
linear_motor::LinearMotor linear_motor_cli("linear_motor_cli", 3, 0x03, modbus_task2, 23, 24);
linear_motor::SwitchMotor switch_motor_cli("switch_motor_cli", 3, 0x03, modbus_task2, 10);
linear_motor::SwitchMotor door_motor_cli("door_motor_cli", 3, 0x03, modbus_task2, 10, 200_ms);

namespace express_cabinet
{

uint8_t uart_num =4;
bool uart_init_success = false;

uint16_t cli_putter_num = 0;
uint16_t cli_linear_position = 0;
uint16_t cli_express_start = 0;
uint16_t cli_express_pull = 0;
uint16_t cli_express_push = 0;
uint16_t cli_express_stop = 0;
uint16_t cli_express_home = 0;

uint16_t cli_express_mode = 0;
uint16_t cli_express_state = 0;
uint16_t cli_express_x = 0;
bool cli_express_state_change = false; 

uint16_t cli_express_box_release = 0;
uint16_t cli_express_box_clamp = 0;
uint16_t cli_express_start_pull = 0;

uint16_t cli_express_drone_clamp = 0;
uint16_t cli_express_drone_release = 0;
uint16_t cli_express_return_push = 0;

int8_t test_mode_steper_motor = 0;
// systime_t test_mode_steper_reversal_time = 0; // s

namespace
{
SerialDriver* const serial_port2 = &SD2;
SerialDriver* const serial_port3 = &SD3;
SerialDriver* const serial_port4 = &SD4;
SerialDriver* const serial_port5 = &SD5;
SerialDriver* const serial_port6 = &SD6;

os::config::Param<unsigned> param_cabinet_uart_set("cabinet_uart_set",2,1,4); //3.4.5.6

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

class ExpressCabinetThread : public chibios_rt::BaseStaticThread<3000>
{
    bool keep_going_ = true;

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

    uint8_t response_buffer[64];

    modbus_motor::ModbusMotorController m1_roller_door{"m1_roller_doors", 6, 0x01, modbus_task1};
    modbus_motor::ModbusMotorController m2_lift_big{"m2_lift_big", 6, 0x02, modbus_task1};
    modbus_motor::ModbusMotorController m3_x{"m3_x", 6, 0x03, modbus_task1};
    modbus_motor::ModbusMotorController m4_y{"m4_y", 6, 0x04, modbus_task1};
    modbus_motor::ModbusMotorController m5_lift_small{"m5_lift_small", 6, 0x05, modbus_task1};
    modbus_motor::ModbusMotorController m6_fill{"m6_fill", 6, 0x06, modbus_task1};

    scheduler::SensorScheduler sensor_scheduler;

    linear_motor::LinearMotor upper_putter_motor{"upper_putter_motor", 3, 0x03, modbus_task2, 23, 24};
    linear_motor::LinearMotor middle_putter_motor{"middle_putter_motor", 3, 0x03, modbus_task2, 25, 26};
    linear_motor::LinearMotor lower_putter_motor{"lower_putter_motor", 3, 0x03, modbus_task2, 27, 28};

    steper_motor::SteperMotor upper_stepper_motor{&PWMD3, 3, GPIOE, 10};
    steper_motor::SteperMotor middle_stepper_motor{&PWMD3, 0, GPIOE, 8};
    steper_motor::SteperMotor lower_stepper_motor{&PWMD3, 1, GPIOE, 7};
    steper_motor::SteperMotor lift_stepper_motor{&PWMD4, 3, GPIOD, 11};

    touch_detection::TouchDetection upper_touch{"upper_touch", GPIOA, 15};
    touch_detection::TouchDetection middle_touch{"middle_touch", GPIOA, 8};
    touch_detection::TouchDetection lower_touch{"lower_touch", GPIOC, 8};
    touch_detection::TouchDetection lift_touch{"lift_touch", GPIOD, 13};

    linear_motor::SwitchMotor upper_tray_lock{"upper_tray_lock", 3, 0x03, modbus_task2, 15};
    linear_motor::SwitchMotor middle_tray_lock{"middle_tray_lock", 3, 0x03, modbus_task2, 14};
    linear_motor::SwitchMotor lower_tray_lock{"lower_tray_lock", 3, 0x03, modbus_task2, 13};

    linear_motor::SwitchMotor upper_door_lock{"upper_door_lock", 3, 0x03, modbus_task2, 10, 200_ms};
    linear_motor::SwitchMotor middle_door_lock{"middle_door_lock", 3, 0x03, modbus_task2, 11, 200_ms};
    linear_motor::SwitchMotor lower_door_lock{"lower_door_lock", 3, 0x03, modbus_task2, 12, 200_ms};

    hrt_abstime update_time = 0;
    systime_t update_time_ch = 0;

    hrt_abstime test_mode_steper_reversal_time = 0;

    // ExpressCabinetState _state{ExpressCabinetState::Init};
    // ExpressCabinetInitState _init_state{ExpressCabinetInitState::Start};
    ExpressCabinetTimedState _state;
    ExpressCabinetInitTimedState _init_state;
    ExpressCabinetPullTimedState _pull_state;
    ExpressCabinetPushTimedState _push_state;
    int16_t _express_x = 0;
    int16_t tray_lock_count = 0;

    bool _is_box_release = false;
    bool _is_box_clamp = false;
    bool _is_start_pull = false;

    // ExpressCabinetPushTimedState cmd
    bool _is_drone_clamp = false;
    bool _is_drone_release = false;
    bool _is_return_push = false;

    // Add ECEF GNSS instance
    // ecef_gnss::EcefGnss ecef_gnss_sensor{"ecef_gnss_sensor"};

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

    void tryInit() 
    {
    	uart_num = param_cabinet_uart_set.get();
    	std::array<const char*, 5> uart_names = {"uart2", "uart3", "uart4", "uart5", "uart6"};
		while (!driver_uarts[uart_num]->configure(watchdog_)) {
			platform_uart[uart_num]->portSetBaudRate(115200);
			os::lowsyslog("%s init failed\n", uart_names[uart_num]);
			pauseOneSec();
		}
		os::lowsyslog("%s init success\n", uart_names[uart_num]);
		uart_init_success = true;

        // modbus_motor::initSerialPort(6, 115200);
        // modbus_task1.initSerialPort(115200);
        os::lowsyslog("\n");
        modbus_task1.startOnce(HIGHPRIO);
        modbus_task2.startOnce(HIGHPRIO - 5);

        // linear_motor::init(3); //uart3
        // modbus_motor init
        os::lowsyslog("\n");
        motor_cli.init();
        m1_roller_door.init();
        m1_roller_door.setPositionEncoderMap(roller_door_encoder_map);
        m2_lift_big.init();
        m2_lift_big.setPositionEncoderMap(lift_big_encoder_map);
        m3_x.init();
        m3_x.setPositionEncoderMap(x_encoder_map);
        m4_y.init();
        m4_y.setPositionEncoderMap(y_encoder_map);
        m5_lift_small.init();
        m5_lift_small.setPositionEncoderMap(lift_small_encoder_map);
        m6_fill.init();
        m6_fill.setPositionEncoderMap(lift_fill_encoder_map);

        // linear_motor init
        os::lowsyslog("\n");
        upper_putter_motor.init(GPIOC, 13, GPIOE, 6);
        middle_putter_motor.init(GPIOE, 5, GPIOE, 4);
        lower_putter_motor.init(GPIOE, 3, GPIOE, 1);

        os::lowsyslog("\n");
        upper_tray_lock.init();
        middle_tray_lock.init();
        lower_tray_lock.init();

        os::lowsyslog("\n");
        upper_door_lock.init();
        middle_door_lock.init();
        lower_door_lock.init();

        // steper_motor init
        os::lowsyslog("\n");
        steper_motor::init();
        upper_stepper_motor.init();
        upper_stepper_motor.setReverse(-1);
        middle_stepper_motor.init();
        middle_stepper_motor.setReverse(-1);
        lower_stepper_motor.init();
        lower_stepper_motor.setReverse(-1);
        lift_stepper_motor.init();
        lift_stepper_motor.setReverse(-1);

        // touch detection init
        os::lowsyslog("\n");
        upper_touch.init();
        middle_touch.init();
        lower_touch.init();
        lift_touch.init();

        // Initialize ECEF GNSS sensor
        // ecef_gnss_sensor.init();

        os::lowsyslog("\n");
        sensor_scheduler.registerSensor(&motor_cli, 1);  // 更新频率5hz
        sensor_scheduler.registerSensor(&m1_roller_door, 1);  // 更新频率5hz
        sensor_scheduler.registerSensor(&m2_lift_big, 1);  // 更新频率2hz
        sensor_scheduler.registerSensor(&m3_x, 1);  // 更新频率2hz
        sensor_scheduler.registerSensor(&m4_y, 1);  // 更新频率2hz
        sensor_scheduler.registerSensor(&m5_lift_small, 1);  // 更新频率2hz
        sensor_scheduler.registerSensor(&m6_fill, 1);  // 更新频率2hz

        sensor_scheduler.registerSensor(&upper_putter_motor, 1);
        sensor_scheduler.registerSensor(&middle_putter_motor, 1);
        sensor_scheduler.registerSensor(&lower_putter_motor, 1);

        sensor_scheduler.registerSensor(&upper_tray_lock, 1);
        sensor_scheduler.registerSensor(&middle_tray_lock, 1);
        sensor_scheduler.registerSensor(&lower_tray_lock, 1);

        sensor_scheduler.registerSensor(&upper_door_lock, 1);
        sensor_scheduler.registerSensor(&middle_door_lock, 1);
        sensor_scheduler.registerSensor(&lower_door_lock, 1);

        sensor_scheduler.registerSensor(&upper_touch, 5);
        sensor_scheduler.registerSensor(&middle_touch, 5);
        sensor_scheduler.registerSensor(&lower_touch, 5);
        sensor_scheduler.registerSensor(&lift_touch, 5);

        // Register ECEF GNSS sensor in scheduler
        // sensor_scheduler.registerSensor(&ecef_gnss_sensor, 5);  // Update frequency 1Hz
        
        sensor_scheduler.startScheduler();

        update_time = hrt_absolute_time();
        test_mode_steper_reversal_time = hrt_absolute_time();
        update_time_ch = chVTGetSystemTime();

        // express cabinet init success
        _state.init(ExpressCabinetState::Init, 5000);        // 5 second timeout
        _init_state.init(ExpressCabinetInitState::Nothing, 10000); // 3 second timeout
        _pull_state.init(ExpressCabinetPullState::Pull_Nothing, 10000); // 3 second timeout
        _push_state.init(ExpressCabinetPushState::Push_Nothing, 10000); // 3 second timeout
        _express_x = -1;
        tray_lock_count = 0;

        _is_box_release = false;
        _is_box_clamp = false;
        _is_start_pull = false;

        _is_drone_clamp = false;
        _is_drone_release = false;
        _is_return_push = false;

    }

    void expressCabinetInit()
    {
        switch(_init_state.get()) {
            case ExpressCabinetInitState::Start:
                // Check if all motors are valid
                if (m1_roller_door.isValid() &&
                    m2_lift_big.isValid() &&
                    m3_x.isValid() &&
                    m4_y.isValid() &&
                    m5_lift_small.isValid() &&
                    m6_fill.isValid() &&
                    upper_putter_motor.isValid() &&
                    middle_putter_motor.isValid() &&
                    lower_putter_motor.isValid() &&
                    upper_tray_lock.isValid() &&
                    middle_tray_lock.isValid() &&
                    lower_tray_lock.isValid() &&
                    upper_door_lock.isValid() &&
                    middle_door_lock.isValid() &&
                    lower_door_lock.isValid()) {
                    os::lowsyslog("All motors are valid\n");
                    _init_state.setState(ExpressCabinetInitState::Lift_small, 10000);

                } else if(_init_state.isTimeout()) {
                    // os::lowsyslog("Some motors are invalid\n");
                }
                break;

            case ExpressCabinetInitState::Roller_door:
                if(_init_state.isTimeout()) {
                    os::lowsyslog("Roller_door timeout\n");

                    _init_state.resetTime();

                    os::lowsyslog("m1_roller_door encoder: %ld\n", m1_roller_door._encoder.current);
                }
                else if(m1_roller_door.isEncoderNearPosition(ROLLER_DOOR_POS_CLOSE)) {
                    _init_state.setState(ExpressCabinetInitState::Lift_stepper, 10000);
                    if( _init_state.getTimeInAction() > 5000) {
                        _init_state.updateActionTime();
                        // os::lowsyslog("init ok");
                    }
                }
                else if(m1_roller_door.getSpeed() > 100) {
                    _init_state.setState(ExpressCabinetInitState::Lift_stepper, 10000);
                    // os::lowsyslog("init ok");
                }
                else if(_init_state.getTimeInAction() > 3000) {
                    _init_state.updateActionTime();
                    os::lowsyslog("%lu, m1_roller_door.enableMotor(true);\n", _init_state.getTimeInAction());
                    os::lowsyslog("m1_roller_door speed %d\n", m1_roller_door.getSpeed());
                    m1_roller_door.enableMotor(true);
                    m1_roller_door.setPosition(ROLLER_DOOR_POS_CLOSE);
                }
                break;

            case ExpressCabinetInitState::Lift_big:
                if(_init_state.isTimeout()) {
                    os::lowsyslog("Lift_big timeout\n");
                    os::lowsyslog("m2_lift_big encoder: %ld\n", m2_lift_big.getEncoder());
                    _init_state.resetTime();
                }
                else {
                    if(abs(m2_lift_big.getEncoder()) < abs(m2_lift_big.getEncoderTargetForPosition(LIFT_BIG_POS_MIDDLE 
                        && m2_lift_big.getPosition() == LIFT_BIG_POS_LOWER))) {
                        _init_state.setState(ExpressCabinetInitState::X, 10000);
                    }
                    else if(_init_state.getTimeInAction() > 3000 
                        && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == LIFT_BIG_POS_LOWER)) {
                        _init_state.updateActionTime();
                        m2_lift_big.enableMotor(true);
                        m2_lift_big.setPosition(LIFT_BIG_POS_LOWER);

                        // os::lowsyslog("m2_lift_big position: %d\n", m2_lift_big.getPosition());
                    }
                }
                break;

            case ExpressCabinetInitState::X:
                if(_init_state.isTimeout()) {
                    os::lowsyslog("X motor timeout\n");

                    _init_state.resetTime();

                    os::lowsyslog("X encoder: %ld\n", m3_x._encoder.current);
                }
                else if ( m3_x.isEncoderNearPosition(X_POS_RELEASE) ) {
                    _init_state.setState(ExpressCabinetInitState::Y, 10000);
                } 
                else if( m3_x.getSpeed() > 100 ) {
                    _init_state.setState(ExpressCabinetInitState::Y, 10000);
                }
                else if ( (_init_state.getTimeInAction() > 3000) 
                    && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_RELEASE)) {
                    _init_state.updateActionTime();
                    os::lowsyslog("%lu, m3_x.enableMotor(true);\n", _init_state.getTimeInAction());
                    os::lowsyslog("m3_x speed %d\n", m3_x.getSpeed());
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_RELEASE);
                }
                break;
                
            case ExpressCabinetInitState::Y:
                if(_init_state.isTimeout()) {
                    os::lowsyslog("Y motor timeout\n");

                    _init_state.resetTime();

                    os::lowsyslog("Y encoder: %ld\n", m4_y._encoder.current);
                }
                else if ( m4_y.isEncoderNearPosition(Y_POS_RELEASE) ) {
                    _init_state.setState(ExpressCabinetInitState::Fill, 10000);
                } 
                else if( m4_y.getSpeed() < -100 ) {
                    _init_state.setState(ExpressCabinetInitState::Fill, 10000);
                }
                else if ( (_init_state.getTimeInAction() > 3000) 
                    && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_RELEASE) ) {
                    _init_state.updateActionTime();
                    os::lowsyslog("%lu, m4_y.enableMotor(true);\n", _init_state.getTimeInAction());
                    os::lowsyslog("m4_y speed %d\n", m4_y.getSpeed());
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_RELEASE);
                }
                break;

            case ExpressCabinetInitState::Lift_small:
                if(_init_state.isTimeout()) {
                    os::lowsyslog("Lift_small timeout\n");

                    _init_state.resetTime();
                }
                else if(m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_LOWER)) {
                    _init_state.setState(ExpressCabinetInitState::Lift_big, 10000);
                }
                else if(m5_lift_small.getSpeed() > 100) {
                    _init_state.setState(ExpressCabinetInitState::Lift_big, 10000);
                }
                else if(_init_state.getTimeInAction() > 3000 
                    && !m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_LOWER)) {
                    _init_state.updateActionTime();
                    os::lowsyslog("m5_lift_small speed %d\n", m5_lift_small.getSpeed());
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_LOWER);
                }
                break;

            case ExpressCabinetInitState::Fill:
                if(_init_state.isTimeout()) {
                    os::lowsyslog("Fill motor timeout\n");

                    _init_state.resetTime();

                    os::lowsyslog("Fill encoder: %ld\n", m6_fill._encoder.current);
                }
                else if ( m6_fill.isEncoderNearPosition(FILL_POS_CLOSE) ) {
                    _init_state.setState(ExpressCabinetInitState::Roller_door, 10000);
                } 
                else if( m6_fill.getSpeed() > 100 ) {
                    _init_state.setState(ExpressCabinetInitState::Roller_door, 10000);
                }
                else if ( (_init_state.getTimeInAction() > 3000) 
                    && !(m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_CLOSE)) {
                    _init_state.updateActionTime();
                    os::lowsyslog("%lu, m6_fill.enableMotor(true);\n", _init_state.getTimeInAction());
                    os::lowsyslog("m6_fill speed %d\n", m6_fill.getSpeed());
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_CLOSE);
                }
                break;  

            case ExpressCabinetInitState::Lift_stepper:
            case ExpressCabinetInitState::Middle_stepper:
            case ExpressCabinetInitState::Lower_stepper:
            case ExpressCabinetInitState::Upper_stepper:
                _init_state.updateActionTime();
                lift_stepper_motor.stop();
                upper_stepper_motor.stop();
                middle_stepper_motor.stop();
                lower_stepper_motor.stop();
                _init_state.setState(ExpressCabinetInitState::Upper_putter, 10000);
                break;

            case ExpressCabinetInitState::Upper_putter:
            case ExpressCabinetInitState::Middle_putter:
            case ExpressCabinetInitState::Lower_putter:
                _init_state.updateActionTime();
                upper_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                middle_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                lower_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                _init_state.setState(ExpressCabinetInitState::Upper_tray_lock, 10000);
                break;

            case ExpressCabinetInitState::Upper_tray_lock:
            case ExpressCabinetInitState::Middle_tray_lock:
            case ExpressCabinetInitState::Lower_tray_lock:
                _init_state.updateActionTime();
                upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                usleep(1000_ms);
                middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                usleep(1000_ms);
                lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                usleep(1000_ms);
                _init_state.setState(ExpressCabinetInitState::Upper_door_lock, 10000);
                break;

            case ExpressCabinetInitState::Upper_door_lock:
            case ExpressCabinetInitState::Middle_door_lock:
            case ExpressCabinetInitState::Lower_door_lock:
                _init_state.updateActionTime();
                upper_door_lock.setState(linear_motor::SwitchMotor_State::OFF);
                usleep(1000_ms);
                middle_door_lock.setState(linear_motor::SwitchMotor_State::OFF);
                usleep(1000_ms);
                lower_door_lock.setState(linear_motor::SwitchMotor_State::OFF);
                usleep(1000_ms);
                _init_state.setState(ExpressCabinetInitState::Nothing, 10000);
                break;


            case ExpressCabinetInitState::ALL_Open:
                static uint16_t count = 0;
                if( _init_state.getTimeInAction() > 100) {
                    count ++;
                    _init_state.updateActionTime();
                }

                if( count == 10 ) {
                    m1_roller_door.enableMotor(true);
                    m1_roller_door.setPosition(ROLLER_DOOR_POS_OPEN);
                    count++;
                }
                else if( count == 20 ) {
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(LIFT_BIG_POS_MAX);
                    count++;
                }
                else if( count == 30 ) {
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_CLAMP);
                    count++;
                }
                else if( count == 40 ) {
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_CLAMP_AGAIN);
                    count++;
                }
                else if( count == 50 ) {
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_PUSH);
                    count++;
                }
                else if( count == 60 ) {
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_OPEN);
                    count++;
                }

                else if( count == 70 ) {
                    upper_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                    middle_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                    lower_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                    count++;
                }

                else if( count == 80 ) {
                    upper_putter_motor.setPosition(linear_motor::Putter_State::Push);
                    middle_putter_motor.setPosition(linear_motor::Putter_State::Push);
                    lower_putter_motor.setPosition(linear_motor::Putter_State::Push);
                    count++;
                }

                else if( count == 90 ) {
                    upper_tray_lock.setState(linear_motor::SwitchMotor_State::ON);
                    count++;
                }
                else if( count == 100 ) {
                    middle_tray_lock.setState(linear_motor::SwitchMotor_State::ON);
                    count++;
                }
                else if( count == 110 ) {
                    lower_tray_lock.setState(linear_motor::SwitchMotor_State::ON);
                    count++;
                }

                else if( count == 120 ) {
                    upper_door_lock.setState(linear_motor::SwitchMotor_State::ON);
                    count++;
                }
                else if( count == 130 ) {
                    middle_door_lock.setState(linear_motor::SwitchMotor_State::ON);
                    count++;
                }
                else if( count == 140 ) {
                    lower_door_lock.setState(linear_motor::SwitchMotor_State::ON);
                    count++;
                }

                else if( count == 150 ) {
                    _init_state.setState(ExpressCabinetInitState::Nothing, 10000);
                    count = 0;
                }

                break;

            case ExpressCabinetInitState::Nothing:
                if(_init_state.getTimeInState() > 3000) {
                    _init_state.resetTime();
                    os::lowsyslog("Nothing");
                }
                break;
            default:
                break;
        }
    }

    void expressCabinetRun()
    {
        if(_state.get() == ExpressCabinetState::Running) {
            _state.setState(ExpressCabinetState::Stop, 5000);
        }
    }

    void expressCabinetPull()
    {
        switch(_pull_state.get()) {
            case ExpressCabinetPullState::Pull_ready:
                if ( m2_lift_big.isEncoderNearPosition(LIFT_BIG_POS_LOWER) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_start, 10000);
                }
                else if (abs(m2_lift_big.getEncoder()) < abs(m2_lift_big.getEncoderTargetForPosition(LIFT_BIG_POS_MIDDLE))) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_start, 10000);
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == LIFT_BIG_POS_LOWER)) {
                    _pull_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(LIFT_BIG_POS_LOWER);
                }

                break;
            case ExpressCabinetPullState::Pull_start:
                _pull_state.setState(ExpressCabinetPullState::Pull_roller_door_open, 10000);
                break;
            
            case ExpressCabinetPullState::Pull_roller_door_open:
                if ( m1_roller_door.isEncoderNearPosition(ROLLER_DOOR_POS_OPEN) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_fill_open, 10000);
                }
                else if(m1_roller_door.getSpeed() < -100) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_fill_open, 10000);
                    // os::lowsyslog("init ok");
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m1_roller_door.getEnable() && m1_roller_door.getPosition() == ROLLER_DOOR_POS_OPEN)) {
                    _pull_state.updateActionTime();
                    m1_roller_door.enableMotor(true);
                    m1_roller_door.setPosition(ROLLER_DOOR_POS_OPEN);
                }
                break;
            
            case ExpressCabinetPullState::Pull_fill_open:
                if ( m6_fill.isEncoderNearPosition(FILL_POS_OPEN) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_x_release, 10000);
                }
                else if(m6_fill.getSpeed() < -100) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_x_release, 10000);
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_OPEN)) {
                    _pull_state.updateActionTime();
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_OPEN);
                }
                break;


            case ExpressCabinetPullState::Pull_x_release:
                if ( m3_x.isEncoderNearPosition(X_POS_RELEASE) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_y_release, 10000);
                }
                else if(m3_x.getSpeed() > 100) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_y_release, 10000);
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_RELEASE)) {
                    _pull_state.updateActionTime();
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_RELEASE);
                }
                break;

            case ExpressCabinetPullState::Pull_y_release:
                if ( m4_y.isEncoderNearPosition(Y_POS_RELEASE) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_big_x, 10000);
                }
                else if(m4_y.getSpeed() > 100) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_big_x, 10000);
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_RELEASE)) {
                    _pull_state.updateActionTime();
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_RELEASE);
                }
                break;

            case ExpressCabinetPullState::Pull_lift_big_x:
                if ( m2_lift_big.isEncoderNearPosition(_express_x - 1) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_small_lower, 10000);
                }
                else if(m2_lift_big.getSpeed() > 100) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_small_lower, 10000);
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == _express_x - 1)) {
                    _pull_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(_express_x - 1);
                }
                break;

            case ExpressCabinetPullState::Pull_lift_small_lower:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_LOWER) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_tray_lock_x_open, 10000);
                }
                else if(_pull_state.getTimeInAction() > 3000
                && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_LOWER)) {
                    _pull_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_LOWER);
                }
                break;

            case ExpressCabinetPullState::Pull_tray_lock_x_open:
                switch(_express_x) {
                    case 1:
                        if(lower_tray_lock.getState() == linear_motor::SwitchMotor_State::OFF && _pull_state.getTimeInAction() > 1000) {
                            _pull_state.setState(ExpressCabinetPullState::Pull_stepper_run, 10000);
                            tray_lock_count = 0;
                        }
                        else if(tray_lock_count == 0 ) {
                            _pull_state.updateActionTime();
                            lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                            lower_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                            tray_lock_count++;
                        }
                        break;
                    case 2:
                        if(middle_tray_lock.getState() == linear_motor::SwitchMotor_State::OFF && _pull_state.getTimeInAction() > 1000) {
                            _pull_state.setState(ExpressCabinetPullState::Pull_stepper_run, 10000);
                            tray_lock_count = 0;
                        }
                        else if(tray_lock_count == 0 ) {
                            _pull_state.updateActionTime();
                            middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                            middle_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                            tray_lock_count++;
                        }
                        break;
                    case 3:
                        if(upper_tray_lock.getState() == linear_motor::SwitchMotor_State::OFF && _pull_state.getTimeInAction() > 1000) {
                            _pull_state.setState(ExpressCabinetPullState::Pull_stepper_run, 10000);
                            tray_lock_count = 0;
                        }
                        else if(tray_lock_count == 0 ) {
                            _pull_state.updateActionTime();
                            upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                            upper_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                            tray_lock_count++;
                        }
                        break;
                }
                break;

            case ExpressCabinetPullState::Pull_stepper_run:
                switch(_express_x) {
                    case 1:
                        _pull_state.updateActionTime();
                        lower_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        break;
                    case 2:
                        _pull_state.updateActionTime();
                        middle_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        break;
                    case 3:
                        _pull_state.updateActionTime();
                        lower_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        break;
                }
                _pull_state.setState(ExpressCabinetPullState::Pull_stepper_stop, 10000);
                break;

            case ExpressCabinetPullState::Pull_stepper_stop:
                switch(_express_x) {
                    case 1:
                        if(lower_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _pull_state.updateActionTime();
                            _pull_state.setState(ExpressCabinetPullState::Pull_lift_big_max, 10000);
                        }
                        break;
                    case 2:
                        if(middle_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _pull_state.updateActionTime();
                            _pull_state.setState(ExpressCabinetPullState::Pull_lift_big_max, 10000);
                        }
                        break;
                    case 3:
                        if(upper_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _pull_state.updateActionTime();
                            _pull_state.setState(ExpressCabinetPullState::Pull_lift_big_max, 10000);
                        }
                        break;
                }
                break;

            case Pull_lift_big_max:
                if ( m2_lift_big.isEncoderNearPosition(LIFT_BIG_POS_MAX) || abs(m2_lift_big.getEncoder()) > abs(ENCODER_POS_LIFT_BIG_MIDDLE)) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_small_pull, 10000);
                }
                else if( _pull_state.action_count == 0 && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == LIFT_BIG_POS_MAX) ) {
                    // os::lowsyslog("Pull_lift_big_max action : %lu , in state : %lu\n", _pull_state.getTimeInAction(), _pull_state.getTimeInState());
                    _pull_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(LIFT_BIG_POS_MAX);
                }
                break;
                
            case ExpressCabinetPullState::Pull_lift_small_pull:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_PULL) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_box_clamp, 10000);
                }
                else if( _pull_state.action_count == 0 && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_PULL) ) {
                    // os::lowsyslog("Pull_lift_small_pull action : %lu , in state : %lu\n", _pull_state.getTimeInAction(), _pull_state.getTimeInState());
                    _pull_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_PULL);
                }
                break;

            case ExpressCabinetPullState::Pull_box_clamp:
                if ( _is_box_clamp ) {
                    _pull_state.updateActionTime();
                    _pull_state.setState(ExpressCabinetPullState::Pull_box_clamp_x, 10000);
                    _is_box_clamp = false;
                }
                break;

            case ExpressCabinetPullState::Pull_box_clamp_x:
                if ( m3_x.isEncoderNearPosition(X_POS_CLAMP) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_box_clamp_y, 10000);
                }
                else if(_pull_state.getActionCount() == 0 && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_CLAMP)) {
                    _pull_state.updateActionTime();
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_CLAMP);
                }
                break;
                
            case ExpressCabinetPullState::Pull_box_clamp_y:
                if ( m4_y.isEncoderNearPosition(Y_POS_CLAMP_AGAIN) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_box_release, 10000);
                }
                else if(_pull_state.getActionCount() == 0 && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_CLAMP)) {
                    _pull_state.updateActionTime();
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_CLAMP_AGAIN);
                }
                break;

            case ExpressCabinetPullState::Pull_box_release:
                if ( _is_box_release ) {
                    _pull_state.updateActionTime();
                    _pull_state.setState(ExpressCabinetPullState::Pull_box_release_x, 10000);
                    _is_box_release = false;
                }
                break;

            case ExpressCabinetPullState::Pull_box_release_x:
                if ( _pull_state.getActionCount() > 0 ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_box_release_y, 10000);
                }
                else if(_pull_state.getActionCount() == 0 && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_RELEASE)) {
                    _pull_state.updateActionTime();
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_RELEASE);
                }
                break;
                
            case ExpressCabinetPullState::Pull_box_release_y:
                if ( m3_x.isEncoderNearPosition(X_POS_RELEASE) && m4_y.isEncoderNearPosition(Y_POS_RELEASE) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_start_pull, 10000);
                }
                else if(_pull_state.getActionCount() == 0 && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_RELEASE)) {
                    _pull_state.updateActionTime();
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_RELEASE);
                }
                break;

            case ExpressCabinetPullState::Pull_start_pull:
                if ( _is_start_pull ) {
                    _pull_state.updateActionTime();
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_big_x_again, 10000);
                    _is_start_pull = false;
                }
                break;

            case ExpressCabinetPullState::Pull_lift_big_x_again:
                if ( m2_lift_big.isEncoderNearPosition(_express_x - 1) || (_pull_state.getActionCount() > 0 && m2_lift_big.getPosition() == _express_x - 1) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_lift_small_lower_again, 10000);
                }
                else if( _pull_state.getActionCount() == 0 && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == _express_x - 1)) {
                    os::lowsyslog("Pull_lift_big_x_again action : %lu , in state : %lu\n", _pull_state.getTimeInAction(), _pull_state.getTimeInState());
                    _pull_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(_express_x - 1);
                }
                break;

            case ExpressCabinetPullState::Pull_lift_small_lower_again:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_LOWER) && m2_lift_big.isEncoderNearPosition(_express_x - 1) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_roller_door_close, 10000);
                }
                else if( _pull_state.getActionCount() == 0 && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_LOWER)) {
                    _pull_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_LOWER);
                }
                break;

            case ExpressCabinetPullState::Pull_roller_door_close:
                if ( m1_roller_door.isEncoderNearPosition(ROLLER_DOOR_POS_CLOSE) || (m1_roller_door.getEnable() && m1_roller_door.getPosition() == ROLLER_DOOR_POS_CLOSE) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_stepper_run_again, 10000);
                }
                else if( _pull_state.getActionCount() == 0 && !(m1_roller_door.getEnable() && m1_roller_door.getPosition() == FILL_POS_CLOSE)) {
                    _pull_state.updateActionTime();
                    m1_roller_door.enableMotor(true);
                    m1_roller_door.setPosition(ROLLER_DOOR_POS_CLOSE);
                }
                break;

            case ExpressCabinetPullState::Pull_stepper_run_again:
                switch(_express_x) {
                    case 1:
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        lower_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        _pull_state.updateActionTime();
                        break;
                    case 2:
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        middle_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        _pull_state.updateActionTime();
                        break;
                    case 3:
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        upper_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        _pull_state.updateActionTime();
                        break;
                }
                _pull_state.setState(ExpressCabinetPullState::Pull_putter_push_x, 10000);
                break;

            case ExpressCabinetPullState::Pull_putter_push_x:
            case ExpressCabinetPullState::Pull_tray_lock_x_off:
            case ExpressCabinetPullState::Pull_door_lock_x_off:
                switch(_express_x) {
                    case 1:
                        if(lower_stepper_motor.getState() == steper_motor::Steper_State::STOP && lift_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _pull_state.setState(ExpressCabinetPullState::Pull_fill_close, 10000);
                        }
                        break;
                    case 2:
                        if(middle_stepper_motor.getState() == steper_motor::Steper_State::STOP && lift_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _pull_state.setState(ExpressCabinetPullState::Pull_fill_close, 10000);
                        }
                        break;
                    case 3:
                        if(upper_stepper_motor.getState() == steper_motor::Steper_State::STOP && lift_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _pull_state.setState(ExpressCabinetPullState::Pull_fill_close, 10000);
                        }
                        break;
                }
                break;

            case ExpressCabinetPullState::Pull_fill_close:
                if ( m6_fill.isEncoderNearPosition(FILL_POS_CLOSE) || (m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_CLOSE) ) {
                    _pull_state.setState(ExpressCabinetPullState::Pull_end, 10000);
                }
                else if( _pull_state.getActionCount() == 0 && !(m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_CLOSE)) {
                    _pull_state.updateActionTime();
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_CLOSE);
                }
                break;

            case ExpressCabinetPullState::Pull_end:
                os::lowsyslog("Pull_end");
                _pull_state.setState(ExpressCabinetPullState::Pull_Nothing, 10000);
                break;

            default:
                break;
        }
    }
    
    void expressCabinetPush()
    {
        switch(_push_state.get()) {
            case ExpressCabinetPushState::Push_ready:
                if ( m2_lift_big.isEncoderNearPosition(LIFT_BIG_POS_LOWER) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_start, 10000);
                }
                else if (abs(m2_lift_big.getEncoder()) < abs(m2_lift_big.getEncoderTargetForPosition(LIFT_BIG_POS_MIDDLE))) {
                    _push_state.setState(ExpressCabinetPushState::Push_start, 10000);
                }
                else if(_push_state.getActionCount() == 0
                && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == LIFT_BIG_POS_LOWER)) {
                    _push_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(LIFT_BIG_POS_LOWER);
                }
                break;

            case ExpressCabinetPushState::Push_start:
                _push_state.setState(ExpressCabinetPushState::Push_roller_door_open, 10000);
                break;
            
            case ExpressCabinetPushState::Push_roller_door_open:
                if ( m1_roller_door.isEncoderNearPosition(ROLLER_DOOR_POS_OPEN) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_fill_close, 10000);
                }
                else if(_push_state.getActionCount() > 0) {
                    _push_state.setState(ExpressCabinetPushState::Push_fill_close, 10000);
                    // os::lowsyslog("init ok");
                }
                else if(_push_state.getActionCount() == 0
                && !(m1_roller_door.getEnable() && m1_roller_door.getPosition() == ROLLER_DOOR_POS_OPEN)) {
                    _push_state.updateActionTime();
                    m1_roller_door.enableMotor(true);
                    m1_roller_door.setPosition(ROLLER_DOOR_POS_OPEN);
                }
                break;
            
            case ExpressCabinetPushState::Push_fill_close:
                if ( m6_fill.isEncoderNearPosition(FILL_POS_CLOSE) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_x_release, 10000);
                }
                else if(_push_state.getActionCount() > 0) {
                    _push_state.setState(ExpressCabinetPushState::Push_x_release, 10000);
                }
                else if(_push_state.getActionCount() == 0
                && !(m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_CLOSE)) {
                    _push_state.updateActionTime();
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_CLOSE);
                }
                break;


            case ExpressCabinetPushState::Push_x_release:
                if ( m3_x.isEncoderNearPosition(X_POS_RELEASE) || _push_state.getActionCount() > 0) {
                    _push_state.setState(ExpressCabinetPushState::Push_y_release, 10000);
                }
                else if(_push_state.getTimeInAction() > 3000
                && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_RELEASE)) {
                    _push_state.updateActionTime();
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_RELEASE);
                }
                break;

            case ExpressCabinetPushState::Push_y_release:
                if ( m4_y.isEncoderNearPosition(Y_POS_RELEASE) 
                && m3_x.isEncoderNearPosition(X_POS_RELEASE) 
                && m6_fill.isEncoderNearPosition(FILL_POS_CLOSE)) {
                    _push_state.setState(ExpressCabinetPushState::Push_drone_clamp, 10000);
                }
                else if(_push_state.getActionCount() == 0
                && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_RELEASE)) {
                    _push_state.updateActionTime();
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_RELEASE);
                }
                break;

            case ExpressCabinetPushState::Push_drone_clamp:
                if (_is_drone_clamp) {
                    _is_drone_clamp = false;
                    _push_state.setState(ExpressCabinetPushState::Push_drone_clamp_x, 10000);
                } 
                break;

            case ExpressCabinetPushState::Push_drone_clamp_x:
                if ( m3_x.isEncoderNearPosition(X_POS_CLAMP) || abs(m3_x.getEncoder()) > abs((X_POS_CLAMP * 0.1)) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_drone_clamp_y, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_CLAMP)) {
                    _push_state.updateActionTime();
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_CLAMP);
                }
                break;

            case ExpressCabinetPushState::Push_drone_clamp_y:
                if ( m4_y.isEncoderNearPosition(Y_POS_CLAMP_AGAIN) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_fill_open, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_CLAMP_AGAIN)) {
                    _push_state.updateActionTime();
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_CLAMP_AGAIN);
                }
                break;

            case ExpressCabinetPushState::Push_fill_open:
                if ( m6_fill.isEncoderNearPosition(FILL_POS_OPEN) 
                || ((m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_OPEN))
                || _push_state.getActionCount() > 0) {
                    _push_state.setState(ExpressCabinetPushState::Push_lift_big_x, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_OPEN)) {
                    _push_state.updateActionTime();
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_OPEN);
                }
                break;

            case ExpressCabinetPushState::Push_lift_big_x:
                if ( m2_lift_big.isEncoderNearPosition(_express_x - 1) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_lift_small_lower, 10000);
                }
                else if(m2_lift_big.getSpeed() > 100) {
                    _push_state.setState(ExpressCabinetPushState::Push_lift_small_lower, 10000);
                }
                else if(_push_state.getTimeInAction() > 3000
                && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == _express_x - 1)) {
                    _push_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(_express_x - 1);
                }
                break;

            case ExpressCabinetPushState::Push_lift_small_lower:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_LOWER) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_tray_lock_x_open, 10000);
                }
                else if(_push_state.getTimeInAction() > 3000
                && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_LOWER)) {
                    _push_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_LOWER);
                }
                break;

            case ExpressCabinetPushState::Push_tray_lock_x_open:
                switch(_express_x) {
                    case 1:
                        if(lower_tray_lock.getState() == linear_motor::SwitchMotor_State::OFF 
                        && lower_putter_motor.getState() == linear_motor::Putter_State::Pull
                        && _push_state.getTimeInAction() > 1000) {
                            _push_state.setState(ExpressCabinetPushState::Push_stepper_run, 10000);
                        }
                        else if( _push_state.getActionCount() == 0 ) {
                            _push_state.updateActionTime();
                            lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                            lower_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                        }
                        break;
                    case 2:
                        if(middle_tray_lock.getState() == linear_motor::SwitchMotor_State::OFF 
                        && lower_putter_motor.getState() == linear_motor::Putter_State::Pull
                        && _push_state.getTimeInAction() > 1000) {
                            _push_state.setState(ExpressCabinetPushState::Push_stepper_run, 10000);
                            lower_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                        }
                        else if( _push_state.getActionCount() == 0 ) {
                            _push_state.updateActionTime();
                            middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                            middle_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                        }
                        break;
                    case 3:
                        if(upper_tray_lock.getState() == linear_motor::SwitchMotor_State::OFF 
                        && lower_putter_motor.getState() == linear_motor::Putter_State::Pull
                        && _push_state.getTimeInAction() > 1000) {
                            _push_state.setState(ExpressCabinetPushState::Push_stepper_run, 10000);
                        }
                        else if( _push_state.getActionCount() == 0 ) {
                            _push_state.updateActionTime();
                            upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                            upper_putter_motor.setPosition(linear_motor::Putter_State::Pull);
                        }
                        break;
                }
                break;

            case ExpressCabinetPushState::Push_stepper_run:
                switch(_express_x) {
                    case 1:
                        _push_state.updateActionTime();
                        lower_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        break;
                    case 2:
                        _push_state.updateActionTime();
                        middle_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        break;
                    case 3:
                        _push_state.updateActionTime();
                        lower_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        break;
                }
                _push_state.setState(ExpressCabinetPushState::Push_stepper_stop, 10000);
                break;

            case ExpressCabinetPushState::Push_stepper_stop:
                switch(_express_x) {
                    case 1:
                        if(lower_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _push_state.updateActionTime();
                            _push_state.setState(ExpressCabinetPushState::Push_lift_big_max, 10000);
                        }
                        break;
                    case 2:
                        if(middle_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _push_state.updateActionTime();
                            _push_state.setState(ExpressCabinetPushState::Push_lift_big_max, 10000);
                        }
                        break;
                    case 3:
                        if(upper_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _push_state.updateActionTime();
                            _push_state.setState(ExpressCabinetPushState::Push_lift_big_max, 10000);
                        }
                        break;
                }
                break;

            case ExpressCabinetPushState::Push_lift_big_max:
                if ( m2_lift_big.isEncoderNearPosition(LIFT_BIG_POS_MAX) 
                || abs(m2_lift_big.getEncoder()) > abs(ENCODER_POS_LIFT_BIG_MIDDLE)) {
                    _push_state.setState(ExpressCabinetPushState::Push_lift_small_push, 10000);
                }
                else if( _push_state.getActionCount() == 0 && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == LIFT_BIG_POS_MAX) ) {
                    _push_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(LIFT_BIG_POS_MAX);
                }
                break;

            case ExpressCabinetPushState::Push_lift_small_push:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_PUSH) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_drone_release, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_PUSH)) {
                    _push_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_PUSH);
                }
                break;

            case ExpressCabinetPushState::Push_drone_release:
                if(_is_drone_release) {
                    _is_drone_release = false;
                    _push_state.setState(ExpressCabinetPushState::Push_drone_release_x, 10000);
                }
                break;
            
            case ExpressCabinetPushState::Push_drone_release_x:
                if( m3_x.isEncoderNearPosition(X_POS_RELEASE) 
                || _push_state.getActionCount() > 0 ) {
                    _push_state.setState(ExpressCabinetPushState::Push_drone_release_y, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m3_x.getEnable() && m3_x.getPosition() == X_POS_RELEASE)) {
                    _push_state.updateActionTime();
                    m3_x.enableMotor(true);
                    m3_x.setPosition(X_POS_RELEASE);
                }
                break;

            case ExpressCabinetPushState::Push_drone_release_y:
                if ( m3_x.isEncoderNearPosition(X_POS_RELEASE) 
                && m4_y.isEncoderNearPosition(Y_POS_RELEASE) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_lift_small_pull, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m4_y.getEnable() && m4_y.getPosition() == Y_POS_RELEASE)) {
                    _push_state.updateActionTime();
                    m4_y.enableMotor(true);
                    m4_y.setPosition(Y_POS_RELEASE);
                }
                break;

            case ExpressCabinetPushState::Push_lift_small_pull:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_PULL) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_return, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_PULL)) {
                    _push_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_PULL);
                }
                break;

            case ExpressCabinetPushState::Push_return:
                if ( _is_return_push) {
                    _is_return_push = false;
                    _push_state.setState(ExpressCabinetPushState::Push_lift_big_x_again, 10000);
                }
                break;

            case ExpressCabinetPushState::Push_lift_big_x_again:
                if ( m2_lift_big.isEncoderNearPosition(_express_x - 1) || _push_state.getActionCount() > 0) {
                    _push_state.setState(ExpressCabinetPushState::Push_lift_small_lower_again, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == _express_x - 1)) {
                    _push_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(_express_x - 1);
                }
                break;
                
            case ExpressCabinetPushState::Push_lift_small_lower_again:
                if ( m5_lift_small.isEncoderNearPosition(LIFT_SMALL_POS_LOWER) && m2_lift_big.isEncoderNearPosition(_express_x -1) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_roller_door_close, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m5_lift_small.getEnable() && m5_lift_small.getPosition() == LIFT_SMALL_POS_LOWER)) {
                    _push_state.updateActionTime();
                    m5_lift_small.enableMotor(true);
                    m5_lift_small.setPosition(LIFT_SMALL_POS_LOWER);
                }
                break;
            
            case ExpressCabinetPushState::Push_roller_door_close:
                if ( m1_roller_door.isEncoderNearPosition(ROLLER_DOOR_POS_CLOSE) || _push_state.getActionCount() > 0) {
                    _push_state.setState(ExpressCabinetPushState::Push_stepper_pull, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m1_roller_door.getEnable() && m1_roller_door.getPosition() == ROLLER_DOOR_POS_CLOSE)) {
                    _push_state.updateActionTime();
                    m1_roller_door.enableMotor(true);
                    m1_roller_door.setPosition(ROLLER_DOOR_POS_CLOSE);
                }
                break;
                
            case ExpressCabinetPushState::Push_stepper_pull:
                switch(_express_x) {
                    case 1:
                        _push_state.updateActionTime();
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        lower_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        break;
                    case 2:
                        _push_state.updateActionTime();
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        middle_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        break;
                    case 3:
                        _push_state.updateActionTime();
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        upper_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        break;
                }
                _push_state.setState(ExpressCabinetPushState::Push_stepper_pull_stop, 10000);
                break;

            case express_cabinet::ExpressCabinetPushState::Push_stepper_pull_stop:
                switch(_express_x) {
                    case 1:
                        if(lower_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _push_state.updateActionTime();
                            _push_state.setState(ExpressCabinetPushState::Push_lift_big_lower, 10000);
                        }
                        break;
                    case 2:
                        if(middle_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _push_state.updateActionTime();
                            _push_state.setState(ExpressCabinetPushState::Push_lift_big_lower, 10000);
                        }
                        break;
                    case 3:
                        if(upper_stepper_motor.getState() == steper_motor::Steper_State::STOP) {
                            _push_state.updateActionTime();
                            _push_state.setState(ExpressCabinetPushState::Push_lift_big_lower, 10000);
                        }
                        break;
                }
                break;

            case ExpressCabinetPushState::Push_lift_big_lower:
                if ( m2_lift_big.isEncoderNearPosition(LIFT_BIG_POS_LOWER) 
                || abs(m2_lift_big.getEncoder()) < abs(m2_lift_big.getEncoderTargetForPosition(LIFT_BIG_POS_MIDDLE)) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_return_fill_close, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m2_lift_big.getEnable() && m2_lift_big.getPosition() == LIFT_BIG_POS_LOWER)) {
                    _push_state.updateActionTime();
                    m2_lift_big.enableMotor(true);
                    m2_lift_big.setPosition(LIFT_BIG_POS_LOWER);
                }
                break;

            case ExpressCabinetPushState::Push_return_fill_close:
                if ( m6_fill.isEncoderNearPosition(FILL_POS_CLOSE) ) {
                    _push_state.setState(ExpressCabinetPushState::Push_end, 10000);
                }
                else if(_push_state.getActionCount() == 0 && !(m6_fill.getEnable() && m6_fill.getPosition() == FILL_POS_CLOSE)) {
                    _push_state.updateActionTime();
                    m6_fill.enableMotor(true);
                    m6_fill.setPosition(FILL_POS_CLOSE);
                }
                break;

            case ExpressCabinetPushState::Push_end:
                os::lowsyslog("Push end");
                _push_state.setState(ExpressCabinetPushState::Push_Nothing, 10000);
                break;

            default:
                break;
        }
    }

    void expressCabinetStop()
    {
        if(_state.get() == ExpressCabinetState::Stop) {
            _state.setState(ExpressCabinetState::Error, 5000);
        }
    }

    void expressCabinetError()
    {
        if(_state.get() == ExpressCabinetState::Error) {
            _state.setState(ExpressCabinetState::None, 5000);
        }
    }

    void expressCabinetNone()
    {
        if(_state.get() == ExpressCabinetState::None) {
            _state.setState(ExpressCabinetState::Init, 5000);
        }
    }

    void tryRun() 
    {
    	uint8_t uart_num = param_cabinet_uart_set.get();
        do
        {
			watchdog_.reset();
			driver_uarts[uart_num]->spin(1);

            // Check ECEF GNSS data availability
            // if (ecef_gnss_sensor.hasValidGnssData()) {
            //     const ua::EcefGnss& gnss_data = ecef_gnss_sensor.getLatestGnssData();
            //     os::lowsyslog("[express_cabinet] GNSS data - Fix type: %d, Satellites: %d", 
            //                  gnss_data.fix_type, gnss_data.pos_sat);
            //     
            //     // Use GNSS data for positioning or navigation
            //     // handleGnssData(gnss_data);
            // }

            if (cli_express_state_change) {
                _state.setState(ExpressCabinetState(cli_express_mode), 10000);
                switch( _state.get() ){
                    case ExpressCabinetState::Init:
                        _init_state.setState(ExpressCabinetInitState(cli_express_state), 10000);
                        break;
                    case ExpressCabinetState::Pull:
                        _pull_state.setState(ExpressCabinetPullState(cli_express_state), 10000);
                        _express_x = cli_express_x;
                        break;
                    case ExpressCabinetState::Push:
                        _is_drone_clamp = false;
                        _is_drone_release = false;
                        _is_return_push = false;
                        _push_state.setState(ExpressCabinetPushState(cli_express_state), 10000);
                        _express_x = cli_express_x;
                        break;
                    default:
                        break;
                }
                cli_express_state_change = false;
            }

            if (cli_express_box_clamp) {
                _is_box_clamp = true;
                cli_express_box_clamp = 0;
            }

            if (cli_express_box_release) {
                _is_box_release = true;
                cli_express_box_release = 0;
            }

            if (cli_express_start_pull) {
                _is_start_pull = true;
                cli_express_start_pull = 0;
            }

            if (cli_express_drone_clamp) {
                _is_drone_clamp = true;
                cli_express_drone_clamp = 0;
            } 
            else if (cli_express_drone_release) {
                _is_drone_release = true;
                cli_express_drone_release = 0;
            }
            else if (cli_express_return_push) {
                _is_return_push = true;
                cli_express_return_push = 0;
            }

            if (_state.get() == ExpressCabinetState::Init) {
                expressCabinetInit();
            } else if(_state.get() == ExpressCabinetState::Running) {
                expressCabinetRun();
            } else if(_state.get() == ExpressCabinetState::Pull) {
                expressCabinetPull();
            } else if(_state.get() == ExpressCabinetState::Push) {
                expressCabinetPush();
            } else if(_state.get() == ExpressCabinetState::Stop) {
                expressCabinetStop();
            } else if(_state.get() == ExpressCabinetState::Error) {
                expressCabinetError();
            }
            else {
                expressCabinetNone();
            }

            hrt_abstime now_time = hrt_absolute_time();
            if ( now_time - upper_touch.getToggleTime() > 500_ms && upper_touch.getToggleTime() != 0 ) {
                os::lowsyslog("upper_touch touch, upper_stepper_motor state: %d\n", upper_stepper_motor._state);
                // usleep(800000);
                upper_stepper_motor.stop();
                lift_stepper_motor.stop();
                upper_tray_lock.setState(linear_motor::SwitchMotor_State::ON); //电磁铁锁
                upper_putter_motor.setPosition(2);  //推杆压
                upper_touch.resetToggleTime();
            }

            if ( now_time - middle_touch.getToggleTime() > 500_ms && middle_touch.getToggleTime() != 0 ) {
                os::lowsyslog("middle_touch touch, middle_stepper_motor state: %d\n", middle_stepper_motor._state);
                // usleep(800000);
                middle_stepper_motor.stop();
                lift_stepper_motor.stop();
                middle_tray_lock.setState(linear_motor::SwitchMotor_State::ON); //电磁铁锁
                middle_putter_motor.setPosition(2);  //推杆压
                middle_touch.resetToggleTime();
            }

            if ( now_time - lower_touch.getToggleTime() > 500_ms && lower_touch.getToggleTime() != 0 ) {
                os::lowsyslog("lower_touch touch, lower_stepper_motor state: %d\n", lower_stepper_motor._state);
                // usleep(800000);
                lower_stepper_motor.stop();
                lift_stepper_motor.stop();
                lower_tray_lock.setState(linear_motor::SwitchMotor_State::ON); // 电磁铁锁
                lower_putter_motor.setPosition(2);  //推杆压
                lower_touch.resetToggleTime();
            }
            // else if(middle_touch._state == touch_detection::TouchState::Touch 
            //         && middle_touch._state_pre == touch_detection::TouchState::Leave) {
            //     os::lowsyslog("middle_touch leave, middle_stepper_motor state: %d\n", middle_stepper_motor._state);
            // }

            if ( now_time - lift_touch.getToggleTime() > 500_ms && lift_touch.getToggleTime() != 0 ) {
                os::lowsyslog("lift_touch touch, lift_stepper_motor state: %d\n", lift_stepper_motor._state);
                usleep(800000);
                upper_stepper_motor.stop();
                middle_stepper_motor.stop();
                lower_stepper_motor.stop();
                lift_stepper_motor.stop();
                lift_touch.resetToggleTime();
            }
            // else if(lift_touch._state == touch_detection::TouchState::Touch 
            //         && lift_touch._state_pre == touch_detection::TouchState::Touch) {
            //     os::lowsyslog("lift_touch leave, lift_stepper_motor state: %d\n", lift_stepper_motor._state);
            // }
            // steper_motor::Steper_State s1_state = upper_stepper_motor.getState();
            // steper_motor::Steper_State s2_state = middle_stepper_motor.getState();
            // steper_motor::Steper_State s3_state = lower_stepper_motor.getState();
            // steper_motor::Steper_State s4_state = lift_stepper_motor.getState();

            // static uint16_t print_count = 0;
            // if(print_count % 1000 == 0) {

                
            // }
            // if(print_count > 10000) {
            //     print_count = 0;
            // }

            // print_count++;

            hrt_abstime elapsed = hrt_elapsed_time(update_time);

            // os::lowsyslog("Time - elapsed: %llu s\n", elapsed);

            
            if (elapsed >  1_s) {
                update_time = hrt_absolute_time();
                systime_t ch_time = chVTGetSystemTime();
                // os::lowsyslog("\n");
                // os::lowsyslog(" [uavcan]: %llu:%llu.%03llu s\n", (uint64_t)(hrt_absolute_time_to_s(update_time)/60), (uint64_t)(hrt_absolute_time_to_s(update_time) % 60), hrt_absolute_time_to_ms(update_time) % 1000);
                // os::lowsyslog("[systime]: %lu:%lu.%03lu s\n", (uint32_t)(ST2S(ch_time)/60), (uint32_t)(ST2S(ch_time) % 60), ST2MS(ch_time) % 1000);
                // os::lowsyslog("[update_time]: %llu s\n", update_time);
                // os::lowsyslog("Time - elapsed: update_time: %llu ; chtime: %lu; ch time scale: %lu\n", hrt_absolute_time_to_ms(update_time), ch_time, ch_time - update_time_ch);
                // m2_lift_big.printState();
                // os::lowsyslog("m2_lift_big position: %d\n", m2_lift_big.getPosition());
                // os::lowsyslog(" m2 : %d", m2_lift_big.getPosition());

                update_time_ch = ch_time;

                systime_t elapsed_steper_reversal_time = hrt_elapsed_time(test_mode_steper_reversal_time);
                if (test_mode_steper_motor == 0 && elapsed_steper_reversal_time > 10_s) {
                    test_mode_steper_motor = 1;
                    test_mode_steper_reversal_time = hrt_absolute_time();
                }
                else if(test_mode_steper_motor == 1 && elapsed_steper_reversal_time > 20_s) {
                    test_mode_steper_motor = 2;
                    test_mode_steper_reversal_time = hrt_absolute_time();
                } 
                else if(test_mode_steper_motor == 2 && elapsed_steper_reversal_time > 10_s) {
                    test_mode_steper_motor = 3;
                    test_mode_steper_reversal_time = hrt_absolute_time();
                }
                else if(test_mode_steper_motor == 3 && elapsed_steper_reversal_time > 20_s) {
                    test_mode_steper_motor = 0;
                    test_mode_steper_reversal_time = hrt_absolute_time();
                }

                // os::lowsyslog("m1_roller_door encoder: %ld\n", m1_roller_door._encoder.current);
                // os::lowsyslog("Test mode: %d, test_mode_steper_motor: %d\n", TEST_MODE, test_mode_steper_motor);

                update_time = hrt_absolute_time();

                // os::lowsyslog(" [motor %d ] %llu.%03llu s, enable: %d, encoder: %06ld,  position: %d, _speed: %04d, _torque: %d, current: %d, vol: %d, tem: %d, error: %d\n",
                //     motor_cli._device_id,
                //     hrt_absolute_time_to_s(update_time),
                //     hrt_absolute_time_to_ms(update_time) % 1000,
                //     motor_cli._enable_motor.current,
                //     motor_cli._encoder.current,
                //     motor_cli._position.current,
                //     motor_cli._speed.current,
                //     motor_cli._torque.current,
                //     motor_cli._current.current,
                //     motor_cli._voltage.current,
                //     motor_cli._temperature.current,
                //     motor_cli._error.current);

                // os::lowsyslog(" [express]: w %llu.%03llu s\n", hrt_absolute_time_to_s(update_time), hrt_absolute_time_to_ms(update_time) % 1000);

            }

            if (TEST_MODE) {
                if(test_mode_steper_motor == 1) {
                    upper_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                    middle_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                    lower_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                    lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                }
                else if(test_mode_steper_motor == 3) {
                    upper_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                    middle_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                    lower_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                    lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                }
                else if(test_mode_steper_motor == 0 || test_mode_steper_motor == 2) {
                    upper_stepper_motor.stop();
                    middle_stepper_motor.stop();
                    lower_stepper_motor.stop();
                    lift_stepper_motor.stop();
                }
            }
            // sendAndReceiveExample();
            // linear_motor::updateState();
            // L1.setPosition(uint16_t(1));
            // os::lowsyslog("linear_motor setPosition 1 success\n");
            // uint8_t buffer[10];
            // buffer[0] = 0x01;
            // buffer[1] = 0x02;
            // buffer[2] = 0x03;
            // buffer[3] = 0x04;
            // buffer[4] = 0x05;
            // buffer[5] = 0x06;
            // modbus_motor::serialWrite(6, buffer, 9);

            if (cli_putter_num == 1) {
                upper_putter_motor.setPosition(cli_linear_position);
                cli_putter_num = 0;
            }
            else if (cli_putter_num == 2) {
                middle_putter_motor.setPosition(cli_linear_position);
                cli_putter_num = 0;
            }
            else if (cli_putter_num == 3) {
                lower_putter_motor.setPosition(cli_linear_position);
                cli_putter_num = 0;
            }
            else if (cli_putter_num == 4) {
                upper_putter_motor.setPosition(cli_linear_position);
                middle_putter_motor.setPosition(cli_linear_position);
                lower_putter_motor.setPosition(cli_linear_position);
                cli_putter_num = 0;
            }
            upper_putter_motor.updateHallState();
            middle_putter_motor.updateHallState();
            lower_putter_motor.updateHallState();

            if (cli_express_start != 0) {
                switch (cli_express_start)
                {
                    case 1:
                        os::lowsyslog("[express]express start 1\n");
                        m1_roller_door.enableMotor(true);
                        m2_lift_big.enableMotor(true);
                        m3_x.enableMotor(true);
                        m4_y.enableMotor(true);
                        m5_lift_small.enableMotor(true);
                        m6_fill.enableMotor(true);
                        m1_roller_door.setPosition(1);
                        break;
                    case 2:
                        m3_x.setPosition(0);
                        os::lowsyslog("[express]express start 2\n");
                        break;
                    case 3:
                        m4_y.setPosition(0);
                        os::lowsyslog("[express]express start 3\n");
                        break;
                    case 4:
                        // m6_fill.setPosition(0);
                        os::lowsyslog("[express]express start 4\n");
                        break;
                    default:
                        break;
                }

                cli_express_start = 0;  

            }


            if(cli_express_pull != 0) {
                switch (cli_express_pull)
                {
                    // XY电机夹紧
                    case 1:
                        os::lowsyslog("[express]express pull x close\n");
                        m3_x.setPosition(1);
                        cli_express_pull = 0;
                        break;
                    case 2:
                        os::lowsyslog("[express]express pull y close\n");
                        m4_y.setPosition(3);
                        cli_express_pull = 0;
                        break;

                    // 填补电机打开
                    case 3:
                        os::lowsyslog("[express]express pull fill open \n");
                        m6_fill.setPosition(1);
                        cli_express_pull = 0;
                        break;

                    // 大抬升电机抬升到最大
                    case 4:
                        os::lowsyslog("[express]express pull big up max 4\n");
                        m2_lift_big.setPosition(3);
                        cli_express_pull = 0;
                        break;
                    
                    // 小举升电机上升
                    case 5:
                        os::lowsyslog("[express]express pull lift small up\n");
                        m5_lift_small.setPosition(1);
                        cli_express_pull = 0;
                        break;
                    // 小举升电机下降
                    case 6:
                        os::lowsyslog("[express]express pull lift small down\n");
                        m5_lift_small.setPosition(0);
                        cli_express_pull = 0;
                        break;
                    
                    //第一层快递拉
                    case 7:
                        os::lowsyslog("[express]express pull up\n");
                        m2_lift_big.setPosition(2); //大抬升第一层
                        m5_lift_small.setPosition(0); //小举升电机下
                        upper_putter_motor.setPosition(1);  //推杆电机缩回
                        upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        cli_express_pull = 0;
                        break;
                    case 8:
                        os::lowsyslog("[express]express pull up transport\n");
                        upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        upper_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        cli_express_pull = 0;
                        break;

                    //第二层快递拉
                    case 9:
                        os::lowsyslog("[express]express pull mid\n");
                        m2_lift_big.setPosition(1); //大抬升第二层
                        m5_lift_small.setPosition(0);   //小举升电机下
                        middle_putter_motor.setPosition(1);  //推杆电机缩回
                        middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        cli_express_pull = 0;
                        break;
                    case 10:
                        os::lowsyslog("[express]express pull mid transport\n");
                        middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        middle_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        cli_express_pull = 0;
                        break;

                    //第三层快递拉
                    case 11:
                        os::lowsyslog("[express]express pull down\n");
                        m2_lift_big.setPosition(0);
                        m5_lift_small.setPosition(0);
                        lower_putter_motor.setPosition(1);  //推杆电机缩回
                        lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                        cli_express_pull = 0;
                        break;
                    case 12:
                        os::lowsyslog("[express]express pull down transport\n");
                        lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);
                        lower_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::CLOCKWISE);
                        cli_express_pull = 0;
                        break;

                    default:
                        break;
                }

                cli_express_pull = 0;
            }

            if(cli_express_push != 0) {
                //快递推
                switch (cli_express_push)
                {
                    // XY电机打开
                    case 1:
                        os::lowsyslog("[express]express push x open\n");
                        m3_x.setPosition(0);
                        cli_express_push = 0;
                        break;
                    case 2:
                        os::lowsyslog("[express]express push y open\n");
                        m4_y.setPosition(0);
                        cli_express_push = 0;
                        break;

                    // 填补电机打开
                    case 3:
                        os::lowsyslog("[express]express push fill open \n");
                        m6_fill.setPosition(1);
                        cli_express_push = 0;
                        break;

                    // 大抬升电机抬升到最大
                    case 4:
                        os::lowsyslog("[express]express push big up max 4\n");
                        m2_lift_big.setPosition(3);
                        cli_express_push = 0;
                        break;
                    
                    // 小举升电机上升
                    case 5:
                        os::lowsyslog("[express]express push lift small up\n");
                        m5_lift_small.setPosition(2);
                        cli_express_push = 0;
                        break;
                    // 小举升电机下降
                    case 6:
                        os::lowsyslog("[express]express push lift small down\n");
                        m5_lift_small.setPosition(0);
                        cli_express_push = 0;
                        break;
                    
                    //第一层快递推
                    case 7:
                        os::lowsyslog("[express]express push up\n");
                        m2_lift_big.setPosition(2); //大抬升上层
                        m5_lift_small.setPosition(0); //小举升电机下
                        upper_putter_motor.setPosition(1);  //推杆电机缩回
                        upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        cli_express_push = 0;
                        break;
                    case 8:
                        os::lowsyslog("[express]express push up transport\n");
                        upper_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        upper_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        cli_express_push = 0;
                        break;

                    //第二层快递推
                    case 9:
                        os::lowsyslog("[express]express push mid\n");
                        m2_lift_big.setPosition(1); //大抬升中层
                        m5_lift_small.setPosition(0);   //小举升电机下
                        middle_putter_motor.setPosition(1);  //推杆电机缩回
                        middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        cli_express_push = 0;
                        break;
                    case 10:
                        os::lowsyslog("[express]express push mid transport\n");
                        middle_tray_lock.setState(linear_motor::SwitchMotor_State::OFF);   //电磁铁打开
                        middle_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        cli_express_push = 0;
                        break;

                    //第三层快递推
                    case 11:
                        os::lowsyslog("[express]express push down\n");
                        m2_lift_big.setPosition(0); //大抬升下层
                        m5_lift_small.setPosition(0); // 小举升电机下
                        lower_putter_motor.setPosition(1);  //推杆电机缩回
                        lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF); // 电磁铁打开
                        cli_express_push = 0;
                        break;
                    case 12:
                        os::lowsyslog("[express]express push down transport\n");
                        lower_tray_lock.setState(linear_motor::SwitchMotor_State::OFF); // 电磁铁打开
                        lower_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        lift_stepper_motor.start(steper_motor::Direction::COUNTER_CLOCKWISE);
                        cli_express_push = 0;
                        break;

                    default:
                        break;
                }

                cli_express_push = 0;
            }


            if(cli_express_home != 0) {
                os::lowsyslog("[express]express home\n");
                switch (cli_express_home)
                {
                    case 1:
                        os::lowsyslog("[express]express home 1\n");
                        m1_roller_door.setPosition(0);
                        break;
                    case 2:
                        os::lowsyslog("[express]express home 2\n");
                        m3_x.setPosition(0);
                        break;
                    case 3:
                        os::lowsyslog("[express]express home 3\n");
                        m4_y.setPosition(0);
                        break;
                    case 4:
                        os::lowsyslog("[express]express home 4\n");
                        m2_lift_big.setPosition(0);
                        break;
                    case 5:
                        os::lowsyslog("[express]express home 5\n");
                        m5_lift_small.setPosition(0);
                        break;
                    case 6:
                        os::lowsyslog("[express]express home 6\n");
                        m6_fill.setPosition(0);
                        break;
                    default:
                        break;
                }
                // m3_x.setPosition(0);
                // m4_y.setPosition(0);
                // m2_lift_big.setPosition(0);
                // m5_lift_small.setPosition(0);
                // m6_fill.setPosition(0);

                // m1_roller_door.enableMotor(false);
                // m2_lift_big.enableMotor(false);
                // m3_x.enableMotor(false);
                // m4_y.enableMotor(false);
                // m5_lift_small.enableMotor(false);
                // m6_fill.enableMotor(false);

                cli_express_home = 0;
            }
            

            if(cli_express_stop != 0) {
                os::lowsyslog("[express]express stop\n");
                switch (cli_express_stop)
                {
                    case 1:
                        os::lowsyslog("[express]express stop 1\n");
                        m1_roller_door.enableMotor(false);
                        m2_lift_big.enableMotor(false);
                        m3_x.enableMotor(false);
                        m4_y.enableMotor(false);
                        m5_lift_small.enableMotor(false);
                        m6_fill.enableMotor(false);
                        
                        upper_stepper_motor.stop();
                        middle_stepper_motor.stop();
                        lower_stepper_motor.stop();
                        lift_stepper_motor.stop();
                        break;
                    case 2:
                        os::lowsyslog("[express] stop 2\n");
                        m1_roller_door.enableMotor(false);
                        m2_lift_big.enableMotor(false);
                        m3_x.enableMotor(false);
                        m4_y.enableMotor(false);
                        m5_lift_small.enableMotor(false);
                        m6_fill.enableMotor(false);
                        break;
                    default:
                        break;
                }
                cli_express_stop = 0;
            }

        }
        while (shouldKeepGoing());
    }

    void sendAndReceiveExample() 
    {
        // uint8_t uart_num = param_cabinet_uart_set.get();
        // Platform_uart* platform = platform_uart[uart_num];

        // unsigned received = platform->portRead(response_buffer, 64, 2000);

        // os::lowsyslog("enable motor\n");
        // const uint8_t* motor_cmd = M1.enableMotor(true);
        // os::lowsyslog("motor_cmd: ");
        // for (int i = 0; i < 11; ++i) {
            // os::lowsyslog("%02X ", motor_cmd[i]);
        // }
        // platform->portWrite(motor_cmd, CMD_W_FRAME_SIZE);

        // uint8_t buffer[10];
        // buffer[0] = 0x01;
        // buffer[1] = 0x02;
        // buffer[2] = 0x03;
        // buffer[3] = 0x04;
        // buffer[4] = 0x05;
        // buffer[5] = 0x06;
        // platform->portWrite(buffer, 10);
        // M1.enableMotor(true);
        // M1.updateEnableStatus();

        // if (received > 0) {
            // 处理接收到的数据
            // os::lowsyslog("Received %d bytes\n", received);
            // modbus_motor::parseResponse(response_buffer, received);

            // 方法1：使用sprintf拼接
            // char log_message[128];
            // snprintf(log_message, sizeof(log_message), "Received %d bytes: ", received);
            // os::lowsyslog(log_message);
            // for (uint8_t i = 0; i < received; i++)
            // {
            //     os::lowsyslog("%02X ", response_buffer[i]);
            // }

            // switch (response_buffer[0]) {
            //     case '1':
            //         os::lowsyslog("set position 1\n");
            //         M1.enableMotor(true);
            //         M1.enableMultiPosition(false);
            //         M1.setPosition(1);
            //         M1.enableMultiPosition(true);
            //         break;
            //     case '2':
            //         os::lowsyslog("set position 2\n");
            //         M1.enableMotor(true);
            //         break;
            //     case '3':
            //         os::lowsyslog("set position 3\n");
            //         M1.setPosition(3);
            //         break;
            //     case '4':
            //         os::lowsyslog("set position 4\n");
            //         M1.setPosition(4);
            //         break;
            //     default:
            //         os::lowsyslog("unknown command\n");
            //         modbus_motor::parseResponse(response_buffer, received);
            //         break;
            // }
        // }
    }

    // Add method to handle GNSS data
    // void handleGnssData(const ua::EcefGnss& gnss_data) {
    //     // Process ECEF GNSS data for express cabinet operations
    //     // GNSS functionality disabled
    // }
    //     // Process ECEF GNSS data for express cabinet operations
    //     // GNSS functionality disabled
    // }

    // Add method to enable/disable precision mode
    void enablePrecisionMode(bool enable) {
        static bool precision_mode_enabled = false;
        
        if (enable != precision_mode_enabled) {
            precision_mode_enabled = enable;
            
            if (enable) {
                os::lowsyslog("[express_cabinet] Precision mode ENABLED - High accuracy GNSS available\n");
                // Adjust movement parameters for higher precision
                // Example: reduce motor speeds, increase positioning accuracy
            } else {
                os::lowsyslog("[express_cabinet] Precision mode DISABLED - Standard operations\n");
                // Use standard movement parameters
            }
        }
    }

    // Add method to get current GNSS status for external queries
    bool isGnssValid() const {
        // return ecef_gnss_sensor.isValid() && ecef_gnss_sensor.hasValidGnssData();
        return false; // GNSS not available
    }

    // Add method to get GNSS position for external use
    bool getCurrentPosition(double& /*x*/, double& /*y*/, double& /*z*/, float& /*accuracy*/) const {
        if (!isGnssValid()) {
            return false;
        }
        
        // const ua::EcefGnss& gnss_data = ecef_gnss_sensor.getLatestGnssData();
        // x = gnss_data.ecef_pos[0];
        // y = gnss_data.ecef_pos[1];
        // z = gnss_data.ecef_pos[2];
        // 
        // // Calculate overall position accuracy (RMS of X,Y,Z std)
        // accuracy = sqrt(gnss_data.ecef_pos_std[0] * gnss_data.ecef_pos_std[0] + 
        //                gnss_data.ecef_pos_std[1] * gnss_data.ecef_pos_std[1] + 
        //                gnss_data.ecef_pos_std[2] * gnss_data.ecef_pos_std[2]);
        
        return false; // GNSS not available
    }

public:
    virtual ~ExpressCabinetThread() { }

    void main() override
    {
        watchdog_.startMSec(10000);
        setName("express_cabinet");

        pauseOneSec();  // Waiting for the receiver to boot
        node::markComponentInitialized(node::ComponentID::Gnss);

        while (shouldKeepGoing())
        {
            pauseOneSec();
            os::lowsyslog("Express cabinet init...\n");
            tryInit();
            tryRun();
            node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_ERROR);
        }

        os::lowsyslog("Express cabinet driver terminated\n");
        while (true)
        {
            pauseOneSec();   // We don't exit the thread because GNSS driver termination is not fatal
        }
    }

    void stop() override
    {
        keep_going_ = false;
    }

} express_cabinet_thread;

}

void init()
{
    (void)express_cabinet_thread.start(HIGHPRIO - 5);
}

void stop()
{
    express_cabinet_thread.stop();
}

}
