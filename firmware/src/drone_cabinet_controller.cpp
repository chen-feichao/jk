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

// Description: Implementation of drone cabinet controller system
// which manages drone landing, cargo retrieval and storage operations
#include "node.hpp"
#include "../../UA_UAVCAN/config.h"

#include "drone_cabinet_controller.hpp"
#include <ch.hpp>
#include <zubax_chibios/util/helpers.hpp>
#include <zubax_chibios/os.hpp>
#include <unistd.h>
#include <cstring>
#include <cstdlib>
#include "drv_hrt.hpp"
#include "express_cabinet.hpp"  // For accessing m3_x_test motor
#include "modbus_task.hpp"      // For modbus_task1
#include "modbus_motor.hpp"     // For buildMotorControlFrame and motor register definitions

// ============================================================================
// MAVLink Standard Include (for SKY_HANGAR_PERIPHERY_INFO)
// ============================================================================
// Enable MAVLink convenience send functions
#define MAVLINK_USE_CONVENIENCE_FUNCTIONS
// Define MAVLINK_SEND_UART_BYTES to avoid needing comm_send_ch function
#define MAVLINK_SEND_UART_BYTES(chan, buf, len) \
    do { \
        (void)chan; \
        sdWrite(SERIAL_PORT_MAVLINK, reinterpret_cast<const uint8_t*>(buf), len); \
    } while(0)

extern "C" {
// Include mavlink_types.h first to get mavlink_system_t definition
#include "../mavlink/mavlink_types.h"

// Global MAVLink system ID and component ID used by convenience functions
// Must be defined before including mavlink.h
mavlink_system_t mavlink_system = {1, 1};

#include "../mavlink/standard/mavlink.h"
}

// ============================================================================
// Bootloader Interface Include (for firmware update)
// ============================================================================
#include "bootloader_interface/bootloader_interface.hpp"

// ============================================================================
// Simple TEST_MODE Switch - Comment/Uncomment to enable/disable test mode
// 简单的测试模式开关 - 注释/取消注释来启用/禁用测试模式
// ============================================================================
// #define ENABLE_TEST_MODE  // Uncomment this line to enable test mode (取消注释启用测试模式)

namespace drone_cabinet_controller
{

namespace
{
    // Global controller instance
    DroneCabinetController* g_controller = nullptr;
    
    // Thread for controller
    class ControllerThread : public chibios_rt::BaseStaticThread<8192>
    {
        bool keep_going_ = true;
        mutable os::watchdog::Timer watchdog_;

        bool shouldKeepGoing() const {
            return keep_going_ && !os::isRebootRequested();
        }

    public:
        virtual ~ControllerThread() {}

        void main() override {
            watchdog_.startMSec(10000);  // Increase watchdog timeout to 10000ms to prevent spurious resets during init
            setName("drone_cab");
    
            // node::markComponentInitialized(UA_NODEID_VBASEBOARD);

            // Wait for system to stabilize
            os::lowsyslog("[drone_cabinet] Thread starting, waiting for system...\n");
            ::usleep(1000000);  // 1 second
            
            os::lowsyslog("[drone_cabinet] Thread started\n");
            os::lowsyslog("[drone_cabinet] Thread priority: NORMALPRIO\n");
            os::lowsyslog("[drone_cabinet] Update rate: 20 Hz (50ms)\n");
            os::lowsyslog("[drone_cabinet] Watchdog timeout: 10000 ms\n");

            // Create and initialize controller
            DroneCabinetController controller;
            g_controller = &controller;
            
            // Reset watchdog before init to ensure enough time for initialization
            watchdog_.reset();
            controller.init();

            // Main control loop
            while (shouldKeepGoing()) {
                watchdog_.reset();
                controller.update();
                ::usleep(50000);  // 50ms update rate
            }

            g_controller = nullptr;
            os::lowsyslog("[drone_cabinet] Thread stopped\n");
        }

        void stop() override {
            keep_going_ = false;
        }
    } controller_thread;

} // anonymous namespace

// ============================================================================
// DroneCabinetController Implementation
// ============================================================================

DroneCabinetController::DroneCabinetController()
    : level1_state_(Level1State::IDLE)
    , level2_state_(Level2State::IDLE)
    , level3_state_(Level3State::IDLE)
    , state_enter_time_us_(0)
    , current_cabinet_index_(0)
    , grating_upper_cached_(false)
    , grating_middle_cached_(false)
    , grating_lower_cached_(false)
    , last_grating_update_time_us_(0)
    , upper_door_open_pin_last_state_(0)
    , upper_door_close_pin_last_state_(0)
    , upper_door_open_toggle_count_(0)
    , upper_door_close_toggle_count_(0)
    , middle_door_open_pin_last_state_(0)
    , middle_door_close_pin_last_state_(0)
    , middle_door_open_toggle_count_(0)
    , middle_door_close_toggle_count_(0)
    , modbus_queue_()
    , last_modbus_send_time_us_(0)
    , response_len_(0)
    , xy_response_len_(0)
    , xy_queue_head_(0)
    , xy_queue_tail_(0)
    , xy_queue_count_(0)
    , last_xy_send_time_us_(0)
    , weather_data_()
    , light_data_()
    , last_keypad_key_(MetalKeypadKey::NONE)
    , pickup_code_length_(0)
    , pickup_code_ready_(false)
    , mavlink_rx_msg_()
    , mavlink_rx_status_()
    , x_axis_position_(0)
    , y_axis_position_(0)
    , curtain_position_(0)
    , discharge_position_(0)
    , last_position_update_time_us_(0)
    , motor_homing_initialized_(false)
    , last_curtain_position_homing_(0)
    , last_x_axis_position_homing_(0)
    , last_y_axis_position_homing_(0)
    , last_discharge_position_homing_(0)
    , last_homing_command_time_ms_(0)
    , upper_door_lock_pulse_active_(false)
    , middle_door_lock_pulse_active_(false)
    , lower_door_lock_pulse_active_(false)
    , upper_door_lock_pulse_start_us_(0)
    , middle_door_lock_pulse_start_us_(0)
    , lower_door_lock_pulse_start_us_(0)
{
    memset(response_buffer_, 0, sizeof(response_buffer_));
    memset(xy_response_buffer_, 0, sizeof(xy_response_buffer_));
    memset(pickup_code_buffer_, 0, sizeof(pickup_code_buffer_));
    memset(xy_cmd_queue_, 0, sizeof(xy_cmd_queue_));
    memset(xy_cmd_len_, 0, sizeof(xy_cmd_len_));
    
    // Initialize MAVLink parsing state
    // 初始化MAVLink解析状态
    memset(&mavlink_rx_msg_, 0, sizeof(mavlink_rx_msg_));
    memset(&mavlink_rx_status_, 0, sizeof(mavlink_rx_status_));
    mavlink_reset_channel_status(MAVLINK_COMM_0);
}

void DroneCabinetController::init()
{
    os::lowsyslog("[drone_cabinet] Init start\n");
    
    // Initialize GPIO pins
    initGPIO();
    
    // Initialize UART3 and UART6 for serial communication
    initSerialPorts();
    
    // Start modbus_task1 for UART6 communication
    os::lowsyslog("[drone_cabinet] Starting modbus_task1 for UART6...\n");
    ::modbus_task1.startOnce(HIGHPRIO);
    ::usleep(100000);  // Wait 100ms for modbus task to start
    os::lowsyslog("[drone_cabinet] modbus_task1 started\n");
    
    // Initialize X-axis test motor (静默模式)
    // os::lowsyslog("[drone_cabinet] Initializing X-axis test motor...\n");
    ::m3_x_test.init();
    
    // Set encoder position mapping for X-axis (4 test positions)
    const int32_t x_test_encoder_map[4] = {0, -10000, -20000, -31320};
    ::m3_x_test.setPositionEncoderMap(x_test_encoder_map);
    // os::lowsyslog("[drone_cabinet] X-axis motor initialized with position map [0, -10000, -20000, -31320]\n");
    
    // Set initial state - start from DRONE_LANDED so that Level2 can run DOOR_INIT
    // 设置初始状态 - 先进入 DRONE_LANDED，使二级状态机先执行 DOOR_INIT 初始化流程
    level1_state_ = Level1State::DRONE_LANDED;
    level2_state_ = Level2State::IDLE;  // Level2 will immediately jump to DOOR_INIT
    level3_state_ = Level3State::IDLE;
    
    resetStateTimer();
    
    // NOTE: CRC debug function available - call debugPrintModbusCRC() when needed
    // Example: debugPrintModbusCRC(data, length, "optional label");
    
    os::lowsyslog("[drone_cabinet] Init done\n");
    // X轴测试模式（静默运行）
    // os::lowsyslog("[drone_cabinet] *** ENTERING X-AXIS TEST MODE ***\n");
    // os::lowsyslog("[drone_cabinet] Motor control via UART6 (Modbus)\n");
    
    // 立即显示初始光栅状态（包括原始GPIO电平）
    os::lowsyslog("\n========================================\n");
    os::lowsyslog("Initial Grating Status (GPIO Diagnostic)\n");
    os::lowsyslog("========================================\n");
    os::lowsyslog("Upper  - Raw GPIO: %d, Active Level: %d, Result: %d\n", 
                  (int)palReadPad(GRATING_UPPER_PORT, GRATING_UPPER_PIN), 
                  (int)GRATING_ACTIVE_LEVEL, 
                  readGratingUpper() ? 1 : 0);
    os::lowsyslog("Middle - Raw GPIO: %d, Active Level: %d, Result: %d\n", 
                  (int)palReadPad(GRATING_MIDDLE_PORT, GRATING_MIDDLE_PIN), 
                  (int)GRATING_ACTIVE_LEVEL, 
                  readGratingMiddle() ? 1 : 0);
    os::lowsyslog("Lower  - Raw GPIO: %d, Active Level: %d, Result: %d\n", 
                  (int)palReadPad(GRATING_LOWER_PORT, GRATING_LOWER_PIN), 
                  (int)GRATING_ACTIVE_LEVEL, 
                  readGratingLower() ? 1 : 0);
    os::lowsyslog("========================================\n");
    os::lowsyslog("NOTE: PAL_LOW=0, PAL_HIGH=1\n");
    os::lowsyslog("GPIO configured with PULLUP, expect HIGH when not blocked\n");
    os::lowsyslog("========================================\n\n");
}

void DroneCabinetController::initGPIO()
{
    // Configure emergency stop button pin as input with pull-up
    // 配置急停按钮引脚为输入模式（上拉）
    palSetPadMode(EMERGENCY_STOP_PORT, EMERGENCY_STOP_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    
    // Configure limit switch pins as inputs with pull-up
    palSetPadMode(X_AXIS_LIMIT_START_PORT, X_AXIS_LIMIT_START_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(X_AXIS_LIMIT_END_PORT, X_AXIS_LIMIT_END_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(Y_AXIS_LIMIT_START_PORT, Y_AXIS_LIMIT_START_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(Y_AXIS_LIMIT_END_PORT, Y_AXIS_LIMIT_END_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    
    // Configure grating sensor pins as inputs with pull-up
    palSetPadMode(GRATING_UPPER_PORT, GRATING_UPPER_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(GRATING_MIDDLE_PORT, GRATING_MIDDLE_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(GRATING_LOWER_PORT, GRATING_LOWER_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    
    // Configure upper cabinet door status pins as inputs with pull-up
    // 配置上层货门状态引脚为输入模式（上拉）
    palSetPadMode(UPPER_DOOR_OPEN_PORT, UPPER_DOOR_OPEN_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(UPPER_DOOR_CLOSE_PORT, UPPER_DOOR_CLOSE_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(MIDDLE_DOOR_OPEN_PORT, MIDDLE_DOOR_OPEN_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    palSetPadMode(MIDDLE_DOOR_CLOSE_PORT, MIDDLE_DOOR_CLOSE_PIN, 
                  PAL_MODE_INPUT_PULLUP);
    
    // Configure guide LED (PD5) as output and set initial state to OFF
    // 配置引导灯(PD5)为输出模式，初始状态为关闭
    palSetPadMode(GUIDE_LED_PORT, GUIDE_LED_PIN, PAL_MODE_OUTPUT_PUSHPULL);
    palClearPad(GUIDE_LED_PORT, GUIDE_LED_PIN);  // Set to OFF initially
    
    // Configure upper door lock enable pin (PA6) as output and set initial state to OFF
    // 配置上门锁使能引脚(PA6)为输出模式，初始状态为关闭
    palSetPadMode(UPPER_DOOR_LOCK_ENABLE_PORT, UPPER_DOOR_LOCK_ENABLE_PIN, PAL_MODE_OUTPUT_PUSHPULL);
    palClearPad(UPPER_DOOR_LOCK_ENABLE_PORT, UPPER_DOOR_LOCK_ENABLE_PIN);  // Set to OFF initially
    
    // Configure middle door lock enable pin (PA7) as output and set initial state to OFF
    // 配置中门锁使能引脚(PA7)为输出模式，初始状态为关闭
    palSetPadMode(MIDDLE_DOOR_LOCK_ENABLE_PORT, MIDDLE_DOOR_LOCK_ENABLE_PIN, PAL_MODE_OUTPUT_PUSHPULL);
    palClearPad(MIDDLE_DOOR_LOCK_ENABLE_PORT, MIDDLE_DOOR_LOCK_ENABLE_PIN);  // Set to OFF initially
    
    // Configure lower door lock enable pin (PC3) as output and set initial state to OFF
    // 配置下门锁使能引脚(PC3)为输出模式，初始状态为关闭
    palSetPadMode(LOWER_DOOR_LOCK_ENABLE_PORT, LOWER_DOOR_LOCK_ENABLE_PIN, PAL_MODE_OUTPUT_PUSHPULL);
    palClearPad(LOWER_DOOR_LOCK_ENABLE_PORT, LOWER_DOOR_LOCK_ENABLE_PIN);  // Set to OFF initially
    
    // Initialize pin states (初始化引脚状态)
    upper_door_open_pin_last_state_ = readUpperDoorOpenPin();
    upper_door_close_pin_last_state_ = readUpperDoorClosePin();
    middle_door_open_pin_last_state_ = readMiddleDoorOpenPin();
    middle_door_close_pin_last_state_ = readMiddleDoorClosePin();
}

void DroneCabinetController::initSerialPorts()
{
    // Initialize UART3 (door control) with 9600 baud, 8N1 (Modbus RTU)
    static SerialConfig serial_cfg3;
    serial_cfg3.speed = 9600;  // Modbus门控制波特率：9600
    serial_cfg3.cr2 = USART_CR2_STOP1_BITS;
    sdStop(SERIAL_PORT_DOOR_CONTROL);
    sdStart(SERIAL_PORT_DOOR_CONTROL, &serial_cfg3);
    
    // Initialize UART2 (MAVLink telemetry) with 57600 baud, 8N1
    static SerialConfig serial_cfg2;
    serial_cfg2 = SerialConfig();
    serial_cfg2.speed = 115200;
    serial_cfg2.cr2 = USART_CR2_STOP1_BITS;
    sdStop(SERIAL_PORT_MAVLINK);
    sdStart(SERIAL_PORT_MAVLINK, &serial_cfg2);
    
    // Initialize UART6 (XY axis control) with 115200 baud, 8N1
    static SerialConfig serial_cfg6;
    serial_cfg6.speed = 115200;
    serial_cfg6.cr2 = USART_CR2_STOP1_BITS;
    sdStop(SERIAL_PORT_XY_CONTROL);
    sdStart(SERIAL_PORT_XY_CONTROL, &serial_cfg6);
    
    // Initialize UART4 (metal keypad) with 9600 baud, 8N1
    static SerialConfig serial_cfg4;
    serial_cfg4.speed = 9600;           // Metal keypad baudrate: 9600
    serial_cfg4.cr2 = USART_CR2_STOP1_BITS;
    sdStop(SERIAL_PORT_KEYPAD);
    sdStart(SERIAL_PORT_KEYPAD, &serial_cfg4);
    
    // Initialize UART5 with 115200 baud, 8N1
    static SerialConfig serial_cfg5;
    serial_cfg5.speed = 115200;         // UART5 baudrate: 115200
    serial_cfg5.cr2 = USART_CR2_STOP1_BITS;
    sdStop(SERIAL_PORT_UART5);
    sdStart(SERIAL_PORT_UART5, &serial_cfg5);
    
    os::lowsyslog("[drone_cabinet] Serial ports initialized:\n");
    os::lowsyslog("  UART3 (Door Control): 9600 baud, 8N1\n");
    os::lowsyslog("  UART6 (XY Control):   115200 baud, 8N1\n");
    os::lowsyslog("  UART4 (Keypad):       9600 baud, 8N1\n");
    os::lowsyslog("  UART5:                115200 baud, 8N1\n");
}
// feichaochen
void DroneCabinetController::update()
{
    // High-frequency read UART2 MAVLink data (called every 50ms)
    // 高频读取UART2 MAVLink数据（每50ms调用一次）
    readMavlinkData();
    
    // High-frequency read UART4 metal keypad data (called every 50ms)
    // 高频读取UART4金属键盘数据（每50ms调用一次）
    readKeypadData();
    
    // High-frequency read UART5 data (called every 50ms)
    // 高频读取UART5数据（每50ms调用一次）
    readUart5Data();
    
    // Process keypad input for pickup code
    // 处理键盘输入用于取货码
    processKeypadInput();
    
    // High-frequency read UART3 data (called every 50ms)
    // 高频读取UART3数据（每50ms调用一次）
    readModbusData();
    
    // Process Modbus command queue - send only (100ms interval for UART3 shared bus)
    // 处理Modbus命令队列 - 仅发送（UART3共享总线，100ms间隔）
    processModbusQueue();
    
    // ============================================================================
    // UART6 XY Axis - Step 2: Data reading + Command queue sending
    // UART6 XY轴 - 步骤2：数据读取 + 命令队列发送
    // ============================================================================
    // High-frequency read UART6 data (called every 50ms)
    // 高频读取UART6数据（每50ms调用一次）
    readXYData();
    
    // Process XY command queue - send only (100ms interval for UART6)
    // 处理XY命令队列 - 仅发送（UART6，100ms间隔）
    processXYQueue();
    
    // 光栅读取 500ms
    updateGratingSensors();
    
    // Check door lock pulses completion (检查门锁脉冲完成)
    checkDoorLockPulses();
    
    // Query motor position every 500ms
    // 每500ms查询一次电机位置
    queryMotorPosition();
    
    // Query weather station every 500ms
    // 每500ms查询一次气象站
    static uint64_t last_weather_query_time = 0;
    uint64_t current_time = hrt_absolute_time();
    
    // Monitor queue status every 5 seconds (optional debug info)
    // 每5秒监控队列状态（可选调试信息）
    static uint64_t last_queue_monitor_time = 0;
    if ((current_time - last_queue_monitor_time) >= 5000000) {  // 5 seconds
        uint16_t queue_size = modbus_queue_.size();
        if (queue_size > MODBUS_CMD_QUEUE_SIZE / 2) {  // Only print if >50% full
            os::lowsyslog("[Modbus Queue] Usage: %d/%d (%.1f%%)\n", 
                         queue_size, MODBUS_CMD_QUEUE_SIZE, 
                         (queue_size * 100.0f) / MODBUS_CMD_QUEUE_SIZE);
        }
        last_queue_monitor_time = current_time;
    }
    if ((current_time - last_weather_query_time) >= 2000000) {  // 2 seconds = 2,000,000 microseconds
        queryWeatherStation();
        last_weather_query_time = current_time;
    }
    
    // Query light sensor every 2 seconds
    // 每2秒查询一次光照传感器
    static uint64_t last_light_query_time = 0;
    if ((current_time - last_light_query_time) >= 2000000) {  // 2 seconds = 2,000,000 microseconds
        queryLightSensor();
        last_light_query_time = current_time;
    }

    // ============================================================================
    // MAVLink SKY_HANGAR_PERIPHERY_INFO message - send at 1 Hz via UART2
    // ============================================================================
    static uint64_t last_mavlink_send_time = 0;
    if ((current_time - last_mavlink_send_time) >= 1000000) {  // 1 second = 1,000,000 microseconds
        // Map internal sensor data to MAVLink periphery info fields
        // Unknown fields are filled with 0.0f by default
        const float rainfall            = 0.0f;
        const float wind_speed          = weather_data_.wind_speed_ms;
        const float wind_direction      = weather_data_.wind_direction_degrees;
        const float uv_intensity        = 0.0f;
        const float light_intensity     = static_cast<float>(light_data_.illuminance_lux);
        const float outdoor_temperature = weather_data_.temperature_celsius;
        const float indoor_temperature  = weather_data_.temperature_celsius;
        const float indoor_humidity     = weather_data_.humidity_percent;
        const float outdoor_humidity    = weather_data_.humidity_percent;
        const float pressure            = weather_data_.pressure_hpa;

        mavlink_msg_sky_hangar_periphery_info_send(
            MAVLINK_COMM_0,
            rainfall,
            wind_speed,
            wind_direction,
            uv_intensity,
            light_intensity,
            outdoor_temperature,
            indoor_temperature,
            indoor_humidity,
            outdoor_humidity,
            pressure);

        last_mavlink_send_time = current_time;
    }

    // ============================================================================
    // MAVLink COMMAND_ACK message - send at 2 Hz via UART2
    // command = 600: 柜子货物相关的反馈
    // result = 1, 2, 3: 代表上中下三个柜子
    // progress: 使用光栅状态（1=有货物，0=无货物）
    // result_param2 = 0 或密码值（如果设置了密码）
    // ============================================================================
    static uint64_t last_command_ack_send_time = 0;
    if ((current_time - last_command_ack_send_time) >= 500000) {  // 2 Hz = 500ms = 500,000 microseconds
        // 发送上层柜子的COMMAND_ACK (result = 1)
        mavlink_msg_command_ack_send(
            MAVLINK_COMM_0,
            600,  // command: 柜子货物相关的反馈
            1,  // result: 1代表上层柜子
            cabinet_info_[0].grating_status ? 1 : 0,  // progress: 使用光栅状态（1=有货物，0=无货物）
            cabinet_info_[0].password,  // result_param2: 密码或0
            0,  // target_system
            0   // target_component
        );

        // 发送中层柜子的COMMAND_ACK (result = 2)
        mavlink_msg_command_ack_send(
            MAVLINK_COMM_0,
            600,  // command: 柜子货物相关的反馈
            2,  // result: 2代表中层柜子
            cabinet_info_[1].grating_status ? 1 : 0,  // progress: 使用光栅状态（1=有货物，0=无货物）
            cabinet_info_[1].password,  // result_param2: 密码或0
            0,  // target_system
            0   // target_component
        );

        // 发送下层柜子的COMMAND_ACK (result = 3)
        mavlink_msg_command_ack_send(
            MAVLINK_COMM_0,
            600,  // command: 柜子货物相关的反馈
            3,  // result: 3代表下层柜子
            cabinet_info_[2].grating_status ? 1 : 0,  // progress: 使用光栅状态（1=有货物，0=无货物）
            cabinet_info_[2].password,  // result_param2: 密码或0
            0,  // target_system
            0   // target_component
        );
        // os::lowsyslog("[mavlink] mavlink_msg_command_ack_send\n");
        last_command_ack_send_time = current_time;
    }
    
    // Level 1 state machine
    // level1_state_ = Level1State::IDLE;
    switch (level1_state_) {
        case Level1State::IDLE:
            handleLevel1Idle();
            break;
            
        case Level1State::DRONE_LANDED:
            handleLevel1DroneLanded();
            break;
            
        case Level1State::DRONE_BINDING:
        case Level1State::CABINET_SPACE_CHECK:
        case Level1State::DRONE_LANDING:
            // Reserved states - do nothing for now
            break;
            
        case Level1State::ERROR:
            // Error state - log and wait
            if (getTimeInCurrentState() > 5000) {
                os::lowsyslog("[drone_cabinet] Level 1 ERROR state\n");
                resetStateTimer();
            }
            break;
    }
}

void DroneCabinetController::handleLevel1Idle()
{
    // In idle state, wait for external trigger to start
    // For now, we can manually set state to DRONE_LANDED
}

void DroneCabinetController::handleLevel1DroneLanded()
{
#ifdef ENABLE_TEST_MODE
    // ============================================================================
    // TEST MODE: Execute test functions for grating sensors, doors, and XY axes
    // 测试模式：执行光栅、货柜门和XY轴的测试函数
    // ============================================================================
    // Test state machine (测试状态机)
    switch (level2_state_) {
        case Level2State::IDLE:
            // Start test mode from door test
            // 从门控测试开始
            os::lowsyslog("\n========================================\n");
            os::lowsyslog("  TEST MODE ACTIVATED\n");
            os::lowsyslog("========================================\n");
            changeLevel2State(Level2State::DOOR_INIT);
            break;
            
        case Level2State::DOOR_INIT:
        {
            // Test 1: Door control test
            // 测试1：货柜门控制测试
            // testDoorControl();
            // Send CLOSE command until feedback received
            // 只发送上层门关门指令
            // sendUpperDoorCloseStop();
            // sendUpperDoorOpen();

            // // // 只发送中层门关门指令
            // sendMiddleDoorCloseStop();
            // sendMiddleDoorOpen();

            // sendUnloadDoorClose();
            // sendUnloadDoorCloseStop();
            // sendUnloadDoorOpen();
            // sendUpperDoorOpenStop();
            // sendUpperDoorClose();

            // sendMiddleDoorOpenStop();
            // sendMiddleDoorClose();
            // 上层门
            // sendUpperDoorCloseStop();
            // sendUpperDoorOpen();
            // 中层门
            // sendMiddleDoorCloseStop();
            // sendMiddleDoorOpen();

            // sendMiddleDoorOpenStop();
            // sendMiddleDoorClose();
            // 下料
            // static uint32_t last_send_time = 0;
            // uint32_t time_in_state = getTimeInCurrentState();
            // setGuideLED(1); // 测试模式下关闭引导灯 高电平开灯
            // // Send commands once every 5 seconds for testing
            // // 每5秒发送一次命令用于测试
            // if ((time_in_state - last_send_time) >= 5000) {
            //     sendMiddleDoorOpenStop();
            //     sendMiddleDoorClose();

            //     // sendMiddleDoorOpen();
            //     // sendMiddleDoorCloseStop();

            //     // sendUpperDoorClose();
            //     // sendUpperDoorOpenStop();
            //     // sendUpperDoorOpen();
            //     // sendUpperDoorCloseStop();
            //     last_send_time = time_in_state;
            // }

            //门锁测试
            // 1、上门锁，5s 电平反转一次
            // {
            //     static uint32_t last_toggle_time = 0;
            //     static uint8_t lock_state = 0;
            //     uint32_t time_in_state = getTimeInCurrentState();
                
            //     // Toggle every 5 seconds
            //     // 每5秒反转一次
            //     if ((time_in_state - last_toggle_time) >= 200) {
            //         lock_state = !lock_state;
            //         setUpperDoorLockEnable(lock_state);
            //         os::lowsyslog("[DOOR_LOCK_TEST] Upper door lock enable toggled to: %d\n", lock_state);
            //         last_toggle_time = time_in_state;
            //     }
            // }

            // 2、中门锁
            // {
            //     static uint32_t last_toggle_time = 0;
            //     static uint8_t lock_state = 0;
            //     uint32_t time_in_state = getTimeInCurrentState();
                
            //     // Toggle every 1 second
            //     // 每1秒反转一次
            //     if ((time_in_state - last_toggle_time) >= 500) {
            //         lock_state = !lock_state;
            //         setMiddleDoorLockEnable(lock_state);
            //         os::lowsyslog("[DOOR_LOCK_TEST] Middle door lock enable toggled to: %d\n", lock_state);
            //         last_toggle_time = time_in_state;
            //     }
            // }

            // 3、下门锁
            // {
            //     static uint32_t last_toggle_time = 0;
            //     static uint8_t lock_state = 0;
            //     uint32_t time_in_state = getTimeInCurrentState();
                
            //     // Toggle every 1 second
            //     // 每1秒反转一次
            //     if ((time_in_state - last_toggle_time) >= 200) {
            //         lock_state = !lock_state;
            //         setLowerDoorLockEnable(lock_state);
            //         os::lowsyslog("[DOOR_LOCK_TEST] Lower door lock enable toggled to: %d\n", lock_state);
            //         last_toggle_time = time_in_state;
            //     }
            // }
            
            // Read emergency stop button state
            // 读取急停按钮状态
            // uint8_t emergency_stop_state = readEmergencyStopPin();
            // os::lowsyslog("[EMERGENCY_STOP] Emergency stop button (PE15) state: %d\n", 
            //                   emergency_stop_state);
            
            // // Detect pin level toggle for upper cabinet door
            // // 检测上层货门引脚电平反转
            // uint8_t current_open_pin = readUpperDoorOpenPin();
            // uint8_t current_close_pin = readUpperDoorClosePin();
            
            // // Check for toggle on open pin (PE6)
            // // 检测开门引脚(PE6)的反转
            // if (current_open_pin != upper_door_open_pin_last_state_) {
            //     upper_door_open_toggle_count_++;
            //     os::lowsyslog("[DOOR_INIT] Upper door open pin (PE6) toggled! "
            //                   "State: %d -> %d, Toggle count: %lu\n",
            //                   upper_door_open_pin_last_state_, current_open_pin,
            //                   upper_door_open_toggle_count_);
            //     upper_door_open_pin_last_state_ = current_open_pin;
            // }
            
            // // Check for toggle on close pin (PC13)
            // // 检测关门引脚(PC13)的反转
            // if (current_close_pin != upper_door_close_pin_last_state_) {
            //     upper_door_close_toggle_count_++;
            //     os::lowsyslog("[DOOR_INIT] Upper door close pin (PC13) toggled! "
            //                   "State: %d -> %d, Toggle count: %lu\n",
            //                   upper_door_close_pin_last_state_, current_close_pin,
            //                   upper_door_close_toggle_count_);
            //     upper_door_close_pin_last_state_ = current_close_pin;
            // }

            // // Detect pin level toggle for middle cabinet door
            // // 检测中层货门引脚电平反转
            // uint8_t current_middle_open_pin = readMiddleDoorOpenPin();
            // uint8_t current_middle_close_pin = readMiddleDoorClosePin();
            
            // // Check for toggle on middle open pin (PE5)
            // // 检测中层开门引脚(PE5)的反转
            // if (current_middle_open_pin != middle_door_open_pin_last_state_) {
            //     middle_door_open_toggle_count_++;
            //     os::lowsyslog("[DOOR_INIT] Middle door open pin (PE5) toggled! "
            //                   "State: %d -> %d, Toggle count: %lu\n",
            //                   middle_door_open_pin_last_state_, current_middle_open_pin,
            //                   middle_door_open_toggle_count_);
            //     middle_door_open_pin_last_state_ = current_middle_open_pin;
            // }
            
            // // Check for toggle on middle close pin (PE4)
            // // 检测中层关门引脚(PE4)的反转
            // if (current_middle_close_pin != middle_door_close_pin_last_state_) {
            //     middle_door_close_toggle_count_++;
            //     os::lowsyslog("[DOOR_INIT] Middle door close pin (PE4) toggled! "
            //                   "State: %d -> %d, Toggle count: %lu\n",
            //                   middle_door_close_pin_last_state_, current_middle_close_pin,
            //                   middle_door_close_toggle_count_);
            //     middle_door_close_pin_last_state_ = current_middle_close_pin;
            // }
            
            break;
        }
        case Level2State::RETRIEVE_XY_TO_START: {
            // Test 2: XY axis control test - Simple command verification
            // 测试2：XY轴控制测试 - 简单命令验证
            testXYAxisControl();
            
            // Send three test commands for verification
            // 发送三条测试命令进行验证
            // Expected commands:
            // 1. 03 10 03 07 00 01 02 00 01 4C 47 - CMD1_REGISTER = 0x0001
            // 2. 03 10 03 03 00 01 02 00 01 4D C3 - ENABLE_REGISTER = 0x0001
            // 3. 03 10 03 05 00 01 02 00 01 4D A5 - MULTI_POS_REGISTER = 0x0001
            
            static bool commands_sent = false;
            static uint32_t last_send_time = 0;
            uint32_t time_in_state = getTimeInCurrentState();
            
            // Send commands once every 5 seconds for testing
            // 每5秒发送一次命令用于测试
            if (!commands_sent || (time_in_state - last_send_time) >= 5000) {
                // os::lowsyslog("[XY Test] Sending verification commands...\n");
                // moveXAxisToPosition(4);
                // moveYAxisToPosition(1);
                // moveDischargeMotorToPosition(1);
                // moveCurtainMotorToPosition(1);
                
                // os::lowsyslog("[XY Test] Queue status: %d commands in queue\n", xy_queue_count_);
                // moveXAxisToPosition(4);
                commands_sent = true;
                last_send_time = time_in_state;
            }
            break;
        }
            
        case Level2State::STORE_CHECK_UPPER: // 
            // Test 3: Grating sensor test
            // 测试3：光栅传感器测试
            testGratingSensors();
            break;
            
        default:
            // Idle in other states
            // 其他状态保持待机
            break;
    }
    
#else
    // ============================================================================
    // NORMAL MODE: Execute standard level2_state_ logic
    // 正常模式：执行标准的 level2_state_ 逻辑
    // ============================================================================
    
    // Drone has landed, start Level 2 state machine
    // if (level2_state_ == Level2State::IDLE) {
    //     changeLevel2State(Level2State::RETRIEVE_INIT);
    //     os::lowsyslog("[drone_cabinet] Starting cargo storage process\n");
    // }
    
    // Execute Level 2 state machine (L2 状态机：货物存取流程)
    switch (level2_state_) {
        case Level2State::IDLE:
            // 待机状态 - 无操作
            changeLevel2State(Level2State::DOOR_INIT);

            break;
            
        case Level2State::DOOR_INIT:
            // 门初始化 - 上电后关闭所有门建立初始状态
            handleLevel2DoorInit();
            break;
            
        case Level2State::RETRIEVE_INIT:
        {
            // 取货初始化 - 开始取货流程
            handleLevel2RetrieveInit();
            break;
        }
            
        case Level2State::RETRIEVE_XY_TO_START:
            // XY轴移动到起始位置 - 准备接收货物- 取消动作
            // handleLevel2RetrieveXYToStart();
            break;
            
        case Level2State::RETRIEVE_XY_TO_END: //3
            // XY轴移动到结束位置 - 将货物送到指定位置
            handleLevel2RetrieveXYToEnd();
            break;
            
        case Level2State::UNLOAD_OPEN_DOOR: //4
        {
            // 打开卸货门 - 让货物从无人机掉落
            handleLevel2UnloadOpenDoor();
            break;
        }   
        case Level2State::UNLOAD_WAIT_CARGO:  //5
        {
            // 等待货物卸下 - 检测货物是否掉落到平台
            handleLevel2UnloadWaitCargo();
            break;
        }
        case Level2State::STORE_CHECK_UPPER:
        {
            // 检查上层柜是否有货 - 决定存储位置
            // handleLevel2StoreCheckUpper();
            break;
        }
        case Level2State::STORE_CHECK_MIDDLE: //6
        {
            // 检查中层柜是否有货 - 上层满时检查中层
            handleLevel2StoreCheckMiddle();
            break;
        }
        case Level2State::STORE_CHECK_LOWER:
            // 检查下层柜是否有货 - 上中层都满时检查下层
            handleLevel2StoreCheckLower();
            break;
            
        case Level2State::STORE_OPEN_UPPER_DOOR: //7
            // 打开上层门 - 准备存储到上层或让货物下落到中层
            // handleLevel2StoreOpenUpperDoor();
            handleLevel2StoreOpenDoor(0);
            break;
            
        case Level2State::STORE_OPEN_MIDDLE_DOOR://8
            // 打开中层门 - 让货物继续下落到下层
            handleLevel2StoreOpenDoor(1);
            break;
            
        case Level2State::STORE_OPEN_LOWER_DOOR:
            // 下层无门 - 货物自然下落到下层
            // 此状态仅用于逻辑兼容，不实际控制门
            os::lowsyslog("[drone_cabinet] Lower cabinet has no door, cargo will drop naturally\n");
            changeLevel2State(Level2State::STORE_WAIT_LOWER);
            break;
            
        case Level2State::STORE_WAIT_UPPER:
            // 等待货物进入上层 - 检测上层光栅是否遮挡
            handleLevel2StoreWaitCargo(0);
            break;
            
        case Level2State::STORE_WAIT_MIDDLE:
            // 等待货物进入中层 - 检测中层光栅是否遮挡
            handleLevel2StoreWaitCargo(1);
            break;
            
        case Level2State::STORE_WAIT_LOWER:
            // 等待货物进入下层 - 检测下层光栅是否遮挡
            handleLevel2StoreWaitCargo(2);
            break;
            
        case Level2State::STORE_CLOSE_DOOR:
            // 关闭门 - 货物存储完成，关闭所有打开的门
            handleLevel2StoreCloseDoor();
            break;
            
        case Level2State::COMPLETED:
            // 完成状态 - 货物存取流程全部完成
            handleLevel2Completed();
            break;
            
        case Level2State::ERROR:
            // 错误状态 - 流程出现异常
            // Error handling
            if (getTimeInCurrentState() > 5000) {
                os::lowsyslog("[drone_cabinet] Level 2 ERROR state\n");
                resetStateTimer();
            }
            break;
    }
#endif
}

// ============================================================================
// Level 2 State Handlers - Step 0: Door Initialization
// ============================================================================

void DroneCabinetController::handleLevel2DoorInit()
{
    // Static flag to track if homing has been completed
    // 静态标志，用于跟踪归零是否已完成
    static bool homing_completed = false;
    static Level2State last_state = Level2State::IDLE;
    
    // Reset flag when entering this state (detect state change)
    // 进入此状态时重置标志（检测状态变化）
    // Initialize homing_completed to false to avoid residual state from previous execution
    // 初始化 homing_completed 为 false，避免上一次执行的状态残余
    bool state_changed = (last_state != Level2State::DOOR_INIT);
    if (state_changed) {
        homing_completed = false;  // Always reset when entering this state
        os::lowsyslog("[Door Init] State entered, resetting homing flag\n");
    }
    // Update last_state before using it to ensure correct state tracking
    // 在使用前更新 last_state，确保状态跟踪正确
    last_state = level2_state_;
    
    // If homing already completed, perform door closing operations
    // 如果归零已完成，执行关门操作
    if (homing_completed) {
        // Static flag to track if door close action is initialized
        // 静态标志，用于跟踪关门动作是否已初始化
        static bool door_close_initialized = false;
        static Level2State last_door_init_state = Level2State::IDLE;
        
        // Reset door close initialization if state changed
        // 如果状态改变，重置关门初始化
        if (state_changed || last_door_init_state != Level2State::DOOR_INIT) {
            door_close_initialized = false;
        }
        last_door_init_state = level2_state_;
        
        // Initialize door close action on first call after homing completed
        // 归零完成后首次调用时初始化关门动作
        if (!door_close_initialized) {
            initUpperDoorClose();
            door_close_initialized = true;
        }
        
        // Update pin toggle detection (called frequently)
        // 更新引脚反转检测（频繁调用）
        updateUpperDoorClosePin();
        
        // Get time elapsed in current state
        // 获取当前状态经过的时间
        uint32_t time_in_state = getTimeInCurrentState();
        
        // Check status and send stop if needed (every 5 seconds)
        // 检查状态并在需要时发送停止指令（每5秒）
        bool door_close_completed = checkUpperDoorCloseStatus(time_in_state);
        
        // If both homing and door close are completed, move to next state
        // 如果归零和关门都已完成，移动到下一个状态
        if (door_close_completed) {
            os::lowsyslog("[Door Init] Both homing and door close completed, moving to RETRIEVE_INIT\n");
            changeLevel2State(Level2State::RETRIEVE_INIT);
            last_state = Level2State::IDLE;
        }
        
        return;
    }
    
    // Use the encapsulated motor homing function
    // 使用封装的电机归零函数
    // Reset all motors (X-axis, Y-axis, curtain, discharge) to position 0
    // 将所有电机（X轴、Y轴、卷帘、下料）归零到位置0
    const uint32_t STAGE_4_CHECK_INTERVAL_MS = 5000;  // Check every 5 seconds
    const int32_t POSITION_TOLERANCE = 20;
    
    // Get time elapsed in current state
    // 获取当前状态经过的时间
    uint32_t time_in_state = getTimeInCurrentState();
    
    bool homing_complete = performMotorHoming(time_in_state, STAGE_4_CHECK_INTERVAL_MS, POSITION_TOLERANCE);
    
    if (homing_complete) {
        os::lowsyslog("[Door Init] Motor homing complete\n");
        homing_completed = true;  // Mark as completed to avoid repeated execution
        // TODO: Move to next state or perform door closing operations
        // TODO: 移动到下一个状态或执行关门操作
    }
}

// ============================================================================
// Level 2 State Handlers - Step 1: Retrieve Drone
// ============================================================================

void DroneCabinetController::handleLevel2RetrieveInit()
{
    // Static flag to track if this is first call after entering state
    // 静态标志，用于跟踪进入状态后是否是首次调用
    static bool first_call = true;
    static Level2State last_state = Level2State::IDLE;
    
    // Reset flag when entering this state (detect state change)
    // 进入此状态时重置标志（检测状态变化）
    bool state_changed = (last_state != Level2State::RETRIEVE_INIT);
    if (state_changed) {
        first_call = true;
        os::lowsyslog("[drone_cabinet] L2: RETRIEVE_INIT - State entered\n");
    }
    last_state = level2_state_;
    
    // Get time elapsed in current state
    // 获取当前状态经过的时间
    uint32_t time_in_state = getTimeInCurrentState();
    
    // Move motors to initial positions for retrieve
    // 移动电机到取货初始位置
    // Reset state on first call
    // 首次调用时重置状态
    bool reset = first_call;
    if (first_call) {
        first_call = false;
    }
    
    bool motors_at_target = moveMotorsToRetrieveInitPositions(time_in_state, reset);
    
    // If all motors reached target positions, move to next state
    // 如果所有电机都到达目标位置，移动到下一个状态
    if (motors_at_target) {
        os::lowsyslog("[RETRIEVE_INIT] All motors reached target positions, moving to RETRIEVE_XY_TO_START\n");
        first_call = true;  // Reset for next time
        changeLevel2State(Level2State::RETRIEVE_XY_TO_END);
    }
}

void DroneCabinetController::handleLevel2RetrieveXYToStart()
{
    // ============================================================================
    // X-Axis Direct Modbus Command Test (Non-blocking)
    // X轴直接Modbus指令测试（非阻塞）
    // ============================================================================
    // Test sequence: 0% position -> wait 20s -> 30% position -> wait 20s -> repeat
    // Each position command set has 4 commands with 100ms interval
    // ============================================================================
    
    enum TestPhase {
        PHASE_SEND_0_PERCENT,      // Sending 0% position commands
        PHASE_WAIT_AT_0_PERCENT,   // Waiting at 0% position
        PHASE_SEND_30_PERCENT,     // Sending 30% position commands
        PHASE_WAIT_AT_30_PERCENT   // Waiting at 30% position
    };
    
    static TestPhase current_phase = PHASE_SEND_0_PERCENT;
    static uint8_t command_index = 0;           // Current command in sequence (0-3)
    static uint32_t phase_start_time = 0;       // Time when phase started
    static uint32_t last_command_time = 0;      // Time of last command sent
    static bool first_run = true;
    
    const uint32_t WAIT_TIME_MS = 20000;        // Wait 20 seconds at each position
    const uint32_t CMD_INTERVAL_MS = 100;       // 100ms between commands
    
    uint32_t time_in_state = getTimeInCurrentState();
    
    // X motor 0% position commands (encoder value 0)
    const uint8_t cmd_0_percent[4][11] = {
        {0x03, 0x10, 0x03, 0x05, 0x00, 0x01, 0x02, 0x00, 0x00, 0x8C, 0x65},  // Multi-segment disable
        {0x03, 0x10, 0x03, 0x07, 0x00, 0x01, 0x02, 0x00, 0x00, 0x8D, 0x87},  // cmd1 = 0
        {0x03, 0x10, 0x03, 0x09, 0x00, 0x01, 0x02, 0x00, 0x00, 0x8C, 0xA9},  // cmd2 = 0
        {0x03, 0x10, 0x03, 0x05, 0x00, 0x01, 0x02, 0x00, 0x01, 0x4D, 0xA5}   // Multi-segment enable
    };
    
    // X motor 30% position commands (encoder value -16000)
    const uint8_t cmd_30_percent[4][11] = {
        {0x03, 0x10, 0x03, 0x05, 0x00, 0x01, 0x02, 0x00, 0x00, 0x8C, 0x65},  // Multi-segment disable
        {0x03, 0x10, 0x03, 0x07, 0x00, 0x01, 0x02, 0x00, 0x01, 0x4C, 0x47},  // cmd1 = 1
        {0x03, 0x10, 0x03, 0x09, 0x00, 0x01, 0x02, 0x00, 0x00, 0x8C, 0xA9},  // cmd2 = 0
        {0x03, 0x10, 0x03, 0x05, 0x00, 0x01, 0x02, 0x00, 0x01, 0x4D, 0xA5}   // Multi-segment enable
    };
    
    // Print entry message on first run
    if (first_run) {
        os::lowsyslog("\n========================================\n");
        os::lowsyslog("  X-AXIS MODBUS TEST MODE (UART6)\n");
        os::lowsyslog("========================================\n");
        os::lowsyslog("Test sequence:\n");
        os::lowsyslog("  1. Send 0%% position (4 cmds, 100ms interval)\n");
        os::lowsyslog("  2. Wait 20 seconds\n");
        os::lowsyslog("  3. Send 30%% position (4 cmds, 100ms interval)\n");
        os::lowsyslog("  4. Wait 20 seconds\n");
        os::lowsyslog("  5. Repeat\n");
        os::lowsyslog("========================================\n\n");
        first_run = false;
        phase_start_time = time_in_state;
    }
    
    switch (current_phase) {
        case PHASE_SEND_0_PERCENT:
            // Send 0% position command sequence
            if (command_index < 4) {
                // Check if enough time has passed since last command
                if (command_index == 0 || (time_in_state - last_command_time >= CMD_INTERVAL_MS)) {
                    os::lowsyslog("\n[X-motor] Sending 0%% position cmd %d/4:\n", command_index + 1);
                    os::lowsyslog("  ");
                    for (int i = 0; i < 11; i++) {
                        os::lowsyslog("%02X ", cmd_0_percent[command_index][i]);
                    }
                    os::lowsyslog("\n");
                    
                    // Send command via UART6
                    sdWrite(SERIAL_PORT_XY_CONTROL, cmd_0_percent[command_index], 11);
                    
                    last_command_time = time_in_state;
                    command_index++;
                }
            } else {
                // All 4 commands sent, move to wait phase
                os::lowsyslog("[X-motor] 0%% position commands sent, waiting 20s...\n\n");
                current_phase = PHASE_WAIT_AT_0_PERCENT;
                phase_start_time = time_in_state;
                command_index = 0;
            }
            break;
            
        case PHASE_WAIT_AT_0_PERCENT:
            // Wait at 0% position
            {
                uint32_t elapsed = time_in_state - phase_start_time;
                // Print status every 5 seconds
                if ((elapsed % 5000) < 50) {
                    uint32_t remaining = WAIT_TIME_MS - elapsed;
                    os::lowsyslog("[X-motor] At 0%% | Waiting... %lu seconds remaining\n", 
                                 remaining / 1000);
                }
                
                if (elapsed >= WAIT_TIME_MS) {
                    os::lowsyslog("\n[X-motor] 0%% wait complete, moving to 30%%...\n");
                    current_phase = PHASE_SEND_30_PERCENT;
                    phase_start_time = time_in_state;
                }
            }
            break;
            
        case PHASE_SEND_30_PERCENT:
            // Send 30% position command sequence
            if (command_index < 4) {
                // Check if enough time has passed since last command
                if (command_index == 0 || (time_in_state - last_command_time >= CMD_INTERVAL_MS)) {
                    os::lowsyslog("\n[X-motor] Sending 30%% position cmd %d/4:\n", command_index + 1);
                    os::lowsyslog("  ");
                    for (int i = 0; i < 11; i++) {
                        os::lowsyslog("%02X ", cmd_30_percent[command_index][i]);
                    }
                    os::lowsyslog("\n");
                    
                    // Send command via UART6
                    sdWrite(SERIAL_PORT_XY_CONTROL, cmd_30_percent[command_index], 11);
                    
                    last_command_time = time_in_state;
                    command_index++;
                }
            } else {
                // All 4 commands sent, move to wait phase
                os::lowsyslog("[X-motor] 30%% position commands sent, waiting 20s...\n\n");
                current_phase = PHASE_WAIT_AT_30_PERCENT;
                phase_start_time = time_in_state;
                command_index = 0;
            }
            break;
            
        case PHASE_WAIT_AT_30_PERCENT:
            // Wait at 30% position
            {
                uint32_t elapsed = time_in_state - phase_start_time;
                // Print status every 5 seconds
                if ((elapsed % 5000) < 50) {
                    uint32_t remaining = WAIT_TIME_MS - elapsed;
                    os::lowsyslog("[X-motor] At 30%% | Waiting... %lu seconds remaining\n", 
                                 remaining / 1000);
                }
                
                if (elapsed >= WAIT_TIME_MS) {
                    os::lowsyslog("\n========================================\n");
                    os::lowsyslog("  Cycle complete, returning to 0%%\n");
                    os::lowsyslog("========================================\n\n");
                    current_phase = PHASE_SEND_0_PERCENT;
                    phase_start_time = time_in_state;
                }
            }
            break;
    }
}

void DroneCabinetController::handleLevel2RetrieveXYToEnd()
{
    // Static flag to track if this is first call after entering state
    // 静态标志，用于跟踪进入状态后是否是首次调用
    static bool first_call = true;
    static Level2State last_state = Level2State::IDLE;
    
    // Reset flag when entering this state (detect state change)
    // 进入此状态时重置标志（检测状态变化）
    bool state_changed = (last_state != Level2State::RETRIEVE_XY_TO_END);
    if (state_changed) {
        first_call = true;
        os::lowsyslog("[drone_cabinet] L2: RETRIEVE_XY_TO_END - State entered\n");
    }
    last_state = level2_state_;
    
    // Get time elapsed in current state
    // 获取当前状态经过的时间
    uint32_t time_in_state = getTimeInCurrentState();
    
    // Move XY axes to end positions for retrieve
    // 移动XY轴到取货结束位置
    // Reset state on first call
    // 首次调用时重置状态
    bool reset = first_call;
    if (first_call) {
        first_call = false;
    }
    
    bool axes_at_target = moveXYAxesToRetrieveEndPositions(time_in_state, reset);
    
    // If both axes reached target positions, move to next state
    // 如果两个轴都到达目标位置，移动到下一个状态
    if (axes_at_target) {
        os::lowsyslog("[RETRIEVE_XY_TO_END] All axes reached target positions, moving to UNLOAD_OPEN_DOOR\n");
        first_call = true;  // Reset for next time
        changeLevel2State(Level2State::UNLOAD_OPEN_DOOR);
    }
}

// ============================================================================
// Level 2 State Handlers - Step 2: Unload Cargo
// ============================================================================

void DroneCabinetController::handleLevel2UnloadOpenDoor()
{
    // Static flag to track if this is first call after entering state
    // 静态标志，用于跟踪进入状态后是否是首次调用
    static bool first_call = true;
    static Level2State last_state = Level2State::IDLE;
    
    // Reset flag when entering this state (detect state change)
    // 进入此状态时重置标志（检测状态变化）
    bool state_changed = (last_state != Level2State::UNLOAD_OPEN_DOOR);
    if (state_changed) {
        first_call = true;
        os::lowsyslog("[drone_cabinet] L2: UNLOAD_OPEN_DOOR - State entered\n");
    }
    last_state = level2_state_;
    
    // Get time elapsed in current state
    // 获取当前状态经过的时间
    uint32_t time_in_state = getTimeInCurrentState();
    
    // Move discharge motor to unload position
    // 移动下料电机到卸货位置
    // Reset state on first call
    // 首次调用时重置状态
    bool reset = first_call;
    if (first_call) {
        first_call = false;
    }
    
    bool discharge_at_target = moveDischargeMotorToUnloadPosition(time_in_state, reset);
    
    // If discharge motor reached target position, move to next state
    // 如果下料电机到达目标位置，移动到下一个状态
    if (discharge_at_target) {
        os::lowsyslog("[UNLOAD_OPEN_DOOR] Discharge motor reached target position, moving to UNLOAD_WAIT_CARGO\n");
        first_call = true;  // Reset for next time
        changeLevel2State(Level2State::UNLOAD_WAIT_CARGO);
    }
}

void DroneCabinetController::handleLevel2UnloadWaitCargo()
{
    // 等到这里，证明快递柜有空位置，不然是不会让无人机放东西进来的。
    // 能到这里，证明货箱已经到达上层柜子，这个时候检查中层柜子是否有货
    changeLevel2State(Level2State::STORE_CHECK_MIDDLE);
    // if (grating_middle_cached_) {
    //     os::lowsyslog("[UNLOAD_WAIT_CARGO] Middle cabinet has cargo, moving to STORE_CHECK_MIDDLE\n");
    //     changeLevel2State(Level2State::STORE_CHECK_MIDDLE);
    // } else if(grating_lower_cached_) {
    //     os::lowsyslog("[UNLOAD_WAIT_CARGO] Middle cabinet is empty, moving to STORE_CHECK_LOWER\n");
    //     changeLevel2State(Level2State::STORE_CHECK_LOWER);
    // }
}

// ============================================================================
// Level 2 State Handlers - Step 3: Store Cargo
// ============================================================================

void DroneCabinetController::handleLevel2StoreCheckUpper()
{
    // ============================================================================
    // GPIO VERIFICATION MODE - Real-time pin status monitoring
    // 纯GPIO验证模式 - 实时监控引脚状态（无任何逻辑判断）
    // ============================================================================
    // Print frequency: 500ms (fast enough to see changes, not too spammy)
    // 打印频率：500ms（足够快速观察变化，又不会刷屏太快）
    
    static uint32_t last_print_time_ms = 0;
    uint32_t current_time_ms = getTimeInCurrentState();
    
    // Print GPIO status every 500ms
    if ((current_time_ms - last_print_time_ms) >= 500) {
        // Read GPIO pins directly (real-time, no cache)
        int upper_gpio = (int)palReadPad(GRATING_UPPER_PORT, GRATING_UPPER_PIN);
        int middle_gpio = (int)palReadPad(GRATING_MIDDLE_PORT, GRATING_MIDDLE_PIN);
        int lower_gpio = (int)palReadPad(GRATING_LOWER_PORT, GRATING_LOWER_PIN);
        
        os::lowsyslog("\n========== [GPIO TEST] Time: %lu ms ==========\n", current_time_ms);
        os::lowsyslog("Upper  (PC4):  GPIO=%d  (0=LOW, 1=HIGH)\n", upper_gpio);
        os::lowsyslog("Middle (PA15): GPIO=%d  (0=LOW, 1=HIGH)\n", middle_gpio);
        os::lowsyslog("Lower  (PA8):  GPIO=%d  (0=LOW, 1=HIGH)\n", lower_gpio);
        os::lowsyslog("==========================================\n");
        os::lowsyslog("*** Manually trigger grating sensors to see GPIO changes ***\n\n");
        
        last_print_time_ms = current_time_ms;
    }
    
    // NO STATE TRANSITIONS - Stay in this verification mode
    // 不进行状态转换 - 保持在验证模式
}

void DroneCabinetController::handleLevel2StoreCheckMiddle()
{
    //如果这里有东西，那么货物就不准从上面下来。
    //如果是空的，就打开上层门，让货物掉下来。
    // if (grating_middle_cached_) {
    //     os::lowsyslog("[STORE_CHECK_MIDDLE] Middle cabinet has cargo, not allowing cargo to drop down\n");
    //     changeLevel2State(Level2State::IDLE);
    // } 
    // else 
        {
            os::lowsyslog("[STORE_CHECK_MIDDLE] Middle cabinet is empty, allowing cargo to drop down\n");
            changeLevel2State(Level2State::STORE_OPEN_UPPER_DOOR);
        }
}

void DroneCabinetController::handleLevel2StoreCheckLower()
{
    // Print grating status every 1 second for testing
    static uint32_t last_print_time = 0;
    uint32_t current_time = getTimeInCurrentState();
    
    if ((current_time - last_print_time) >= 1000) {
        os::lowsyslog("\n========================================\n");
        os::lowsyslog("[CHECK_LOWER] Grating Status:\n");
        os::lowsyslog("Upper cabinet: %d\n", grating_upper_cached_ ? 1 : 0);
        os::lowsyslog("Middle cabinet: %d\n", grating_middle_cached_ ? 1 : 0);
        os::lowsyslog("Lower cabinet: %d\n", grating_lower_cached_ ? 1 : 0);
        os::lowsyslog("========================================\n\n");
        last_print_time = current_time;
    }
    
    // State transition disabled for testing
    // Use cached grating state (updated every 500ms in update())
    // if (grating_lower_cached_) {
    //     os::lowsyslog("-> ERROR: All cabinets FULL!\n\n");
    //     changeLevel2State(Level2State::ERROR);
    // } else {
    //     os::lowsyslog("-> Store in Lower\n\n");
    //     current_cabinet_index_ = 2;
    //     changeLevel2State(Level2State::STORE_OPEN_UPPER_DOOR);
    // }
}

void DroneCabinetController::handleLevel2StoreOpenDoor(uint8_t cabinet_index)
{
    (void)cabinet_index;  // 抑制未使用参数警告
    
    // Static variables for timing control
    static uint32_t last_send_time = 0;
    static Level2State last_state_check = Level2State::IDLE;
    
    uint32_t time_in_state = getTimeInCurrentState();
    
    // Reset timer if state changed (ensure immediate first send)
    if (last_state_check != level2_state_) {
        last_send_time = time_in_state - 500; // Set to past to trigger immediate send
        last_state_check = level2_state_;
    }
    
    // 注意：只控制上层和中层门，下层没有门
    // 周期性发送开门命令（严格每500ms发送一次）
    if ((time_in_state - last_send_time) >= 500) {
        if (level2_state_ == Level2State::STORE_OPEN_UPPER_DOOR) {
            sendUpperDoorOpen();  // 打开上层门
        } else if (level2_state_ == Level2State::STORE_OPEN_MIDDLE_DOOR) {
            sendMiddleDoorOpen();  // 打开中层门
        }
        last_send_time = time_in_state;
    }
    
    // 等待门完全打开（使用 DOOR_OPERATION_TIME 作为完成标准），然后发送停止命令
    if (time_in_state >= DOOR_OPERATION_TIME) {
        if (level2_state_ == Level2State::STORE_OPEN_UPPER_DOOR) {
            sendUpperDoorOpenStop();  // 停止上层门开门动作
            os::lowsyslog("[drone_cabinet] Upper door opened\n");
        } else if (level2_state_ == Level2State::STORE_OPEN_MIDDLE_DOOR) {
            sendMiddleDoorOpenStop();  // 停止中层门开门动作
            os::lowsyslog("[drone_cabinet] Middle door opened\n");
        }
        
        // 状态转换：上层门打开完成后 -> 打开中层门
        // State transition: after upper door opened -> open middle door
        if (level2_state_ == Level2State::STORE_OPEN_UPPER_DOOR) {
            // 上层门已打开，接下来打开中层门
            // Upper door opened, next open middle door
            changeLevel2State(Level2State::STORE_OPEN_MIDDLE_DOOR);
        } else if (level2_state_ == Level2State::STORE_OPEN_MIDDLE_DOOR) {
            // 中层门已打开，接下来关闭门
            // Middle door opened, next close doors
            changeLevel2State(Level2State::STORE_CLOSE_DOOR);
        }
    }
    // 检查超时
    else if (checkTimeout(TIMEOUT_DOOR_OPERATION)) {
        if (level2_state_ == Level2State::STORE_OPEN_UPPER_DOOR) {
            sendUpperDoorOpenStop();
        } else if (level2_state_ == Level2State::STORE_OPEN_MIDDLE_DOOR) {
            sendMiddleDoorOpenStop();
        }
        
        changeLevel2State(Level2State::ERROR);
    }
}

void DroneCabinetController::handleLevel2StoreWaitCargo(uint8_t cabinet_index)
{
    const char* cabinet_names[] = {"UPPER", "MIDDLE", "LOWER"};
    
    // Use cached grating state (updated every 500ms in update())
    bool cargo_detected = false;
    
    switch (cabinet_index) {
        case 0:  // Upper
            cargo_detected = grating_upper_cached_;
            break;
        case 1:  // Middle
            cargo_detected = grating_middle_cached_;
            break;
        case 2:  // Lower
            cargo_detected = grating_lower_cached_;
            break;
    }
    
    // Print status every 1 second
    static uint32_t last_print_time = 0;
    uint32_t current_time = getTimeInCurrentState();
    if ((current_time - last_print_time) > 1000) {
        os::lowsyslog("[Wait] %s: %d\n", cabinet_names[cabinet_index], cargo_detected ? 1 : 0);
        last_print_time = current_time;
    }
    
    if (cargo_detected) {
        os::lowsyslog("-> %s cargo detected, closing doors\n\n", cabinet_names[cabinet_index]);
        changeLevel2State(Level2State::STORE_CLOSE_DOOR);
    }
    // Check timeout
    else if (checkTimeout(TIMEOUT_GRATING_CHECK)) {
        os::lowsyslog("-> %s timeout, continuing\n\n", cabinet_names[cabinet_index]);
        changeLevel2State(Level2State::STORE_CLOSE_DOOR);
    }
}

void DroneCabinetController::handleLevel2StoreCloseDoor()
{
    // Static variables for timing control
    static uint32_t last_send_time = 0;
    static Level2State last_state_check = Level2State::IDLE;
    
    uint32_t time_in_state = getTimeInCurrentState();
    
    // Reset timer if state changed (ensure immediate first send)
    if (last_state_check != level2_state_) {
        last_send_time = time_in_state - 500; // Set to past to trigger immediate send
        last_state_check = level2_state_;
    }

    // 周期性发送关门命令（严格每500ms发送一次）
    // 关闭上层和中层门
    // Periodically send close commands (every 500ms)
    // Close upper and middle doors
    if ((time_in_state - last_send_time) >= 500) {
        sendUpperDoorClose();
        sendMiddleDoorClose();
        last_send_time = time_in_state;
    }
    
    // 等待门完全关闭（使用 DOOR_OPERATION_TIME 作为完成标准），然后发送停止命令
    if (time_in_state >= DOOR_OPERATION_TIME) {  // 30秒
        // 停止上层和中层门关闭动作
        // Stop upper and middle door close actions
        sendUpperDoorCloseStop();
        sendMiddleDoorCloseStop();
        os::lowsyslog("[drone_cabinet] Upper and Middle doors closed, returning to IDLE\n");
        // 关门完成后，返回到IDLE状态
        // After doors closed, return to IDLE state
        changeLevel2State(Level2State::IDLE);
        // 如果当前处于 DRONE_LANDED 顶层状态，则在流程结束后回到 L1 的 IDLE
        // If top-level state is DRONE_LANDED, return Level 1 state to IDLE after process finished
        if (level1_state_ == Level1State::DRONE_LANDED) {
            setLevel1State(Level1State::IDLE);
        }
    }
    // 检查超时
    else if (checkTimeout(TIMEOUT_DOOR_OPERATION)) {
        // 超时时也要发送停止命令
        // Send stop commands on timeout
        sendUpperDoorCloseStop();
        sendMiddleDoorCloseStop();
        os::lowsyslog("[drone_cabinet] ERROR: Door close timeout, returning to IDLE\n");
        changeLevel2State(Level2State::IDLE);
        // 同样在超时错误情况下，也把一级状态机拉回 IDLE，避免卡在 DRONE_LANDED
        // Also in timeout case, bring Level 1 state back to IDLE to avoid being stuck in DRONE_LANDED
        if (level1_state_ == Level1State::DRONE_LANDED) {
            setLevel1State(Level1State::IDLE);
        }
    }
}

void DroneCabinetController::handleLevel2Completed()
{

}

// ============================================================================
// Helper Functions
// ============================================================================

void DroneCabinetController::sendXYControlCommand(uint16_t data)
{
    // Send command via UART6 to control XY axes
    uint8_t buffer[TEST_CMD_SIZE];
    buffer[0] = (data >> 8) & 0xFF;  // High byte
    buffer[1] = data & 0xFF;         // Low byte
    
    sdWrite(SERIAL_PORT_XY_CONTROL, buffer, TEST_CMD_SIZE);
}

void DroneCabinetController::sendDoorControlCommand(uint16_t data)
{
    // 已弃用：使用新的Modbus门控制函数替代
    // Deprecated: Use new Modbus door control functions instead
    uint8_t buffer[TEST_CMD_SIZE];
    buffer[0] = (data >> 8) & 0xFF;  // High byte
    buffer[1] = data & 0xFF;         // Low byte
    
    sdWrite(SERIAL_PORT_DOOR_CONTROL, buffer, TEST_CMD_SIZE);
}

// ============================================================================
// Modbus Command Queue Management Functions
// ============================================================================

// Enqueue a Modbus command to the queue
// 将Modbus命令加入队列
bool DroneCabinetController::enqueueModbusCommand(const ModbusCommand& cmd)
{
    if (modbus_queue_.isFull()) {
        // os::lowsyslog("[Modbus Queue] Queue FULL, cannot enqueue command\n");
        return false;
    }
    
    bool success = modbus_queue_.enqueue(cmd);
    if (success && cmd.debug_label != nullptr) {
        // os::lowsyslog("[Modbus Queue] Enqueued: %s (queue size: %d)\n", 
        //               cmd.debug_label, modbus_queue_.size());
    }
    
    return success;
}

// High-frequency function to read UART3 data
// Called every 50ms in update() to continuously read serial data
// 高频读取UART3数据的函数
// 在update()中每50ms调用一次，持续读取串口数据
void DroneCabinetController::readModbusData()
{
    // Continuously read and process all available data
    // 持续读取并处理所有可用数据
    readModbusResponse(response_buffer_, MODBUS_MAX_DATA_LEN, response_len_);
}

// ============================================================================
// UART6 XY Axis Data Reading Functions
// UART6 XY轴数据读取函数
// ============================================================================

// High-frequency function to read UART6 data (Step 1: Basic reading)
// Called every 50ms in update() to continuously read serial data
// 高频读取UART6数据的函数（步骤1：基础读取）
// 在update()中每50ms调用一次，持续读取串口数据
void DroneCabinetController::readXYData()
{
    // Continuously read and process all available data
    // 持续读取并处理所有可用数据
    readXYResponse(xy_response_buffer_, XY_MAX_RESPONSE_LEN, xy_response_len_);
}

// ============================================================================
// MAVLink Data Reading and Parsing Functions (UART2)
// MAVLink数据读取和解析函数（串口2）
// ============================================================================

// High-frequency function to read and parse MAVLink messages from UART2
// Called every 50ms in update() to continuously read and parse serial data
// 高频读取和解析UART2 MAVLink消息的函数
// 在update()中每50ms调用一次，持续读取并解析串口数据
void DroneCabinetController::readMavlinkData()
{
    const uint32_t MAX_RETRY = 20;  // Max 20 retries
    const uint32_t MAX_BYTES = 64;  // Max 64 bytes per call (prevent long blocking)
    uint32_t retry_count = 0;
    uint32_t bytes_read_count = 0;
    
    // Upgrade command detection buffer (升级指令检测缓冲区)
    // Support two upgrade commands:
    // 1. "download2" - Direct YModem mode
    // 2. "kdg_app@update_Request.start:1" - KDG protocol mode
    static const char UPGRADE_CMD1[] = "download2";
    static const char UPGRADE_CMD2[] = "kdg_app@update_Request.start:1";
    static const uint8_t UPGRADE_CMD1_LEN = sizeof(UPGRADE_CMD1) - 1;
    static const uint8_t UPGRADE_CMD2_LEN = sizeof(UPGRADE_CMD2) - 1;
    static uint8_t upgrade_buffer[64] = {0};  // Circular buffer for command detection
    static uint8_t upgrade_buf_idx = 0;       // Current index in circular buffer
    static uint32_t total_bytes_received = 0; // Total bytes received counter for debugging
    static bool upgrade_triggered = false;    // Flag to prevent multiple triggers
    
    // Temporary buffer to collect bytes in this call for debugging
    static uint8_t debug_buffer[64] = {0};
    uint8_t debug_buf_len = 0;
    
    // Read and parse all available bytes with retry
    while (retry_count < MAX_RETRY && bytes_read_count < MAX_BYTES) {
        uint8_t byte;
        size_t bytes_read = sdReadTimeout(SERIAL_PORT_MAVLINK, &byte, 1, MS2ST(1));  // 1ms timeout
        
        if (bytes_read == 1) {
            bytes_read_count++;
            retry_count = 0;  // Reset retry count on successful read
            total_bytes_received++;
            
            // Store in debug buffer
            if (debug_buf_len < sizeof(debug_buffer)) {
                debug_buffer[debug_buf_len++] = byte;
            }
            
            // Store byte in circular buffer for upgrade command detection
            upgrade_buffer[upgrade_buf_idx] = byte;
            upgrade_buf_idx = (upgrade_buf_idx + 1) % sizeof(upgrade_buffer);
            
            // Check for upgrade commands
            bool upgrade_cmd_found = false;
            bool is_kdg_protocol = false;
            
            // Check for "download2" command
            if (total_bytes_received >= UPGRADE_CMD1_LEN && !upgrade_triggered) {
                bool match = true;
                for (uint8_t j = 0; j < UPGRADE_CMD1_LEN; j++) {
                    uint8_t buf_idx = (upgrade_buf_idx + sizeof(upgrade_buffer) - UPGRADE_CMD1_LEN + j) % sizeof(upgrade_buffer);
                    if (upgrade_buffer[buf_idx] != (uint8_t)UPGRADE_CMD1[j]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    upgrade_cmd_found = true;
                    is_kdg_protocol = false;
                }
            }
            
            // Check for "kdg_app@update_Request.start:1" command
            if (!upgrade_cmd_found && total_bytes_received >= UPGRADE_CMD2_LEN && !upgrade_triggered) {
                bool match = true;
                for (uint8_t j = 0; j < UPGRADE_CMD2_LEN; j++) {
                    uint8_t buf_idx = (upgrade_buf_idx + sizeof(upgrade_buffer) - UPGRADE_CMD2_LEN + j) % sizeof(upgrade_buffer);
                    if (upgrade_buffer[buf_idx] != (uint8_t)UPGRADE_CMD2[j]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    upgrade_cmd_found = true;
                    is_kdg_protocol = true;
                }
            }
            
            // If upgrade command detected, jump to bootloader
            if (upgrade_cmd_found) {
                upgrade_triggered = true;  // Set flag to prevent re-triggering
                
                os::lowsyslog("[drone_cabinet] ========================================\n");
                os::lowsyslog("[drone_cabinet] *** UPGRADE COMMAND DETECTED ***\n");
                if (is_kdg_protocol) {
                    os::lowsyslog("[drone_cabinet] Command: kdg_app@update_Request.start:1\n");
                    os::lowsyslog("[drone_cabinet] Mode: KDG Protocol\n");
                } else {
                    os::lowsyslog("[drone_cabinet] Command: download2\n");
                    os::lowsyslog("[drone_cabinet] Mode: Direct YModem\n");
                }
                os::lowsyslog("[drone_cabinet] Total bytes received: %lu\n", (unsigned long)total_bytes_received);
                os::lowsyslog("[drone_cabinet] ========================================\n");
                os::lowsyslog("[drone_cabinet] Preparing to jump to bootloader...\n");
                
                // Send response to host
                if (is_kdg_protocol) {
                    const char* response = "kdg_boot@update_Answer.start:1\r\n";
                    sdWrite(SERIAL_PORT_MAVLINK, reinterpret_cast<const uint8_t*>(response), strlen(response));
                } else {
                    const char* response = "OK\r\n";
                    sdWrite(SERIAL_PORT_MAVLINK, reinterpret_cast<const uint8_t*>(response), strlen(response));
                }
                ::usleep(100000);  // Wait 100ms for response to be sent
                
                os::lowsyslog("[drone_cabinet] Response sent to host\n");
                
                // ============================================================================
                // CRITICAL: Reset Flash controller BEFORE rebooting
                // 关键：在重启前重置Flash控制器
                // ============================================================================
                os::lowsyslog("[drone_cabinet] Resetting Flash controller...\n");
                
                // Disable interrupts
                __disable_irq();
                
                // Unlock Flash
                FLASH->KEYR = 0x45670123;
                FLASH->KEYR = 0xCDEF89AB;
                
                // Clear all error flags
                FLASH->SR = FLASH_SR_EOP | FLASH_SR_WRPERR | FLASH_SR_PGAERR | 
                           FLASH_SR_PGPERR | FLASH_SR_PGSERR;
                
                // Clear control register
                FLASH->CR = 0;
                
                // Lock Flash
                FLASH->CR |= FLASH_CR_LOCK;
                
                // Re-enable interrupts
                __enable_irq();
                
                os::lowsyslog("[drone_cabinet] Flash controller reset\n");
                os::lowsyslog("[drone_cabinet] Flash SR=0x%08X CR=0x%08X\n", 
                             (unsigned)FLASH->SR, (unsigned)FLASH->CR);
                
                // Prepare bootloader shared structure
                bootloader_interface::AppShared shared;
                shared.stay_in_bootloader = true;  // Stay in bootloader for firmware update
                
                // Write shared structure to memory
                bootloader_interface::writeSharedStruct(shared);
                
                os::lowsyslog("[drone_cabinet] Bootloader shared structure written\n");
                
                // Request system reboot
                os::requestReboot();
                
                os::lowsyslog("[drone_cabinet] Reboot requested, system will restart in bootloader mode\n");
                os::lowsyslog("[drone_cabinet] ========================================\n");
                
                // Clear upgrade buffer to prevent re-triggering
                memset(upgrade_buffer, 0, sizeof(upgrade_buffer));
                upgrade_buf_idx = 0;
                
                return;  // Exit function immediately after requesting reboot
            }
            
            // Parse the byte using mavlink_parse_char (normal MAVLink processing)
            uint8_t result = mavlink_parse_char(MAVLINK_COMM_0, byte, &mavlink_rx_msg_, &mavlink_rx_status_);
            
            if (result == MAVLINK_FRAMING_OK) {
                // Complete message received, handle it
                handleMavlinkMessage(&mavlink_rx_msg_);
            } else if (result == MAVLINK_FRAMING_BAD_CRC || result == MAVLINK_FRAMING_BAD_SIGNATURE) {
                // Parse error occurred, status is automatically updated by mavlink_parse_char
            }
        } else {
            // Timeout or no data available
            retry_count++;
        }
    }
}

// ============================================================================
// Metal Keypad Reading Functions (UART4)
// 金属键盘读取函数（串口4）
// ============================================================================

// 高频从UART4读取金属键盘数据
// 在update()中每50ms调用一次，持续读取并解析键值
void DroneCabinetController::readKeypadData()
{
    const uint32_t MAX_RETRY = 10;   // 最多尝试读取10次
    const uint32_t MAX_BYTES = 16;   // 每次调用最多读取16字节，避免长时间阻塞
    uint32_t retry_count = 0;
    uint32_t bytes_read_count = 0;
    
    // 最近一次解析到的按键，默认无
    MetalKeypadKey detected_key = MetalKeypadKey::NONE;
    
    while (retry_count < MAX_RETRY && bytes_read_count < MAX_BYTES) {
        uint8_t byte = 0;
        size_t bytes_read = sdReadTimeout(SERIAL_PORT_KEYPAD, &byte, 1, MS2ST(1));  // 1ms 超时，非阻塞
        
        if (bytes_read == 1) {
            bytes_read_count++;
            retry_count = 0; // 读到数据则重置重试计数
            
            // 新协议：串口直接发送字符 '1'~'9', '*', '0', '#'
            switch (byte) {
                case '1': detected_key = MetalKeypadKey::KEY_1;    break;
                case '2': detected_key = MetalKeypadKey::KEY_2;    break;
                case '3': detected_key = MetalKeypadKey::KEY_3;    break;
                case '4': detected_key = MetalKeypadKey::KEY_4;    break;
                case '5': detected_key = MetalKeypadKey::KEY_5;    break;
                case '6': detected_key = MetalKeypadKey::KEY_6;    break;
                case '7': detected_key = MetalKeypadKey::KEY_7;    break;
                case '8': detected_key = MetalKeypadKey::KEY_8;    break;
                case '9': detected_key = MetalKeypadKey::KEY_9;    break;
                case '0': detected_key = MetalKeypadKey::KEY_0;    break;
                case '*': detected_key = MetalKeypadKey::KEY_STAR; break;
                case '#': detected_key = MetalKeypadKey::KEY_HASH; break;
                default:
                    // 未知字符，暂不处理
                    break;
            }
        } else {
            // 本次未读到数据，增加重试计数
            retry_count++;
        }
    }
    
    // 如果本次轮询中解析到了按键，则更新最近按键
    if (detected_key != MetalKeypadKey::NONE) {
        last_keypad_key_ = detected_key;
    }
}

// UART5 Serial Data Reading Functions (串口5数据读取函数)
// ============================================================================

// 高频从UART5读取串口数据
// 在update()中每50ms调用一次，持续读取数据
void DroneCabinetController::readUart5Data()
{
    const uint32_t MAX_RETRY = 10;   // 最多尝试读取10次
    const uint32_t MAX_BYTES = 16;   // 每次调用最多读取16字节，避免长时间阻塞
    uint32_t retry_count = 0;
    uint32_t bytes_read_count = 0;
    
    // 缓冲区用于收集本次读取的所有字节
    uint8_t uart5_buffer[64] = {0};
    uint8_t uart5_buf_idx = 0;
    
    while (retry_count < MAX_RETRY && bytes_read_count < MAX_BYTES) {
        uint8_t byte = 0;
        size_t bytes_read = sdReadTimeout(SERIAL_PORT_UART5, &byte, 1, MS2ST(1));  // 1ms 超时，非阻塞
        
        if (bytes_read == 1) {
            bytes_read_count++;
            retry_count = 0; // 读到数据则重置重试计数
            
            // 存储到缓冲区
            if (uart5_buf_idx < sizeof(uart5_buffer) - 1) {
                uart5_buffer[uart5_buf_idx++] = byte;
            }
            
        } else {
            // 本次未读到数据，增加重试计数
            retry_count++;
        }
    }
    
    // 如果本次读取到了数据，打印接收到的数据
    if (uart5_buf_idx > 0) {
        // 打印十六进制格式
        os::lowsyslog("[UART5 RX] %d bytes: ", uart5_buf_idx);
        for (uint8_t i = 0; i < uart5_buf_idx; i++) {
            os::lowsyslog("%02X ", uart5_buffer[i]);
        }
        os::lowsyslog("| ");
        // 打印ASCII格式（可打印字符）
        for (uint8_t i = 0; i < uart5_buf_idx; i++) {
            uint8_t c = uart5_buffer[i];
            os::lowsyslog("%c", (c >= 32 && c < 127) ? c : '.');
        }
        os::lowsyslog("\n");
        
        // 提取数字字符串（去除换行符、回车符等）
        char code_str[16] = {0};
        uint8_t code_str_idx = 0;
        for (uint8_t i = 0; i < uart5_buf_idx && code_str_idx < sizeof(code_str) - 1; i++) {
            uint8_t c = uart5_buffer[i];
            // 只提取数字字符
            if (c >= '0' && c <= '9') {
                code_str[code_str_idx++] = c;
            }
        }
        code_str[code_str_idx] = '\0';
        
        // 如果提取到6位数字，检查是否匹配密码
        if (code_str_idx == 6) {
            os::lowsyslog("[UART5] Extracted 6-digit code: %s\n", code_str);
            int8_t cabinet_index = checkAndClearPassword(code_str, 6);
            if (cabinet_index >= 0) {
                // 密码匹配成功并已清空，打开对应的柜门
                if (cabinet_index == 0) {
                    handleOpenUpperCabinet();  // 打开上层柜门
                } else if (cabinet_index == 1) {
                    handleOpenMiddleCabinet();  // 打开中层柜门
                } else if (cabinet_index == 2) {
                    handleOpenLowerCabinet();  // 打开下层柜门
                }
                os::lowsyslog("[UART5] Password matched and cleared from barcode scan, opened cabinet %d\n", cabinet_index);
            } else {
                os::lowsyslog("[UART5] Code %s does not match any cabinet password\n", code_str);
            }
        } else if (code_str_idx > 0) {
            os::lowsyslog("[UART5] Extracted code length is %d (expected 6): %s\n", code_str_idx, code_str);
        }
    }
}

// Process keypad input for pickup code
// 处理键盘输入用于取货码
void DroneCabinetController::processKeypadInput()
{
    // 检查是否有新按键
    if (last_keypad_key_ == MetalKeypadKey::NONE) {
        return;
    }
    
    // 处理按键输入
    switch (last_keypad_key_) {
        case MetalKeypadKey::KEY_0:
        case MetalKeypadKey::KEY_1:
        case MetalKeypadKey::KEY_2:
        case MetalKeypadKey::KEY_3:
        case MetalKeypadKey::KEY_4:
        case MetalKeypadKey::KEY_5:
        case MetalKeypadKey::KEY_6:
        case MetalKeypadKey::KEY_7:
        case MetalKeypadKey::KEY_8:
        case MetalKeypadKey::KEY_9:
            // 数字键：如果取货码已确认，清除旧数据并开始新输入
            if (pickup_code_ready_) {
                pickup_code_length_ = 0;
                pickup_code_ready_ = false;
                memset(pickup_code_buffer_, 0, sizeof(pickup_code_buffer_));
                os::lowsyslog("[drone_cabinet] Pickup code cleared, starting new input\n");
            }
            // 添加到取货码缓冲区
            if (pickup_code_length_ < PICKUP_CODE_MAX_LEN) {
                char digit;
                // 根据枚举值转换为字符
                // KEY_1=1, KEY_2=2, ..., KEY_9=9, KEY_0=10
                if (last_keypad_key_ == MetalKeypadKey::KEY_0) {
                    digit = '0';
                } else {
                    // KEY_1 到 KEY_9 直接对应 1-9
                    digit = '0' + static_cast<int>(last_keypad_key_);
                }
                pickup_code_buffer_[pickup_code_length_] = digit;
                pickup_code_length_++;
                pickup_code_buffer_[pickup_code_length_] = '\0';  // 确保字符串以null结尾
                
                os::lowsyslog("[drone_cabinet] Pickup code input: %s (length: %d)\n", 
                             pickup_code_buffer_, pickup_code_length_);
            } else {
                os::lowsyslog("[drone_cabinet] Pickup code buffer full, max length: %d\n", PICKUP_CODE_MAX_LEN);
            }
            break;
            
        case MetalKeypadKey::KEY_STAR:
            // '*' 键：如果取货码已确认，清除并允许重新输入；否则退格
            if (pickup_code_ready_) {
                pickup_code_length_ = 0;
                pickup_code_ready_ = false;
                memset(pickup_code_buffer_, 0, sizeof(pickup_code_buffer_));
                os::lowsyslog("[drone_cabinet] Pickup code cleared by * key\n");
            } else if (pickup_code_length_ > 0) {
                // 退格，删除最后一个字符
                pickup_code_length_--;
                pickup_code_buffer_[pickup_code_length_] = '\0';
                
                os::lowsyslog("[drone_cabinet] Pickup code backspace: %s (length: %d)\n", 
                             pickup_code_buffer_, pickup_code_length_);
            }
            break;
            
        case MetalKeypadKey::KEY_HASH:
            // '#' 键：确认输入
            if (pickup_code_ready_) {
                // 如果已经确认，忽略重复的 # 键
                os::lowsyslog("[drone_cabinet] Pickup code already confirmed, ignoring # key\n");
            } else if (pickup_code_length_ > 0) {
                pickup_code_ready_ = true;
                os::lowsyslog("[drone_cabinet] Pickup code confirmed: %s (length: %d)\n", 
                             pickup_code_buffer_, pickup_code_length_);
                
                // 检查取货码是否匹配任一柜子密码并清空
                int8_t cabinet_index = checkAndClearPassword(pickup_code_buffer_, pickup_code_length_);
                if (cabinet_index >= 0) {
                    // 密码匹配成功并已清空，打开对应的柜门
                    if (cabinet_index == 0) {
                        handleOpenUpperCabinet();  // 打开上层柜门
                    } else if (cabinet_index == 1) {
                        handleOpenMiddleCabinet();  // 打开中层柜门
                    } else if (cabinet_index == 2) {
                        handleOpenLowerCabinet();  // 打开下层柜门
                    }
                    // 清除取货码缓冲区
                    clearPickupCode();
                }
            } else {
                os::lowsyslog("[drone_cabinet] Pickup code empty, cannot confirm\n");
            }
            break;
            
        default:
            break;
    }
    
    // 清除按键标志，等待下一次按键
    last_keypad_key_ = MetalKeypadKey::NONE;
}

// Clear pickup code buffer
// 清除取货码缓冲区
void DroneCabinetController::clearPickupCode()
{
    pickup_code_length_ = 0;
    pickup_code_ready_ = false;
    memset(pickup_code_buffer_, 0, sizeof(pickup_code_buffer_));
    os::lowsyslog("[drone_cabinet] Pickup code cleared\n");
}

// Check if pickup code matches any cabinet password and clear it
// 检查取货码是否匹配任一柜子密码并清空
// Returns cabinet index (0=upper, 1=middle, 2=lower) or -1 if no match
// 返回柜子索引（0=上层，1=中层，2=下层）或-1表示不匹配
int8_t DroneCabinetController::checkAndClearPassword(const char* code_str, uint8_t code_length)
{
    // 密码必须是6位数字
    if (code_length != 6) {
        return -1;
    }
    
    // 将字符串转换为整数
    int32_t code_value = static_cast<int32_t>(atoi(code_str));
    
    // 检查是否匹配三个柜子中的任一密码
    for (uint8_t i = 0; i < 3; i++) {
        if (cabinet_info_[i].password == code_value && cabinet_info_[i].password != 0) {
            // 匹配成功，清空对应柜子的密码
            cabinet_info_[i].password = 0;
            const char* cabinet_names[] = {"upper", "middle", "lower"};
            os::lowsyslog("[drone_cabinet] Password matched! Cleared %s cabinet password (code: %s)\n", 
                         cabinet_names[i], code_str);
            return static_cast<int8_t>(i);  // 返回柜子索引
        }
    }
    
    return -1;  // 没有匹配
}

// Handle parsed MAVLink message
// 处理解析后的MAVLink消息
void DroneCabinetController::handleMavlinkMessage(const mavlink_message_t* msg)
{
    if (msg == nullptr) {
        return;
    }
    
    // Handle different message types based on msgid
    // 根据msgid处理不同的消息类型
    switch (msg->msgid) {
        case 0:  // HEARTBEAT (msgid 0)
        {
            // Example: Handle HEARTBEAT message
            // 示例：处理HEARTBEAT消息
            // mavlink_heartbeat_t heartbeat;
            // mavlink_msg_heartbeat_decode(msg, &heartbeat);
            // Process heartbeat data here
            // 在这里处理心跳数据
            break;
        }
        
        case MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO:  // 10000
        {
        	 os::lowsyslog("[Motor Query] Failed to build curtain motor query command\n");
        	 os::lowsyslog("[Motor Query] Failed to build curtain motor query command\n");
        	 os::lowsyslog("[Motor Query] Failed to build curtain motor query command\n");
        	 os::lowsyslog("[Motor Query] Failed to build curtain motor query command\n");
            // Handle SKY_HANGAR_PERIPHERY_INFO message (if received)
            // 处理SKY_HANGAR_PERIPHERY_INFO消息（如果收到）
            // mavlink_sky_hangar_periphery_info_t periphery_info;
            // mavlink_msg_sky_hangar_periphery_info_decode(msg, &periphery_info);
            // Process periphery info data here
            // 在这里处理外围信息数据
            break;
        }
        case MAVLINK_MSG_ID_COMMAND_INT: // 75
        {
            mavlink_command_int_t cmd_int;
            mavlink_msg_command_int_decode(msg,&cmd_int);

            os::lowsyslog("[command_int] command:%d\n",cmd_int.command);
            // OPEN_ROLLER_DOOR = 400      # 开卷帘门
            // CLOSE_ROLLER_DOOR = 401     # 关卷帘门
            // OPEN_UPPER_CABINET = 402    # 开上柜门
            // OPEN_MIDDLE_CABINET = 403   # 开中柜门
            // OPEN_LOWER_CABINET = 404    # 开下柜门
            // RELEASE_AIRCRAFT = 405      # 释放飞行器
            // RETRACT_AIRCRAFT = 406      # 收纳飞行器
            // OPEN_DISCHARGE_DOOR = 407   # 开下料门
            // CLOSE_DISCHARGE_DOOR = 408  # 关下料门
            // ADJUST_CARGO = 409          # 货物调整
            
            switch(cmd_int.command) {
                case 400: // OPEN_ROLLER_DOOR - 开卷帘门
                    handleOpenRollerDoor();
                    break;
                case 401: // CLOSE_ROLLER_DOOR - 关卷帘门
                    handleCloseRollerDoor();
                    break;
                case 402: // OPEN_UPPER_CABINET - 开上柜门
                    handleOpenUpperCabinet();
                    break;
                case 403: // OPEN_MIDDLE_CABINET - 开中柜门
                    handleOpenMiddleCabinet();
                    break;
                case 404: // OPEN_LOWER_CABINET - 开下柜门
                    handleOpenLowerCabinet();
                    break;
                case 405: // RELEASE_AIRCRAFT - 释放飞行器
                    handleReleaseAircraft();
                    break;
                case 406: // RETRACT_AIRCRAFT - 收纳飞行器
                    handleRetractAircraft();
                    break;
                case 407: // OPEN_DISCHARGE_DOOR - 开下料门
                    handleOpenDischargeDoor();
                    break;
                case 408: // CLOSE_DISCHARGE_DOOR - 关下料门
                    handleCloseDischargeDoor();
                    break;
                case 409: // ADJUST_CARGO - 货物调整
                    handleAdjustCargo();
                    break;
                case 500: // SET_CABINET_PASSWORD - 设置柜子密码
                    // frame: 柜子序号 (1=上层, 2=中层, 3=下层)
                    // x: 设置的密码
                    if (cmd_int.frame >= 1 && cmd_int.frame <= 3) {
                        uint8_t cabinet_index = cmd_int.frame - 1;  // 转换为数组索引 (0, 1, 2)
                        cabinet_info_[cabinet_index].password = cmd_int.x;
                        os::lowsyslog("[command_int] Set cabinet %d password: %ld\n", 
                                     cmd_int.frame, static_cast<long>(cmd_int.x));
                    } else {
                        os::lowsyslog("[command_int] Invalid cabinet frame: %d (should be 1, 2, or 3)\n", 
                                     cmd_int.frame);
                    }
                    break;
                default:
                    os::lowsyslog("[command_int] Unknown command: %d\n", cmd_int.command);
                    break;
            }
            
            break;
        }
        
        default:
        {
            // Unknown message type, can be logged or ignored
            // 未知消息类型，可以记录或忽略
            // os::lowsyslog("[MAVLink] Received unknown message ID: %u\n", msg->msgid);
            break;
        }
    }
}

// Read XY motor response from UART6 (simple version, similar to UART3)
// 从UART6读取XY电机响应（简单版本，类似串口3）
bool DroneCabinetController::readXYResponse(uint8_t* buffer, uint16_t max_len, uint16_t& actual_len)
{
    bool data_received = false;
    uint32_t retry_count = 0;
    const uint32_t MAX_RETRY = 20;  // Max 20 retries
    const uint32_t MAX_BYTES = 32;  // Max 32 bytes per call (prevent long blocking)
    uint32_t bytes_read_count = 0;  // Total bytes read in this call
    
    // Read and process all available bytes with retry
    // Limits: max 20 consecutive timeouts OR max 32 bytes total
    // 读取并处理所有可用字节，带重试机制
    // 限制：最多20次连续超时 或 总共最多32字节
    while (retry_count < MAX_RETRY && bytes_read_count < MAX_BYTES) {
        uint8_t byte;
        size_t bytes_read = sdReadTimeout(SERIAL_PORT_XY_CONTROL, &byte, 1, MS2ST(1));  // 1ms timeout
        
        if (bytes_read == 1) {
            bytes_read_count++;
            data_received = true;
            
            // Store byte in buffer
            if (actual_len < max_len) {
                buffer[actual_len++] = byte;
            } else {
                // Buffer full, stop reading
                break;
            }
            
            retry_count = 0;  // Reset retry counter when data received
        } else {
            // No data available, increment retry counter
            retry_count++;
            
            if (actual_len == 0) {
                break;  // No data at all, exit
            }
        }
    }
    
    // If we have received data, try to parse motor position response
    // 如果接收到数据，尝试解析电机位置反馈
    if (actual_len > 0) {
        // Try to parse motor position from response
        // 尝试从反馈中解析电机位置
        parseMotorPositionResponse(buffer, actual_len);
        
        // Also print raw data for debugging
        // 同时打印原始数据用于调试
        // os::lowsyslog("[UART6 RX] %d bytes: ", actual_len);
        // for (uint16_t i = 0; i < actual_len; i++) {
        //     os::lowsyslog("%02X ", buffer[i]);
        // }
        // os::lowsyslog("\n");
        
        // Reset buffer after processing
        actual_len = 0;
    }
    
    return data_received;
}

// Build Modbus RTU read command for motor encoder position
// 构建电机编码器位置的Modbus RTU读取命令
// Format: [从机地址|功能码|寄存器地址|读取个数|CRC校验]
// Example: 01 03 0B 07 00 02 77 EE
bool DroneCabinetController::buildMotorPositionReadCommand(uint8_t device_id, uint8_t* buffer, uint16_t* frame_length)
{
    if (buffer == nullptr || frame_length == nullptr) {
        return false;
    }
    
    // 从机地址
    buffer[0] = device_id;
    
    // 功能码 (Function code: 0x03 = Read Holding Registers)
    buffer[1] = modbus_motor::CMD_READ;
    
    // 寄存器地址 (Register address: 0x0B07 = ENCODER_REGISTER)
    buffer[2] = static_cast<uint8_t>(modbus_motor::ENCODER_REGISTER >> 8);
    buffer[3] = static_cast<uint8_t>(modbus_motor::ENCODER_REGISTER & 0xFF);
    
    // 读取个数 (Number of registers: 2 registers for int32_t encoder value)
    buffer[4] = 0x00;
    buffer[5] = 0x02;
    
    // 计算CRC校验 (Calculate CRC)
    uint16_t data_length = 6;  // 从机地址到数据结束的长度
    uint16_t crc = modbus_motor::lookupTableCRC(buffer, data_length);
    
    // CRC校验 (CRC, low byte first in Modbus RTU)
    // Note: lookupTableCRC may swap bytes if LittlEndian is true
    // 注意：如果LittlEndian为true，lookupTableCRC可能会交换字节
    #if defined(LittlEndian) && LittlEndian
        crc = (crc >> 8) | (crc << 8);  // Swap back to get original CRC value
    #endif
    buffer[6] = static_cast<uint8_t>(crc & 0xFF);   // Low byte
    buffer[7] = static_cast<uint8_t>(crc >> 8);    // High byte
    
    // 总帧长度: 8 bytes (从机地址 + 功能码 + 寄存器地址 + 读取个数 + CRC)
    *frame_length = 8;
    
    return true;
}

// Query motor encoder position every 500ms for each motor
// 每500ms查询一次每个电机的编码器位置
void DroneCabinetController::queryMotorPosition()
{
    static uint64_t last_query_time_curtain = 0;
    static uint64_t last_query_time_x_axis = 0;
    static uint64_t last_query_time_y_axis = 0;
    static uint64_t last_query_time_discharge = 0;
    
    uint64_t current_time = hrt_absolute_time();
    uint8_t cmd_buffer[16];
    uint16_t frame_length = 0;
    
    // Query curtain motor position every 500ms
    // 每500ms查询一次卷帘电机位置
    if ((current_time - last_query_time_curtain) >= 1000000) {  // 500ms in microseconds
        if (buildMotorPositionReadCommand(MOTOR_ADDR_CURTAIN, cmd_buffer, &frame_length)) {
            if (enqueueXYCommand(cmd_buffer, frame_length)) {
                // os::lowsyslog("[Motor Query] Curtain motor position query enqueued\n");
            } else {
                os::lowsyslog("[Motor Query] Failed to enqueue curtain motor query (queue full?)\n");
            }
        } else {
            os::lowsyslog("[Motor Query] Failed to build curtain motor query command\n");
        }
        last_query_time_curtain = current_time;
    }
    
    // Query X-axis motor position every 500ms
    // 每500ms查询一次X轴电机位置
    if ((current_time - last_query_time_x_axis) >= 1000000) {  // 500ms in microseconds
        if (buildMotorPositionReadCommand(MOTOR_ADDR_X_AXIS, cmd_buffer, &frame_length)) {
            if (enqueueXYCommand(cmd_buffer, frame_length)) {
                // os::lowsyslog("[Motor Query] X-axis motor position query enqueued\n");
            } else {
                os::lowsyslog("[Motor Query] Failed to enqueue X-axis motor query (queue full?)\n");
            }
        } else {
            os::lowsyslog("[Motor Query] Failed to build X-axis motor query command\n");
        }
        last_query_time_x_axis = current_time;
    }
    
    // Query Y-axis motor position every 500ms
    // 每500ms查询一次Y轴电机位置
    if ((current_time - last_query_time_y_axis) >= 1000000) {  // 500ms in microseconds
        if (buildMotorPositionReadCommand(MOTOR_ADDR_Y_AXIS, cmd_buffer, &frame_length)) {
            if (enqueueXYCommand(cmd_buffer, frame_length)) {
                // os::lowsyslog("[Motor Query] Y-axis motor position query enqueued\n");
            } else {
                os::lowsyslog("[Motor Query] Failed to enqueue Y-axis motor query (queue full?)\n");
            }
        } else {
            os::lowsyslog("[Motor Query] Failed to build Y-axis motor query command\n");
        }
        last_query_time_y_axis = current_time;
    }
    
    // Query discharge motor position every 500ms
    // 每500ms查询一次下料电机位置
    if ((current_time - last_query_time_discharge) >= 1000000) {  // 500ms in microseconds
        if (buildMotorPositionReadCommand(MOTOR_ADDR_DISCHARGE, cmd_buffer, &frame_length)) {
            if (enqueueXYCommand(cmd_buffer, frame_length)) {
                // os::lowsyslog("[Motor Query] Discharge motor position query enqueued\n");
            } else {
                os::lowsyslog("[Motor Query] Failed to enqueue discharge motor query (queue full?)\n");
            }
        } else {
            os::lowsyslog("[Motor Query] Failed to build discharge motor query command\n");
        }
        last_query_time_discharge = current_time;
    }
}

// Parse motor position from response data
// 从反馈数据中解析电机位置
// Response format: [从机地址|功能码|字节数|数据高字节|数据次高字节|数据次低字节|数据低字节|CRC校验]
// Example: 01 03 04 12 80 FF FE AC 8C
// Position value: 12 80 FF FE (int32_t, big-endian)
void DroneCabinetController::parseMotorPositionResponse(uint8_t* buffer, uint16_t length)
{
    // Minimum response length: 从机地址(1) + 功能码(1) + 字节数(1) + 数据(4) + CRC(2) = 9 bytes
    // 最小响应长度：9字节
    if (length < 9) {
        return;  // Too short, not a valid response
    }
    
    // Search for valid response frame (device_id + function_code 0x03)
    // 搜索有效的响应帧（从机地址 + 功能码0x03）
    for (uint16_t i = 0; i <= length - 9; i++) {
        uint8_t device_id = buffer[i];
        uint8_t function_code = buffer[i + 1];
        
        // Check if this is a valid read response
        // 检查是否是有效的读取响应
        if (function_code == modbus_motor::CMD_READ) {
            uint8_t byte_count = buffer[i + 2];
            
            // Verify byte count (should be 4 for 2 registers)
            // 验证字节数（2个寄存器应该是4字节）
            // Response format: [从机地址|功能码|字节数|数据1(12)|数据2(80)|数据3(ff)|数据4(fe)|CRC]
            // 响应格式：从机反馈 01 03 04 12 80 ff fe ac 8c
            // Position value: 12 80 ff fe -> rearrange to ff fe 12 80 (signed int32_t, big-endian)
            // 位置值：12 80 ff fe -> 重新排列为 ff fe 12 80（有符号int32_t，大端序）
            if (byte_count == 4 && (i + 2 + byte_count + 2) <= length) {
                // Extract 4 bytes: 12 80 ff fe
                // 提取4个字节：12 80 ff fe
                uint8_t byte1 = buffer[i + 3];  // 12
                uint8_t byte2 = buffer[i + 4];  // 80
                uint8_t byte3 = buffer[i + 5];  // ff
                uint8_t byte4 = buffer[i + 6];  // fe
                
                // Rearrange to: ff fe 12 80 (for signed int32_t parsing)
                // 重新排列为：ff fe 12 80（用于有符号int32_t解析）
                // Format: [最高字节|次高字节|次低字节|最低字节]
                uint32_t raw_value = 0;
                raw_value |= static_cast<uint32_t>(byte3) << 24;  // ff (最高字节)
                raw_value |= static_cast<uint32_t>(byte4) << 16;  // fe (次高字节)
                raw_value |= static_cast<uint32_t>(byte1) << 8;   // 12 (次低字节)
                raw_value |= static_cast<uint32_t>(byte2);       // 80 (最低字节)
                
                // Convert to signed int32_t (handles negative values correctly)
                // 转换为有符号int32_t（正确处理负数值）
                int32_t position = static_cast<int32_t>(raw_value);
                
                // Verify CRC (optional, can be added later)
                // 验证CRC（可选，可以稍后添加）
                
                // Store and print position based on device ID
                // 根据设备ID存储并打印位置
                switch (device_id) {
                    case MOTOR_ADDR_CURTAIN:
                        curtain_position_ = position;
                        // os::lowsyslog("[Curtain Motor] Position: %ld (0x%08lX)\n", position, position);
                        break;
                    case MOTOR_ADDR_DISCHARGE:
                        discharge_position_ = position;
                        // os::lowsyslog("[Discharge Motor] Position: %ld (0x%08lX)\n", position, position);
                        break;
                    case MOTOR_ADDR_X_AXIS:
                        x_axis_position_ = position;
                        // os::lowsyslog("[X-Axis Motor] Position: %ld (0x%08lX)\n", position, position);
                        break;
                    case MOTOR_ADDR_Y_AXIS:
                        y_axis_position_ = position;
                        // os::lowsyslog("[Y-Axis Motor] Position: %ld (0x%08lX)\n", position, position);
                        break;
                    default:
                        // os::lowsyslog("[Motor %02X] Position: %ld (0x%08lX)\n", device_id, position, position);
                        break;
                }
                
                // Update last position update time
                // 更新上次位置更新时间
                last_position_update_time_us_ = hrt_absolute_time();
                
                // Found valid response, exit
                // 找到有效响应，退出
                return;
            }
        }
    }
}

// ============================================================================
// UART6 XY Axis Command Queue Functions
// UART6 XY轴命令队列函数
// ============================================================================

// Enqueue an XY command
// 将XY命令加入队列
bool DroneCabinetController::enqueueXYCommand(const uint8_t* cmd, uint8_t cmd_len)
{
    if (xy_queue_count_ >= XY_CMD_QUEUE_SIZE) {
                // os::lowsyslog("[XY Queue] Queue FULL (%d/%d), cannot enqueue\n", 
                //             xy_queue_count_, XY_CMD_QUEUE_SIZE);
        return false;  // Queue full (队列满)
    }
    
    if (cmd_len > XY_MAX_CMD_LEN) {
            // os::lowsyslog("[XY Queue] Command too long (%d > %d)\n", cmd_len, XY_MAX_CMD_LEN);
        return false;  // Command too long (命令太长)
    }
    
    // Copy command to queue
    memcpy(xy_cmd_queue_[xy_queue_tail_], cmd, cmd_len);
    xy_cmd_len_[xy_queue_tail_] = cmd_len;
    
    // Update tail and count
    xy_queue_tail_ = (xy_queue_tail_ + 1) % XY_CMD_QUEUE_SIZE;
    xy_queue_count_++;
    
    // Debug log
    // os::lowsyslog("[XY Queue] Enqueued %d bytes (queue: %d/%d)\n", 
    //             cmd_len, xy_queue_count_, XY_CMD_QUEUE_SIZE);
    
    return true;
}

// Build Modbus RTU write command frame for motor control
// 构建电机控制Modbus RTU写命令帧
bool DroneCabinetController::buildMotorControlCommand(uint8_t device_id, uint16_t start_addr, 
                                                      uint16_t reg_count, uint16_t value,
                                                      uint8_t* buffer, uint16_t* frame_length)
{
    if (buffer == nullptr || frame_length == nullptr) {
        return false;
    }
    
    // Use modbus_motor::buildMotorControlFrame to build the command frame
    // 使用 modbus_motor::buildMotorControlFrame 构建命令帧
    uint8_t* result = modbus_motor::buildMotorControlFrame(device_id, start_addr, 
                                                           reg_count, value, 
                                                           buffer, frame_length);
    
    return (result != nullptr);
}

// Motor control high-level functions implementation
// 电机控制高级功能函数实现

// Enable/disable motor (使能/禁用电机)
bool DroneCabinetController::sendMotorEnable(uint8_t device_id, bool enable)
{
    uint8_t cmd_buffer[16];
    uint16_t frame_length = 0;
    uint16_t value = enable ? modbus_motor::ENABLE_CMD : modbus_motor::DISABLE_CMD;
    
    if (buildMotorControlCommand(device_id, 
                                modbus_motor::ENABLE_REGISTER, 
                                1,  // Register count
                                value, 
                                cmd_buffer, 
                                &frame_length)) {
        return enqueueXYCommand(cmd_buffer, frame_length);
    }
    return false;
}

// Enable/disable multi-position mode (使能/禁用多位置模式)
bool DroneCabinetController::sendMotorMultiPosition(uint8_t device_id, bool enable)
{
    uint8_t cmd_buffer[16];
    uint16_t frame_length = 0;
    uint16_t value = enable ? modbus_motor::MULTI_ENABLE : modbus_motor::MULTI_DISABLE;
    
    if (buildMotorControlCommand(device_id, 
                                modbus_motor::MULTI_POS_REGISTER, 
                                1,  // Register count
                                value, 
                                cmd_buffer, 
                                &frame_length)) {
        return enqueueXYCommand(cmd_buffer, frame_length);
    }
    return false;
}

// Set CMD1 register (设置CMD1寄存器)
bool DroneCabinetController::sendMotorCMD1(uint8_t device_id, uint16_t value)
{
    uint8_t cmd_buffer[16];
    uint16_t frame_length = 0;
    
    if (buildMotorControlCommand(device_id, 
                                modbus_motor::CMD1_REGISTER, 
                                1,  // Register count
                                value, 
                                cmd_buffer, 
                                &frame_length)) {
        return enqueueXYCommand(cmd_buffer, frame_length);
    }
    return false;
}

// Set CMD2 register (设置CMD2寄存器)
bool DroneCabinetController::sendMotorCMD2(uint8_t device_id, uint16_t value)
{
    uint8_t cmd_buffer[16];
    uint16_t frame_length = 0;
    
    if (buildMotorControlCommand(device_id, 
                                modbus_motor::CMD2_REGISTER, 
                                1,  // Register count
                                value, 
                                cmd_buffer, 
                                &frame_length)) {
        return enqueueXYCommand(cmd_buffer, frame_length);
    }
    return false;
}

// Emergency stop (紧急停止)
bool DroneCabinetController::sendMotorEmergencyStop(uint8_t device_id, bool stop)
{
    uint8_t cmd_buffer[16];
    uint16_t frame_length = 0;
    uint16_t value = stop ? modbus_motor::ENABLE_CMD : modbus_motor::DISABLE_CMD;
    
    if (buildMotorControlCommand(device_id, 
                                modbus_motor::EMERGENCY_REGISTER, 
                                1,  // Register count
                                value, 
                                cmd_buffer, 
                                &frame_length)) {
        return enqueueXYCommand(cmd_buffer, frame_length);
    }
    return false;
}

// Move X-axis motor to specified position (移动X轴电机到指定位置)
// Position: 0, 1, 2, or 4
// Position mapping:
//   Position 0: cmd1=0, cmd2=0
//   Position 1: cmd1=1, cmd2=0
//   Position 2: cmd1=0, cmd2=1
//   Position 4: cmd1=1, cmd2=1
bool DroneCabinetController::moveXAxisToPosition(uint8_t position)
{
    // Validate position
    // 验证位置
    // if (position != 0 && position != 1 && position != 2 && position != 4) {
    //     os::lowsyslog("[X-Axis] Invalid position: %d (valid: 0, 1, 2, 4)\n", position);
    //     return false;
    // }
    
    // Calculate cmd1 and cmd2 based on position
    // 根据位置计算cmd1和cmd2
    uint16_t cmd1_value = 0;
    uint16_t cmd2_value = 0;
    
    switch (position) {
        case 0:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 1:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 2:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        case 4:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        default:
            return false;
    }
    
        // os::lowsyslog("[X-Axis] Moving to position %d (cmd1=%d, cmd2=%d)\n", 
        //              position, cmd1_value, cmd2_value);
    
    // Step 1: Reset sequence - must be sent before every position change
    // 步骤1：复位序列 - 每次位置改变前必须发送
    // Expected: 03 10 03 05 00 01 02 00 00 8C 65 - Multi-position disable
    // Expected: 03 10 03 07 00 01 02 00 00 8D 87 - CMD1 = 0
    // Expected: 03 10 03 09 00 01 02 00 00 8C A9 - CMD2 = 0
    bool success = true;
    
    // Step 1.1: Disable multi-position mode
    // 步骤1.1：禁用多位置模式
    if (!sendMotorMultiPosition(MOTOR_ADDR_X_AXIS, false)) {
        // os::lowsyslog("[X-Axis] Failed to disable multi-position mode\n");
        success = false;
    }
    
    // Step 1.2: Reset CMD1 to 0
    // 步骤1.2：复位CMD1为0
    if (!sendMotorCMD1(MOTOR_ADDR_X_AXIS, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[X-Axis] Failed to reset CMD1 to 0\n");
        success = false;
    }
    
    // Step 1.3: Reset CMD2 to 0
    // 步骤1.3：复位CMD2为0
    if (!sendMotorCMD2(MOTOR_ADDR_X_AXIS, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[X-Axis] Failed to reset CMD2 to 0\n");
        success = false;
    }
    
    // Step 2: Set new CMD1 value
    // 步骤2：设置新的CMD1值
    if (!sendMotorCMD1(MOTOR_ADDR_X_AXIS, cmd1_value)) {
        // os::lowsyslog("[X-Axis] Failed to set CMD1 to %d\n", cmd1_value);
        success = false;
    }
    
    // Step 3: Set new CMD2 value
    // 步骤3：设置新的CMD2值
    if (!sendMotorCMD2(MOTOR_ADDR_X_AXIS, cmd2_value)) {
        // os::lowsyslog("[X-Axis] Failed to set CMD2 to %d\n", cmd2_value);
        success = false;
    }
    
    // Step 4: Enable motor
    // 步骤4：使能电机
    if (!sendMotorEnable(MOTOR_ADDR_X_AXIS, true)) {
        // os::lowsyslog("[X-Axis] Failed to enable motor\n");
        success = false;
    }
    
    // Step 5: Enable multi-position mode (motor will move to preset position)
    // 步骤5：使能多位置模式（电机会移动到预设位置）
    if (!sendMotorMultiPosition(MOTOR_ADDR_X_AXIS, true)) {
        // os::lowsyslog("[X-Axis] Failed to enable multi-position mode\n");
        success = false;
    }
    
    if (success) {
        // os::lowsyslog("[X-Axis] Position %d command sequence sent successfully\n", position);
    } else {
        // os::lowsyslog("[X-Axis] Some commands failed, but sequence sent\n");
    }
    
    return success;
}

// Move Y-axis motor to specified position (移动Y轴电机到指定位置)
// Position: 0, 1, 2, or 4
// Position mapping:
//   Position 0: cmd1=0, cmd2=0
//   Position 1: cmd1=1, cmd2=0
//   Position 2: cmd1=0, cmd2=1
//   Position 4: cmd1=1, cmd2=1
bool DroneCabinetController::moveYAxisToPosition(uint8_t position)
{
    // Validate position
    // 验证位置
    // if (position != 0 && position != 1 && position != 2 && position != 4) {
    //     os::lowsyslog("[Y-Axis] Invalid position: %d (valid: 0, 1, 2, 4)\n", position);
    //     return false;
    // }
    
    // Calculate cmd1 and cmd2 based on position
    // 根据位置计算cmd1和cmd2
    uint16_t cmd1_value = 0;
    uint16_t cmd2_value = 0;
    
    switch (position) {
        case 0:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 1:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 2:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        case 4:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        default:
            return false;
    }
    
    // os::lowsyslog("[Y-Axis] Moving to position %d (cmd1=%d, cmd2=%d)\n", 
    //              position, cmd1_value, cmd2_value);
    
    // Step 1: Reset sequence - must be sent before every position change
    // 步骤1：复位序列 - 每次位置改变前必须发送
    // Expected: 04 10 03 05 00 01 02 00 00 XX XX - Multi-position disable
    // Expected: 04 10 03 07 00 01 02 00 00 XX XX - CMD1 = 0
    // Expected: 04 10 03 09 00 01 02 00 00 XX XX - CMD2 = 0
    bool success = true;
    
    // Step 1.1: Disable multi-position mode
    // 步骤1.1：禁用多位置模式
    if (!sendMotorMultiPosition(MOTOR_ADDR_Y_AXIS, false)) {
        // os::lowsyslog("[Y-Axis] Failed to disable multi-position mode\n");
        success = false;
    }
    
    // Step 1.2: Reset CMD1 to 0
    // 步骤1.2：复位CMD1为0
    if (!sendMotorCMD1(MOTOR_ADDR_Y_AXIS, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[Y-Axis] Failed to reset CMD1 to 0\n");
        success = false;
    }
    
    // Step 1.3: Reset CMD2 to 0
    // 步骤1.3：复位CMD2为0
    if (!sendMotorCMD2(MOTOR_ADDR_Y_AXIS, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[Y-Axis] Failed to reset CMD2 to 0\n");
        success = false;
    }
    
    // Step 2: Set new CMD1 value
    // 步骤2：设置新的CMD1值
    if (!sendMotorCMD1(MOTOR_ADDR_Y_AXIS, cmd1_value)) {
        // os::lowsyslog("[Y-Axis] Failed to set CMD1 to %d\n", cmd1_value);
        success = false;
    }
    
    // Step 3: Set new CMD2 value
    // 步骤3：设置新的CMD2值
    if (!sendMotorCMD2(MOTOR_ADDR_Y_AXIS, cmd2_value)) {
        // os::lowsyslog("[Y-Axis] Failed to set CMD2 to %d\n", cmd2_value);
        success = false;
    }
    
    // Step 4: Enable motor
    // 步骤4：使能电机
    if (!sendMotorEnable(MOTOR_ADDR_Y_AXIS, true)) {
        // os::lowsyslog("[Y-Axis] Failed to enable motor\n");
        success = false;
    }
    
    // Step 5: Enable multi-position mode (motor will move to preset position)
    // 步骤5：使能多位置模式（电机会移动到预设位置）
    if (!sendMotorMultiPosition(MOTOR_ADDR_Y_AXIS, true)) {
        // os::lowsyslog("[Y-Axis] Failed to enable multi-position mode\n");
        success = false;
    }
    
    if (success) {
        // os::lowsyslog("[Y-Axis] Position %d command sequence sent successfully\n", position);
    } else {
        // os::lowsyslog("[Y-Axis] Some commands failed, but sequence sent\n");
    }
    
    return success;
}

// Move curtain motor to specified position (移动卷帘电机到指定位置)
// Position: 0, 1, 2, or 4
// Position mapping:
//   Position 0: cmd1=0, cmd2=0
//   Position 1: cmd1=1, cmd2=0
//   Position 2: cmd1=0, cmd2=1
//   Position 4: cmd1=1, cmd2=1
bool DroneCabinetController::moveCurtainMotorToPosition(uint8_t position)
{
    // Validate position
    // 验证位置
    if (position != 0 && position != 1 && position != 2 && position != 4) {
        os::lowsyslog("[Curtain Motor] Invalid position: %d (valid: 0, 1, 2, 4)\n", position);
        return false;
    }
    
    // Calculate cmd1 and cmd2 based on position
    // 根据位置计算cmd1和cmd2
    uint16_t cmd1_value = 0;
    uint16_t cmd2_value = 0;
    
    switch (position) {
        case 0:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 1:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 2:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        case 4:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        default:
            return false;
    }
    
    os::lowsyslog("[Curtain Motor] Moving to position %d (cmd1=%d, cmd2=%d)\n", 
                 position, cmd1_value, cmd2_value);
    
    // Step 1: Reset sequence - must be sent before every position change
    // 步骤1：复位序列 - 每次位置改变前必须发送
    bool success = true;
    
    // Step 1.1: Disable multi-position mode
    // 步骤1.1：禁用多位置模式
    if (!sendMotorMultiPosition(MOTOR_ADDR_CURTAIN, false)) {
        // os::lowsyslog("[Curtain Motor] Failed to disable multi-position mode\n");
        success = false;
    }
    
    // Step 1.2: Reset CMD1 to 0
    // 步骤1.2：复位CMD1为0
    if (!sendMotorCMD1(MOTOR_ADDR_CURTAIN, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[Curtain Motor] Failed to reset CMD1 to 0\n");
        success = false;
    }
    
    // Step 1.3: Reset CMD2 to 0
    // 步骤1.3：复位CMD2为0
    if (!sendMotorCMD2(MOTOR_ADDR_CURTAIN, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[Curtain Motor] Failed to reset CMD2 to 0\n");
        success = false;
    }
    
    // Step 2: Set new CMD1 value
    // 步骤2：设置新的CMD1值
    if (!sendMotorCMD1(MOTOR_ADDR_CURTAIN, cmd1_value)) {
        // os::lowsyslog("[Curtain Motor] Failed to set CMD1 to %d\n", cmd1_value);
        success = false;
    }
    
    // Step 3: Set new CMD2 value
    // 步骤3：设置新的CMD2值
    if (!sendMotorCMD2(MOTOR_ADDR_CURTAIN, cmd2_value)) {
        // os::lowsyslog("[Curtain Motor] Failed to set CMD2 to %d\n", cmd2_value);
        success = false;
    }
    
    // Step 4: Enable motor
    // 步骤4：使能电机
    if (!sendMotorEnable(MOTOR_ADDR_CURTAIN, true)) {
        // os::lowsyslog("[Curtain Motor] Failed to enable motor\n");
        success = false;
    }
    
    // Step 5: Enable multi-position mode (motor will move to preset position)
    // 步骤5：使能多位置模式（电机会移动到预设位置）
    if (!sendMotorMultiPosition(MOTOR_ADDR_CURTAIN, true)) {
        // os::lowsyslog("[Curtain Motor] Failed to enable multi-position mode\n");
        success = false;
    }
    
    if (success) {
        // os::lowsyslog("[Curtain Motor] Position %d command sequence sent successfully\n", position);
    } else {
        // os::lowsyslog("[Curtain Motor] Some commands failed, but sequence sent\n");
    }
    
    return success;
}

// Move discharge motor to specified position (移动下料电机到指定位置)
// Position: 0, 1, 2, or 4
// Position mapping:
//   Position 0: cmd1=0, cmd2=0
//   Position 1: cmd1=1, cmd2=0
//   Position 2: cmd1=0, cmd2=1
//   Position 4: cmd1=1, cmd2=1
bool DroneCabinetController::moveDischargeMotorToPosition(uint8_t position)
{
    // Validate position
    // 验证位置
    if (position != 0 && position != 1 && position != 2 && position != 4) {
        os::lowsyslog("[Discharge Motor] Invalid position: %d (valid: 0, 1, 2, 4)\n", position);
        return false;
    }
    
    // Calculate cmd1 and cmd2 based on position
    // 根据位置计算cmd1和cmd2
    uint16_t cmd1_value = 0;
    uint16_t cmd2_value = 0;
    
    switch (position) {
        case 0:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 1:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::DISABLE_CMD;  // 0
            break;
        case 2:
            cmd1_value = modbus_motor::DISABLE_CMD;  // 0
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        case 4:
            cmd1_value = modbus_motor::ENABLE_CMD;   // 1
            cmd2_value = modbus_motor::ENABLE_CMD;    // 1
            break;
        default:
            return false;
    }
    
    // os::lowsyslog("[Discharge Motor] Moving to position %d (cmd1=%d, cmd2=%d)\n", 
    //              position, cmd1_value, cmd2_value);
    
    // Step 1: Reset sequence - must be sent before every position change
    // 步骤1：复位序列 - 每次位置改变前必须发送
    bool success = true;
    
    // Step 1.1: Disable multi-position mode
    // 步骤1.1：禁用多位置模式
    if (!sendMotorMultiPosition(MOTOR_ADDR_DISCHARGE, false)) {
        // os::lowsyslog("[Discharge Motor] Failed to disable multi-position mode\n");
        success = false;
    }
    
    // Step 1.2: Reset CMD1 to 0
    // 步骤1.2：复位CMD1为0
    if (!sendMotorCMD1(MOTOR_ADDR_DISCHARGE, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[Discharge Motor] Failed to reset CMD1 to 0\n");
        success = false;
    }
    
    // Step 1.3: Reset CMD2 to 0
    // 步骤1.3：复位CMD2为0
    if (!sendMotorCMD2(MOTOR_ADDR_DISCHARGE, modbus_motor::DISABLE_CMD)) {
        // os::lowsyslog("[Discharge Motor] Failed to reset CMD2 to 0\n");
        success = false;
    }
    
    // Step 2: Set new CMD1 value
    // 步骤2：设置新的CMD1值
    if (!sendMotorCMD1(MOTOR_ADDR_DISCHARGE, cmd1_value)) {
        // os::lowsyslog("[Discharge Motor] Failed to set CMD1 to %d\n", cmd1_value);
        success = false;
    }
    
    // Step 3: Set new CMD2 value
    // 步骤3：设置新的CMD2值
    if (!sendMotorCMD2(MOTOR_ADDR_DISCHARGE, cmd2_value)) {
        // os::lowsyslog("[Discharge Motor] Failed to set CMD2 to %d\n", cmd2_value);
        success = false;
    }
    
    // Step 4: Enable motor
    // 步骤4：使能电机
    if (!sendMotorEnable(MOTOR_ADDR_DISCHARGE, true)) {
        // os::lowsyslog("[Discharge Motor] Failed to enable motor\n");
        success = false;
    }
    
    // Step 5: Enable multi-position mode (motor will move to preset position)
    // 步骤5：使能多位置模式（电机会移动到预设位置）
    if (!sendMotorMultiPosition(MOTOR_ADDR_DISCHARGE, true)) {
        // os::lowsyslog("[Discharge Motor] Failed to enable multi-position mode\n");
        success = false;
    }
    
    if (success) {
        // os::lowsyslog("[Discharge Motor] Position %d command sequence sent successfully\n", position);
    } else {
        // os::lowsyslog("[Discharge Motor] Some commands failed, but sequence sent\n");
    }
    
    return success;
}

// Motor homing function - Reset all motors to position 0
// 电机归零函数 - 将所有电机归零到位置0
bool DroneCabinetController::performMotorHoming(uint32_t time_elapsed_ms, 
                                                uint32_t check_interval_ms,
                                                int32_t position_tolerance)
{
    // Initialize on first call
    // 首次调用时初始化
    static uint32_t last_print_time_ms = 0;
    if (!motor_homing_initialized_) {
        last_curtain_position_homing_ = curtain_position_;
        last_x_axis_position_homing_ = x_axis_position_;
        last_y_axis_position_homing_ = y_axis_position_;
        last_discharge_position_homing_ = discharge_position_;
        last_homing_command_time_ms_ = 0;  // Set to 0 to trigger immediate command on first check
        last_print_time_ms = 0;
        motor_homing_initialized_ = true;
        os::lowsyslog("[Motor Homing] Initialized\n");
    }
    
    // Position targets
    // 位置目标
    const int32_t TARGET_POSITION = 0;  // All motors target position 0
    
    // Periodic logging (1s)
    if (last_print_time_ms == 0 || (time_elapsed_ms - last_print_time_ms) >= 1000) {
        last_print_time_ms = time_elapsed_ms;
        os::lowsyslog("[Motor Homing] Status:\n");
        os::lowsyslog("  Curtain: %ld (target: %ld +/- %ld)\n", 
                     curtain_position_, TARGET_POSITION, position_tolerance);
        os::lowsyslog("  X-axis: %ld (target: %ld +/- %ld)\n", 
                     x_axis_position_, TARGET_POSITION, position_tolerance);
        os::lowsyslog("  Y-axis: %ld (target: %ld +/- %ld)\n", 
                     y_axis_position_, TARGET_POSITION, position_tolerance);
        os::lowsyslog("  Discharge: %ld (target: %ld +/- %ld)\n", 
                     discharge_position_, TARGET_POSITION, position_tolerance);
    }
    
    // Check if it's time to check positions and resend commands
    // 检查是否到了检查位置并重新发送命令的时间
    // First check: if last_homing_command_time_ms_ is 0, execute immediately
    // 第一次检查：如果last_homing_command_time_ms_为0，立即执行
    if (last_homing_command_time_ms_ == 0 || 
        (time_elapsed_ms - last_homing_command_time_ms_) >= check_interval_ms) {
        last_homing_command_time_ms_ = time_elapsed_ms;
        
        // Check if curtain position has changed (motor has action)
        // 检查卷帘位置是否已更新（电机是否有动作）
        bool curtain_position_updated = (curtain_position_ != last_curtain_position_homing_);
        last_curtain_position_homing_ = curtain_position_;
        
        // Check if X-axis position has changed (motor has action)
        // 检查X轴位置是否已更新（电机是否有动作）
        bool x_axis_position_updated = (x_axis_position_ != last_x_axis_position_homing_);
        last_x_axis_position_homing_ = x_axis_position_;
        
        // Check if Y-axis position has changed (motor has action)
        // 检查Y轴位置是否已更新（电机是否有动作）
        bool y_axis_position_updated = (y_axis_position_ != last_y_axis_position_homing_);
        last_y_axis_position_homing_ = y_axis_position_;
        
        // Check if discharge position has changed (motor has action)
        // 检查下料电机位置是否已更新（电机是否有动作）
        bool discharge_position_updated = (discharge_position_ != last_discharge_position_homing_);
        last_discharge_position_homing_ = discharge_position_;
        
        // Send command only if motor has no action (position not updated)
        // 只在电机没有动作时（位置未更新）发送命令
        if (!curtain_position_updated) {
            if (moveCurtainMotorToPosition(0)) {
                // os::lowsyslog("[Motor Homing] Curtain command sent (pos: %ld, target: %ld)\n", 
                //              curtain_position_, TARGET_POSITION);
            }
        }
        
        if (!x_axis_position_updated) {
            if (moveXAxisToPosition(0)) {
                // os::lowsyslog("[Motor Homing] X-axis command sent (pos: %ld, target: %ld)\n", 
                //              x_axis_position_, TARGET_POSITION);
            }
        }
        
        if (!y_axis_position_updated) {
            if (moveYAxisToPosition(0)) {
                // os::lowsyslog("[Motor Homing] Y-axis command sent (pos: %ld, target: %ld)\n", 
                //              y_axis_position_, TARGET_POSITION);
            }
        }
        
        if (!discharge_position_updated) {
            if (moveDischargeMotorToPosition(0)) {
                // os::lowsyslog("[Motor Homing] Discharge command sent (pos: %ld, target: %ld)\n", 
                //              discharge_position_, TARGET_POSITION);
            }
        }
        
        // Check if all motors are at target position
        // 检查所有电机是否到达目标位置
        bool curtain_at_target = (curtain_position_ >= (TARGET_POSITION - position_tolerance)) &&
                                (curtain_position_ <= (TARGET_POSITION + position_tolerance));
        bool x_axis_at_target = (x_axis_position_ >= (TARGET_POSITION - position_tolerance)) &&
                               (x_axis_position_ <= (TARGET_POSITION + position_tolerance));
        bool y_axis_at_target = (y_axis_position_ >= (TARGET_POSITION - position_tolerance)) &&
                               (y_axis_position_ <= (TARGET_POSITION + position_tolerance));
        bool discharge_at_target = (discharge_position_ >= (TARGET_POSITION - position_tolerance)) &&
                                  (discharge_position_ <= (TARGET_POSITION + position_tolerance));
        
        // Check if all motors are at target positions
        // 检查所有电机是否到达目标位置
        if (curtain_at_target && x_axis_at_target && y_axis_at_target && discharge_at_target) {
            os::lowsyslog("[Motor Homing] All motors reached target positions!\n");
            os::lowsyslog("  Curtain: %ld (target: %ld +/- %ld)\n", 
                         curtain_position_, TARGET_POSITION, position_tolerance);
            os::lowsyslog("  X-axis: %ld (target: %ld +/- %ld)\n", 
                         x_axis_position_, TARGET_POSITION, position_tolerance);
            os::lowsyslog("  Y-axis: %ld (target: %ld +/- %ld)\n", 
                         y_axis_position_, TARGET_POSITION, position_tolerance);
            os::lowsyslog("  Discharge: %ld (target: %ld +/- %ld)\n", 
                         discharge_position_, TARGET_POSITION, position_tolerance);
            
            // Reset initialization flag for next time
            // 重置初始化标志，以便下次使用
            motor_homing_initialized_ = false;
            
            return true;  // Homing complete
        }
    }
    
    return false;  // Homing in progress
}

// Move motors to initial positions for retrieve
// 移动电机到取货初始位置
bool DroneCabinetController::moveMotorsToRetrieveInitPositions(uint32_t time_elapsed_ms, bool reset)
{
    // Static variables to track state
    // 静态变量用于跟踪状态
    static bool initialized = false;
    static uint32_t last_command_time = 0;
    static int32_t last_curtain_position = 0;
    static int32_t last_x_axis_position = 0;
    static int32_t last_y_axis_position = 0;
    static int32_t last_discharge_position = 0;
    
    // Constants
    // 常量
    const uint32_t COMMAND_CHECK_INTERVAL_MS = 2000;  // Check every 2 seconds (每2秒检查一次)
    const int32_t CURTAIN_TARGET_POSITION = -464997;   // Target curtain position (卷帘目标位置)
    const int32_t CURTAIN_TOLERANCE = 20;              // Curtain position tolerance (卷帘位置容差)
    const int32_t AXIS_TARGET_POSITION = 0;            // Target axis position (轴目标位置)
    const int32_t AXIS_TOLERANCE = 20;                 // Axis position tolerance (轴位置容差)
    
    // Reset state if requested
    // 如果请求，重置状态
    if (reset) {
        initialized = false;
        last_command_time = 0;
        last_curtain_position = 0;
        last_x_axis_position = 0;
        last_y_axis_position = 0;
        last_discharge_position = 0;
        os::lowsyslog("[Retrieve Init] State reset\n");
    }
    
    // Initialize on first call
    // 首次调用时初始化
    if (!initialized) {
        last_curtain_position = curtain_position_;
        last_x_axis_position = x_axis_position_;
        last_y_axis_position = y_axis_position_;
        last_discharge_position = discharge_position_;
        last_command_time = 0;  // Set to 0 to trigger immediate check
        initialized = true;
        os::lowsyslog("[Retrieve Init] Initialized, checking positions immediately\n");
        os::lowsyslog("  Curtain target: %ld +/- %ld\n", CURTAIN_TARGET_POSITION, CURTAIN_TOLERANCE);
        os::lowsyslog("  X/Y/Discharge target: %ld +/- %ld\n", AXIS_TARGET_POSITION, AXIS_TOLERANCE);
    }
    
    // Check if it's time to check positions and resend commands (every 2 seconds or just entered)
    // 检查是否到了检查位置并重新发送命令的时间（每2秒一次或刚进入）
    bool just_entered = (last_command_time == 0);
    if (just_entered || (time_elapsed_ms - last_command_time) >= COMMAND_CHECK_INTERVAL_MS) {
        last_command_time = time_elapsed_ms;
        
        // Check if curtain position has changed
        // 检查卷帘位置是否已更新
        bool curtain_position_updated = (curtain_position_ != last_curtain_position);
        bool curtain_position_unchanged = !curtain_position_updated;
        last_curtain_position = curtain_position_;
        
        // Check if X-axis position has changed
        // 检查X轴位置是否已更新
        bool x_axis_position_updated = (x_axis_position_ != last_x_axis_position);
        bool x_axis_position_unchanged = !x_axis_position_updated;
        last_x_axis_position = x_axis_position_;
        
        // Check if Y-axis position has changed
        // 检查Y轴位置是否已更新
        bool y_axis_position_updated = (y_axis_position_ != last_y_axis_position);
        bool y_axis_position_unchanged = !y_axis_position_updated;
        last_y_axis_position = y_axis_position_;
        
        // Check if discharge position has changed
        // 检查下料电机位置是否已更新
        bool discharge_position_updated = (discharge_position_ != last_discharge_position);
        bool discharge_position_unchanged = !discharge_position_updated;
        last_discharge_position = discharge_position_;
        
        // Check if curtain is at target position
        // 检查卷帘是否到达目标位置
        bool curtain_at_target = (curtain_position_ >= (CURTAIN_TARGET_POSITION - CURTAIN_TOLERANCE)) &&
                                (curtain_position_ <= (CURTAIN_TARGET_POSITION + CURTAIN_TOLERANCE));
        
        // Check if X-axis is at target position
        // 检查X轴是否到达目标位置
        bool x_axis_at_target = (x_axis_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                               (x_axis_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
        
        // Check if Y-axis is at target position
        // 检查Y轴是否到达目标位置
        bool y_axis_at_target = (y_axis_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                               (y_axis_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
        
        // Check if discharge is at target position
        // 检查下料电机是否到达目标位置
        bool discharge_at_target = (discharge_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                  (discharge_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
        
        // Print current positions with detailed status
        // 打印当前位置及详细状态
        if (just_entered) {
            os::lowsyslog("[Retrieve Init] Immediate Check:\n");
        } else {
            os::lowsyslog("[Retrieve Init] 2s Check:\n");
        }
        os::lowsyslog("  Curtain: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                     curtain_position_, CURTAIN_TARGET_POSITION,
                     curtain_position_unchanged ? "YES" : "NO",
                     curtain_at_target ? "YES" : "NO");
        os::lowsyslog("  X: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                     x_axis_position_, AXIS_TARGET_POSITION,
                     x_axis_position_unchanged ? "YES" : "NO",
                     x_axis_at_target ? "YES" : "NO");
        os::lowsyslog("  Y: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                     y_axis_position_, AXIS_TARGET_POSITION,
                     y_axis_position_unchanged ? "YES" : "NO",
                     y_axis_at_target ? "YES" : "NO");
        os::lowsyslog("  Discharge: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                     discharge_position_, AXIS_TARGET_POSITION,
                     discharge_position_unchanged ? "YES" : "NO",
                     discharge_at_target ? "YES" : "NO");
        
        // Send curtain command only if position unchanged and not at target
        // 只有当位置未变化且未到达目标时，才发送卷帘命令
        if (curtain_position_unchanged && !curtain_at_target) {
            if (moveCurtainMotorToPosition(1)) {
                os::lowsyslog("[Retrieve Init] >> Curtain CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                             curtain_position_, CURTAIN_TARGET_POSITION);
            }
        }
        
        // Send X-axis command only if position unchanged and not at target
        // 只有当位置未变化且未到达目标时，才发送X轴命令
        if (x_axis_position_unchanged && !x_axis_at_target) {
            if (moveXAxisToPosition(0)) {
                os::lowsyslog("[Retrieve Init] >> X-axis CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                             x_axis_position_, AXIS_TARGET_POSITION);
            }
        }
        
        // Send Y-axis command only if position unchanged and not at target
        // 只有当位置未变化且未到达目标时，才发送Y轴命令
        if (y_axis_position_unchanged && !y_axis_at_target) {
            if (moveYAxisToPosition(0)) {
                os::lowsyslog("[Retrieve Init] >> Y-axis CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                             y_axis_position_, AXIS_TARGET_POSITION);
            }
        }
        
        // Send discharge command only if position unchanged and not at target
        // 只有当位置未变化且未到达目标时，才发送下料电机命令
        if (discharge_position_unchanged && !discharge_at_target) {
            if (moveDischargeMotorToPosition(0)) {
                os::lowsyslog("[Retrieve Init] >> Discharge CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                             discharge_position_, AXIS_TARGET_POSITION);
            }
        }
        
        // Check if all motors are at target positions
        // 检查所有电机是否到达目标位置
        if (curtain_at_target && x_axis_at_target && y_axis_at_target) {
            os::lowsyslog("[Retrieve Init] All motors reached target positions!\n");
            os::lowsyslog("  Curtain: %ld (target: %ld +/- %ld)\n", 
                         curtain_position_, CURTAIN_TARGET_POSITION, CURTAIN_TOLERANCE);
            os::lowsyslog("  X-axis: %ld (target: %ld +/- %ld)\n", 
                         x_axis_position_, AXIS_TARGET_POSITION, AXIS_TOLERANCE);
            os::lowsyslog("  Y-axis: %ld (target: %ld +/- %ld)\n", 
                         y_axis_position_, AXIS_TARGET_POSITION, AXIS_TOLERANCE);
            
            // Reset initialization flag for next time
            // 重置初始化标志，以便下次使用
            initialized = false;
            
            return true;  // All motors at target positions
        }
    }
    
    return false;  // Motors moving to target positions
}

// Move XY axes to end positions for retrieve
// 移动XY轴到取货结束位置
bool DroneCabinetController::moveXYAxesToRetrieveEndPositions(uint32_t time_elapsed_ms, bool reset)
{
    // Static variables to track state
    // 静态变量用于跟踪状态
    static bool initialized = false;
    static int32_t last_x_axis_position = 0;
    static int32_t last_y_axis_position = 0;
    static uint32_t last_command_time = 0;
    static bool last_x_at_11000 = false;  // Track if X-axis was at 11000 in last check
    static bool last_x_at_7000 = false;   // Track if X-axis was at 7000 in last check
    
    // Constants
    // 常量
    const uint32_t COMMAND_CHECK_INTERVAL_MS = 2000;  // Check every 2 seconds (每2秒检查一次)
    const int32_t X_AXIS_TARGET_11000 = 11000;
    const int32_t X_AXIS_TARGET_7000 = 7000;
    const int32_t X_AXIS_TARGET_15500 = 15500;
    const int32_t Y_AXIS_TARGET_21000 = 21000;
    const int32_t POSITION_TOLERANCE = 200;
    
    // Reset state if requested
    // 如果请求，重置状态
    if (reset) {
        initialized = false;
        last_x_axis_position = 0;
        last_y_axis_position = 0;
        last_command_time = 0;
        last_x_at_11000 = false;
        last_x_at_7000 = false;
        os::lowsyslog("[Retrieve XY End] State reset\n");
    }
    
    // Initialize on first call
    // 首次调用时初始化
    if (!initialized) {
        last_x_axis_position = x_axis_position_;
        last_y_axis_position = y_axis_position_;
        last_command_time = 0;  // Set to 0 to trigger immediate command on first check
        last_x_at_11000 = false;
        last_x_at_7000 = false;
        initialized = true;
        os::lowsyslog("[Retrieve XY End] Initialized, checking positions immediately\n");
        os::lowsyslog("  X-axis targets: 11000 -> 7000 -> 15500 (tolerance: +/- %ld)\n", POSITION_TOLERANCE);
        os::lowsyslog("  Y-axis target: 21000 (tolerance: +/- %ld)\n", POSITION_TOLERANCE);
    }
    
    // Real-time check: immediately send next command when X-axis reaches intermediate position
    // 实时检测：当X轴到达中间位置时，立即发送下一个位置的指令
    bool x_at_11000 = (x_axis_position_ >= (X_AXIS_TARGET_11000 - POSITION_TOLERANCE)) &&
                      (x_axis_position_ <= (X_AXIS_TARGET_11000 + POSITION_TOLERANCE));
    bool x_at_7000 = (x_axis_position_ >= (X_AXIS_TARGET_7000 - POSITION_TOLERANCE)) &&
                     (x_axis_position_ <= (X_AXIS_TARGET_7000 + POSITION_TOLERANCE));
    bool x_at_15500 = (x_axis_position_ >= (X_AXIS_TARGET_15500 - POSITION_TOLERANCE)) &&
                      (x_axis_position_ <= (X_AXIS_TARGET_15500 + POSITION_TOLERANCE));
    
    // Check if X-axis just reached 11000, send command to 7000 immediately
    // 检查X轴是否刚到达11000，立即发送到7000的指令
    if (x_at_11000 && !last_x_at_11000) {
        last_x_at_11000 = true;
        if (moveXAxisToPosition(2)) {
            os::lowsyslog("[Retrieve XY End] >> X-axis CMD sent immediately: pos=%ld -> target=7000 (cmd_pos=2, reached 11000)\n", 
                         x_axis_position_);
        }
    }
    
    // Check if X-axis just reached 7000, send command to 15500 immediately
    // 检查X轴是否刚到达7000，立即发送到15500的指令
    if (x_at_7000 && !last_x_at_7000) {
        last_x_at_7000 = true;
        if (moveXAxisToPosition(4)) {
            os::lowsyslog("[Retrieve XY End] >> X-axis CMD sent immediately: pos=%ld -> target=15500 (cmd_pos=4, reached 7000)\n", 
                         x_axis_position_);
        }
    }
    
    // Reset flags when leaving intermediate positions
    // 当离开中间位置时重置标志
    if (!x_at_11000) {
        last_x_at_11000 = false;
    }
    if (!x_at_7000) {
        last_x_at_7000 = false;
    }
    
    // Check if it's time to check positions and resend commands (every 2 seconds or just entered)
    // 检查是否到了检查位置并重新发送命令的时间（每2秒一次或刚进入）
    bool just_entered = (last_command_time == 0);
    if (just_entered || (time_elapsed_ms - last_command_time) >= COMMAND_CHECK_INTERVAL_MS) {
        last_command_time = time_elapsed_ms;
        
        // Check if X-axis position has changed
        // 检查X轴位置是否已更新
        bool x_axis_position_updated = (x_axis_position_ != last_x_axis_position);
        bool x_axis_position_unchanged = !x_axis_position_updated;
        last_x_axis_position = x_axis_position_;
        
        // Check if Y-axis position has changed
        // 检查Y轴位置是否已更新
        bool y_axis_position_updated = (y_axis_position_ != last_y_axis_position);
        bool y_axis_position_unchanged = !y_axis_position_updated;
        last_y_axis_position = y_axis_position_;
        
        // Check X-axis position states
        // 检查X轴位置状态
        bool x_at_11000_check = (x_axis_position_ >= (X_AXIS_TARGET_11000 - POSITION_TOLERANCE)) &&
                                (x_axis_position_ <= (X_AXIS_TARGET_11000 + POSITION_TOLERANCE));
        bool x_at_7000_check = (x_axis_position_ >= (X_AXIS_TARGET_7000 - POSITION_TOLERANCE)) &&
                               (x_axis_position_ <= (X_AXIS_TARGET_7000 + POSITION_TOLERANCE));
        bool x_at_15500_check = (x_axis_position_ >= (X_AXIS_TARGET_15500 - POSITION_TOLERANCE)) &&
                                (x_axis_position_ <= (X_AXIS_TARGET_15500 + POSITION_TOLERANCE));
        
        // Update flags in 2-second check cycle
        // 在2秒检查周期中更新标志
        if (x_at_11000_check) {
            last_x_at_11000 = true;
        }
        if (x_at_7000_check) {
            last_x_at_7000 = true;
        }
        
        // Check Y-axis position state
        // 检查Y轴位置状态
        bool y_at_21000 = (y_axis_position_ >= (Y_AXIS_TARGET_21000 - POSITION_TOLERANCE)) &&
                          (y_axis_position_ <= (Y_AXIS_TARGET_21000 + POSITION_TOLERANCE));
        
        // Determine X-axis target position based on current state
        // 根据当前状态确定X轴目标位置
        uint8_t x_target_position = 1;  // Default: move to position 1 (target 11000)
        int32_t x_current_target = X_AXIS_TARGET_11000;
        bool x_at_current_target = x_at_11000_check;
        
        // Check if X-axis has reached final target (15500), if so, stop sending commands
        // 检查X轴是否已到达最终目标（15500），如果到达则停止发送命令
        if (x_at_15500_check) {
            // X-axis reached final target, no more commands needed
            // X轴已到达最终目标，不再需要发送命令
            x_at_current_target = true;  // Set to true to prevent sending commands
        } else if (x_at_11000_check) {
            // X-axis reached 11000, next target is 7000 (position 2)
            // X轴到达11000，下一个目标是7000（位置2）
            x_target_position = 2;
            x_current_target = X_AXIS_TARGET_7000;
            x_at_current_target = x_at_7000_check;
        } else if (x_at_7000_check) {
            // X-axis reached 7000, next target is 15500 (position 4)
            // X轴到达7000，下一个目标是15500（位置4）
            x_target_position = 4;
            x_current_target = X_AXIS_TARGET_15500;
            x_at_current_target = x_at_15500_check;
        }
        
        // Print current positions with detailed status
        // 打印当前位置及详细状态
        if (just_entered) {
            os::lowsyslog("[Retrieve XY End] Immediate Check:\n");
        } else {
            os::lowsyslog("[Retrieve XY End] 2s Check:\n");
        }
        os::lowsyslog("  X: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                     x_axis_position_, x_current_target,
                     x_axis_position_unchanged ? "YES" : "NO",
                     x_at_current_target ? "YES" : "NO");
        os::lowsyslog("  Y: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                     y_axis_position_, Y_AXIS_TARGET_21000,
                     y_axis_position_unchanged ? "YES" : "NO",
                     y_at_21000 ? "YES" : "NO");
        
        // Send X-axis command only if position unchanged and not at target
        // 只有当位置未变化且未到达目标时，才发送X轴命令
        // Do not send command if X-axis has reached final target (15500)
        // 如果X轴已到达最终目标（15500），不发送命令
        if (!x_at_15500_check && x_axis_position_unchanged && !x_at_current_target) {
            if (moveXAxisToPosition(x_target_position)) {
                os::lowsyslog("[Retrieve XY End] >> X-axis CMD sent: pos=%ld -> target=%ld (cmd_pos=%d, unchanged)\n", 
                             x_axis_position_, x_current_target, x_target_position);
            }
        }
        
        // Send Y-axis command only if position unchanged and not at target
        // 只有当位置未变化且未到达目标时，才发送Y轴命令
        if (y_axis_position_unchanged && !y_at_21000 && (x_at_11000_check || x_at_15500_check)) {
            if (moveYAxisToPosition(1)) {
                os::lowsyslog("[Retrieve XY End] >> Y-axis CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                             y_axis_position_, Y_AXIS_TARGET_21000);
            }
        }
        
        // Check if both axes reached final targets
        // 检查两个轴是否都到达最终目标
        if (x_at_15500_check && y_at_21000) {
            os::lowsyslog("[Retrieve XY End] All axes reached final targets!\n");
            os::lowsyslog("  X-axis: %ld (target: %ld +/- %ld)\n", 
                         x_axis_position_, X_AXIS_TARGET_15500, POSITION_TOLERANCE);
            os::lowsyslog("  Y-axis: %ld (target: %ld +/- %ld)\n", 
                         y_axis_position_, Y_AXIS_TARGET_21000, POSITION_TOLERANCE);
            
            // Reset initialization flag for next time
            // 重置初始化标志，以便下次使用
            initialized = false;
            
            return true;  // All axes at target positions
        }
    }
    
    return false;  // Axes moving to target positions
}

// Move discharge motor to unload position
// 移动下料电机到卸货位置
bool DroneCabinetController::moveDischargeMotorToUnloadPosition(uint32_t time_elapsed_ms, bool reset)
{
    // Static variables to track state
    // 静态变量用于跟踪状态
    static bool initialized = false;
    static int32_t last_discharge_position = 0;
    static uint32_t last_command_time = 0;
    
    // Constants
    // 常量
    const uint32_t COMMAND_CHECK_INTERVAL_MS = 5000;  // Check every 5 seconds (每5秒检查一次)
    const int32_t DISCHARGE_TARGET_POSITION = 16200;  // Target discharge position (下料电机目标位置)
    const int32_t POSITION_TOLERANCE = 20;             // Position tolerance (位置容差)
    
    // Reset state if requested
    // 如果请求，重置状态
    if (reset) {
        initialized = false;
        last_discharge_position = 0;
        last_command_time = 0;
        os::lowsyslog("[Unload Discharge] State reset\n");
    }
    
    // Initialize on first call
    // 首次调用时初始化
    if (!initialized) {
        last_discharge_position = discharge_position_;
        last_command_time = 0;  // Set to 0 to trigger immediate command on first check
        initialized = true;
        os::lowsyslog("[Unload Discharge] Initialized, checking position immediately\n");
        os::lowsyslog("  Discharge target: %ld +/- %ld\n", DISCHARGE_TARGET_POSITION, POSITION_TOLERANCE);
    }
    
    // Check if it's time to check positions and resend commands (every 5 seconds or just entered)
    // 检查是否到了检查位置并重新发送命令的时间（每5秒一次或刚进入）
    bool just_entered = (last_command_time == 0);
    if (just_entered || (time_elapsed_ms - last_command_time) >= COMMAND_CHECK_INTERVAL_MS) {
        last_command_time = time_elapsed_ms;
        
        // Check if discharge position has changed
        // 检查下料电机位置是否已更新
        bool discharge_position_updated = (discharge_position_ != last_discharge_position);
        last_discharge_position = discharge_position_;
        
        // Check if discharge is at target position
        // 检查下料电机是否到达目标位置
        bool discharge_at_target = (discharge_position_ >= (DISCHARGE_TARGET_POSITION - POSITION_TOLERANCE)) &&
                                  (discharge_position_ <= (DISCHARGE_TARGET_POSITION + POSITION_TOLERANCE));
        
        // Print current position with detailed status
        // 打印当前位置及详细状态
        if (just_entered) {
            os::lowsyslog("[Unload Discharge] Immediate Check:\n");
        } else {
            os::lowsyslog("[Unload Discharge] 5s Check:\n");
        }
        os::lowsyslog("  Discharge: pos=%ld - target=%ld, updated=%s, at_target=%s\n",
                     discharge_position_, DISCHARGE_TARGET_POSITION,
                     discharge_position_updated ? "YES" : "NO",
                     discharge_at_target ? "YES" : "NO");
        
        // Send discharge command if position not updated or not at target
        // 如果位置未更新或未到达目标，发送下料电机命令
        if (!discharge_position_updated || !discharge_at_target) {
            if (moveDischargeMotorToPosition(1)) {
                os::lowsyslog("[Unload Discharge] >> Discharge CMD sent: pos=%ld -> target=%ld\n", 
                             discharge_position_, DISCHARGE_TARGET_POSITION);
            } else {
                os::lowsyslog("[Unload Discharge] >> Discharge CMD failed: pos=%ld -> target=%ld\n", 
                             discharge_position_, DISCHARGE_TARGET_POSITION);
            }
        } else {
            os::lowsyslog("[Unload Discharge] >> Discharge CMD skipped: pos=%ld -> target=%ld (updated=%s, at_target=%s)\n", 
                         discharge_position_, DISCHARGE_TARGET_POSITION,
                         discharge_position_updated ? "YES" : "NO",
                         discharge_at_target ? "YES" : "NO");
        }
        
        // Check if discharge reached final target
        // 检查下料电机是否到达最终目标
        if (discharge_at_target) {
            os::lowsyslog("[Unload Discharge] Discharge reached target position!\n");
            os::lowsyslog("  Discharge: %ld (target: %ld +/- %ld)\n",
                         discharge_position_, DISCHARGE_TARGET_POSITION, POSITION_TOLERANCE);
            
            // Reset initialization flag for next time
            // 重置初始化标志，以便下次使用
            initialized = false;
            
            return true;  // Discharge at target position
        }
    }
    
    return false;  // Discharge moving to target position
}

// Process the XY command queue - SEND ONLY (called every 50ms in update())
// Send one command every 100ms
// 处理XY命令队列 - 仅负责发送（在update()中每50ms调用一次）
// 每100ms发送一个命令
void DroneCabinetController::processXYQueue()
{
    uint64_t current_time_us = hrt_absolute_time();
    uint32_t elapsed_ms = (current_time_us - last_xy_send_time_us_) / 1000;
    
    // Check if enough time has passed since last send (100ms interval)
    // 检查距离上次发送是否已经过了足够时间（100ms间隔）
    if (elapsed_ms < XY_SEND_INTERVAL_MS) {
        return;  // Not time to send yet
    }
    
    // Check if queue has commands
    if (xy_queue_count_ == 0) {
        // Queue empty (队列空) - no debug log to avoid spam
        return;
    }
    
    // Get command from queue head
    uint8_t cmd_len = xy_cmd_len_[xy_queue_head_];
    const uint8_t* cmd = xy_cmd_queue_[xy_queue_head_];
    
    // Send command via UART6
    sdWrite(SERIAL_PORT_XY_CONTROL, cmd, cmd_len);
    
    // Debug: Print sent command
    // os::lowsyslog("[XY Queue] Sent %d bytes: ", cmd_len);
    // for (uint8_t i = 0; i < cmd_len; i++) {
    //     os::lowsyslog("%02X ", cmd[i]);
    // }
    // os::lowsyslog("\n");
    
    // Update head and count
    xy_queue_head_ = (xy_queue_head_ + 1) % XY_CMD_QUEUE_SIZE;
    xy_queue_count_--;
    
    // Update last send time
    last_xy_send_time_us_ = current_time_us;
}

// Process the Modbus command queue - SEND ONLY (called every 50ms in update())
// Send one command every 100ms to avoid bus conflicts
// 处理Modbus命令队列 - 仅负责发送（在update()中每50ms调用一次）
// 每100ms发送一个命令以避免总线冲突
void DroneCabinetController::processModbusQueue()
{
    uint64_t current_time_us = hrt_absolute_time();
    uint32_t elapsed_ms = (current_time_us - last_modbus_send_time_us_) / 1000;
    
    // Check if enough time has passed since last send (100ms interval)
    // 检查距离上次发送是否已经过了足够时间（100ms间隔）
    if (elapsed_ms < MODBUS_SEND_INTERVAL_MS) {
        return;  // Not time to send yet
    }
    
    // Try to dequeue and send next command
    // 尝试出队并发送下一个命令
    ModbusCommand cmd;
    if (modbus_queue_.dequeue(cmd)) {
        // Reset response buffer for new command
        // 重置响应缓冲区准备接收新命令的响应
        response_len_ = 0;
        
        // Send command via UART3 with CRC
        // 通过UART3发送命令（含CRC）
        sendModbusCommandWithCRC(cmd.data, cmd.data_len);
        
        // Update last send time
        // 更新上次发送时间
        last_modbus_send_time_us_ = current_time_us;
        
        // Log command details (commented out for cleaner output)
        // 记录命令详情（为了简洁输出已注释）
        // if (cmd.debug_label != nullptr) {
        //     os::lowsyslog("[Modbus Queue] Sent: %s\n", cmd.debug_label);
        // }
    }
}

// Process one byte from UART3 - state machine based (similar to SCP4::MessageReceiver::nextByte)
// 从UART3处理一个字节 - 基于状态机（参考SCP4::MessageReceiver::nextByte）
// Handles multiple Modbus devices: door controller (0x02), weather station (0xFF) and light sensor (0x01)
// 处理多个Modbus设备：门控制器（0x02）、气象站（0xFF）和光照传感器（0x01）
bool DroneCabinetController::processWeatherStationByte(uint8_t byte, uint8_t* buffer, uint16_t max_len, uint16_t& rx_len)
{
    // Check for frame start (0x02 for door controller, 0xFF for weather station, 0x01 for light sensor)
    // 检查帧起始（门控制器为0x02，气象站为0xFF，光照传感器为0x01）
    if (rx_len == 0) {
        if (byte == MODBUS_ADDR_DOOR_UPPER || byte == MODBUS_ADDR_WEATHER_STATION || byte == MODBUS_ADDR_LIGHT_SENSOR) {
            buffer[rx_len++] = byte;
            return false;
        } else {
            // Discard non-start byte
            // 丢弃非起始字节
            return false;
        }
    }
    
    // If we have started receiving
    // 如果已经开始接收
    if (rx_len > 0) {
        buffer[rx_len++] = byte;
        
        // Check if we have enough bytes to determine frame length
        // 检查是否有足够字节来确定帧长度
        if (rx_len >= 3) {
            // Determine expected frame length based on device address and function code
            // 根据设备地址和功能码确定期望帧长度
            uint8_t device_addr = buffer[0];
            uint8_t func_code = buffer[1];
            uint16_t expected_len = 0;
            
            // Handle different function codes for different devices
            // 根据不同设备处理不同的功能码
            if (device_addr == MODBUS_ADDR_DOOR_UPPER) {
                // Door controller uses function code 0x06 (Write Single Register)
                // Response format: addr(1) + func(1) + reg_addr(2) + reg_data(2) + crc(2) = 8 bytes
                // 门控制器使用功能码0x06（写单个寄存器）
                // 响应格式：地址(1) + 功能码(1) + 寄存器地址(2) + 寄存器数据(2) + CRC(2) = 8字节
                if (func_code != 0x06) {
                    rx_len = 0;
                    return false;
                }
                expected_len = 8;  // Fixed length for function code 0x06
            } else if (device_addr == MODBUS_ADDR_WEATHER_STATION || device_addr == MODBUS_ADDR_LIGHT_SENSOR) {
                // Weather station and light sensor use function code 0x03 (Read Holding Registers)
                // Response format: addr(1) + func(1) + count(1) + data + crc(2)
                // 气象站和光照传感器使用功能码0x03（读保持寄存器）
                // 响应格式：地址(1) + 功能码(1) + 字节数(1) + 数据 + CRC(2)
            if (func_code != 0x03) {
                    rx_len = 0;
                    return false;
                }
                uint8_t byte_count = buffer[2];
                expected_len = 1 + 1 + 1 + byte_count + 2;
            } else {
                // Unknown device
                rx_len = 0;
                return false;
            }
            
            // Check if we have received complete frame
            // 检查是否接收到完整帧
            if (rx_len == expected_len) {
                // Complete frame received - print full data for debugging
                // 完整帧接收完成 - 打印完整数据用于调试
                // os::lowsyslog("[Modbus RX] Complete frame from 0x%02X (%d bytes): ", device_addr, rx_len);
                // for (uint16_t i = 0; i < rx_len; i++) {
                //     os::lowsyslog("%02X ", buffer[i]);
                // }
                // os::lowsyslog("\n");
                
                // Parse the frame based on device address
                // 根据设备地址解析帧
                if (device_addr == MODBUS_ADDR_WEATHER_STATION) {
                    parseWeatherStationResponse(buffer, rx_len);
                    // Reset for next frame after parsing
                    // 解析后重置准备接收下一帧
                    rx_len = 0;
                } else if (device_addr == MODBUS_ADDR_LIGHT_SENSOR) {
                    parseLightSensorResponse(buffer, rx_len);
                    // Reset for next frame after parsing
                    // 解析后重置准备接收下一帧
                    rx_len = 0;
                } else if (device_addr == MODBUS_ADDR_DOOR_UPPER) {
                    // Door controller response - keep in buffer for testDoorControl() to check
                    // Don't reset rx_len here, let testDoorControl() clear it after checking
                    // 门控制器响应 - 保留在缓冲区中供testDoorControl()检查
                    // 不在这里重置rx_len，让testDoorControl()检查后再清除
                    // Note: rx_len will stay at expected_len value, allowing feedback detection
                    // 注意：rx_len保持在expected_len值，允许反馈检测
                }
                
                return true;
            }
        }
    }
    
    // Prevent buffer overflow
    // 防止缓冲区溢出
    if (rx_len >= max_len) {
        // os::lowsyslog("[Modbus RX] Buffer overflow, reset\n");
        rx_len = 0;
    }
    
    return false;
}

// Read Modbus response from UART3 (process byte by byte)
// 从UART3读取Modbus响应（逐字节处理）
// Update rate: 50ms (20Hz), need to read multiple times to get complete frame
// 更新频率：50ms（20Hz），需要多次读取以获得完整帧
bool DroneCabinetController::readModbusResponse(uint8_t* buffer, uint16_t max_len, uint16_t& actual_len)
{
    bool frame_received = false;
    uint32_t retry_count = 0;
    const uint32_t MAX_RETRY = 20;  // Max 20 retries (about 20ms at 9600 baud)
    
    // Read and process all available bytes with retry
    // 读取并处理所有可用字节，带重试机制
    while (retry_count < MAX_RETRY) {
        uint8_t byte;
        size_t bytes_read = sdReadTimeout(SERIAL_PORT_DOOR_CONTROL, &byte, 1, MS2ST(1));  // 1ms timeout
        
        if (bytes_read == 1) {
            // Print received byte immediately (commented out for cleaner output)
            // 立即打印接收到的字节（为简洁输出已注释）
            // os::lowsyslog("[RX] 0x%02X\n", byte);
            
            // Process this byte
            // 处理该字节
            if (processWeatherStationByte(byte, buffer, max_len, actual_len)) {
                frame_received = true;
                break;  // Complete frame received, exit
            }
            
            retry_count = 0;  // Reset retry counter when data received
        } else {
            // No data available, increment retry counter
            // 无数据可用，增加重试计数
            retry_count++;
            
            // If we have started receiving but no new data, keep waiting
            // 如果已经开始接收但没有新数据，继续等待
            if (actual_len > 0 && actual_len < 15) {
                continue;  // Keep trying to get more data
            } else if (actual_len == 0) {
                break;  // No data at all, exit
            }
        }
    }
    
    // Timeout check (disabled print for cleaner output)
    // 超时检查（已禁用打印以简化输出）
    if (actual_len > 0 && actual_len < 15 && !frame_received) {
        // os::lowsyslog("[RX] Incomplete frame: %d bytes, reset\n", actual_len);
        actual_len = 0;
    }
    
    return frame_received;
}

// ============================================================================
// Modbus Door Control Functions
// ============================================================================

// 计算Modbus CRC16校验码
uint16_t DroneCabinetController::calculateModbusCRC(const uint8_t* data, uint16_t length)
{
    // CRC lookup table for Modbus RTU
    static const uint16_t crc_table[] = {
        0x0000,0xC0C1,0xC181,0x0140,0xC301,0x03C0,0x0280,0xC241,
        0xC601,0x06C0,0x0780,0xC741,0x0500,0xC5C1,0xC481,0x0440,
        0xCC01,0x0CC0,0x0D80,0xCD41,0x0F00,0xCFC1,0xCE81,0x0E40,
        0x0A00,0xCAC1,0xCB81,0x0B40,0xC901,0x09C0,0x0880,0xC841,
        0xD801,0x18C0,0x1980,0xD941,0x1B00,0xDBC1,0xDA81,0x1A40,
        0x1E00,0xDEC1,0xDF81,0x1F40,0xDD01,0x1DC0,0x1C80,0xDC41,
        0x1400,0xD4C1,0xD581,0x1540,0xD701,0x17C0,0x1680,0xD641,
        0xD201,0x12C0,0x1380,0xD341,0x1100,0xD1C1,0xD081,0x1040,
        0xF001,0x30C0,0x3180,0xF141,0x3300,0xF3C1,0xF281,0x3240,
        0x3600,0xF6C1,0xF781,0x3740,0xF501,0x35C0,0x3480,0xF441,
        0x3C00,0xFCC1,0xFD81,0x3D40,0xFF01,0x3FC0,0x3E80,0xFE41,
        0xFA01,0x3AC0,0x3B80,0xFB41,0x3900,0xF9C1,0xF881,0x3840,
        0x2800,0xE8C1,0xE981,0x2940,0xEB01,0x2BC0,0x2A80,0xEA41,
        0xEE01,0x2EC0,0x2F80,0xEF41,0x2D00,0xEDC1,0xEC81,0x2C40,
        0xE401,0x24C0,0x2580,0xE541,0x2700,0xE7C1,0xE681,0x2640,
        0x2200,0xE2C1,0xE381,0x2340,0xE101,0x21C0,0x2080,0xE041,
        0xA001,0x60C0,0x6180,0xA141,0x6300,0xA3C1,0xA281,0x6240,
        0x6600,0xA6C1,0xA781,0x6740,0xA501,0x65C0,0x6480,0xA441,
        0x6C00,0xACC1,0xAD81,0x6D40,0xAF01,0x6FC0,0x6E80,0xAE41,
        0xAA01,0x6AC0,0x6B80,0xAB41,0x6900,0xA9C1,0xA881,0x6840,
        0x7800,0xB8C1,0xB981,0x7940,0xBB01,0x7BC0,0x7A80,0xBA41,
        0xBE01,0x7EC0,0x7F80,0xBF41,0x7D00,0xBDC1,0xBC81,0x7C40,
        0xB401,0x74C0,0x7580,0xB541,0x7700,0xB7C1,0xB681,0x7640,
        0x7200,0xB2C1,0xB381,0x7340,0xB101,0x71C0,0x7080,0xB041,
        0x5000,0x90C1,0x9181,0x5140,0x9301,0x53C0,0x5280,0x9241,
        0x9601,0x56C0,0x5780,0x9741,0x5500,0x95C1,0x9481,0x5440,
        0x9C01,0x5CC0,0x5D80,0x9D41,0x5F00,0x9FC1,0x9E81,0x5E40,
        0x5A00,0x9AC1,0x9B81,0x5B40,0x9901,0x59C0,0x5880,0x9841,
        0x8801,0x48C0,0x4980,0x8941,0x4B00,0x8BC1,0x8A81,0x4A40,
        0x4E00,0x8EC1,0x8F81,0x4F40,0x8D01,0x4DC0,0x4C80,0x8C41,
        0x4400,0x84C1,0x8581,0x4540,0x8701,0x47C0,0x4680,0x8641,
        0x8201,0x42C0,0x4380,0x8341,0x4100,0x81C1,0x8081,0x4040
    };
    
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < length; i++) {
        uint8_t temp = data[i] ^ crc;
        crc >>= 8;
        crc ^= crc_table[temp];
    }
    
    return crc;
}

// Send Modbus command with CRC via UART3 (actual hardware transmission)
// 通过UART3发送带CRC的Modbus命令（实际硬件传输）
void DroneCabinetController::sendModbusCommandWithCRC(const uint8_t* data, uint16_t length)
{
    // 创建包含CRC的完整帧
    uint8_t frame[length + 2];
    
    // 复制数据部分
    for (uint16_t i = 0; i < length; i++) {
        frame[i] = data[i];
    }
    
    // 计算并添加CRC（低字节在前，高字节在后）
    uint16_t crc = calculateModbusCRC(data, length);
    frame[length] = crc & 0xFF;         // CRC低字节
    frame[length + 1] = (crc >> 8) & 0xFF;  // CRC高字节
    
    // Print complete frame for debugging (commented out for cleaner output)
    // 打印完整帧用于调试（为了简洁输出已注释）
    // os::lowsyslog("[Modbus TX] ");
    // for (uint16_t i = 0; i < length + 2; i++) {
    //     os::lowsyslog("%02X ", frame[i]);
    // }
    // os::lowsyslog("\n");
    
    // Send complete frame via UART3
    // 通过UART3发送完整帧
    sdWrite(SERIAL_PORT_DOOR_CONTROL, frame, length + 2);
    
    // Add a small delay to ensure transmission completes
    // 添加小延时确保传输完成
    chThdSleepMilliseconds(2);
}

// ============================================================================
// Universal Modbus Packet Builder Function
// 通用Modbus组包函数
// ============================================================================
// This function builds a standard Modbus RTU packet and enqueues it for transmission
// Supports both function codes 0x03 (Read Holding Registers) and 0x06 (Write Single Register)
// 
// 该函数构建标准Modbus RTU数据包并加入队列等待发送
// 支持功能码 0x03（读保持寄存器）和 0x06（写单个寄存器）
//
// Packet format (6 bytes, CRC will be added automatically):
// 数据包格式（6字节，CRC会自动添加）：
//   Byte 0:   Device Address (设备地址)
//   Byte 1:   Function Code (功能码)
//   Byte 2-3: Register Address (寄存器地址，大端序)
//   Byte 4-5: Register Data/Count (寄存器数据/数量，大端序)
//
// Usage examples (使用示例):
//   Door control:     buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
//                                                  DOOR_REG_UPPER_OPEN, DOOR_DATA_ACTION, "Upper Open")
//   Weather query:    buildAndEnqueueModbusCommand(MODBUS_ADDR_WEATHER_STATION, MODBUS_FUNC_READ_HOLDING, 
//                                                  WEATHER_REG_START, WEATHER_REG_COUNT, "Weather")
//   Light query:      buildAndEnqueueModbusCommand(MODBUS_ADDR_LIGHT_SENSOR, MODBUS_FUNC_READ_HOLDING, 
//                                                  LIGHT_REG_START, LIGHT_REG_COUNT, "Light")
//
bool DroneCabinetController::buildAndEnqueueModbusCommand(uint8_t device_addr, 
                                                          uint8_t function_code, 
                                                          uint16_t register_addr, 
                                                          uint16_t register_data,
                                                          const char* debug_label)
{
    // Build Modbus packet (without CRC, will be added by processModbusQueue)
    // 构建Modbus数据包（不含CRC，由processModbusQueue自动添加）
    ModbusCommand cmd;
    cmd.device_addr = device_addr;
    cmd.data_len = 6;  // Standard length: addr(1) + func(1) + reg_addr(2) + reg_data(2)
    
    // Byte 0: Device address
    cmd.data[0] = device_addr;
    
    // Byte 1: Function code
    cmd.data[1] = function_code;
    
    // Byte 2-3: Register address (big-endian)
    // 寄存器地址（大端序）
    cmd.data[2] = (register_addr >> 8) & 0xFF;  // High byte
    cmd.data[3] = register_addr & 0xFF;         // Low byte
    
    // Byte 4-5: Register data or count (big-endian)
    // 寄存器数据或数量（大端序）
    cmd.data[4] = (register_data >> 8) & 0xFF;  // High byte
    cmd.data[5] = register_data & 0xFF;         // Low byte
    
    // Set command properties
    cmd.expect_response = true;
    cmd.debug_label = debug_label;
    
    // Enqueue command
    bool success = enqueueModbusCommand(cmd);
    
    if (!success) {
        os::lowsyslog("[Modbus] Queue full! Failed to enqueue: %s\n", 
                     debug_label ? debug_label : "Unknown");
    }
    
    return success;
}

// Legacy function: enqueue Modbus command (deprecated direct send, now uses queue)
// 遗留函数：将Modbus命令加入队列（已弃用直接发送，现在使用队列）
void DroneCabinetController::sendModbusCommand(const uint8_t* data, uint16_t length)
{
    // Create ModbusCommand and enqueue it
    // 创建ModbusCommand并加入队列
    ModbusCommand cmd;
    cmd.device_addr = data[0];  // First byte is device address
    cmd.data_len = length;
    
    for (uint16_t i = 0; i < length && i < MODBUS_MAX_DATA_LEN; i++) {
        cmd.data[i] = data[i];
    }
    
    cmd.expect_response = true;
    cmd.debug_label = "Legacy command";
    
    enqueueModbusCommand(cmd);
}

// 上层门控制函数
void DroneCabinetController::sendUpperDoorClose()
{
    // 上层门关门
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UPPER_CLOSE, DOOR_DATA_ACTION, "Upper Close");
    os::lowsyslog("[Modbus] Upper door CLOSE\n");
}

void DroneCabinetController::sendUpperDoorCloseStop()
{
    // 上层门关门停止
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UPPER_CLOSE, DOOR_DATA_STOP, "Upper Close Stop");
    os::lowsyslog("[Modbus] Upper door close STOP\n");
}

void DroneCabinetController::sendUpperDoorOpen()
{
    // 上层门开门
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UPPER_OPEN, DOOR_DATA_ACTION, "Upper Open");
    os::lowsyslog("[Modbus] Upper door OPEN\n");
}

void DroneCabinetController::sendUpperDoorOpenStop()
{
    // 上层门开门停止
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UPPER_OPEN, DOOR_DATA_STOP, "Upper Open Stop");
    os::lowsyslog("[Modbus] Upper door open STOP\n");
}

// Upper door close function with toggle detection
// 上层门关闭函数，带反转检测
DroneCabinetController::UpperDoorCloseStatus DroneCabinetController::closeUpperDoorWithToggleDetection(uint32_t time_elapsed_ms, bool reset)
{
    // Static variables to track state
    // 静态变量用于跟踪状态
    static bool close_command_sent = false;
    static uint32_t last_close_command_time = 0;
    static uint32_t last_toggle_count = 0;
    static uint32_t no_change_check_count = 0;  // Count of consecutive checks with no toggle change (连续无反转变化的检查次数)
    static bool timeout_handled = false;
    static bool toggle_ever_detected = false;  // Track if any toggle was detected (跟踪是否检测到反转)
    
    // Reset state if requested
    // 如果请求，重置状态
    if (reset) {
        close_command_sent = false;
        last_close_command_time = 0;
        last_toggle_count = 0;
        no_change_check_count = 0;
        timeout_handled = false;
        toggle_ever_detected = false;
        os::lowsyslog("[Upper Door Close] State reset\n");
    }
    
    // Constants
    // 常量
    const uint32_t CLOSE_COMMAND_INTERVAL_MS = 1000;  // Send close command every 1 second (每1秒发送一次关门指令)
    const uint32_t CHECK_INTERVAL_MS = 1000;          // Check toggle count every 1 second (每1秒检查一次反转计数)
    const uint32_t NO_CHANGE_THRESHOLD = 5;           // Stop if count unchanged for 5 consecutive checks (连续5次检查无变化则停止)
    
    // Initialize on first call
    // 首次调用时初始化
    if (!close_command_sent) {
        // Send open stop first, then close command
        // 先发送开门停止，然后发送关门指令
        sendUpperDoorOpenStop();
        sendUpperDoorClose();
        close_command_sent = true;
        last_close_command_time = time_elapsed_ms;
        last_toggle_count = upper_door_close_toggle_count_;
        no_change_check_count = 0;
        timeout_handled = false;
        toggle_ever_detected = false;
        os::lowsyslog("[Upper Door Close] Started closing, initial toggle count: %lu\n", 
                      upper_door_close_toggle_count_);
        return DroneCabinetController::UpperDoorCloseStatus::IN_PROGRESS;
    }
    
    // Send close command every 1 second (only if not timeout handled)
    // 每1秒发送一次关门指令（仅在未处理超时的情况下）
    if (!timeout_handled && 
        (time_elapsed_ms - last_close_command_time) >= CLOSE_COMMAND_INTERVAL_MS) {
        sendUpperDoorClose();
        last_close_command_time = time_elapsed_ms;
        os::lowsyslog("[Upper Door Close] Close command sent, toggle count: %lu\n", 
                      upper_door_close_toggle_count_);
    }
    
    // Check toggle count change periodically (every 1 second)
    // 定期检查反转计数变化（每1秒）
    static uint32_t last_check_time = 0;
    if ((time_elapsed_ms - last_check_time) >= CHECK_INTERVAL_MS) {
        last_check_time = time_elapsed_ms;
        
        // Check if toggle count has changed
        // 检查反转计数是否发生变化
        if (upper_door_close_toggle_count_ != last_toggle_count) {
            // Toggle detected, reset no-change counter
            // 检测到反转，重置无变化计数器
            no_change_check_count = 0;
            last_toggle_count = upper_door_close_toggle_count_;
            toggle_ever_detected = true;  // Mark that toggle was detected (标记已检测到反转)
            os::lowsyslog("[Upper Door Close] Toggle detected! Count: %lu (no-change: %lu)\n", 
                          upper_door_close_toggle_count_, no_change_check_count);
        } else {
            // No toggle change, increment no-change counter
            // 无反转变化，增加无变化计数器
            no_change_check_count++;
            os::lowsyslog("[Upper Door Close] No toggle change. Count: %lu, no-change checks: %lu\n", 
                          upper_door_close_toggle_count_, no_change_check_count);
            
            // Check if count unchanged for threshold number of checks
            // 检查是否达到阈值次数的无变化检查
            if (no_change_check_count >= NO_CHANGE_THRESHOLD && !timeout_handled) {
                // Stop close command and send close stop
                // 停止关门指令并发送关门停止指令
                sendUpperDoorCloseStop();
                timeout_handled = true;
                
                // If toggle was ever detected, consider door closed (COMPLETED)
                // 如果之前检测到反转，则认为门已关闭（完成）
                // Otherwise, consider it a timeout (TIMEOUT)
                // 否则，认为这是超时（超时）
                if (toggle_ever_detected) {
                    os::lowsyslog("[Upper Door Close] Door closed! Count unchanged for %lu checks. "
                                  "Final toggle count: %lu\n", 
                                  no_change_check_count, upper_door_close_toggle_count_);
                    return DroneCabinetController::UpperDoorCloseStatus::COMPLETED;
                } else {
                    os::lowsyslog("[Upper Door Close] Timeout! No toggle detected in %lu checks. "
                                  "Stopped close command. Final toggle count: %lu\n", 
                                  no_change_check_count, upper_door_close_toggle_count_);
                    return DroneCabinetController::UpperDoorCloseStatus::TIMEOUT;
                }
            }
        }
    }
    
    // If timeout was handled, return appropriate status
    // 如果已处理超时，返回相应状态
    if (timeout_handled) {
        return toggle_ever_detected ? DroneCabinetController::UpperDoorCloseStatus::COMPLETED : DroneCabinetController::UpperDoorCloseStatus::TIMEOUT;
    }
    
    // Door is still closing
    // 门仍在关闭中
    return DroneCabinetController::UpperDoorCloseStatus::IN_PROGRESS;
}

// 中层门控制函数
void DroneCabinetController::sendMiddleDoorClose()
{
    // 中层门关门
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_MIDDLE_CLOSE, DOOR_DATA_ACTION, "Middle Close");
    os::lowsyslog("[Modbus] Middle door CLOSE\n");
}

void DroneCabinetController::sendMiddleDoorCloseStop()
{
    // 中层门关门停止
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_MIDDLE_CLOSE, DOOR_DATA_STOP, "Middle Close Stop");
    os::lowsyslog("[Modbus] Middle door close STOP\n");
}

void DroneCabinetController::sendMiddleDoorOpen()
{
    // 中层门开门
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_MIDDLE_OPEN, DOOR_DATA_ACTION, "Middle Open");
    os::lowsyslog("[Modbus] Middle door OPEN\n");
}

void DroneCabinetController::sendMiddleDoorOpenStop()
{
    // 中层门开门停止
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_MIDDLE_OPEN, DOOR_DATA_STOP, "Middle Open Stop");
    os::lowsyslog("[Modbus] Middle door open STOP\n");
}

// 下料门（卸货门）控制函数
void DroneCabinetController::sendUnloadDoorClose()
{
    // 下料门关门
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UNLOAD_CLOSE, DOOR_DATA_ACTION, "Unload Close");
    os::lowsyslog("[Modbus] Unload door CLOSE\n");
}

void DroneCabinetController::sendUnloadDoorCloseStop()
{
    // 下料门关门停止
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UNLOAD_CLOSE, DOOR_DATA_STOP, "Unload Close Stop");
    os::lowsyslog("[Modbus] Unload door close STOP\n");
}

void DroneCabinetController::sendUnloadDoorOpen()
{
    // 下料门开门
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UNLOAD_OPEN, DOOR_DATA_ACTION, "Unload Open");
    os::lowsyslog("[Modbus] Unload door OPEN\n");
}

void DroneCabinetController::sendUnloadDoorOpenStop()
{
    // 下料门开门停止
    buildAndEnqueueModbusCommand(MODBUS_ADDR_DOOR_UPPER, MODBUS_FUNC_WRITE_SINGLE, 
                                  DOOR_REG_UNLOAD_OPEN, DOOR_DATA_STOP, "Unload Open Stop");
    os::lowsyslog("[Modbus] Unload door open STOP\n");
}

// Close all doors function
// 关闭所有门函数
void DroneCabinetController::closeAllDoors()
{
    // Send open stop commands first to ensure doors are not opening
    // 先发送开门停止指令，确保门不在开门状态
    sendUpperDoorOpenStop();
    sendMiddleDoorOpenStop();
    sendUnloadDoorOpenStop();
    
    // Send close commands to all doors
    // 向所有门发送关门指令
    sendUpperDoorClose();
    sendMiddleDoorClose();
    sendUnloadDoorClose();
    
    os::lowsyslog("[Door Control] All doors close commands sent (Upper, Middle, Unload)\n");
}

// Upper door close action functions
// 上层门关闭动作函数

// Initialize upper door close action
// 初始化上层门关闭动作
void DroneCabinetController::initUpperDoorClose()
{
    // Send open stop first, then close command
    // 先发送开门停止，然后发送关门指令
    sendUpperDoorOpenStop();
    sendUpperDoorClose();
    
    // Reset toggle count tracking
    // 重置反转计数跟踪
    upper_door_close_toggle_count_ = 0;
    upper_door_close_pin_last_state_ = readUpperDoorClosePin();
    
    os::lowsyslog("[Upper Door Close] Initialized: open stop + close command sent, initial pin state: %d\n",
                  upper_door_close_pin_last_state_);
}

// Update upper door close pin toggle detection
// 更新上层门关闭引脚反转检测
void DroneCabinetController::updateUpperDoorClosePin()
{
    // Read current pin state
    // 读取当前引脚状态
    uint8_t current_close_pin = readUpperDoorClosePin();
    
    // Check for toggle (level change)
    // 检查反转（电平变化）
    if (current_close_pin != upper_door_close_pin_last_state_) {
        // Toggle detected, increment count
        // 检测到反转，增加计数
        upper_door_close_toggle_count_++;
        os::lowsyslog("[Upper Door Close] Pin toggle detected! State: %d -> %d, Toggle count: %lu\n",
                      upper_door_close_pin_last_state_, current_close_pin,
                      upper_door_close_toggle_count_);
        upper_door_close_pin_last_state_ = current_close_pin;
    }
}

// Check upper door close status and send stop if needed
// 检查上层门关闭状态，并在需要时发送停止指令
// Returns true if door close is completed (stop command sent)
// 如果关门完成（已发送停止指令）返回true
bool DroneCabinetController::checkUpperDoorCloseStatus(uint32_t time_elapsed_ms)
{
    // Static variables to track check state
    // 静态变量用于跟踪检查状态
    static uint32_t last_check_time = 0;
    static uint32_t last_toggle_count = 0;
    static bool stop_sent = false;
    static Level2State last_state = Level2State::IDLE;
    
    // Reset static variables when state changes to avoid residual state
    // 状态变化时重置静态变量，避免状态残余
    if (last_state != level2_state_) {
        last_check_time = 0;
        last_toggle_count = 0;
        stop_sent = false;
        last_state = level2_state_;
        os::lowsyslog("[Upper Door Close] State changed, resetting check status\n");
    }
    
    // Constants
    // 常量
    const uint32_t CHECK_INTERVAL_MS = 5000;  // Check every 5 seconds (每5秒检查一次)
    
    // Check if it's time to check (every 5 seconds)
    // 检查是否到了检查时间（每5秒）
    if ((time_elapsed_ms - last_check_time) >= CHECK_INTERVAL_MS) {
        last_check_time = time_elapsed_ms;
        
        // Check if count is the same as last check
        // 检查计数是否与上次检查相同
        if (upper_door_close_toggle_count_ == last_toggle_count && !stop_sent) {
            // Count unchanged, send close stop command
            // 计数未变化，发送关门停止指令
            sendUpperDoorCloseStop();
            stop_sent = true;
            os::lowsyslog("[Upper Door Close] Count unchanged for 5s. Count: %lu, Stop command sent\n",
                          upper_door_close_toggle_count_);
            return true;  // Door close completed (关门完成)
        } else if (upper_door_close_toggle_count_ != last_toggle_count) {
            // Count changed, update last count
            // 计数变化，更新上次计数
            last_toggle_count = upper_door_close_toggle_count_;
            os::lowsyslog("[Upper Door Close] Count changed. Current count: %lu\n",
                          upper_door_close_toggle_count_);
        }
    }
    
    // Return true if stop command already sent (door close completed)
    // 如果已发送停止指令（关门完成），返回true
    return stop_sent;
}

// ============================================================================
// Upper Door Open Action Functions (上层门打开动作函数)
// ============================================================================

// Initialize upper door open action
// 初始化上层门打开动作
void DroneCabinetController::initUpperDoorOpen()
{
    // Send close stop first, then open command
    // 先发送关门停止，然后发送开门指令
    sendUpperDoorCloseStop();
    sendUpperDoorOpen();
    
    // Reset toggle count tracking
    // 重置反转计数跟踪
    upper_door_open_toggle_count_ = 0;
    upper_door_open_pin_last_state_ = readUpperDoorOpenPin();
    
    os::lowsyslog("[Upper Door Open] Initialized: close stop + open command sent, initial pin state: %d\n",
                  upper_door_open_pin_last_state_);
}

// Update upper door open pin toggle detection
// 更新上层门打开引脚反转检测
void DroneCabinetController::updateUpperDoorOpenPin()
{
    // Read current pin state
    // 读取当前引脚状态
    uint8_t current_open_pin = readUpperDoorClosePin();
    
    // Periodic debug print (every 1 second) to check pin state
    // 定期调试打印（每1秒）以检查引脚状态
    static uint32_t last_debug_time = 0;
    static Level2State last_debug_state = Level2State::IDLE;
    uint32_t current_time = getTimeInCurrentState();
    
    // Reset debug time when state changes
    // 状态改变时重置调试时间
    if (last_debug_state != level2_state_) {
        last_debug_time = 0;
        last_debug_state = level2_state_;
    }
    
    if ((current_time - last_debug_time) >= 1000) {
        last_debug_time = current_time;
        os::lowsyslog("[Upper Door Open] Pin state: %d, last state: %d, toggle count: %lu (time: %lu ms)\n",
                      current_open_pin, upper_door_open_pin_last_state_, upper_door_open_toggle_count_, current_time);
    }
    
    // Check for toggle (level change)
    // 检查反转（电平变化）
    if (current_open_pin != upper_door_open_pin_last_state_) {
        // Toggle detected, increment count
        // 检测到反转，增加计数
        upper_door_open_toggle_count_++;
        os::lowsyslog("[Upper Door Open] Pin toggle detected! State: %d -> %d, Toggle count: %lu\n",
                      upper_door_open_pin_last_state_, current_open_pin,
                      upper_door_open_toggle_count_);
        upper_door_open_pin_last_state_ = current_open_pin;
    }
}

// Check upper door open status and send stop if needed
// 检查上层门打开状态，并在需要时发送停止指令
// Returns true if door open is completed (stop command sent)
// 如果开门完成（已发送停止指令）返回true
bool DroneCabinetController::checkUpperDoorOpenStatus(uint32_t time_elapsed_ms)
{
    // Static variables to track check state
    // 静态变量用于跟踪检查状态
    static uint32_t last_check_time = 0;
    static uint32_t last_toggle_count = 0;
    static bool stop_sent = false;
    static bool first_check = true;  // Track if this is the first check (跟踪是否是第一次检查)
    static Level2State last_state = Level2State::IDLE;
    
    // Reset static variables when state changes
    // 状态改变时重置静态变量
    if (last_state != level2_state_) {
        last_check_time = 0;
        last_toggle_count = 0;
        stop_sent = false;
        first_check = true;  // Reset first check flag (重置第一次检查标志)
        last_state = level2_state_;
    }
    
    // Constants
    // 常量
    const uint32_t CHECK_INTERVAL_MS = 5000;  // Check every 5 seconds (每5秒检查一次)
    
    // Check if it's time to check (every 5 seconds)
    // 检查是否到了检查时间（每5秒）
    if ((time_elapsed_ms - last_check_time) >= CHECK_INTERVAL_MS) {
        last_check_time = time_elapsed_ms;
        
        // On first check, just record the initial count, don't compare
        // 第一次检查时，只记录初始计数，不进行比较
        if (first_check) {
            last_toggle_count = upper_door_open_toggle_count_;
            first_check = false;
            os::lowsyslog("[Upper Door Open] First check, initial count: %lu (time: %lu ms)\n",
                          upper_door_open_toggle_count_, time_elapsed_ms);
        } else {
            // Print previous count and current count for debugging
            // 打印上一次计数和当前计数以便调试
            os::lowsyslog("[Upper Door Open] Check: previous count: %lu, current count: %lu (time: %lu ms)\n",
                          last_toggle_count, upper_door_open_toggle_count_, time_elapsed_ms);
            
            // Check if count is the same as last check
            // 检查计数是否与上次检查相同
            if (upper_door_open_toggle_count_ == last_toggle_count && !stop_sent) {
                // Count unchanged, send open stop command
                // 计数未变化，发送开门停止指令
                sendUpperDoorOpenStop();
                stop_sent = true;
                os::lowsyslog("[Upper Door Open] Count unchanged for 5s. Count: %lu, Stop command sent\n",
                              upper_door_open_toggle_count_);
                return true;  // Door open completed (开门完成)
            } else if (upper_door_open_toggle_count_ != last_toggle_count) {
                // Count changed, update last count
                // 计数变化，更新上次计数
                last_toggle_count = upper_door_open_toggle_count_;
                os::lowsyslog("[Upper Door Open] Count changed. Updated last count to: %lu\n",
                              last_toggle_count);
            }
        }
    }
    
    // Return true if stop command already sent (door open completed)
    // 如果已发送停止指令（开门完成），返回true
    return stop_sent;
}

// Handle Level 2 Store Open Upper Door state
// 处理Level 2存储打开上层门状态
void DroneCabinetController::handleLevel2StoreOpenUpperDoor()
{
    // Static flag to track if door open action is initialized
    // 静态标志，用于跟踪开门动作是否已初始化
    static bool door_open_initialized = false;
    static Level2State last_state = Level2State::IDLE;
    
    // Reset door open initialization if state changed
    // 如果状态改变，重置开门初始化
    bool state_changed = (last_state != Level2State::STORE_OPEN_UPPER_DOOR);
    if (state_changed) {
        door_open_initialized = false;
        os::lowsyslog("[Store Open Upper Door] State entered, resetting door open flag\n");
    }
    last_state = level2_state_;
    
    // Initialize door open action on first call after state entered
    // 进入状态后首次调用时初始化开门动作
    if (!door_open_initialized) {
        initUpperDoorOpen();
        door_open_initialized = true;
    }
    
    // Update pin toggle detection (called frequently)
    // 更新引脚反转检测（频繁调用）
    updateUpperDoorOpenPin();
    
    // Get time elapsed in current state
    // 获取当前状态经过的时间
    uint32_t time_in_state = getTimeInCurrentState();
    
    // Check status and send stop if needed (every 5 seconds)
    // 检查状态并在需要时发送停止指令（每5秒）
    bool door_open_completed = checkUpperDoorOpenStatus(time_in_state);
    
    // If door open is completed, move to next state
    // 如果开门完成，移动到下一个状态
    if (door_open_completed) {
        // os::lowsyslog("[Store Open Upper Door] Door open completed, moving to next state\n");
    }
}

bool DroneCabinetController::checkXYAtStart()
{
    // Check if both X and Y axes are at start position
    return readXAxisStartLimit() && readYAxisStartLimit();
}

bool DroneCabinetController::checkXYAtEnd()
{
    // Check if both X and Y axes are at end position
    return readXAxisEndLimit() && readYAxisEndLimit();
}

bool DroneCabinetController::checkTimeout(uint32_t timeout_ms)
{
    return getTimeInCurrentState() >= timeout_ms;
}

void DroneCabinetController::changeLevel2State(Level2State new_state)
{
    if (level2_state_ != new_state) {
        os::lowsyslog("[drone_cabinet] L2 State: %d -> %d\n", 
                      static_cast<uint8_t>(level2_state_), 
                      static_cast<uint8_t>(new_state));
        level2_state_ = new_state;
        resetStateTimer();
    }
}

void DroneCabinetController::resetStateTimer()
{
    state_enter_time_us_ = hrt_absolute_time();
}

// Update grating sensor cached states every 500ms
// NOTE: Periodic printing disabled during GPIO verification mode
void DroneCabinetController::updateGratingSensors()
{
    uint64_t current_time_us = hrt_absolute_time();
    
    // Update cache every 500ms (500000 microseconds)
    if ((current_time_us - last_grating_update_time_us_) >= 500000) {
        grating_upper_cached_ = readGratingUpper();
        grating_middle_cached_ = readGratingMiddle();
        grating_lower_cached_ = readGratingLower();
        
        // Update grating status in cabinet_info_ array
        // 更新cabinet_info_数组中的光栅状态
        cabinet_info_[0].grating_status = grating_upper_cached_;   // 上层柜子 (index 0)
        cabinet_info_[1].grating_status = grating_middle_cached_; // 中层柜子 (index 1)
        cabinet_info_[2].grating_status = grating_lower_cached_;   // 下层柜子 (index 2)
        
        last_grating_update_time_us_ = current_time_us;
        
        // Silent update - no logging to avoid interference with GPIO test mode
        // 静默更新 - 不打印日志以免干扰GPIO测试模式的输出
        // os::lowsyslog("[Grating Sensors] Update: Upper: %d, Middle: %d, Lower: %d\n", 
        //               grating_upper_cached_, grating_middle_cached_, grating_lower_cached_);
    }
}

uint32_t DroneCabinetController::getTimeInCurrentState() const
{
    return (hrt_absolute_time() - state_enter_time_us_) / 1000;  // Convert to milliseconds
}

void DroneCabinetController::setLevel1State(Level1State state)
{
    if (level1_state_ != state) {
        os::lowsyslog("[drone_cabinet] L1 State: %d -> %d\n", 
                      static_cast<uint8_t>(level1_state_), 
                      static_cast<uint8_t>(state));
        level1_state_ = state;
        resetStateTimer();
    }
}

void DroneCabinetController::setLevel2State(Level2State state)
{
    changeLevel2State(state);
}

void DroneCabinetController::printStatus()
{
    os::lowsyslog("========================================\n");
    os::lowsyslog("  Drone Cabinet Controller Status\n");
    os::lowsyslog("========================================\n");
    os::lowsyslog("L1 State: %d\n", static_cast<uint8_t>(level1_state_));
    os::lowsyslog("L2 State: %d\n", static_cast<uint8_t>(level2_state_));
    os::lowsyslog("L3 State: %d\n", static_cast<uint8_t>(level3_state_));
    os::lowsyslog("Time in state: %lu ms\n", getTimeInCurrentState());
    
    os::lowsyslog("\n--- Limit Switches ---\n");
    os::lowsyslog("X Start: %d  |  X End: %d\n", 
                 readXAxisStartLimit(), readXAxisEndLimit());
    os::lowsyslog("Y Start: %d  |  Y End: %d\n", 
                 readYAxisStartLimit(), readYAxisEndLimit());
    
    os::lowsyslog("\n--- Grating Sensors (Cached) ---\n");
    os::lowsyslog("Upper:  %s\n", grating_upper_cached_ ? "CARGO [1]" : "EMPTY [0]");
    os::lowsyslog("Middle: %s\n", grating_middle_cached_ ? "CARGO [1]" : "EMPTY [0]");
    os::lowsyslog("Lower:  %s\n", grating_lower_cached_ ? "CARGO [1]" : "EMPTY [0]");
    os::lowsyslog("Last update: %llu us ago\n", 
                 hrt_absolute_time() - last_grating_update_time_us_);
    
    os::lowsyslog("\n--- Grating Sensors (Real-time) ---\n");
    os::lowsyslog("Upper:  %s\n", readGratingUpper() ? "CARGO [1]" : "EMPTY [0]");
    os::lowsyslog("Middle: %s\n", readGratingMiddle() ? "CARGO [1]" : "EMPTY [0]");
    os::lowsyslog("Lower:  %s\n", readGratingLower() ? "CARGO [1]" : "EMPTY [0]");
    
    os::lowsyslog("========================================\n");
}

// Debug function to calculate and print Modbus CRC for any data
void DroneCabinetController::debugPrintModbusCRC(const uint8_t* data, uint16_t length, const char* label)
{
    // CRC lookup table for Modbus RTU
    static const uint16_t crc_table[] = {
        0x0000,0xC0C1,0xC181,0x0140,0xC301,0x03C0,0x0280,0xC241,
        0xC601,0x06C0,0x0780,0xC741,0x0500,0xC5C1,0xC481,0x0440,
        0xCC01,0x0CC0,0x0D80,0xCD41,0x0F00,0xCFC1,0xCE81,0x0E40,
        0x0A00,0xCAC1,0xCB81,0x0B40,0xC901,0x09C0,0x0880,0xC841,
        0xD801,0x18C0,0x1980,0xD941,0x1B00,0xDBC1,0xDA81,0x1A40,
        0x1E00,0xDEC1,0xDF81,0x1F40,0xDD01,0x1DC0,0x1C80,0xDC41,
        0x1400,0xD4C1,0xD581,0x1540,0xD701,0x17C0,0x1680,0xD641,
        0xD201,0x12C0,0x1380,0xD341,0x1100,0xD1C1,0xD081,0x1040,
        0xF001,0x30C0,0x3180,0xF141,0x3300,0xF3C1,0xF281,0x3240,
        0x3600,0xF6C1,0xF781,0x3740,0xF501,0x35C0,0x3480,0xF441,
        0x3C00,0xFCC1,0xFD81,0x3D40,0xFF01,0x3FC0,0x3E80,0xFE41,
        0xFA01,0x3AC0,0x3B80,0xFB41,0x3900,0xF9C1,0xF881,0x3840,
        0x2800,0xE8C1,0xE981,0x2940,0xEB01,0x2BC0,0x2A80,0xEA41,
        0xEE01,0x2EC0,0x2F80,0xEF41,0x2D00,0xEDC1,0xEC81,0x2C40,
        0xE401,0x24C0,0x2580,0xE541,0x2700,0xE7C1,0xE681,0x2640,
        0x2200,0xE2C1,0xE381,0x2340,0xE101,0x21C0,0x2080,0xE041,
        0xA001,0x60C0,0x6180,0xA141,0x6300,0xA3C1,0xA281,0x6240,
        0x6600,0xA6C1,0xA781,0x6740,0xA501,0x65C0,0x6480,0xA441,
        0x6C00,0xACC1,0xAD81,0x6D40,0xAF01,0x6FC0,0x6E80,0xAE41,
        0xAA01,0x6AC0,0x6B80,0xAB41,0x6900,0xA9C1,0xA881,0x6840,
        0x7800,0xB8C1,0xB981,0x7940,0xBB01,0x7BC0,0x7A80,0xBA41,
        0xBE01,0x7EC0,0x7F80,0xBF41,0x7D00,0xBDC1,0xBC81,0x7C40,
        0xB401,0x74C0,0x7580,0xB541,0x7700,0xB7C1,0xB681,0x7640,
        0x7200,0xB2C1,0xB381,0x7340,0xB101,0x71C0,0x7080,0xB041,
        0x5000,0x90C1,0x9181,0x5140,0x9301,0x53C0,0x5280,0x9241,
        0x9601,0x56C0,0x5780,0x9741,0x5500,0x95C1,0x9481,0x5440,
        0x9C01,0x5CC0,0x5D80,0x9D41,0x5F00,0x9FC1,0x9E81,0x5E40,
        0x5A00,0x9AC1,0x9B81,0x5B40,0x9901,0x59C0,0x5880,0x9841,
        0x8801,0x48C0,0x4980,0x8941,0x4B00,0x8BC1,0x8A81,0x4A40,
        0x4E00,0x8EC1,0x8F81,0x4F40,0x8D01,0x4DC0,0x4C80,0x8C41,
        0x4400,0x84C1,0x8581,0x4540,0x8701,0x47C0,0x4680,0x8641,
        0x8201,0x42C0,0x4380,0x8341,0x4100,0x81C1,0x8081,0x4040
    };
    
    // Calculate CRC
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < length; i++) {
        uint8_t temp = data[i] ^ crc;
        crc >>= 8;
        crc ^= crc_table[temp];
    }
    
    // Swap bytes (as per existing implementation)
    crc = (crc >> 8) | (crc << 8);
    
    // Extract high and low bytes
    uint8_t crc_high = (crc >> 8) & 0xFF;
    uint8_t crc_low = crc & 0xFF;
    
    // Print label if provided
    if (label != nullptr) {
        os::lowsyslog("[Modbus CRC Debug] %s\n", label);
    } else {
        os::lowsyslog("[Modbus CRC Debug]\n");
    }
    
    // Print data bytes
    os::lowsyslog("Data (%d bytes): ", length);
    for (uint16_t i = 0; i < length; i++) {
        os::lowsyslog("%02X ", data[i]);
    }
    os::lowsyslog("\n");
    
    // Print CRC result
    os::lowsyslog("CRC16: %02X %02X\n", crc_high, crc_low);
    os::lowsyslog("Complete frame: ");
    for (uint16_t i = 0; i < length; i++) {
        os::lowsyslog("%02X ", data[i]);
    }
    os::lowsyslog("%02X %02X\n", crc_high, crc_low);
}

// ============================================================================
// Weather Station Functions
// ============================================================================

// Query weather station data via Modbus
// Command: FF 03 00 09 00 05 [CRC]
// 查询气象站数据（通过Modbus）
// 命令：FF 03 00 09 00 05 [CRC]
void DroneCabinetController::queryWeatherStation()
{
    // Query weather station: 读取温度、湿度、气压、风速、风向
    buildAndEnqueueModbusCommand(MODBUS_ADDR_WEATHER_STATION, MODBUS_FUNC_READ_HOLDING, 
                                  WEATHER_REG_START, WEATHER_REG_COUNT, "Weather Query");
}

// Parse weather station response
// Response format: FF 03 0A [10 data bytes] [CRC_L CRC_H]
// 解析气象站响应
// 响应格式：FF 03 0A [10个数据字节] [CRC低 CRC高]
bool DroneCabinetController::parseWeatherStationResponse(const uint8_t* response, uint16_t length)
{
    // Expected response length: 1(addr) + 1(func) + 1(byte_count) + 10(data) + 2(crc) = 15 bytes
    // 期望响应长度：1(地址) + 1(功能码) + 1(字节数) + 10(数据) + 2(CRC) = 15字节
    if (length < 15) {
        // os::lowsyslog("[Weather] Length error: %d bytes (expect 15)\n", length);
        return false;
    }
    
    // Verify device address
    // 验证设备地址
    if (response[0] != MODBUS_ADDR_WEATHER_STATION) {
        // os::lowsyslog("[Weather] Address error: 0x%02X (expect 0x%02X)\n", response[0], MODBUS_ADDR_WEATHER_STATION);
        return false;
    }
    
    // Verify function code
    // 验证功能码
    if (response[1] != 0x03) {
        // os::lowsyslog("[Weather] Function code error: 0x%02X (expect 0x03)\n", response[1]);
        return false;
    }
    
    // Verify data byte count
    // 验证数据字节数
    if (response[2] != 0x0A) {
        // os::lowsyslog("[Weather] Byte count error: 0x%02X (expect 0x0A)\n", response[2]);
        return false;
    }
    
    // Verify CRC
    // 验证CRC校验码
    uint16_t calculated_crc = calculateModbusCRC(response, length - 2);
    uint16_t received_crc = response[length - 2] | (response[length - 1] << 8);
    
    if (calculated_crc != received_crc) {
        // os::lowsyslog("[Weather] CRC ERROR! Calc: 0x%04X, Recv: 0x%04X\n", calculated_crc, received_crc);
        return false;
    }
    
    // Parse temperature (bytes 3-4, big-endian)
    // 解析温度（字节3-4，大端序）
    uint16_t temp_raw = (response[3] << 8) | response[4];
    weather_data_.temperature_celsius = (temp_raw / 100.0f) - 40.0f;
    
    // Parse humidity (bytes 5-6, big-endian)
    // 解析湿度（字节5-6，大端序）
    uint16_t humidity_raw = (response[5] << 8) | response[6];
    weather_data_.humidity_percent = humidity_raw / 100.0f;
    
    // Parse pressure (bytes 7-8, big-endian)
    // 解析气压（字节7-8，大端序）
    uint16_t pressure_raw = (response[7] << 8) | response[8];
    weather_data_.pressure_hpa = pressure_raw / 10.0f;
    
    // Parse wind speed (bytes 9-10, big-endian)
    // 解析风速（字节9-10，大端序）
    uint16_t wind_speed_raw = (response[9] << 8) | response[10];
    weather_data_.wind_speed_ms = wind_speed_raw / 100.0f;
    
    // Parse wind direction (bytes 11-12, big-endian)
    // 解析风向（字节11-12，大端序）
    uint16_t wind_dir_raw = (response[11] << 8) | response[12];
    weather_data_.wind_direction_degrees = wind_dir_raw / 10.0f;
    
    // Update timestamp and validity flag
    // 更新时间戳和有效性标志
    weather_data_.last_update_time_us = hrt_absolute_time();
    weather_data_.data_valid = true;
    
    // Print parsed data (disabled for cleaner output)
    // 打印解析后的数据（已禁用以简化输出）
    // os::lowsyslog("[Weather Data] Temp: %.2f | Humidity: %.2f%% | Pressure: %.1fhPa | Wind: %.2fm/s @ %.1f\n",
    //               weather_data_.temperature_celsius,
    //               weather_data_.humidity_percent,
    //               weather_data_.pressure_hpa,
    //               weather_data_.wind_speed_ms,
    //               weather_data_.wind_direction_degrees);
    
    return true;
}

// ============================================================================
// Light Sensor Functions
// 光照传感器功能函数
// ============================================================================

// Query light sensor data via Modbus
// Command: 01 03 00 07 00 02 [CRC]
// 查询光照传感器数据（通过Modbus）
// 命令：01 03 00 07 00 02 [CRC]
void DroneCabinetController::queryLightSensor()
{
    // Query light sensor: 读取光照强度值
    buildAndEnqueueModbusCommand(MODBUS_ADDR_LIGHT_SENSOR, MODBUS_FUNC_READ_HOLDING, 
                                  LIGHT_REG_START, LIGHT_REG_COUNT, "Light Query");
}

// Parse light sensor response
// Response format: 01 03 04 [4 data bytes] [CRC_L CRC_H]
// 解析光照传感器响应
// 响应格式：01 03 04 [4个数据字节] [CRC低 CRC高]
bool DroneCabinetController::parseLightSensorResponse(const uint8_t* response, uint16_t length)
{
    // Expected response length: 1(addr) + 1(func) + 1(byte_count) + 4(data) + 2(crc) = 9 bytes
    // 期望响应长度：1(地址) + 1(功能码) + 1(字节数) + 4(数据) + 2(CRC) = 9字节
    if (length < 9) {
        // os::lowsyslog("[Light] Length error: %d bytes (expect 9)\n", length);
        return false;
    }
    
    // Verify device address
    // 验证设备地址
    if (response[0] != MODBUS_ADDR_LIGHT_SENSOR) {
        // os::lowsyslog("[Light] Address error: 0x%02X (expect 0x%02X)\n", response[0], MODBUS_ADDR_LIGHT_SENSOR);
        return false;
    }
    
    // Verify function code
    // 验证功能码
    if (response[1] != 0x03) {
        // os::lowsyslog("[Light] Function code error: 0x%02X (expect 0x03)\n", response[1]);
        return false;
    }
    
    // Verify data byte count
    // 验证数据字节数
    if (response[2] != 0x04) {
        // os::lowsyslog("[Light] Byte count error: 0x%02X (expect 0x04)\n", response[2]);
        return false;
    }
    
    // Verify CRC
    // 验证CRC校验码
    uint16_t calculated_crc = calculateModbusCRC(response, length - 2);
    uint16_t received_crc = response[length - 2] | (response[length - 1] << 8);
    
    if (calculated_crc != received_crc) {
        // os::lowsyslog("[Light] CRC ERROR! Calc: 0x%04X, Recv: 0x%04X\n", calculated_crc, received_crc);
        return false;
    }
    
    // Parse illuminance (bytes 3-6, big-endian, 4 bytes)
    // 解析光照强度（字节3-6，大端序，4字节）
    uint32_t illuminance = ((uint32_t)response[3] << 24) | 
                           ((uint32_t)response[4] << 16) | 
                           ((uint32_t)response[5] << 8) | 
                           ((uint32_t)response[6]);
    
    light_data_.illuminance_lux = illuminance;
    
    // Update timestamp and validity flag
    // 更新时间戳和有效性标志
    light_data_.last_update_time_us = hrt_absolute_time();
    light_data_.data_valid = true;
    
    // Print parsed data (disabled for cleaner output)
    // 打印解析后的数据（已禁用以简化输出）
    // os::lowsyslog("[Light Data] Illuminance: %lu Lux\n", light_data_.illuminance_lux);
    
    return true;
}

// ============================================================================
// Test Mode Functions
// 测试模式函数
// ============================================================================

// Test 1: Door control test
// 测试1：货柜门控制测试
void DroneCabinetController::testDoorControl()
{
    // ============================================================================
    // Door Control Test with Feedback-driven State Machine
    // 基于反馈驱动的门控制测试状态机
    // ============================================================================
    // Test sequence for BOTH upper and middle doors:
    // 1. OPEN command (200ms interval) until feedback received
    // 2. Wait 12 seconds after feedback
    // 3. OPEN STOP command (200ms interval) until feedback received
    // 4. CLOSE command (200ms interval) until feedback received
    // 5. Wait 12 seconds after feedback
    // 6. CLOSE STOP command (200ms interval) until feedback received
    // 7. Repeat cycle
    // ============================================================================
    
    // Test phases for each door
    enum DoorTestPhase {
        PHASE_OPENING,              // Sending OPEN command, waiting for feedback (发送开门命令，等待反馈)
        PHASE_OPEN_WAITING,         // Waiting 12s after open feedback (开门反馈后等待12秒)
        PHASE_OPEN_STOPPING,        // Sending OPEN STOP command, waiting for feedback (发送停止开门命令，等待反馈)
        PHASE_CLOSING,              // Sending CLOSE command, waiting for feedback (发送关门命令，等待反馈)
        PHASE_CLOSE_WAITING,        // Waiting 12s after close feedback (关门反馈后等待12秒)
        PHASE_CLOSE_STOPPING        // Sending CLOSE STOP command, waiting for feedback (发送停止关门命令，等待反馈)
    };
    
    // State variables for upper door
    static DoorTestPhase upper_phase = PHASE_OPENING;
    static uint32_t upper_last_send_time = 0;
    static uint32_t upper_phase_start_time = 0;
    static uint8_t upper_expected_response[8] = {0};  // Expected response for verification
    static uint8_t upper_expected_len = 0;
    static bool upper_feedback_received = false;
    
    // State variables for middle door
    static DoorTestPhase middle_phase = PHASE_OPENING;
    static uint32_t middle_last_send_time = 0;
    static uint32_t middle_phase_start_time = 0;
    static uint8_t middle_expected_response[8] = {0};  // Expected response for verification
    static uint8_t middle_expected_len = 0;
    static bool middle_feedback_received = false;
    
    // State variables for unload door
    static DoorTestPhase unload_phase = PHASE_OPENING;
    static uint32_t unload_last_send_time = 0;
    static uint32_t unload_phase_start_time = 0;
    static uint8_t unload_expected_response[8] = {0};  // Expected response for verification
    static uint8_t unload_expected_len = 0;
    static bool unload_feedback_received = false;
    
    static bool first_run = true;
    
    const uint32_t SEND_INTERVAL_MS = 200;      // 200ms interval for commands (命令发送间隔)
    const uint32_t WAIT_TIME_MS = 12000;        // 12 seconds wait time (等待时间)
    
    uint32_t current_time_ms = getTimeInCurrentState();
    
    // Print entry message on first run
    if (first_run) {
        os::lowsyslog("\n========================================\n");
        os::lowsyslog("  DOOR CONTROL TEST MODE\n");
        os::lowsyslog("  门控制测试模式\n");
        os::lowsyslog("========================================\n");
        os::lowsyslog("Test sequence (all 3 doors parallel):\n");
        os::lowsyslog("  - Upper Door  (上层门)\n");
        os::lowsyslog("  - Middle Door (中层门)\n");
        os::lowsyslog("  - Unload Door (下料门)\n");
        os::lowsyslog("  1. OPEN (200ms) until feedback\n");
        os::lowsyslog("  2. Wait 12 seconds\n");
        os::lowsyslog("  3. OPEN STOP (200ms) until feedback\n");
        os::lowsyslog("  4. CLOSE (200ms) until feedback\n");
        os::lowsyslog("  5. Wait 12 seconds\n");
        os::lowsyslog("  6. CLOSE STOP (200ms) until feedback\n");
        os::lowsyslog("  7. Repeat\n");
        os::lowsyslog("========================================\n\n");
        first_run = false;
        upper_phase_start_time = current_time_ms;
        middle_phase_start_time = current_time_ms;
        unload_phase_start_time = current_time_ms;
    }
    
    // ============================================================================
    // Helper lambda: Check if expected response matches received response
    // 辅助函数：检查期望响应是否匹配接收到的响应
    // ============================================================================
    auto checkFeedback = [this](const uint8_t* expected, uint8_t expected_len, bool& feedback_flag) -> bool {
        if (response_len_ >= expected_len && expected_len > 0) {
            // Check if response matches expected (门反馈的数据和下发的一样)
            bool match = true;
            for (uint8_t i = 0; i < expected_len; i++) {
                if (response_buffer_[i] != expected[i]) {
                    match = false;
                    break;
                }
            }
            
            if (match && !feedback_flag) {
                // Feedback received! (收到反馈)
                feedback_flag = true;
                // Clear response buffer for next command
                response_len_ = 0;
                return true;
            }
        }
        return false;
    };
    
    // ============================================================================
    // Helper lambda: Send command and setup expected response (no print)
    // 辅助函数：发送命令并设置期望响应（不打印，只在状态变化时打印）
    // ============================================================================
    auto sendCommand = [this](const uint8_t* cmd, uint8_t cmd_len, uint8_t* expected_resp, uint8_t& expected_len_out, 
                              uint32_t& last_send_time, uint32_t current_time, const char* label) {
        (void)label;  // Suppress unused warning
        if (current_time - last_send_time >= SEND_INTERVAL_MS) {
            // Check if queue is nearly full (reserve space for critical commands like weather/light queries)
            // 检查队列是否快满（为气象站/光照等关键查询预留空间）
            if (modbus_queue_.size() >= (MODBUS_CMD_QUEUE_SIZE - 10)) {
                // Queue nearly full, skip this door command to avoid blocking critical queries
                // 队列快满，跳过本次门控制命令，避免阻塞关键查询
                static uint32_t last_warning_time = 0;
                if ((current_time - last_warning_time) > 5000) {  // Print warning every 5s
                    os::lowsyslog("[Door Test] Queue near full (%d/%d), skipping door commands temporarily\n", 
                                 modbus_queue_.size(), MODBUS_CMD_QUEUE_SIZE);
                    last_warning_time = current_time;
                }
                return;  // Skip this command
            }
            
            // Copy command to expected response (门反馈和下发数据一样)
            for (uint8_t i = 0; i < cmd_len; i++) {
                expected_resp[i] = cmd[i];
            }
            expected_len_out = cmd_len;
            
            // Send command (no print here, only print on state change)
            sendModbusCommand(cmd, cmd_len);
            last_send_time = current_time;
        }
    };
    
    // ============================================================================
    // UPPER DOOR State Machine
    // 上层门状态机
    // ============================================================================
    static DoorTestPhase upper_prev_phase = PHASE_OPENING;
    
    // Print on state change
    if (upper_phase != upper_prev_phase) {
        switch (upper_phase) {
            case PHASE_OPENING:
                os::lowsyslog("[Upper] >>> OPENING (sending OPEN commands)\n");
                break;
            case PHASE_OPEN_WAITING:
                os::lowsyslog("[Upper] >>> OPEN WAITING (12s countdown)\n");
                break;
            case PHASE_OPEN_STOPPING:
                os::lowsyslog("[Upper] >>> OPEN STOPPING (sending STOP commands)\n");
                break;
            case PHASE_CLOSING:
                os::lowsyslog("[Upper] >>> CLOSING (sending CLOSE commands)\n");
                break;
            case PHASE_CLOSE_WAITING:
                os::lowsyslog("[Upper] >>> CLOSE WAITING (12s countdown)\n");
                break;
            case PHASE_CLOSE_STOPPING:
                os::lowsyslog("[Upper] >>> CLOSE STOPPING (sending STOP commands)\n");
                break;
        }
        upper_prev_phase = upper_phase;
    }
    upper_phase = PHASE_CLOSING;
    switch (upper_phase) {
        case PHASE_OPENING: {
            // Send OPEN command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x01, 0x00, 0x01};
            sendCommand(cmd, sizeof(cmd), upper_expected_response, upper_expected_len, 
                       upper_last_send_time, current_time_ms, "Upper OPEN");
            
            // Check for feedback
            if (checkFeedback(upper_expected_response, upper_expected_len, upper_feedback_received)) {
                os::lowsyslog("[Upper] Feedback received!\n");
                upper_phase = PHASE_OPEN_WAITING;
                upper_phase_start_time = current_time_ms;
                upper_feedback_received = false;
            }
            break;
        }
        
        case PHASE_OPEN_WAITING: {
            // Wait 12 seconds
            uint32_t elapsed = current_time_ms - upper_phase_start_time;
            if (elapsed >= WAIT_TIME_MS) {
                upper_phase = PHASE_OPEN_STOPPING;
                upper_last_send_time = 0;  // Force immediate send
            }
            break;
        }
        
        case PHASE_OPEN_STOPPING: {
            // Send OPEN STOP command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x01, 0x00, 0x00};
            sendCommand(cmd, sizeof(cmd), upper_expected_response, upper_expected_len, 
                       upper_last_send_time, current_time_ms, "Upper OPEN STOP");
            
            // Check for feedback
            if (checkFeedback(upper_expected_response, upper_expected_len, upper_feedback_received)) {
                os::lowsyslog("[Upper] Feedback received!\n");
                upper_phase = PHASE_CLOSING;
                upper_last_send_time = 0;  // Force immediate send
                upper_feedback_received = false;
            }
            break;
        }
        
        case PHASE_CLOSING: {
            // Send CLOSE command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x00, 0x00, 0x01};
            sendCommand(cmd, sizeof(cmd), upper_expected_response, upper_expected_len, 
                       upper_last_send_time, current_time_ms, "Upper CLOSE");
            
            // Check for feedback
            if (checkFeedback(upper_expected_response, upper_expected_len, upper_feedback_received)) {
                os::lowsyslog("[Upper] Feedback received!\n");
                upper_phase = PHASE_CLOSE_WAITING;
                upper_phase_start_time = current_time_ms;
                upper_feedback_received = false;
            }
            break;
        }
        
        case PHASE_CLOSE_WAITING: {
            // Wait 12 seconds
            uint32_t elapsed = current_time_ms - upper_phase_start_time;
            if (elapsed >= WAIT_TIME_MS) {
                upper_phase = PHASE_CLOSE_STOPPING;
                upper_last_send_time = 0;  // Force immediate send
            }
            break;
        }
        
        case PHASE_CLOSE_STOPPING: {
            // Send CLOSE STOP command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x00, 0x00, 0x00};
            sendCommand(cmd, sizeof(cmd), upper_expected_response, upper_expected_len, 
                       upper_last_send_time, current_time_ms, "Upper CLOSE STOP");
            
            // Check for feedback
            if (checkFeedback(upper_expected_response, upper_expected_len, upper_feedback_received)) {
                os::lowsyslog("[Upper] Feedback received! Cycle complete.\n\n");
                upper_phase = PHASE_OPENING;
                upper_last_send_time = 0;  // Force immediate send
                upper_feedback_received = false;
            }
            break;
        }
    }
    
    // ============================================================================
    // MIDDLE DOOR State Machine
    // 中层门状态机
    // ============================================================================
    static DoorTestPhase middle_prev_phase = PHASE_OPENING;
    
    // Print on state change
    if (middle_phase != middle_prev_phase) {
        switch (middle_phase) {
            case PHASE_OPENING:
                os::lowsyslog("[Middle] >>> OPENING (sending OPEN commands)\n");
                break;
            case PHASE_OPEN_WAITING:
                os::lowsyslog("[Middle] >>> OPEN WAITING (12s countdown)\n");
                break;
            case PHASE_OPEN_STOPPING:
                os::lowsyslog("[Middle] >>> OPEN STOPPING (sending STOP commands)\n");
                break;
            case PHASE_CLOSING:
                os::lowsyslog("[Middle] >>> CLOSING (sending CLOSE commands)\n");
                break;
            case PHASE_CLOSE_WAITING:
                os::lowsyslog("[Middle] >>> CLOSE WAITING (12s countdown)\n");
                break;
            case PHASE_CLOSE_STOPPING:
                os::lowsyslog("[Middle] >>> CLOSE STOPPING (sending STOP commands)\n");
                break;
        }
        middle_prev_phase = middle_phase;
    }
    middle_phase = PHASE_CLOSING;
    switch (middle_phase) {
        case PHASE_OPENING: {
            // Send OPEN command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x03, 0x00, 0x01};
            sendCommand(cmd, sizeof(cmd), middle_expected_response, middle_expected_len, 
                       middle_last_send_time, current_time_ms, "Middle OPEN");
            
            // Check for feedback
            if (checkFeedback(middle_expected_response, middle_expected_len, middle_feedback_received)) {
                os::lowsyslog("[Middle] Feedback received!\n");
                middle_phase = PHASE_OPEN_WAITING;
                middle_phase_start_time = current_time_ms;
                middle_feedback_received = false;
            }
            break;
        }
        
        case PHASE_OPEN_WAITING: {
            // Wait 12 seconds
            uint32_t elapsed = current_time_ms - middle_phase_start_time;
            if (elapsed >= WAIT_TIME_MS) {
                middle_phase = PHASE_OPEN_STOPPING;
                middle_last_send_time = 0;  // Force immediate send
            }
            break;
        }
        
        case PHASE_OPEN_STOPPING: {
            // Send OPEN STOP command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x03, 0x00, 0x00};
            sendCommand(cmd, sizeof(cmd), middle_expected_response, middle_expected_len, 
                       middle_last_send_time, current_time_ms, "Middle OPEN STOP");
            
            // Check for feedback
            if (checkFeedback(middle_expected_response, middle_expected_len, middle_feedback_received)) {
                os::lowsyslog("[Middle] Feedback received!\n");
                middle_phase = PHASE_CLOSING;
                middle_last_send_time = 0;  // Force immediate send
                middle_feedback_received = false;
            }
            break;
        }
        
        case PHASE_CLOSING: {
            // Send CLOSE command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x02, 0x00, 0x01};
            sendCommand(cmd, sizeof(cmd), middle_expected_response, middle_expected_len, 
                       middle_last_send_time, current_time_ms, "Middle CLOSE");
            
            // Check for feedback
            if (checkFeedback(middle_expected_response, middle_expected_len, middle_feedback_received)) {
                os::lowsyslog("[Middle] Feedback received!\n");
                middle_phase = PHASE_CLOSE_WAITING;
                middle_phase_start_time = current_time_ms;
                middle_feedback_received = false;
            }
            break;
        }
        
        case PHASE_CLOSE_WAITING: {
            // Wait 12 seconds
            uint32_t elapsed = current_time_ms - middle_phase_start_time;
            if (elapsed >= WAIT_TIME_MS) {
                middle_phase = PHASE_CLOSE_STOPPING;
                middle_last_send_time = 0;  // Force immediate send
            }
            break;
        }
        
        case PHASE_CLOSE_STOPPING: {
            // Send CLOSE STOP command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x02, 0x00, 0x00};
            sendCommand(cmd, sizeof(cmd), middle_expected_response, middle_expected_len, 
                       middle_last_send_time, current_time_ms, "Middle CLOSE STOP");
            
            // Check for feedback
            if (checkFeedback(middle_expected_response, middle_expected_len, middle_feedback_received)) {
                os::lowsyslog("[Middle] Feedback received! Cycle complete.\n\n");
                middle_phase = PHASE_OPENING;
                middle_last_send_time = 0;  // Force immediate send
                middle_feedback_received = false;
            }
            break;
        }
    }
    
    // ============================================================================
    // UNLOAD DOOR State Machine
    // 下料门状态机
    // ============================================================================
    static DoorTestPhase unload_prev_phase = PHASE_OPENING;
    
    // Print on state change
    if (unload_phase != unload_prev_phase) {
        switch (unload_phase) {
            case PHASE_OPENING:
                os::lowsyslog("[Unload] >>> OPENING (sending OPEN commands)\n");
                break;
            case PHASE_OPEN_WAITING:
                os::lowsyslog("[Unload] >>> OPEN WAITING (12s countdown)\n");
                break;
            case PHASE_OPEN_STOPPING:
                os::lowsyslog("[Unload] >>> OPEN STOPPING (sending STOP commands)\n");
                break;
            case PHASE_CLOSING:
                os::lowsyslog("[Unload] >>> CLOSING (sending CLOSE commands)\n");
                break;
            case PHASE_CLOSE_WAITING:
                os::lowsyslog("[Unload] >>> CLOSE WAITING (12s countdown)\n");
                break;
            case PHASE_CLOSE_STOPPING:
                os::lowsyslog("[Unload] >>> CLOSE STOPPING (sending STOP commands)\n");
                break;
        }
        unload_prev_phase = unload_phase;
    }
    
    switch (unload_phase) {
        case PHASE_OPENING: {
            // Send OPEN command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x05, 0x00, 0x01};
            sendCommand(cmd, sizeof(cmd), unload_expected_response, unload_expected_len, 
                       unload_last_send_time, current_time_ms, "Unload OPEN");
            
            // Check for feedback
            if (checkFeedback(unload_expected_response, unload_expected_len, unload_feedback_received)) {
                os::lowsyslog("[Unload] Feedback received!\n");
                unload_phase = PHASE_OPEN_WAITING;
                unload_phase_start_time = current_time_ms;
                unload_feedback_received = false;
            }
            break;
        }
        
        case PHASE_OPEN_WAITING: {
            // Wait 12 seconds
            uint32_t elapsed = current_time_ms - unload_phase_start_time;
            if (elapsed >= WAIT_TIME_MS) {
                unload_phase = PHASE_OPEN_STOPPING;
                unload_last_send_time = 0;  // Force immediate send
            }
            break;
        }
        
        case PHASE_OPEN_STOPPING: {
            // Send OPEN STOP command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x05, 0x00, 0x00};
            sendCommand(cmd, sizeof(cmd), unload_expected_response, unload_expected_len, 
                       unload_last_send_time, current_time_ms, "Unload OPEN STOP");
            
            // Check for feedback
            if (checkFeedback(unload_expected_response, unload_expected_len, unload_feedback_received)) {
                os::lowsyslog("[Unload] Feedback received!\n");
                unload_phase = PHASE_CLOSING;
                unload_last_send_time = 0;  // Force immediate send
                unload_feedback_received = false;
            }
            break;
        }
        
        case PHASE_CLOSING: {
            // Send CLOSE command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x04, 0x00, 0x01};
            sendCommand(cmd, sizeof(cmd), unload_expected_response, unload_expected_len, 
                       unload_last_send_time, current_time_ms, "Unload CLOSE");
            
            // Check for feedback
            if (checkFeedback(unload_expected_response, unload_expected_len, unload_feedback_received)) {
                os::lowsyslog("[Unload] Feedback received!\n");
                unload_phase = PHASE_CLOSE_WAITING;
                unload_phase_start_time = current_time_ms;
                unload_feedback_received = false;
            }
            break;
        }
        
        case PHASE_CLOSE_WAITING: {
            // Wait 12 seconds
            uint32_t elapsed = current_time_ms - unload_phase_start_time;
            if (elapsed >= WAIT_TIME_MS) {
                unload_phase = PHASE_CLOSE_STOPPING;
                unload_last_send_time = 0;  // Force immediate send
            }
            break;
        }
        
        case PHASE_CLOSE_STOPPING: {
            // Send CLOSE STOP command until feedback received
            const uint8_t cmd[] = {0x02, 0x06, 0x00, 0x04, 0x00, 0x00};
            sendCommand(cmd, sizeof(cmd), unload_expected_response, unload_expected_len, 
                       unload_last_send_time, current_time_ms, "Unload CLOSE STOP");
            
            // Check for feedback
            if (checkFeedback(unload_expected_response, unload_expected_len, unload_feedback_received)) {
                os::lowsyslog("[Unload] Feedback received! Cycle complete.\n\n");
                unload_phase = PHASE_OPENING;
                unload_last_send_time = 0;  // Force immediate send
                unload_feedback_received = false;
            }
            break;
        }
    }
}

// Send door close command only (without state machine loop)
// 仅发送关门指令（不执行状态机循环）
void DroneCabinetController::testDoorCloseOnly()
{
    // Send close command for all three doors
    // 发送三个门的关门指令
    
    // Upper door close command: {0x02, 0x06, 0x00, 0x00, 0x00, 0x01}
    // 上层门关门命令
    const uint8_t upper_close_cmd[] = {0x02, 0x06, 0x00, 0x00, 0x00, 0x01};
    sendModbusCommand(upper_close_cmd, sizeof(upper_close_cmd));
    os::lowsyslog("[Door Close] Upper door CLOSE command sent\n");
    
    // Middle door close command: {0x02, 0x06, 0x00, 0x02, 0x00, 0x01}
    // 中层门关门命令
    const uint8_t middle_close_cmd[] = {0x02, 0x06, 0x00, 0x02, 0x00, 0x01};
    sendModbusCommand(middle_close_cmd, sizeof(middle_close_cmd));
    os::lowsyslog("[Door Close] Middle door CLOSE command sent\n");
    
    // Unload door close command: {0x02, 0x06, 0x00, 0x04, 0x00, 0x01}
    // 下料门关门命令
    const uint8_t unload_close_cmd[] = {0x02, 0x06, 0x00, 0x04, 0x00, 0x01};
    sendModbusCommand(unload_close_cmd, sizeof(unload_close_cmd));
    os::lowsyslog("[Door Close] Unload door CLOSE command sent\n");
    
    os::lowsyslog("[Door Close] All door close commands sent\n");
}

// Test 2: XY axis control test
// 测试2：XY轴控制测试
void DroneCabinetController::testXYAxisControl()
{
    // ============================================================================
    // XY Axis Control Test with Position Feedback
    // XY轴控制测试（带位置反馈）
    // ============================================================================
    // Test stages:
    //   Stage 1: Move curtain to position 1, X/Y axis to 0, discharge to 0
    //   Stage 2-4: Reserved (empty)
    //   Stage 5: Return to Stage 1
    // ============================================================================
    
    enum TestStage {
        STAGE_1 = 1,  // Move all motors to initial positions
        STAGE_2 = 2,  // Reserved (empty)
        STAGE_3 = 3,  // Reserved (empty)
        STAGE_4 = 4,  // Reserved (empty)
        STAGE_5 = 5   // Return to Stage 1
    };
    
    static TestStage current_stage = STAGE_1;
    static bool first_run = true;
    static uint32_t last_command_time = 0;      // Last time commands were sent (ms)
    static int32_t last_curtain_position = 0;   // Last curtain position read
    static int32_t last_x_axis_position = 0;    // Last X-axis position read
    static int32_t last_y_axis_position = 0;    // Last Y-axis position read
    static int32_t last_discharge_position = 0; // Last discharge position read
    
    const uint32_t COMMAND_CHECK_INTERVAL_MS = 2000;  // Check every 1 second
    const int32_t CURTAIN_TARGET_POSITION = -464997;   // Target curtain position
    const int32_t CURTAIN_TOLERANCE = 20;              // Curtain position tolerance
    const int32_t AXIS_TARGET_POSITION = 0;            // Target axis position
    const int32_t AXIS_TOLERANCE = 20;                 // Axis position tolerance
    
    uint32_t time_in_state = getTimeInCurrentState();  // Get time in milliseconds
    
    // Print entry message on first run
    if (first_run) {
        os::lowsyslog("\n========================================\n");
        os::lowsyslog("  XY AXIS CONTROL TEST (UART6)\n");
        os::lowsyslog("========================================\n");
        os::lowsyslog("Stage 1: Move motors to initial positions\n");
        os::lowsyslog("  - Curtain: position 1 (target: %ld +/- %ld)\n", CURTAIN_TARGET_POSITION, CURTAIN_TOLERANCE);
        os::lowsyslog("  - X-axis: position 0 (target: %ld +/- %ld)\n", AXIS_TARGET_POSITION, AXIS_TOLERANCE);
        os::lowsyslog("  - Y-axis: position 0 (target: %ld +/- %ld)\n", AXIS_TARGET_POSITION, AXIS_TOLERANCE);
        os::lowsyslog("  - Discharge: position 0 (target: %ld +/- %ld)\n", AXIS_TARGET_POSITION, AXIS_TOLERANCE);
        os::lowsyslog("========================================\n\n");
        first_run = false;
        last_command_time = 0;  // Set to 0 to trigger immediate command on first check
        current_stage = STAGE_1;
        // Initialize last positions to current positions to detect updates
        // 初始化上次位置为当前位置以检测更新
        last_curtain_position = curtain_position_;
        last_x_axis_position = x_axis_position_;
        last_y_axis_position = y_axis_position_;
        last_discharge_position = discharge_position_;
    }
    
    // Read position data (called frequently in update loop)
    // 读取位置数据（在更新循环中频繁调用）
    // Note: readXYData() is already called in update(), so positions should be updated
    // 注意：readXYData()已在update()中调用，位置应该已更新
    
    // Stage 1: Move all motors to initial positions
    // 阶段1：移动所有电机到初始位置
    if (current_stage == STAGE_1) {
        // Static variable for status print timer
        // 状态打印定时器的静态变量
        static uint32_t last_status_print_time = 0;
        static TestStage last_stage = STAGE_2;  // Initialize to different stage to detect first entry
        const uint32_t STATUS_PRINT_INTERVAL_MS = 1000;  // Print every 1 second
        
        // Detect if just entered Stage 1 (first time or switched from other stage)
        // 检测是否刚进入阶段1（第一次进入或从其他阶段切换）
        bool just_entered_stage1 = (last_stage != STAGE_1) || (last_command_time == 0);
        if (just_entered_stage1) {
            // Reset last positions when entering Stage 1
            // 进入阶段1时重置上次位置
            last_curtain_position = curtain_position_;
            last_x_axis_position = x_axis_position_;
            last_y_axis_position = y_axis_position_;
            last_discharge_position = discharge_position_;
            last_command_time = 0;  // Set to 0 to trigger immediate check
            os::lowsyslog("[Stage 1] Entered, checking positions immediately\n");
        }
        last_stage = current_stage;
        
        // Print status flags every 1 second
        // 每1秒打印一次到位标志
        if ((time_in_state - last_status_print_time) >= STATUS_PRINT_INTERVAL_MS) {
            last_status_print_time = time_in_state;
            
            // Check if all motors are at target position
            // 检查所有电机是否到达目标位置
            bool curtain_at_target = (curtain_position_ >= (CURTAIN_TARGET_POSITION - CURTAIN_TOLERANCE)) &&
                                    (curtain_position_ <= (CURTAIN_TARGET_POSITION + CURTAIN_TOLERANCE));
            bool x_axis_at_target = (x_axis_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                   (x_axis_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
            bool y_axis_at_target = (y_axis_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                   (y_axis_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
            bool discharge_at_target = (discharge_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                      (discharge_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
            
            // os::lowsyslog("[Stage 1] AtTarget: Curtain=%s X=%s Y=%s Discharge=%s\n",
            //              curtain_at_target ? "OK" : "NO",
            //              x_axis_at_target ? "OK" : "NO",
            //              y_axis_at_target ? "OK" : "NO",
            //              discharge_at_target ? "OK" : "NO");
        }
        
        // Check if it's time to check positions and resend commands (every 5 seconds or just entered)
        // 检查是否到了检查位置并重新发送命令的时间（每5秒一次或刚进入）
        if (just_entered_stage1 || (time_in_state - last_command_time) >= 2000) {
            last_command_time = time_in_state;
            
            // Check if curtain position has changed
            // 检查卷帘位置是否已更新
            bool curtain_position_updated = (curtain_position_ != last_curtain_position);
            bool curtain_position_unchanged = !curtain_position_updated;
            last_curtain_position = curtain_position_;
            
            // Check if X-axis position has changed
            // 检查X轴位置是否已更新
            bool x_axis_position_updated = (x_axis_position_ != last_x_axis_position);
            bool x_axis_position_unchanged = !x_axis_position_updated;
            last_x_axis_position = x_axis_position_;
            
            // Check if Y-axis position has changed
            // 检查Y轴位置是否已更新
            bool y_axis_position_updated = (y_axis_position_ != last_y_axis_position);
            bool y_axis_position_unchanged = !y_axis_position_updated;
            last_y_axis_position = y_axis_position_;
            
            // Check if discharge position has changed
            // 检查下料电机位置是否已更新
            bool discharge_position_updated = (discharge_position_ != last_discharge_position);
            bool discharge_position_unchanged = !discharge_position_updated;
            last_discharge_position = discharge_position_;
            
            // Check if curtain is at target position
            // 检查卷帘是否到达目标位置
            bool curtain_at_target = (curtain_position_ >= (CURTAIN_TARGET_POSITION - CURTAIN_TOLERANCE)) &&
                                    (curtain_position_ <= (CURTAIN_TARGET_POSITION + CURTAIN_TOLERANCE));
            
            // Check if X-axis is at target position
            // 检查X轴是否到达目标位置
            bool x_axis_at_target = (x_axis_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                   (x_axis_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
            
            // Check if Y-axis is at target position
            // 检查Y轴是否到达目标位置
            bool y_axis_at_target = (y_axis_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                   (y_axis_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
            
            // Check if discharge is at target position
            // 检查下料电机是否到达目标位置
            bool discharge_at_target = (discharge_position_ >= (AXIS_TARGET_POSITION - AXIS_TOLERANCE)) &&
                                      (discharge_position_ <= (AXIS_TARGET_POSITION + AXIS_TOLERANCE));
            
            // Print current positions with detailed status
            // 打印当前位置及详细状态
            if (just_entered_stage1) {
                os::lowsyslog("[Stage 1] Immediate Check:\n");
            } else {
                os::lowsyslog("[Stage 1] 5s Check:\n");
            }
            os::lowsyslog("  Curtain: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                         curtain_position_, CURTAIN_TARGET_POSITION,
                         curtain_position_unchanged ? "YES" : "NO",
                         curtain_at_target ? "YES" : "NO");
            os::lowsyslog("  X: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                         x_axis_position_, AXIS_TARGET_POSITION,
                         x_axis_position_unchanged ? "YES" : "NO",
                         x_axis_at_target ? "YES" : "NO");
            os::lowsyslog("  Y: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                         y_axis_position_, AXIS_TARGET_POSITION,
                         y_axis_position_unchanged ? "YES" : "NO",
                         y_axis_at_target ? "YES" : "NO");
            os::lowsyslog("  Discharge: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                         discharge_position_, AXIS_TARGET_POSITION,
                         discharge_position_unchanged ? "YES" : "NO",
                         discharge_at_target ? "YES" : "NO");
            
            // Send curtain command only if position unchanged and not at target
            // 只有当位置未变化且未到达目标时，才发送卷帘命令
            if (curtain_position_unchanged && !curtain_at_target) {
                if (moveCurtainMotorToPosition(1)) {
                    os::lowsyslog("[Stage 1] >> Curtain CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                                 curtain_position_, CURTAIN_TARGET_POSITION);
                }
            }
            
            // Send X-axis command only if position unchanged and not at target
            // 只有当位置未变化且未到达目标时，才发送X轴命令
            if (x_axis_position_unchanged && !x_axis_at_target) {
                if (moveXAxisToPosition(0)) {
                    os::lowsyslog("[Stage 1] >> X-axis CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                                 x_axis_position_, AXIS_TARGET_POSITION);
                }
            }
            
            // Send Y-axis command only if position unchanged and not at target
            // 只有当位置未变化且未到达目标时，才发送Y轴命令
            if (y_axis_position_unchanged && !y_axis_at_target) {
                if (moveYAxisToPosition(0)) {
                    os::lowsyslog("[Stage 1] >> Y-axis CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                                 y_axis_position_, AXIS_TARGET_POSITION);
                }
            }
            
            // Send discharge command only if position unchanged and not at target
            // 只有当位置未变化且未到达目标时，才发送下料电机命令
            if (discharge_position_unchanged && !discharge_at_target) {
                if (moveDischargeMotorToPosition(0)) {
                    os::lowsyslog("[Stage 1] >> Discharge CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                                 discharge_position_, AXIS_TARGET_POSITION);
                }
            }
            
            // Check if all motors are at target positions, move to Stage 2
            // 检查所有电机是否到达目标位置，移动到阶段2
            if (curtain_at_target && x_axis_at_target && y_axis_at_target){ //&& discharge_at_target) {
                os::lowsyslog("[Stage 1] All motors reached target positions, moving to Stage 4\n");
                current_stage = STAGE_2;
            }
        }
    }
    // Stage 2: XY axis sequential movement
    // 阶段2：XY轴顺序移动
    else if (current_stage == STAGE_2) {
        // Initialize last positions on first entry to Stage 2
        // 首次进入阶段2时初始化上次位置
        static bool stage2_initialized = false;
        static int32_t last_x_axis_position_stage2 = 0;
        static int32_t last_y_axis_position_stage2 = 0;
        static uint32_t last_command_time_stage2 = 0;
        static bool last_x_at_11000 = false;  // Track if X-axis was at 11000 in last check
        static bool last_x_at_7000 = false;   // Track if X-axis was at 7000 in last check
        
        if (!stage2_initialized) {
            last_x_axis_position_stage2 = x_axis_position_;
            last_y_axis_position_stage2 = y_axis_position_;
            last_command_time_stage2 = 0;  // Set to 0 to trigger immediate command on first check
            last_x_at_11000 = false;
            last_x_at_7000 = false;
            stage2_initialized = true;
            os::lowsyslog("[Stage 2] Initialized\n");
        }
        
        // Position targets and tolerances
        // 位置目标和容差
        const int32_t X_AXIS_TARGET_11000 = 11000;
        const int32_t X_AXIS_TARGET_7000 = 7000;
        const int32_t X_AXIS_TARGET_15500 = 15500;
        const int32_t Y_AXIS_TARGET_21000 = 21000;
        const int32_t POSITION_TOLERANCE = 200;
        
        // Static variable for status print timer
        // 状态打印定时器的静态变量
        static uint32_t last_status_print_time_stage2 = 0;
        const uint32_t STATUS_PRINT_INTERVAL_MS = 1000;  // Print every 1 second
        
        // Print status flags every 1 second
        // 每1秒打印一次到位标志
        if ((time_in_state - last_status_print_time_stage2) >= STATUS_PRINT_INTERVAL_MS) {
            last_status_print_time_stage2 = time_in_state;
            
            // Check X-axis position states
            // 检查X轴位置状态
            bool x_at_11000 = (x_axis_position_ >= (X_AXIS_TARGET_11000 - POSITION_TOLERANCE)) &&
                              (x_axis_position_ <= (X_AXIS_TARGET_11000 + POSITION_TOLERANCE));
            bool x_at_7000 = (x_axis_position_ >= (X_AXIS_TARGET_7000 - POSITION_TOLERANCE)) &&
                             (x_axis_position_ <= (X_AXIS_TARGET_7000 + POSITION_TOLERANCE));
            bool x_at_15500 = (x_axis_position_ >= (X_AXIS_TARGET_15500 - POSITION_TOLERANCE)) &&
                              (x_axis_position_ <= (X_AXIS_TARGET_15500 + POSITION_TOLERANCE));
            
            // Check Y-axis position state
            // 检查Y轴位置状态
            bool y_at_21000 = (y_axis_position_ >= (Y_AXIS_TARGET_21000 - POSITION_TOLERANCE)) &&
                              (y_axis_position_ <= (Y_AXIS_TARGET_21000 + POSITION_TOLERANCE));
            
            // os::lowsyslog("[Stage 2] AtTarget: X=%s Y=%s\n",
            //              x_at_15500 ? "OK" : "NO",
            //              y_at_21000 ? "OK" : "NO");
        }
        
        // Real-time check: immediately send next command when X-axis reaches intermediate position
        // 实时检测：当X轴到达中间位置时，立即发送下一个位置的指令
        bool x_at_11000 = (x_axis_position_ >= (X_AXIS_TARGET_11000 - POSITION_TOLERANCE)) &&
                          (x_axis_position_ <= (X_AXIS_TARGET_11000 + POSITION_TOLERANCE));
        bool x_at_7000 = (x_axis_position_ >= (X_AXIS_TARGET_7000 - POSITION_TOLERANCE)) &&
                         (x_axis_position_ <= (X_AXIS_TARGET_7000 + POSITION_TOLERANCE));
        bool x_at_15500 = (x_axis_position_ >= (X_AXIS_TARGET_15500 - POSITION_TOLERANCE)) &&
                          (x_axis_position_ <= (X_AXIS_TARGET_15500 + POSITION_TOLERANCE));
        
        // Check if X-axis just reached 11000, send command to 7000 immediately
        // 检查X轴是否刚到达11000，立即发送到7000的指令
        if (x_at_11000 && !last_x_at_11000) {
            last_x_at_11000 = true;
            if (moveXAxisToPosition(2)) {
                os::lowsyslog("[Stage 2] >> X-axis CMD sent immediately: pos=%ld -> target=7000 (cmd_pos=2, reached 11000)\n", 
                             x_axis_position_);
            }
        }
        
        // Check if X-axis just reached 7000, send command to 15500 immediately
        // 检查X轴是否刚到达7000，立即发送到15500的指令
        if (x_at_7000 && !last_x_at_7000) {
            last_x_at_7000 = true;
            if (moveXAxisToPosition(4)) {
                os::lowsyslog("[Stage 2] >> X-axis CMD sent immediately: pos=%ld -> target=15500 (cmd_pos=4, reached 7000)\n", 
                             x_axis_position_);
            }
        }
        
        // Reset flags when leaving intermediate positions
        // 当离开中间位置时重置标志
        if (!x_at_11000) {
            last_x_at_11000 = false;
        }
        if (!x_at_7000) {
            last_x_at_7000 = false;
        }
        
        // Check if it's time to check positions and resend commands (every 5 seconds)
        // 检查是否到了检查位置并重新发送命令的时间（每5秒一次）
        if (last_command_time_stage2 == 0 || (time_in_state - last_command_time_stage2) >= 2000) {
            last_command_time_stage2 = time_in_state;
            
            // Check if X-axis position has changed
            // 检查X轴位置是否已更新
            bool x_axis_position_updated = (x_axis_position_ != last_x_axis_position_stage2);
            bool x_axis_position_unchanged = !x_axis_position_updated;
            last_x_axis_position_stage2 = x_axis_position_;
            
            // Check if Y-axis position has changed
            // 检查Y轴位置是否已更新
            bool y_axis_position_updated = (y_axis_position_ != last_y_axis_position_stage2);
            bool y_axis_position_unchanged = !y_axis_position_updated;
            last_y_axis_position_stage2 = y_axis_position_;
            
            // Check X-axis position states
            // 检查X轴位置状态
            bool x_at_11000_check = (x_axis_position_ >= (X_AXIS_TARGET_11000 - POSITION_TOLERANCE)) &&
                                    (x_axis_position_ <= (X_AXIS_TARGET_11000 + POSITION_TOLERANCE));
            bool x_at_7000_check = (x_axis_position_ >= (X_AXIS_TARGET_7000 - POSITION_TOLERANCE)) &&
                                   (x_axis_position_ <= (X_AXIS_TARGET_7000 + POSITION_TOLERANCE));
            bool x_at_15500_check = (x_axis_position_ >= (X_AXIS_TARGET_15500 - POSITION_TOLERANCE)) &&
                                    (x_axis_position_ <= (X_AXIS_TARGET_15500 + POSITION_TOLERANCE));
            bool x_at_15500 = x_at_15500_check;  // Alias for consistency
            
            // Update flags in 5-second check cycle
            // 在5秒检查周期中更新标志
            if (x_at_11000_check) {
                last_x_at_11000 = true;
            }
            if (x_at_7000_check) {
                last_x_at_7000 = true;
            }
            
            // Check Y-axis position state
            // 检查Y轴位置状态
            bool y_at_21000 = (y_axis_position_ >= (Y_AXIS_TARGET_21000 - POSITION_TOLERANCE)) &&
                              (y_axis_position_ <= (Y_AXIS_TARGET_21000 + POSITION_TOLERANCE));
            
            // Determine X-axis target position based on current state
            // 根据当前状态确定X轴目标位置
            uint8_t x_target_position = 1;  // Default: move to position 1 (target 11000)
            int32_t x_current_target = X_AXIS_TARGET_11000;
            bool x_at_current_target = x_at_11000_check;
            
            // Check if X-axis has reached final target (15500), if so, stop sending commands
            // 检查X轴是否已到达最终目标（15500），如果到达则停止发送命令
            if (x_at_15500) {
                // X-axis reached final target, no more commands needed
                // X轴已到达最终目标，不再需要发送命令
                x_at_current_target = true;  // Set to true to prevent sending commands
            } else if (x_at_11000_check) {
                // X-axis reached 11000, next target is 7000 (position 2)
                // X轴到达11000，下一个目标是7000（位置2）
                x_target_position = 2;
                x_current_target = X_AXIS_TARGET_7000;
                x_at_current_target = x_at_7000_check;
            } else if (x_at_7000_check) {
                // X-axis reached 7000, next target is 15500 (position 4)
                // X轴到达7000，下一个目标是15500（位置4）
                x_target_position = 4;
                x_current_target = X_AXIS_TARGET_15500;
                x_at_current_target = x_at_15500;
            }
            
            // Print current positions with detailed status
            // 打印当前位置及详细状态
            os::lowsyslog("[Stage 2] 5s Check:\n");
            os::lowsyslog("  X: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                         x_axis_position_, x_current_target,
                         x_axis_position_unchanged ? "YES" : "NO",
                         x_at_current_target ? "YES" : "NO");
            os::lowsyslog("  Y: pos=%ld - target=%ld, unchanged=%s, at_target=%s\n",
                         y_axis_position_, Y_AXIS_TARGET_21000,
                         y_axis_position_unchanged ? "YES" : "NO",
                         y_at_21000 ? "YES" : "NO");
            
            // Send X-axis command only if position unchanged and not at target
            // 只有当位置未变化且未到达目标时，才发送X轴命令
            // Do not send command if X-axis has reached final target (15500)
            // 如果X轴已到达最终目标（15500），不发送命令
            if (!x_at_15500 && x_axis_position_unchanged && !x_at_current_target) {
                if (moveXAxisToPosition(x_target_position)) {
                    os::lowsyslog("[Stage 2] >> X-axis CMD sent: pos=%ld -> target=%ld (cmd_pos=%d, unchanged)\n", 
                                 x_axis_position_, x_current_target, x_target_position);
                }
            }
            
            // Send Y-axis command only if position unchanged and not at target
            // 只有当位置未变化且未到达目标时，才发送Y轴命令
            if (y_axis_position_unchanged && !y_at_21000 && (x_at_11000_check || x_at_15500)) {
                if (moveYAxisToPosition(1)) {
                    os::lowsyslog("[Stage 2] >> Y-axis CMD sent: pos=%ld -> target=%ld (unchanged)\n", 
                                 y_axis_position_, Y_AXIS_TARGET_21000);
                }
            }
            
            // Check if both axes reached final targets, move to Stage 1
            // 检查两个轴是否都到达最终目标，移动到阶段1
            if (x_at_15500 && y_at_21000) {
                os::lowsyslog("[Stage 2] All axes reached final targets, moving to Stage 1\n");
                current_stage = STAGE_3;
                // Reset initialization flag for next time Stage 2 is entered
                // 重置初始化标志，以便下次进入阶段2时重新初始化
                stage2_initialized = false;
            }
        }
    }
    // Stage 3: Reserved (empty)
    // 阶段3：保留（空）
    else if (current_stage == STAGE_3) {
        // Initialize last positions on first entry to Stage 3
        // 首次进入阶段3时初始化上次位置
        static bool stage3_initialized = false;
        static int32_t last_discharge_position_stage3 = 0;
        static uint32_t last_command_time_stage3 = 0;
        
        if (!stage3_initialized) {
            last_discharge_position_stage3 = discharge_position_;
            last_command_time_stage3 = 0;  // Set to 0 to trigger immediate command on first check
            stage3_initialized = true;
            os::lowsyslog("[Stage 3] Initialized\n");
        }
        
        // Position targets and tolerances
        // 位置目标和容差
        const int32_t DISCHARGE_TARGET_POSITION = 16200;
        const int32_t POSITION_TOLERANCE = 20;
        
        // Check interval for Stage 3
        // 阶段3的检查间隔
        const uint32_t STAGE_3_CHECK_INTERVAL_MS = 5000;  // Check every 5 seconds
        
        // Check if it's time to check positions and resend commands
        // 检查是否到了检查位置并重新发送命令的时间
        // First check: if last_command_time_stage3 is 0, execute immediately
        // 第一次检查：如果last_command_time_stage3为0，立即执行
        if (last_command_time_stage3 == 0 || (time_in_state - last_command_time_stage3) >= STAGE_3_CHECK_INTERVAL_MS) {
            last_command_time_stage3 = time_in_state;
            
            // Check if discharge position has changed
            // 检查下料电机位置是否已更新
            bool discharge_position_updated = (discharge_position_ != last_discharge_position_stage3);
            last_discharge_position_stage3 = discharge_position_;
            
            // Check if discharge is at target position
            // 检查下料电机是否到达目标位置
            bool discharge_at_target = (discharge_position_ >= (DISCHARGE_TARGET_POSITION - POSITION_TOLERANCE)) &&
                                      (discharge_position_ <= (DISCHARGE_TARGET_POSITION + POSITION_TOLERANCE));
            
            // Send discharge command if position not updated or not at target
            // 如果位置未更新或未到达目标，发送下料电机命令
            if (!discharge_position_updated || !discharge_at_target) {
                os::lowsyslog("[Stage 3] Attempting to send discharge command (pos: %ld, target: %ld, updated: %d, at_target: %d)\n", 
                             discharge_position_, DISCHARGE_TARGET_POSITION, discharge_position_updated, discharge_at_target);
                if (moveDischargeMotorToPosition(1)) {
                    os::lowsyslog("[Stage 3] Discharge command sent successfully (pos: %ld, target: %ld)\n", 
                                 discharge_position_, DISCHARGE_TARGET_POSITION);
                } else {
                    os::lowsyslog("[Stage 3] Discharge command failed (pos: %ld, target: %ld)\n", 
                                 discharge_position_, DISCHARGE_TARGET_POSITION);
                }
            } else {
                os::lowsyslog("[Stage 3] Discharge command skipped (pos: %ld, target: %ld, updated: %d, at_target: %d)\n", 
                             discharge_position_, DISCHARGE_TARGET_POSITION, discharge_position_updated, discharge_at_target);
            }
            
            // Check if discharge reached final target, move to Stage 4
            // 检查下料电机是否到达最终目标，移动到阶段4
            if (discharge_at_target) {
                os::lowsyslog("[Stage 3] Discharge reached final target!\n");
                os::lowsyslog("  Discharge: %ld (target: %ld +/- %ld)\n",
                             discharge_position_, DISCHARGE_TARGET_POSITION, POSITION_TOLERANCE);
                os::lowsyslog("[Stage 3] Moving to Stage 4\n");
                current_stage = STAGE_4;
                // Reset initialization flag for next time Stage 3 is entered
                // 重置初始化标志，以便下次进入阶段3时重新初始化
                stage3_initialized = false;
            }
        }
    }
    // Stage 4: Motor homing - Reset all motors to position 0
    // 阶段4：电机归零 - 将所有电机归零到位置0
    else if (current_stage == STAGE_4) {
        // Use the encapsulated motor homing function
        // 使用封装的电机归零函数
        const uint32_t STAGE_4_CHECK_INTERVAL_MS = 5000;  // Check every 5 seconds
        const int32_t POSITION_TOLERANCE = 20;
        
        bool homing_complete = performMotorHoming(time_in_state, STAGE_4_CHECK_INTERVAL_MS, POSITION_TOLERANCE);
        
        if (homing_complete) {
            os::lowsyslog("[Stage 4] Motor homing complete, moving to Stage 1\n");
            current_stage = STAGE_1;
        }
    }
    // Stage 5: Return to Stage 1
    // 阶段5：返回到阶段1
    else if (current_stage == STAGE_5) {
        static bool stage5_entered = false;
        if (!stage5_entered) {
            os::lowsyslog("[Stage 5] Entered, returning to Stage 1\n");
            stage5_entered = true;
        }
        // Reset and return to Stage 1
        // 重置并返回到阶段1
        last_command_time = time_in_state;
        current_stage = STAGE_1;
    }
}

// Test 3: Grating sensor test
// 测试3：光栅传感器测试
void DroneCabinetController::testGratingSensors()
{

}

// ============================================================================
// MAVLink Command Handlers
// MAVLink命令处理函数
// ============================================================================

// Handle OPEN_ROLLER_DOOR command (处理开卷帘门命令)
void DroneCabinetController::handleOpenRollerDoor()
{
    // 直接控制卷帘电机到“打开”位置
    // 这里复用已有的卷帘电机多位置控制接口，不经过 L2 状态机
    os::lowsyslog("[drone_cabinet] Command: OPEN_ROLLER_DOOR\n");

    // 根据当前项目的约定，position=1 用于驱动卷帘门打开
    // （在 REVERSE / RETRIEVE 流程里也是用 position=1 作为目标）
    if (!moveCurtainMotorToPosition(1)) {
        os::lowsyslog("[drone_cabinet] OPEN_ROLLER_DOOR failed: moveCurtainMotorToPosition(1) returned false\n");
    }
}

// Handle CLOSE_ROLLER_DOOR command (处理关卷帘门命令)
void DroneCabinetController::handleCloseRollerDoor()
{
    // 直接控制卷帘电机到“关闭/归零”位置
    // 同样复用基础的卷帘电机接口
    os::lowsyslog("[drone_cabinet] Command: CLOSE_ROLLER_DOOR\n");

    // position=0 对应 CMD1=0, CMD2=0，等价于收回卷帘门到基准位置
    if (!moveCurtainMotorToPosition(0)) {
        os::lowsyslog("[drone_cabinet] CLOSE_ROLLER_DOOR failed: moveCurtainMotorToPosition(0) returned false\n");
    }
}

// Handle OPEN_UPPER_CABINET command (处理开上柜门命令)
void DroneCabinetController::handleOpenUpperCabinet()
{
    // 触发式指令：立即设置高电平，脉冲完成由主循环检查
    setUpperDoorLockEnable(1);
    upper_door_lock_pulse_start_us_ = hrt_absolute_time();
    upper_door_lock_pulse_active_ = true;
    os::lowsyslog("[drone_cabinet] Command: OPEN_UPPER_CABINET - Lock pulse HIGH\n");
}

// Handle OPEN_MIDDLE_CABINET command (处理开中柜门命令)
void DroneCabinetController::handleOpenMiddleCabinet()
{
    // 触发式指令：立即设置高电平，脉冲完成由主循环检查
    setMiddleDoorLockEnable(1);
    middle_door_lock_pulse_start_us_ = hrt_absolute_time();
    middle_door_lock_pulse_active_ = true;
    os::lowsyslog("[drone_cabinet] Command: OPEN_MIDDLE_CABINET - Lock pulse HIGH\n");
}

// Handle OPEN_LOWER_CABINET command (处理开下柜门命令)
void DroneCabinetController::handleOpenLowerCabinet()
{
    // 触发式指令：立即设置高电平，脉冲完成由主循环检查
    setLowerDoorLockEnable(1);
    lower_door_lock_pulse_start_us_ = hrt_absolute_time();
    lower_door_lock_pulse_active_ = true;
    os::lowsyslog("[drone_cabinet] Command: OPEN_LOWER_CABINET - Lock pulse HIGH\n");
}

// Check door lock pulses and complete them after 100ms (检查门锁脉冲并在100ms后完成)
void DroneCabinetController::checkDoorLockPulses()
{
    const uint32_t PULSE_DURATION_MS = 100;  // 100ms脉冲宽度
    uint64_t current_time_us = hrt_absolute_time();
    
    // Check upper door lock pulse (检查上门锁脉冲)
    if (upper_door_lock_pulse_active_) {
        uint64_t elapsed_us = current_time_us - upper_door_lock_pulse_start_us_;
        uint32_t elapsed_ms = elapsed_us / 1000;
        
        if (elapsed_ms >= PULSE_DURATION_MS) {
            setUpperDoorLockEnable(0);
            upper_door_lock_pulse_active_ = false;
            os::lowsyslog("[drone_cabinet] Upper door lock pulse LOW (completed)\n");
        }
    }
    
    // Check middle door lock pulse (检查中门锁脉冲)
    if (middle_door_lock_pulse_active_) {
        uint64_t elapsed_us = current_time_us - middle_door_lock_pulse_start_us_;
        uint32_t elapsed_ms = elapsed_us / 1000;
        
        if (elapsed_ms >= PULSE_DURATION_MS) {
            setMiddleDoorLockEnable(0);
            middle_door_lock_pulse_active_ = false;
            os::lowsyslog("[drone_cabinet] Middle door lock pulse LOW (completed)\n");
        }
    }
    
    // Check lower door lock pulse (检查下门锁脉冲)
    if (lower_door_lock_pulse_active_) {
        uint64_t elapsed_us = current_time_us - lower_door_lock_pulse_start_us_;
        uint32_t elapsed_ms = elapsed_us / 1000;
        
        if (elapsed_ms >= PULSE_DURATION_MS) {
            setLowerDoorLockEnable(0);
            lower_door_lock_pulse_active_ = false;
            os::lowsyslog("[drone_cabinet] Lower door lock pulse LOW (completed)\n");
        }
    }
}

// Handle RELEASE_AIRCRAFT command (处理释放飞行器命令)
void DroneCabinetController::handleReleaseAircraft()
{
    // 直接控制XY轴电机回到初始位置（位置0）
    // 复用已有的XY轴电机多位置控制接口，不经过 L2 状态机
    os::lowsyslog("[drone_cabinet] Command: RELEASE_AIRCRAFT - Moving XY motors to initial position\n");

    // X轴电机回到初始位置（position=0）
    if (!moveXAxisToPosition(0)) {
        os::lowsyslog("[drone_cabinet] RELEASE_AIRCRAFT failed: moveXAxisToPosition(0) returned false\n");
    }

    // Y轴电机回到初始位置（position=0）
    if (!moveYAxisToPosition(0)) {
        os::lowsyslog("[drone_cabinet] RELEASE_AIRCRAFT failed: moveYAxisToPosition(0) returned false\n");
    }
}

// Handle RETRACT_AIRCRAFT command (处理收纳飞行器命令)
void DroneCabinetController::handleRetractAircraft()
{
    // 收到“收纳飞行器”指令时，启动一级状态机 DRONE_LANDED 流程，
    // 并从 Level2 的取/存货流程入口开始执行。
    os::lowsyslog("[drone_cabinet] Command: RETRACT_AIRCRAFT received, starting DRONE_LANDED flow\n");

    // 顶层状态切换到 DRONE_LANDED，由一级状态机驱动后续逻辑
    setLevel1State(Level1State::DRONE_LANDED);

    // 确保二级状态机从取货初始化开始运行
    // Ensure Level 2 state machine starts from retrieve/init flow
    changeLevel2State(Level2State::RETRIEVE_INIT);
}

// Handle OPEN_DISCHARGE_DOOR command (处理开下料门命令)
void DroneCabinetController::handleOpenDischargeDoor()
{
    // 直接控制下料电机到“打开/出料”位置
    // 复用已有的下料电机多位置控制接口，不经过 L2 状态机
    os::lowsyslog("[drone_cabinet] Command: OPEN_DISCHARGE_DOOR\n");

    // 在卸货流程中，下料电机通常使用 position=1 作为“打开/出料”目标
    if (!moveDischargeMotorToPosition(1)) {
        os::lowsyslog("[drone_cabinet] OPEN_DISCHARGE_DOOR failed: moveDischargeMotorToPosition(1) returned false\n");
    }
}

// Handle CLOSE_DISCHARGE_DOOR command (处理关下料门命令)
void DroneCabinetController::handleCloseDischargeDoor()
{
    // 直接控制下料电机回到“关闭/归零”位置
    os::lowsyslog("[drone_cabinet] Command: CLOSE_DISCHARGE_DOOR\n");

    // position=0 对应 CMD1=0, CMD2=0，相当于收回下料门到基准位置
    if (!moveDischargeMotorToPosition(0)) {
        os::lowsyslog("[drone_cabinet] CLOSE_DISCHARGE_DOOR failed: moveDischargeMotorToPosition(0) returned false\n");
    }
}

// Handle ADJUST_CARGO command (处理货物调整命令)
void DroneCabinetController::handleAdjustCargo()
{
    // TODO: 实现货物调整逻辑
}

// ============================================================================
// GPIO Control Functions
// GPIO控制函数
// ============================================================================

// Set guide LED state
// 设置引导灯状态
void DroneCabinetController::setGuideLED(uint8_t value)
{
    if (value) {
        // Turn ON guide LED
        palSetPad(GUIDE_LED_PORT, GUIDE_LED_PIN);
        // os::lowsyslog("[Guide LED] ON\n");
    } else {
        // Turn OFF guide LED
        palClearPad(GUIDE_LED_PORT, GUIDE_LED_PIN);
        // os::lowsyslog("[Guide LED] OFF\n");
    }
}

// Set upper door lock enable pin state
// 设置上门锁使能引脚状态
void DroneCabinetController::setUpperDoorLockEnable(uint8_t value)
{
    if (value) {
        // Turn ON upper door lock enable
        palSetPad(UPPER_DOOR_LOCK_ENABLE_PORT, UPPER_DOOR_LOCK_ENABLE_PIN);
        // os::lowsyslog("[Upper Door Lock Enable] ON\n");
    } else {
        // Turn OFF upper door lock enable
        palClearPad(UPPER_DOOR_LOCK_ENABLE_PORT, UPPER_DOOR_LOCK_ENABLE_PIN);
        // os::lowsyslog("[Upper Door Lock Enable] OFF\n");
    }
}

// Set middle door lock enable pin state
// 设置中门锁使能引脚状态
void DroneCabinetController::setMiddleDoorLockEnable(uint8_t value)
{
    if (value) {
        // Turn ON middle door lock enable
        palSetPad(MIDDLE_DOOR_LOCK_ENABLE_PORT, MIDDLE_DOOR_LOCK_ENABLE_PIN);
        // os::lowsyslog("[Middle Door Lock Enable] ON\n");
    } else {
        // Turn OFF middle door lock enable
        palClearPad(MIDDLE_DOOR_LOCK_ENABLE_PORT, MIDDLE_DOOR_LOCK_ENABLE_PIN);
        // os::lowsyslog("[Middle Door Lock Enable] OFF\n");
    }
}

// Set lower door lock enable pin state
// 设置下门锁使能引脚状态
void DroneCabinetController::setLowerDoorLockEnable(uint8_t value)
{
    if (value) {
        // Turn ON lower door lock enable
        palSetPad(LOWER_DOOR_LOCK_ENABLE_PORT, LOWER_DOOR_LOCK_ENABLE_PIN);
        // os::lowsyslog("[Lower Door Lock Enable] ON\n");
    } else {
        // Turn OFF lower door lock enable
        palClearPad(LOWER_DOOR_LOCK_ENABLE_PORT, LOWER_DOOR_LOCK_ENABLE_PIN);
        // os::lowsyslog("[Lower Door Lock Enable] OFF\n");
    }
}

// ============================================================================
// Global Functions
// ============================================================================

void init()
{
    os::lowsyslog("[drone_cabinet] Starting controller thread\n");
    (void)controller_thread.start(NORMALPRIO);
}

void stop()
{
    os::lowsyslog("[drone_cabinet] Stopping controller thread\n");
    controller_thread.stop();
}

} // namespace drone_cabinet_controller



