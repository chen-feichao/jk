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

// modbus_motor.hpp
#pragma once

#include <cstdint>
#include <vector>
#include <functional>
#include <math.h>
#include <unistd.h>

#include <modbus_task.hpp>
#include <sensor.hpp>

#define STM32F407xx

#if defined(STM32F407xx)
    #include <hal.h>
    #include <zubax_chibios/os.hpp>
#endif

namespace modbus_motor {
    
#if defined(STM32F407xx)
    void initSerialPort(uint8_t port, uint32_t baudrate = 115200);
    size_t serialWrite(uint8_t port, const uint8_t* data, size_t len);
    size_t serialRead(uint8_t port, uint8_t* buffer, size_t maxlen);
#endif

#define LittlEndian true
#define CRC_SIZE 2
#define CMD_W_FRAME_SIZE 11
#define CMD_R_FRAME_SIZE 8
#define CMD_WRITE_SIZE 9
#define CMD_READ_SIZE 6
#define ACK_WRITE_SIZE 6
#define ACK_READ_SIZE 5
#define ACK_WRITE_FRAME_SIZE 8
#define ACK_READ_FRAME_SIZE 7

#define ACK_WRITE_BUFFER_SIZE 32
#define ACK_READ_BUFFER_SIZE 127

#define TIME_OUT_COUNT 1
#define TIME_OUT_MS 1000000 // 1s

#define MAX_ERROR_COUNT 5

// Device address definitions (从机地址定义)
#define DEVICE_ADDR_CURTAIN_MOTOR    0x01  // 卷帘电机
#define DEVICE_ADDR_DISCHARGE_MOTOR  0x02  // 下料电机
#define DEVICE_ADDR_X_AXIS_MOTOR     0x03  // X轴电机
#define DEVICE_ADDR_Y_AXIS_MOTOR     0x04  // Y轴电机

// 寄存器地址
static constexpr uint16_t ENABLE_REGISTER      = 0x0303;
static constexpr uint16_t MULTI_POS_REGISTER   = 0x0305;
static constexpr uint16_t CMD1_REGISTER        = 0x0307;
static constexpr uint16_t CMD2_REGISTER        = 0x0309;
static constexpr uint16_t EMERGENCY_REGISTER   = 0x030B;

static constexpr uint16_t MONITOR_REGISTER     = 0x0B00;
static constexpr uint16_t SPEED_REGISTER       = 0x0B00;
static constexpr uint16_t TORQUE_REGISTER      = 0x0B01;
static constexpr uint16_t ENCODER_REGISTER     = 0x0B07;
static constexpr uint16_t CURRENT_REGISTER     = 0x0B18;
static constexpr uint16_t VOLTAGE_REGISTER     = 0x0B1A;
static constexpr uint16_t TEMPERATURE_REGISTER = 0x0B1B;
static constexpr uint16_t ERROR_REGISTER       = 0x0B22;

// 命令参数
static constexpr uint16_t ENABLE_CMD       = 0x0001;
static constexpr uint16_t DISABLE_CMD      = 0x0000;
static constexpr uint16_t MULTI_ENABLE     = 0x0001;
static constexpr uint16_t MULTI_DISABLE    = 0x0000;

template<typename T>
struct State{
    T last;
    T current;
};

enum CmdTYPE {
    CMD_WRITE = 0x10,
    CMD_READ = 0x03,
    CMD_ERROR = 0x00,
};

enum WriteACKType {
    WRITE_ACK_OK = 0x00,
    WRITE_ACK_ERROR_FRAME = 0x01,
    WRITE_ACK_ERROR_ID = 0x02,
    WRITE_ACK_ERROR_FUNCTION = 0x03,
    WRITE_ACK_ERROR_LENGTH = 0x04,
    WRITE_ACK_ERROR_CRC = 0x05,
};

enum ReadACKType {
    READ_ACK_OK = 0x00,
    READ_ACK_ERROR_FRAME = 0x01,
    READ_ACK_ERROR_ID = 0x02,
    READ_ACK_ERROR_FUNCTION = 0x03,
    READ_ACK_ERROR_LENGTH = 0x04,
    READ_ACK_ERROR_CRC = 0x05,
};

struct Response {
    CmdTYPE type;
    uint8_t device_id;
    uint8_t function_code;
    uint16_t reg_address;
    uint16_t reg_value;
    uint16_t received_crc;
};

enum UartStatus {
    Idle = 0,
    Write = 1,
    Read = 2,
    Error = 3,
};

extern uint8_t uart_status[5];

// 添加写操作优先标志
extern volatile bool write_pending;

const uint8_t* buildWLongCmd(uint8_t port, uint8_t device_id, uint16_t reg,
                             uint16_t reg_num, uint8_t data_length, uint16_t* data);
const uint8_t* buildRLongCmd(uint8_t port, uint8_t device_id, uint16_t reg, uint16_t num);
// Build Modbus RTU write command frame (构建Modbus RTU写命令帧)
// Format: [从机地址|功能码|起始地址|写入个数|字节数|写入数值|CRC校验]
// Returns: pointer to command buffer, buffer size is returned via output parameter
uint8_t* buildMotorControlFrame(uint8_t device_id, uint16_t start_addr, 
                                 uint16_t reg_count, uint16_t value, 
                                 uint8_t* buffer, uint16_t* frame_length);
uint16_t calculateCRC(const uint8_t* data, uint16_t length);
uint16_t lookupTableCRC(const uint8_t* data, uint16_t length);
WriteACKType checkWriteResponse(uint8_t* buffer, uint16_t length, uint8_t device_id, 
                                uint16_t crc_of_right);
ReadACKType checkReadResponse(uint8_t* buffer, uint16_t length, uint8_t device_id);
CmdTYPE parseResponse(uint8_t* response, uint16_t length);

class ModbusMotorController : public sensor::SensorBase {
public:
    // 构造函数
    ModbusMotorController(const char* name, uint8_t uart_num, uint8_t device_id, modbus_task::ModbusTask& task)
        : sensor::SensorBase(name)
        , _uart_num(uart_num)
        , _device_id(device_id)
        , _task(task)
    { 
        // os::lowsyslog("[modbus_motor %s] uart_num: %u, device_id: %u\n", getName(), _uart_num, _device_id);
    }
    
    // 初始化
    void init();

    // 实现传感器基类的纯虚函数
    void update() override;
    bool isValid() const override;

    // Check if encoder value is close to the target value
    bool isEncoderNear(int32_t target, int32_t threshold = 10) const {
        // Return true if the absolute difference is within the threshold
        return isValid() && (std::abs(_encoder.current - target) <= threshold);
    }

    // Get encoder target value for a specific position segment
    int32_t getEncoderTargetForPosition(int16_t position) const;
    
    // Check if current encoder is near the target position segment
    bool isEncoderNearPosition(int16_t position, int32_t threshold = 200) const {
        int32_t target = getEncoderTargetForPosition(position);
        return isEncoderNear(target, threshold);
    }
    
    // Set encoder position mapping for this motor
    void setPositionEncoderMap(const int32_t map[4]);

    // 读取命令
    void updateState();
    bool updateEnableStatus();
    bool updatePositionStatus();
    bool getMultiPositionStatus();
    bool updateEnaPosEme();
    bool updateSpeedTorqueEncoder();
    bool getVoltage();
    bool getErrorCode();
    bool getCurVolTem();
    bool getEmergencyStatus();


    // get state
    int16_t getEnable() const {
        return _enable_motor.current;
    };
    int16_t getPosition() const {
        return _position.current;
    };
    int32_t getEncoder() const{
        return _encoder.current;
    };
    int16_t getSpeed() const {
        return _speed.current;
    };


    // 基本控制命令
    bool enableMotor(bool enable);
    bool enableMultiPosition(bool enable);
    bool emergencyStop(bool stop);
    bool setPosition(uint8_t point);
    void setID(uint8_t id);

    void printState();

    uint8_t _uart_num;
    uint8_t _device_id;
    State<int16_t> _enable_motor = {-1, -1};
    State<int16_t> _emergency_stop = {-1, -1};
    State<int16_t> _multi_position = {-1, -1};
    State<int16_t> _position = {-1, -1};
    State<int16_t> _speed = {-1, -1};
    State<int16_t> _torque = {-1, -1};
    State<int32_t> _encoder = {-1, -1};
    State<int16_t> _current = {-1, -1};
    State<int16_t> _voltage = {-1, -1};
    State<int16_t> _temperature = {-1, -1};
    State<int16_t> _error = {-1, -1};
    bool _connected = true;
    uint8_t _error_count = 0;

    uint16_t _cmd1 = 0;
    uint16_t _cmd2 = 0;

    modbus_task::ModbusTask& _task;

private:

    static constexpr size_t WRITE_CMD_SIZE = 20;
    static constexpr size_t READ_CMD_SIZE = 32;
    
    uint8_t _write_buffer[WRITE_CMD_SIZE];
    uint8_t _read_buffer[READ_CMD_SIZE];
    uint8_t _cmd_buffer[18];

    // Encoder position mapping for different motors (can be customized per motor)
    int32_t _position_encoder_map[4] = {1000, 1000, 1000, 1000}; // Default mapping

    const uint8_t* buildWriteCommand(uint16_t reg, uint16_t value);
    const uint8_t* buildReadCommand(uint16_t reg, uint16_t num);
};
}