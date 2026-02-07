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

// Description: This file implements the drone cabinet controller system
// which manages drone landing, cargo retrieval and storage operations

#pragma once

#include "zubax_chibios/sys/sys.hpp"
#define STM32F407xx

#include <ch.hpp>
#include <hal.h>
#include <cstdint>
#include <cstring>  // For memset in ModbusCommand constructor

// Include MAVLink types for member variables
// 包含MAVLink类型定义用于成员变量
extern "C" {
#include "../mavlink/mavlink_types.h"
}

namespace drone_cabinet_controller
{

// ============================================================================
// Test Mode Configuration
// ============================================================================
// Uncomment the following line to enable TEST_MODE
// 取消注释以下行以启用测试模式
// #define TEST_MODE

// ============================================================================
// GPIO Pin Definitions - Limit Switches and Grating Sensors
// ============================================================================

// X-axis motor limit switches
#define X_AXIS_LIMIT_START_PORT     GPIOD
#define X_AXIS_LIMIT_START_PIN      GPIOD_PIN0
#define X_AXIS_LIMIT_END_PORT       GPIOE
#define X_AXIS_LIMIT_END_PIN        GPIOE_PIN12

// Y-axis motor limit switches
#define Y_AXIS_LIMIT_START_PORT     GPIOE
#define Y_AXIS_LIMIT_START_PIN      GPIOE_PIN14
#define Y_AXIS_LIMIT_END_PORT       GPIOE
#define Y_AXIS_LIMIT_END_PIN        GPIOE_PIN15

// Grating sensors (active low)
#define GRATING_UPPER_PORT          GPIOB
#define GRATING_UPPER_PIN           GPIOB_PIN0      // PB0
#define GRATING_MIDDLE_PORT         GPIOA
#define GRATING_MIDDLE_PIN          15U             // PA15 (修改)
#define GRATING_LOWER_PORT          GPIOA
#define GRATING_LOWER_PIN           8U              // PA8

// Grating signal logic level (active low = 0, active high = 1)
#define GRATING_ACTIVE_LEVEL        PAL_LOW

// Emergency stop button pin (PE15 急停按钮引脚)
#define EMERGENCY_STOP_PORT         GPIOE
#define EMERGENCY_STOP_PIN          GPIOE_PIN15    // PE15 - 急停按钮

// Upper cabinet door status pins (上层货门状态引脚)
#define UPPER_DOOR_OPEN_PORT        GPIOE
#define UPPER_DOOR_OPEN_PIN         GPIOE_PIN6      // PE6 - 开门引脚
#define UPPER_DOOR_CLOSE_PORT       GPIOC
#define UPPER_DOOR_CLOSE_PIN        GPIOC_PIN13    // PC13 - 关门引脚

// Middle cabinet door status pins (中层货门状态引脚)
#define MIDDLE_DOOR_OPEN_PORT       GPIOE
#define MIDDLE_DOOR_OPEN_PIN        GPIOE_PIN5      // PE5 - 中层开门引脚
#define MIDDLE_DOOR_CLOSE_PORT      GPIOE
#define MIDDLE_DOOR_CLOSE_PIN       GPIOE_PIN4      // PE4 - 中层关门引脚

// Guide LED control pin (PD5 引导灯控制引脚)
#define GUIDE_LED_PORT              GPIOD
#define GUIDE_LED_PIN               5U              // PD5 - 引导灯

// Upper door lock enable pin (PE9 上门锁使能引脚)
#define UPPER_DOOR_LOCK_ENABLE_PORT GPIOE
#define UPPER_DOOR_LOCK_ENABLE_PIN  9U              // PE9 - 上门锁使能

// Middle door lock enable pin (PE11 中门锁使能引脚)
#define MIDDLE_DOOR_LOCK_ENABLE_PORT GPIOE
#define MIDDLE_DOOR_LOCK_ENABLE_PIN  11U              // PE11 - 中门锁使能

// Lower door lock enable pin (PE13 下门锁使能引脚)
#define LOWER_DOOR_LOCK_ENABLE_PORT GPIOE
#define LOWER_DOOR_LOCK_ENABLE_PIN  13U              // PE13 - 下门锁使能

// Serial port definitions
#define SERIAL_PORT_XY_CONTROL      &SD6  // UART6 for XY axis control
#define SERIAL_PORT_DOOR_CONTROL    &SD3  // UART3 for door control and weather station (shared Modbus bus)
// UART2 is used for MAVLink telemetry output
#define SERIAL_PORT_MAVLINK         &SD2  // UART2 for MAVLink telemetry
// UART4 is used for metal keypad input
#define SERIAL_PORT_KEYPAD          &SD4  // UART4 for metal keypad (9600 baud)
// UART5 is used for general serial data reading
#define SERIAL_PORT_UART5           &SD5  // UART5 for serial data (115200 baud)

// Metal keypad key codes (metal keypad scan codes -> logical keys)
enum class MetalKeypadKey : uint8_t
{
    NONE = 0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_0,
    KEY_STAR,   // '*'
    KEY_HASH    // '#'
};


// ============================================================================
// UART3 Modbus Command Queue Configuration
// ============================================================================
// UART3 is shared by multiple Modbus devices (door controller + weather station)
// All commands must be queued and sent at 100ms intervals
// 串口3由多个Modbus设备共享（门控制器 + 气象站）
// 所有命令必须入队并以100ms间隔发送

#define MODBUS_CMD_QUEUE_SIZE       64      // Maximum queue size (队列最大容量，测试模式需要更大)
#define MODBUS_MAX_DATA_LEN         32      // Maximum Modbus frame data length (最大帧数据长度)
#define MODBUS_SEND_INTERVAL_MS     100     // Send interval in milliseconds (发送间隔)
#define MODBUS_RESPONSE_TIMEOUT_MS  120     // Wait time for device response (等待设备响应时间) - 120ms per attempt

// UART6 XY Axis Configuration (串口6 XY轴配置)
#define XY_MAX_RESPONSE_LEN         32      // Maximum XY response length (最大XY响应长度)
#define XY_CMD_QUEUE_SIZE           64      // XY command queue size (XY命令队列大小)
#define XY_MAX_CMD_LEN              16      // Maximum XY command length (最大XY命令长度)
#define XY_SEND_INTERVAL_MS         100     // Send interval in milliseconds (发送间隔100ms)

// Modbus device addresses (设备地址)
#define MODBUS_ADDR_DOOR_UPPER      0x02    // Upper/Middle/Unload door controller (上中下门控制器)
#define MODBUS_ADDR_WEATHER_STATION 0xFF    // Weather station (气象站)
#define MODBUS_ADDR_LIGHT_SENSOR    0x01    // Light intensity sensor (光照强度传感器)

// Motor device addresses (电机从机地址)
#define MOTOR_ADDR_CURTAIN          0x01    // Curtain motor (卷帘电机)
#define MOTOR_ADDR_DISCHARGE        0x02    // Discharge motor (下料电机)
#define MOTOR_ADDR_X_AXIS           0x03    // X-axis motor (X轴电机)
#define MOTOR_ADDR_Y_AXIS           0x04    // Y-axis motor (Y轴电机)

// Modbus function codes (功能码)
#define MODBUS_FUNC_READ_HOLDING    0x03    // Read holding registers (读保持寄存器)
#define MODBUS_FUNC_WRITE_SINGLE    0x06    // Write single register (写单个寄存器)

// Door control register addresses (门控制寄存器地址)
#define DOOR_REG_UPPER_CLOSE        0x0000  // Upper door close register (上层门关门寄存器)
#define DOOR_REG_UPPER_OPEN         0x0001  // Upper door open register (上层门开门寄存器)
#define DOOR_REG_MIDDLE_CLOSE       0x0002  // Middle door close register (中层门关门寄存器)
#define DOOR_REG_MIDDLE_OPEN        0x0003  // Middle door open register (中层门开门寄存器)
#define DOOR_REG_UNLOAD_CLOSE       0x0004  // Unload door close register (下料门关门寄存器)
#define DOOR_REG_UNLOAD_OPEN        0x0005  // Unload door open register (下料门开门寄存器)

// Door control data values (门控制数据值)
#define DOOR_DATA_ACTION            0x0001  // Start action (开始动作)
#define DOOR_DATA_STOP              0x0000  // Stop action (停止动作)

// Weather station query parameters (气象站查询参数)
#define WEATHER_REG_START           0x0009  // Start register address (起始寄存器地址)
#define WEATHER_REG_COUNT           0x0005  // Number of registers to read (读取寄存器数量)

// Light sensor query parameters (光照传感器查询参数)
#define LIGHT_REG_START             0x0007  // Start register address (起始寄存器地址)
#define LIGHT_REG_COUNT             0x0002  // Number of registers to read (读取寄存器数量)

// ============================================================================
// Cabinet Structure (货柜结构)
// ============================================================================
// 三层货柜，从上到下：
// - 上层（Upper）：有门控制
// - 中层（Middle）：有门控制
// - 下层（Lower）：无门（开放式）
// 
// 货物存储流程：
// 存储到上层：打开上层门 → 货物进入上层 → 关闭上层门
// 存储到中层：打开上层门 → 货物穿过上层进入中层 → 关闭上层门
// 存储到下层：打开上层门 → 打开中层门 → 货物穿过上层和中层落入下层 → 关闭中层和上层门

// Door control commands
#define DOOR_CMD_CLOSE              1234  // 关门命令
#define DOOR_CMD_OPEN               5678  // 开门命令
#define DOOR_CMD_SIZE               2     // 2 bytes for uint16_t
#define DOOR_OPERATION_TIME         27000 // 门从完全开到完全关的时间 (30秒)

// Legacy test command (deprecated, use DOOR_CMD_CLOSE/OPEN instead)
#define TEST_CMD_DATA               1234
#define TEST_CMD_SIZE               2

// Timeout definitions (milliseconds)
#define TIMEOUT_MOTOR_MOVEMENT      30000  // 30 seconds for motor movement
#define TIMEOUT_DOOR_OPERATION      31000  // 31 seconds for door operation (30s + 1s margin)
#define TIMEOUT_GRATING_CHECK       5000   // 5 seconds for grating check
#define TIMEOUT_STATE_GENERAL       60000  // 60 seconds general timeout

// ============================================================================
// State Machine Definitions
// ============================================================================

// Level 1 State Machine: Drone-Cabinet Interaction
enum class Level1State : uint8_t {
    IDLE = 0,
    DRONE_BINDING,              // Reserved: drone binding process
    CABINET_SPACE_CHECK,        // Reserved: check if cabinet has empty space
    DRONE_LANDING,              // Reserved: drone landing process
    DRONE_LANDED,               // Drone has completed landing, start Level 2
    ERROR
};

// Level 2 State Machine: Cargo Storage Operations
enum class Level2State : uint8_t {
    IDLE = 0,
    // 步骤0: 门初始化（上电后首次运行）
    DOOR_INIT,                  // 关闭所有门以建立已知位置（12秒）
    // 步骤1: 取回带有货物的无人机
    RETRIEVE_INIT,              // 初始化取回流程
    RETRIEVE_XY_TO_START,       // 移动XY轴到起始位置
    RETRIEVE_XY_TO_END,         // 移动XY轴到终点位置，带上货物
    
    // 步骤2: 卸载货物
    UNLOAD_OPEN_DOOR,           // 打开卸载门
    UNLOAD_WAIT_CARGO,          // 等待货物掉落
    
    // 步骤3: 将货物存储到货柜
    STORE_CHECK_UPPER,          // 检查上层货柜光栅
    STORE_CHECK_MIDDLE,         // 检查中层货柜光栅
    STORE_CHECK_LOWER,          // 检查下层货柜光栅
    STORE_OPEN_UPPER_DOOR,      // 打开上层货柜门（实际控制门）
    STORE_OPEN_MIDDLE_DOOR,     // 打开中层货柜门（实际控制门）
    STORE_OPEN_LOWER_DOOR,      // 保留状态（下层无门，仅用于逻辑兼容）
    STORE_WAIT_UPPER,           // 等待货物进入上层货柜
    STORE_WAIT_MIDDLE,          // 等待货物进入中层货柜
    STORE_WAIT_LOWER,           // 等待货物进入下层货柜
    STORE_CLOSE_DOOR,           // 关闭当前货柜门
    
    COMPLETED,                  // 存储流程完成
    ERROR
};

// Level 3 State Machine: User Retrieval Operations (Reserved)
enum class Level3State : uint8_t {
    IDLE = 0,
    SELECT_CABINET,             // Reserved: user selects which cabinet
    OPEN_SELECTED_DOOR,         // Reserved: open selected cabinet door
    WAIT_USER_RETRIEVE,         // Reserved: wait for user to take cargo
    CLOSE_SELECTED_DOOR,        // Reserved: close cabinet door
    COMPLETED,                  // Reserved: retrieval completed
    ERROR
};

// ============================================================================
// Helper Functions and Utilities
// ============================================================================

// GPIO reading functions
inline bool readXAxisStartLimit() {
    return palReadPad(X_AXIS_LIMIT_START_PORT, X_AXIS_LIMIT_START_PIN) == PAL_LOW;
}

inline bool readXAxisEndLimit() {
    return palReadPad(X_AXIS_LIMIT_END_PORT, X_AXIS_LIMIT_END_PIN) == PAL_LOW;
}

inline bool readYAxisStartLimit() {
    return palReadPad(Y_AXIS_LIMIT_START_PORT, Y_AXIS_LIMIT_START_PIN) == PAL_LOW;
}

inline bool readYAxisEndLimit() {
    return palReadPad(Y_AXIS_LIMIT_END_PORT, Y_AXIS_LIMIT_END_PIN) == PAL_LOW;
}

inline bool readGratingUpper() {
    return palReadPad(GRATING_UPPER_PORT, GRATING_UPPER_PIN) == GRATING_ACTIVE_LEVEL;
}

inline bool readGratingMiddle() {
    return palReadPad(GRATING_MIDDLE_PORT, GRATING_MIDDLE_PIN) == GRATING_ACTIVE_LEVEL;
}

inline bool readGratingLower() {
    return palReadPad(GRATING_LOWER_PORT, GRATING_LOWER_PIN) == GRATING_ACTIVE_LEVEL;
}

// Emergency stop button reading function (急停按钮读取函数)
inline uint8_t readEmergencyStopPin() {
    return palReadPad(EMERGENCY_STOP_PORT, EMERGENCY_STOP_PIN);
}

// Upper cabinet door status reading functions (上层货门状态读取函数)
inline uint8_t readUpperDoorOpenPin() {
    return palReadPad(UPPER_DOOR_OPEN_PORT, UPPER_DOOR_OPEN_PIN);
}

inline uint8_t readUpperDoorClosePin() {
    return palReadPad(UPPER_DOOR_CLOSE_PORT, UPPER_DOOR_CLOSE_PIN);
}

// Middle cabinet door status reading functions (中层货门状态读取函数)
inline uint8_t readMiddleDoorOpenPin() {
    return palReadPad(MIDDLE_DOOR_OPEN_PORT, MIDDLE_DOOR_OPEN_PIN);
}

inline uint8_t readMiddleDoorClosePin() {
    return palReadPad(MIDDLE_DOOR_CLOSE_PORT, MIDDLE_DOOR_CLOSE_PIN);
}

// ============================================================================
// Modbus Command Queue Structures
// ============================================================================

// Modbus command structure for queue
// Modbus命令结构体（用于队列）
struct ModbusCommand {
    uint8_t device_addr;                    // Device address (设备地址)
    uint8_t data[MODBUS_MAX_DATA_LEN];      // Command data without CRC (命令数据，不含CRC)
    uint16_t data_len;                      // Data length (数据长度)
    bool expect_response;                   // Whether to expect a response (是否期待响应)
    const char* debug_label;                // Debug label for logging (调试标签)
    
    ModbusCommand() 
        : device_addr(0)
        , data_len(0)
        , expect_response(true)
        , debug_label(nullptr)
    {
        memset(data, 0, sizeof(data));
    }
};

// Circular queue for Modbus commands
// Modbus命令循环队列
class ModbusCommandQueue {
public:
    ModbusCommandQueue() 
        : head_(0)
        , tail_(0)
        , count_(0)
    {}
    
    // Enqueue a command (入队)
    bool enqueue(const ModbusCommand& cmd) {
        if (count_ >= MODBUS_CMD_QUEUE_SIZE) {
            return false;  // Queue full (队列满)
        }
        
        queue_[tail_] = cmd;
        tail_ = (tail_ + 1) % MODBUS_CMD_QUEUE_SIZE;
        count_++;
        return true;
    }
    
    // Dequeue a command (出队)
    bool dequeue(ModbusCommand& cmd) {
        if (count_ == 0) {
            return false;  // Queue empty (队列空)
        }
        
        cmd = queue_[head_];
        head_ = (head_ + 1) % MODBUS_CMD_QUEUE_SIZE;
        count_--;
        return true;
    }
    
    // Check if queue is empty (检查队列是否为空)
    bool isEmpty() const {
        return count_ == 0;
    }
    
    // Check if queue is full (检查队列是否满)
    bool isFull() const {
        return count_ >= MODBUS_CMD_QUEUE_SIZE;
    }
    
    // Get current queue size (获取当前队列大小)
    uint16_t size() const {
        return count_;
    }
    
    // Clear queue (清空队列)
    void clear() {
        head_ = 0;
        tail_ = 0;
        count_ = 0;
    }
    
private:
    ModbusCommand queue_[MODBUS_CMD_QUEUE_SIZE];
    uint16_t head_;     // Queue head index (队列头索引)
    uint16_t tail_;     // Queue tail index (队列尾索引)
    uint16_t count_;    // Current number of items (当前元素数量)
};

// ============================================================================
// Weather Station Data Structure
// ============================================================================

// Weather station data parsed from Modbus response
// 气象站数据（从Modbus响应中解析）
struct WeatherStationData {
    float temperature_celsius;      // Temperature in °C (温度，单位°C)
    float humidity_percent;         // Relative humidity in % (相对湿度，单位%)
    float pressure_hpa;             // Atmospheric pressure in hPa (气压，单位hPa)
    float wind_speed_ms;            // Wind speed in m/s (风速，单位m/s)
    float wind_direction_degrees;   // Wind direction in degrees (风向，单位度)
    bool data_valid;                // Data validity flag (数据有效性标志)
    uint64_t last_update_time_us;   // Last update timestamp (上次更新时间戳)
    
    WeatherStationData() 
        : temperature_celsius(0.0f)
        , humidity_percent(0.0f)
        , pressure_hpa(0.0f)
        , wind_speed_ms(0.0f)
        , wind_direction_degrees(0.0f)
        , data_valid(false)
        , last_update_time_us(0)
    {}
};

// Light sensor data structure
// 光照传感器数据结构
struct LightSensorData {
    uint32_t illuminance_lux;       // Light intensity in Lux (光照强度，单位Lux)
    bool data_valid;                // Data validity flag (数据有效性标志)
    uint64_t last_update_time_us;   // Last update timestamp (上次更新时间戳)
    
    LightSensorData()
        : illuminance_lux(0)
        , data_valid(false)
        , last_update_time_us(0)
    {}
};

// Cabinet information structure
// 柜子信息数据结构
struct CabinetInfo {
    bool grating_status;            // Grating sensor status (光栅状态: true=有货物, false=无货物)
    int32_t password;                // Cabinet password (柜子密码)
    
    CabinetInfo()
        : grating_status(false)
        , password(0)
    {}
};

// ============================================================================
// Main Controller Class
// ============================================================================

class DroneCabinetController {
public:
    DroneCabinetController();
    ~DroneCabinetController() = default;

    // Initialize the controller
    void init();
    
    // Main update function (called periodically)
    void update();
    
    // Manual state control for testing/debugging
    void setLevel1State(Level1State state);
    void setLevel2State(Level2State state);
    
    // Get current states
    Level1State getLevel1State() const { return level1_state_; }
    Level2State getLevel2State() const { return level2_state_; }
    Level3State getLevel3State() const { return level3_state_; }
    
    // Get state timing information
    uint32_t getTimeInCurrentState() const;
    
    // Debug functions
    void printStatus();
    void debugPrintModbusCRC(const uint8_t* data, uint16_t length, const char* label = nullptr);
    
    // Weather station functions
    // 气象站功能函数
    void queryWeatherStation();                         // Query weather station data (查询气象站数据)
    bool parseWeatherStationResponse(const uint8_t* response, uint16_t length);  // Parse response (解析响应)
    const WeatherStationData& getWeatherData() const { return weather_data_; }   // Get weather data (获取气象数据)
    
    // Light sensor functions
    // 光照传感器功能函数
    void queryLightSensor();                            // Query light sensor data (查询光照传感器数据)
    bool parseLightSensorResponse(const uint8_t* response, uint16_t length);  // Parse response (解析响应)
    const LightSensorData& getLightData() const { return light_data_; }       // Get light data (获取光照数据)
    
    // Metal keypad functions (UART4)
    // 金属键盘功能（串口4）
    void readKeypadData();                              // High-frequency keypad data reading (高频读取键盘数据)
    MetalKeypadKey getLastKeypadKey() const { return last_keypad_key_; }  // 获取最新一次按键
    
    // UART5 serial data reading functions (串口5数据读取功能)
    void readUart5Data();                               // High-frequency UART5 data reading (高频读取串口5数据)
    
    // Pickup code input functions (取货码输入功能)
    // 取货码输入功能
    void processKeypadInput();                          // Process keypad input for pickup code (处理键盘输入用于取货码)
    bool isPickupCodeReady() const { return pickup_code_ready_; }  // Check if pickup code is confirmed (检查取货码是否已确认)
    void clearPickupCode();                             // Clear pickup code buffer (清除取货码缓冲区)
    const char* getPickupCode() const { return pickup_code_buffer_; }  // Get current pickup code (获取当前取货码)
    uint8_t getPickupCodeLength() const { return pickup_code_length_; }  // Get pickup code length (获取取货码长度)
    int8_t checkAndClearPassword(const char* code_str, uint8_t code_length);  // Check if pickup code matches any cabinet password and clear it, returns cabinet index (0=upper, 1=middle, 2=lower) or -1 if no match (检查取货码是否匹配任一柜子密码并清空，返回柜子索引或-1)
    
    // Test mode functions
    // 测试模式函数
    void testDoorControl();                             // Test door control (测试货柜门控制)
    void testDoorCloseOnly();                            // Send door close command only (仅发送关门指令)
    void testXYAxisControl();                           // Test XY axis control (测试XY轴控制)
    void testGratingSensors();                          // Test grating sensors (测试光栅传感器)
    
    // GPIO control functions
    // GPIO控制函数
    void setGuideLED(uint8_t value);                    // Set guide LED (1=ON, 0=OFF) (设置引导灯)
    void setUpperDoorLockEnable(uint8_t value);         // Set upper door lock enable (1=ON, 0=OFF) (设置上门锁使能)
    void setMiddleDoorLockEnable(uint8_t value);        // Set middle door lock enable (1=ON, 0=OFF) (设置中门锁使能)
    void setLowerDoorLockEnable(uint8_t value);         // Set lower door lock enable (1=ON, 0=OFF) (设置下门锁使能)

private:
    // State machine variables
    Level1State level1_state_;
    Level2State level2_state_;
    Level3State level3_state_;
    
    uint64_t state_enter_time_us_;  // Time when current state was entered (microseconds)
    
    // Current cabinet being processed (0=upper, 1=middle, 2=lower)
    uint8_t current_cabinet_index_;
    
    // Grating sensor cached states (updated every 500ms)
    bool grating_upper_cached_;
    bool grating_middle_cached_;
    bool grating_lower_cached_;
    uint64_t last_grating_update_time_us_;  // Last time grating sensors were read
    
    // Upper cabinet door pin status tracking (上层货门引脚状态跟踪)
    uint8_t upper_door_open_pin_last_state_;   // Last state of open pin (PE6) (开门引脚上次状态)
    uint8_t upper_door_close_pin_last_state_;  // Last state of close pin (PC13) (关门引脚上次状态)
    uint32_t upper_door_open_toggle_count_;    // Toggle count for open pin (开门引脚反转计数)
    uint32_t upper_door_close_toggle_count_;   // Toggle count for close pin (关门引脚反转计数)
    
    // Middle cabinet door pin status tracking (中层货门引脚状态跟踪)
    uint8_t middle_door_open_pin_last_state_;   // Last state of open pin (PE5) (开门引脚上次状态)
    uint8_t middle_door_close_pin_last_state_;  // Last state of close pin (PE4) (关门引脚上次状态)
    uint32_t middle_door_open_toggle_count_;    // Toggle count for open pin (开门引脚反转计数)
    uint32_t middle_door_close_toggle_count_;   // Toggle count for close pin (关门引脚反转计数)
    
    // Modbus command queue for UART3 (shared bus for door + weather station)
    // UART3 Modbus命令队列（门控制 + 气象站共享总线）
    ModbusCommandQueue modbus_queue_;
    uint64_t last_modbus_send_time_us_;     // Last time a Modbus command was sent (上次发送命令的时间)
    uint8_t response_buffer_[MODBUS_MAX_DATA_LEN];  // Buffer for storing device response (设备响应缓冲区)
    uint16_t response_len_;                 // Length of received response (接收到的响应长度)
    
    // XY axis response buffer for UART6
    // UART6 XY轴响应缓冲区
    uint8_t xy_response_buffer_[XY_MAX_RESPONSE_LEN];  // Buffer for storing XY motor response (XY电机响应缓冲区)
    uint16_t xy_response_len_;              // Length of received XY response (接收到的XY响应长度)
    
    // XY axis command queue for UART6 (simple circular buffer)
    // UART6 XY轴命令队列（简单循环缓冲区）
    uint8_t xy_cmd_queue_[XY_CMD_QUEUE_SIZE][XY_MAX_CMD_LEN];  // Command queue (命令队列)
    uint8_t xy_cmd_len_[XY_CMD_QUEUE_SIZE];     // Length of each command (每个命令的长度)
    uint16_t xy_queue_head_;                    // Queue head index (队列头索引)
    uint16_t xy_queue_tail_;                    // Queue tail index (队列尾索引)
    uint16_t xy_queue_count_;                   // Current number of commands (当前命令数量)
    uint64_t last_xy_send_time_us_;             // Last time an XY command was sent (上次发送XY命令的时间)
    
    // Weather station data
    // 气象站数据
    WeatherStationData weather_data_;       // Parsed weather data (解析后的气象数据)
    
    // Light sensor data
    // 光照传感器数据
    LightSensorData light_data_;            // Parsed light sensor data (解析后的光照数据)
    
    // Metal keypad state (metal keypad via UART4)
    // 金属键盘状态（串口4）
    MetalKeypadKey last_keypad_key_;        // Last decoded keypad key (最近一次解析到的按键)
    
    // Pickup code input state (取货码输入状态)
    // 取货码输入状态
    static const uint8_t PICKUP_CODE_MAX_LEN = 16;  // Maximum pickup code length (最大取货码长度)
    char pickup_code_buffer_[PICKUP_CODE_MAX_LEN + 1];  // Pickup code input buffer (取货码输入缓冲区)
    uint8_t pickup_code_length_;            // Current pickup code length (当前取货码长度)
    bool pickup_code_ready_;                // Flag indicating pickup code is confirmed (取货码已确认标志)
    
    // MAVLink message parsing state (MAVLink消息解析状态)
    // MAVLink消息解析状态
    mavlink_message_t mavlink_rx_msg_;     // Received MAVLink message (接收到的MAVLink消息)
    mavlink_status_t mavlink_rx_status_;   // MAVLink parsing status (MAVLink解析状态)
    
    // Motor position data (电机位置数据)
    int32_t x_axis_position_;               // X-axis motor position (X轴电机位置)
    int32_t y_axis_position_;               // Y-axis motor position (Y轴电机位置)
    int32_t curtain_position_;              // Curtain motor position (卷帘电机位置)
    int32_t discharge_position_;            // Discharge motor position (下料电机位置)
    uint64_t last_position_update_time_us_; // Last time position was updated (上次位置更新时间)
    
    // Motor homing state (电机归零状态)
    bool motor_homing_initialized_;         // Whether motor homing has been initialized (电机归零是否已初始化)
    int32_t last_curtain_position_homing_;  // Last curtain position during homing (归零过程中的上次卷帘位置)
    int32_t last_x_axis_position_homing_;  // Last X-axis position during homing (归零过程中的上次X轴位置)
    int32_t last_y_axis_position_homing_;  // Last Y-axis position during homing (归零过程中的上次Y轴位置)
    int32_t last_discharge_position_homing_; // Last discharge position during homing (归零过程中的上次下料位置)
    uint32_t last_homing_command_time_ms_; // Last time homing command was sent (上次发送归零命令的时间)
    
    // Door lock pulse control state (门锁脉冲控制状态)
    bool upper_door_lock_pulse_active_;    // Whether upper door lock pulse is active (上门锁脉冲是否激活)
    bool middle_door_lock_pulse_active_;   // Whether middle door lock pulse is active (中门锁脉冲是否激活)
    bool lower_door_lock_pulse_active_;   // Whether lower door lock pulse is active (下门锁脉冲是否激活)
    uint64_t upper_door_lock_pulse_start_us_;  // Upper door lock pulse start time (上门锁脉冲开始时间)
    uint64_t middle_door_lock_pulse_start_us_; // Middle door lock pulse start time (中门锁脉冲开始时间)
    uint64_t lower_door_lock_pulse_start_us_;  // Lower door lock pulse start time (下门锁脉冲开始时间)
    
    // Cabinet information array (柜子信息数组)
    // Index 0 = upper cabinet (上层柜子), 1 = middle cabinet (中层柜子), 2 = lower cabinet (下层柜子)
    CabinetInfo cabinet_info_[3];          // Array to store grating status and password for three cabinets (保存三个柜子的光栅状态和密码的数组)
    
    // Level 1 state machine handlers
    void handleLevel1Idle();
    void handleLevel1DroneLanded();
    
    // Level 2 state machine handlers
    void handleLevel2DoorInit();
    void handleLevel2RetrieveInit();
    void handleLevel2RetrieveXYToStart();
    void handleLevel2RetrieveXYToEnd();
    void handleLevel2UnloadOpenDoor();
    void handleLevel2UnloadWaitCargo();
    void handleLevel2StoreCheckUpper();
    void handleLevel2StoreCheckMiddle();
    void handleLevel2StoreCheckLower();
    void handleLevel2StoreOpenDoor(uint8_t cabinet_index);
    void handleLevel2StoreOpenUpperDoor();
    void handleLevel2StoreWaitCargo(uint8_t cabinet_index);
    void handleLevel2StoreCloseDoor();
    void handleLevel2Completed();
    
    // Helper functions
    void sendXYControlCommand(uint16_t data);
    void sendDoorControlCommand(uint16_t data);  // 已弃用，使用Modbus门控制函数
    bool checkXYAtStart();
    bool checkXYAtEnd();
    bool checkTimeout(uint32_t timeout_ms);
    void changeLevel2State(Level2State new_state);
    void resetStateTimer();
    
    // Grating sensor periodic update (called every 500ms in update())
    void updateGratingSensors();
    
    // Door lock pulse completion check (called periodically in update())
    void checkDoorLockPulses();
    
    // Modbus command queue management functions (UART3)
    // Modbus命令队列管理函数（串口3）
    bool enqueueModbusCommand(const ModbusCommand& cmd);  // Enqueue a Modbus command (命令入队)
    void processModbusQueue();                            // Process queue and send commands (处理队列并发送命令)
    void readModbusData();                                // High-frequency read function (高频读取函数)
    bool readModbusResponse(uint8_t* buffer, uint16_t max_len, uint16_t& actual_len);  // Read device response (读取设备响应)
    bool processWeatherStationByte(uint8_t byte, uint8_t* buffer, uint16_t max_len, uint16_t& rx_len);  // Process single byte state machine (单字节处理状态机)
    
    // XY axis data reading functions (UART6)
    // XY轴数据读取函数（串口6）
    void readXYData();                                    // High-frequency read function for UART6 (高频读取UART6函数)
    bool readXYResponse(uint8_t* buffer, uint16_t max_len, uint16_t& actual_len);  // Read XY motor response (读取XY电机响应)
    void parseMotorPositionResponse(uint8_t* buffer, uint16_t length);  // Parse motor position from response (解析电机位置反馈)
    
    // MAVLink data reading and parsing functions (UART2)
    // MAVLink数据读取和解析函数（串口2）
    void readMavlinkData();                               // High-frequency read function for MAVLink (高频读取MAVLink函数)
    void handleMavlinkMessage(const mavlink_message_t* msg);  // Handle parsed MAVLink message (处理解析后的MAVLink消息)
    void jumpToBootloader();                              // Jump to bootloader for firmware upgrade (跳转到bootloader进行固件升级)
    
    // MAVLink command handlers (MAVLink命令处理函数)
    void handleOpenRollerDoor();          // Handle OPEN_ROLLER_DOOR command (处理开卷帘门命令)
    void handleCloseRollerDoor();         // Handle CLOSE_ROLLER_DOOR command (处理关卷帘门命令)
    void handleOpenUpperCabinet();        // Handle OPEN_UPPER_CABINET command (处理开上柜门命令)
    void handleOpenMiddleCabinet();       // Handle OPEN_MIDDLE_CABINET command (处理开中柜门命令)
    void handleOpenLowerCabinet();        // Handle OPEN_LOWER_CABINET command (处理开下柜门命令)
    void handleReleaseAircraft();         // Handle RELEASE_AIRCRAFT command (处理释放飞行器命令)
    void handleRetractAircraft();         // Handle RETRACT_AIRCRAFT command (处理收纳飞行器命令)
    void handleOpenDischargeDoor();       // Handle OPEN_DISCHARGE_DOOR command (处理开下料门命令)
    void handleCloseDischargeDoor();      // Handle CLOSE_DISCHARGE_DOOR command (处理关下料门命令)
    void handleAdjustCargo();             // Handle ADJUST_CARGO command (处理货物调整命令)
    
    // Motor position query functions (电机位置查询函数)
    // Query motor encoder position every 500ms (每500ms查询电机编码器位置)
    void queryMotorPosition();                            // Query motor positions (查询电机位置)
    bool buildMotorPositionReadCommand(uint8_t device_id, uint8_t* buffer, uint16_t* frame_length);  // Build read command (构建读取命令)
    
    // XY axis command queue management functions (UART6)
    // XY轴命令队列管理函数（串口6）
    bool enqueueXYCommand(const uint8_t* cmd, uint8_t cmd_len);  // Enqueue an XY command (XY命令入队)
    void processXYQueue();                                       // Process XY queue and send commands (处理XY队列并发送命令)
    
    // Motor control command builder (电机控制命令组包函数)
    // Build Modbus RTU write command frame for motor control
    // 构建电机控制Modbus RTU写命令帧
    // Format: [从机地址|功能码|起始地址|写入个数|字节数|写入数值|CRC校验]
    bool buildMotorControlCommand(uint8_t device_id, uint16_t start_addr, 
                                  uint16_t reg_count, uint16_t value,
                                  uint8_t* buffer, uint16_t* frame_length);
    
    // Motor control high-level functions (电机控制高级功能函数)
    // These functions build and enqueue motor control commands
    // 这些函数构建并入队电机控制命令
    bool sendMotorEnable(uint8_t device_id, bool enable);              // Enable/disable motor (使能/禁用电机)
    bool sendMotorMultiPosition(uint8_t device_id, bool enable);        // Enable/disable multi-position mode (使能/禁用多位置模式)
    bool sendMotorCMD1(uint8_t device_id, uint16_t value);             // Set CMD1 register (设置CMD1寄存器)
    bool sendMotorCMD2(uint8_t device_id, uint16_t value);             // Set CMD2 register (设置CMD2寄存器)
    bool sendMotorEmergencyStop(uint8_t device_id, bool stop);         // Emergency stop (紧急停止)
    
    // X-axis position control function (X轴位置控制函数)
    // Move X-axis motor to specified position (0, 1, 2, or 4)
    // 移动X轴电机到指定位置（0, 1, 2, 或 4）
    // Position mapping: 0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    // 位置映射：0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    bool moveXAxisToPosition(uint8_t position);                         // Move X-axis to position (移动X轴到位置)
    
    // Y-axis position control function (Y轴位置控制函数)
    // Move Y-axis motor to specified position (0, 1, 2, or 4)
    // 移动Y轴电机到指定位置（0, 1, 2, 或 4）
    // Position mapping: 0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    // 位置映射：0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    bool moveYAxisToPosition(uint8_t position);                         // Move Y-axis to position (移动Y轴到位置)
    
    // Curtain motor position control function (卷帘电机位置控制函数)
    // Move curtain motor to specified position (0, 1, 2, or 4)
    // 移动卷帘电机到指定位置（0, 1, 2, 或 4）
    // Position mapping: 0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    // 位置映射：0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    bool moveCurtainMotorToPosition(uint8_t position);                 // Move curtain motor to position (移动卷帘电机到位置)
    
    // Discharge motor position control function (下料电机位置控制函数)
    // Move discharge motor to specified position (0, 1, 2, or 4)
    // 移动下料电机到指定位置（0, 1, 2, 或 4）
    // Position mapping: 0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    // 位置映射：0(cmd1=0,cmd2=0), 1(cmd1=1,cmd2=0), 2(cmd1=0,cmd2=1), 4(cmd1=1,cmd2=1)
    bool moveDischargeMotorToPosition(uint8_t position);               // Move discharge motor to position (移动下料电机到位置)
    
    // Motor homing function (电机归零函数)
    // Reset all motors (curtain, X-axis, Y-axis, discharge) to position 0
    // 将所有电机（卷帘、X轴、Y轴、下料）归零到位置0
    // Returns true when all motors have reached target position (0 ± tolerance)
    // 当所有电机都到达目标位置（0 ± 容差）时返回true
    // Parameters:
    //   - time_elapsed_ms: Time elapsed since function was first called (ms)
    //   - check_interval_ms: Interval between position checks (default: 5000ms)
    //   - position_tolerance: Position tolerance for target check (default: 20)
    // 参数：
    //   - time_elapsed_ms: 自函数首次调用以来经过的时间（毫秒）
    //   - check_interval_ms: 位置检查间隔（默认：5000毫秒）
    //   - position_tolerance: 目标检查的位置容差（默认：20）
    bool performMotorHoming(uint32_t time_elapsed_ms, 
                            uint32_t check_interval_ms = 5000,
                            int32_t position_tolerance = 20);
    
    // Move motors to initial positions for retrieve (移动电机到取货初始位置)
    // Move curtain to position 1, X/Y axis to 0, discharge to 0
    // 将卷帘移动到位置1，X/Y轴移动到0，下料电机移动到0
    // Returns true when all motors have reached target positions
    // 当所有电机都到达目标位置时返回true
    // Parameters:
    //   - time_elapsed_ms: Time elapsed since function was first called (ms)
    //   - reset: If true, reset internal state (default: false)
    // 参数：
    //   - time_elapsed_ms: 自函数首次调用以来经过的时间（毫秒）
    //   - reset: 如果为true，重置内部状态（默认：false）
    bool moveMotorsToRetrieveInitPositions(uint32_t time_elapsed_ms, bool reset = false);
    
    // Move XY axes to end positions for retrieve (移动XY轴到取货结束位置)
    // X-axis sequential movement: 11000 -> 7000 -> 15500
    // Y-axis movement: 21000
    // X轴顺序移动：11000 -> 7000 -> 15500
    // Y轴移动：21000
    // Returns true when both axes have reached final target positions
    // 当两个轴都到达最终目标位置时返回true
    // Parameters:
    //   - time_elapsed_ms: Time elapsed since function was first called (ms)
    //   - reset: If true, reset internal state (default: false)
    // 参数：
    //   - time_elapsed_ms: 自函数首次调用以来经过的时间（毫秒）
    //   - reset: 如果为true，重置内部状态（默认：false）
    bool moveXYAxesToRetrieveEndPositions(uint32_t time_elapsed_ms, bool reset = false);
    
    // Move discharge motor to unload position (移动下料电机到卸货位置)
    // Move discharge motor to position 16200 for unloading
    // 将下料电机移动到位置16200用于卸货
    // Returns true when discharge motor has reached target position
    // 当下料电机到达目标位置时返回true
    // Parameters:
    //   - time_elapsed_ms: Time elapsed since function was first called (ms)
    //   - reset: If true, reset internal state (default: false)
    // 参数：
    //   - time_elapsed_ms: 自函数首次调用以来经过的时间（毫秒）
    //   - reset: 如果为true，重置内部状态（默认：false）
    bool moveDischargeMotorToUnloadPosition(uint32_t time_elapsed_ms, bool reset = false);
    
    // Modbus door control functions (now use queue instead of direct send)
    // Modbus门控制函数（现在使用队列而不是直接发送）
    uint16_t calculateModbusCRC(const uint8_t* data, uint16_t length);
    void sendModbusCommand(const uint8_t* data, uint16_t length);  // Legacy: direct send (已废弃：直接发送)
    void sendModbusCommandWithCRC(const uint8_t* data, uint16_t length);  // Send with CRC via UART3 (通过串口3发送含CRC的完整帧)
    
    // Universal Modbus packet builder - supports all devices (doors, weather, light)
    // 通用Modbus组包函数 - 支持所有设备（门、气象站、光照）
    bool buildAndEnqueueModbusCommand(uint8_t device_addr, 
                                      uint8_t function_code, 
                                      uint16_t register_addr, 
                                      uint16_t register_data,
                                      const char* debug_label = nullptr);
    
    // Upper door close status (上层门关闭状态)
    enum class UpperDoorCloseStatus : uint8_t {
        IN_PROGRESS = 0,    // Closing in progress (关闭进行中)
        COMPLETED = 1,      // Close completed (关闭完成)
        TIMEOUT = 2         // Timeout - no toggle detected for 5s (超时 - 5秒内未检测到反转)
    };
    
    // Upper door (上层门) control functions
    void sendUpperDoorClose();          // 上层门关门
    void sendUpperDoorCloseStop();      // 上层门关门停止
    void sendUpperDoorOpen();           // 上层门开门
    void sendUpperDoorOpenStop();       // 上层门开门停止
    
    // Upper door close function with toggle detection (上层门关闭函数，带反转检测)
    // Close upper door and monitor toggle count
    // 关闭上层门并监控反转计数
    // Returns: UpperDoorCloseStatus indicating current status
    // 返回：UpperDoorCloseStatus 表示当前状态
    // Note: To close door, send open stop first, then close command
    // 注意：关门需要先发送开门停止，然后发送关门指令
    // Parameters:
    //   - time_elapsed_ms: Time elapsed since function was first called (ms)
    //   - reset: If true, reset internal state (default: false)
    // 参数：
    //   - time_elapsed_ms: 自函数首次调用以来经过的时间（毫秒）
    //   - reset: 如果为true，重置内部状态（默认：false）
    UpperDoorCloseStatus closeUpperDoorWithToggleDetection(uint32_t time_elapsed_ms, bool reset = false);
    
    // Upper door close action function (上层门关闭动作函数)
    // Encapsulate upper door close action with pin toggle detection
    // 封装上层门关闭动作，带引脚反转检测
    // This function should be called:
    // 此函数应被调用：
    // 1. initUpperDoorClose() - once to start closing (初始化，发送开门停止+关门指令)
    // 2. updateUpperDoorClosePin() - called frequently to detect pin toggle (频繁调用以检测引脚反转)
    // 3. checkUpperDoorCloseStatus() - called every 5s to check count (每5秒调用一次检查计数)
    void initUpperDoorClose();                                    // Initialize and send close commands (初始化并发送关门指令)
    void updateUpperDoorClosePin();                                 // Update pin toggle detection (更新引脚反转检测)
    bool checkUpperDoorCloseStatus(uint32_t time_elapsed_ms);    // Check count and send stop if needed, returns true if door close completed (检查计数并在需要时发送停止指令，如果关门完成返回true)
    
    // Upper door open action function (上层门打开动作函数)
    // Encapsulate upper door open action with pin toggle detection
    // 封装上层门打开动作，带引脚反转检测
    // This function should be called:
    // 此函数应被调用：
    // 1. initUpperDoorOpen() - once to start opening (初始化，发送关门停止+开门指令)
    // 2. updateUpperDoorOpenPin() - called frequently to detect pin toggle (频繁调用以检测引脚反转)
    // 3. checkUpperDoorOpenStatus() - called every 5s to check count (每5秒调用一次检查计数)
    void initUpperDoorOpen();                                    // Initialize and send open commands (初始化并发送开门指令)
    void updateUpperDoorOpenPin();                                 // Update pin toggle detection (更新引脚反转检测)
    bool checkUpperDoorOpenStatus(uint32_t time_elapsed_ms);    // Check count and send stop if needed, returns true if door open completed (检查计数并在需要时发送停止指令，如果开门完成返回true)
    
    // Middle door (中层门) control functions
    void sendMiddleDoorClose();         // 中层门关门
    void sendMiddleDoorCloseStop();     // 中层门关门停止
    void sendMiddleDoorOpen();          // 中层门开门
    void sendMiddleDoorOpenStop();      // 中层门开门停止
    
    // Unload door (下料门/卸货门) control functions
    void sendUnloadDoorClose();         // 下料门关门
    void sendUnloadDoorCloseStop();     // 下料门关门停止
    void sendUnloadDoorOpen();          // 下料门开门
    void sendUnloadDoorOpenStop();      // 下料门开门停止
    
    // Close all doors function (关闭所有门函数)
    // Close all doors (upper, middle, unload) for initialization
    // 关闭所有门（上层、中层、下料门）用于初始化
    // This function sends close commands to all doors
    // 此函数向所有门发送关门指令
    void closeAllDoors();
    
    // GPIO initialization
    void initGPIO();
    
    // Serial port initialization
    void initSerialPorts();
};

// ============================================================================
// Global Functions
// ============================================================================

void init();
void stop();

} // namespace drone_cabinet_controller

