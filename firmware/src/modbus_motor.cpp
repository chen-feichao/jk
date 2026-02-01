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

// modbus_motor.cpp
#include "modbus_motor.hpp"
#include <algorithm>
#include <cstring>
#include <cstdarg>  // 添加这行来支持可变参数

namespace modbus_motor {  

uint8_t uart_status[5] = {Idle,Idle,Idle,Idle,Idle};

// 添加写操作优先标志
volatile bool write_pending = false;

// 添加互斥锁声明
static mutex_t serial_mutex;

uint8_t write_buffer[32];
uint8_t read_buffer[64];

uint8_t ack_write_buffer[ACK_WRITE_BUFFER_SIZE];
uint8_t ack_read_buffer[ACK_READ_BUFFER_SIZE];

#if defined(STM32F407xx)
    // 串口初始化和读写函数实现（仅适用于STM32F407xx）
    // SerialDriver* serial_port6 = &SD6;
    // SerialDriver* serial_port3 = &SD3;
    SerialDriver* serial_ports[] = { &SD1, &SD2, &SD3, &SD4, &SD5, &SD6 };

    // 初始化串口
    void initSerialPort(uint8_t port, uint32_t baudrate) {
        // 初始化互斥锁
        chMtxObjectInit(&serial_mutex);

        static SerialConfig serial_cfg;
        serial_cfg = SerialConfig();
        serial_cfg.speed = baudrate;
        serial_cfg.cr2 = USART_CR2_STOP1_BITS;

        port = port - 1;
        port = std::max(uint8_t(1), std::min(port, uint8_t(5)));
        sdStop(serial_ports[port]);
        sdStart(serial_ports[port], &serial_cfg);
        // os::lowsyslog("[modbus_motor] initSerialPort success, port: %d, baudrate: %ld\n", port+1, baudrate);
    }

    // 串口写数据
    size_t serialWrite(uint8_t port, const uint8_t* data, size_t len) {
        port = port - 1;
        return sdWrite(serial_ports[port], data, len);
    }

    // 串口读数据（带超时，单位ms）
    size_t serialRead(uint8_t port, uint8_t* buffer, size_t maxlen) {
        port = port - 1;
        return sdReadTimeout(serial_ports[port], buffer, maxlen, 500);
    }
#endif

void ModbusMotorController::init() {
    os::lowsyslog("[modbus_motor %s] uart_num: %u, device_id: %u\n", getName(), _uart_num, _device_id);
    setValid(false);
}

void ModbusMotorController::update() {
    hrt_abstime last_update_time = hrt_absolute_time();

    // if(_connected && _error_count > MAX_ERROR_COUNT) {
    //     _connected = false;
    //     setValid(false);
    //     os::lowsyslog(" [modbus_motor %d ]: disconnected %llu.%03llu s\n", 
    //         _device_id, hrt_absolute_time_to_s(last_update_time), hrt_absolute_time_to_ms(last_update_time) % 1000);
    //     return;
    // }
    // else if(!_connected) {
    //     // return;
    // }
    updateEnaPosEme();
    // updateEnableStatus();
    // updatePositionStatus();
    // getEmergencyStatus();
    updateSpeedTorqueEncoder();
    // getCurVolTem();
    getErrorCode();
    setValid(true);
    // os::lowsyslog(" [modbus_motor %d ]: r %llu.%03llu s\n", 
    //     _device_id, hrt_absolute_time_to_s(last_update_time), hrt_absolute_time_to_ms(last_update_time) % 1000);
}


void ModbusMotorController::updateState() {
    updateEnableStatus();
    // getMultiPositionStatus();
    // motor_controller.getEmergencyStatus();
    // updatePositionStatus();
    updateSpeedTorqueEncoder();
    // getCurVolTem();

    const uint8_t* read_buffer = buildReadCommand(ERROR_REGISTER, 0x01);
    if(read_buffer[0] != 0) {
        const uint16_t* registers = (const uint16_t*)(read_buffer + 3);
        _error.current = __builtin_bswap16(registers[0]);
        #if defined(STM32F407xx)
            #ifdef ENABLE_DEBUG_LOG
                os::lowsyslog("    error %04x %08X (%6d)\n", ERROR_REGISTER, _error.current, _error.current);
            #endif
        #endif
    }
}

void ModbusMotorController::printState() {
    os::lowsyslog("motor %d - state:\n", _device_id);
    os::lowsyslog("  enable_motor: %d\n", _enable_motor.current);
    os::lowsyslog("  emergency_stop: %d\n", _emergency_stop.current);
    os::lowsyslog("  multi_position: %d\n", _multi_position.current);
    os::lowsyslog("  position: %d\n", _position.current);
    os::lowsyslog("  encoder: %ld\n", _encoder.current);
    os::lowsyslog("  speed: %d\n", _speed.current);
    os::lowsyslog("  voltage: %d\n", _voltage.current);
    os::lowsyslog("  current: %d\n", _current.current);
    os::lowsyslog("  temperature: %d\n", _temperature.current);
    os::lowsyslog("  error: %d\n", _error.current);
}

bool ModbusMotorController::isValid() const {
    return getValid();
}

bool ModbusMotorController::updateEnaPosEme() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, ENABLE_REGISTER, 13);
    if(read_buffer[0] == _device_id) {
        uint16_t data[40];
        // 将字节数组重构为uint16_t数组
        const uint16_t* registers = (const uint16_t*)(read_buffer + 3);
        
        // 输出所有32个寄存器值
        for(int i = 0; i < 13; i++) {
            // 注意：可能需要处理字节序（大端序转小端序）
            data[i] = __builtin_bswap16(registers[i]);  // 大端序转小端序
            // os::lowsyslog("Reg[%02d] 0x%04X: 0x%04X (%d)\n", i, 0x0303 + i, data[i], data[i]);
        }

        // _speed.current = (int16_t)data[0];
        // _torque.current = (int16_t)data[1];
        // _encoder.current = (int32_t)(data[5] | (data[6] << 16));
        _enable_motor.current = (int16_t)data[0]; 
        _multi_position.current = (int16_t)data[2]; 
        _emergency_stop.current = (int16_t)data[8];

        _cmd1 = data[4];
        _cmd2 = data[6];
        uint8_t binara_value = ((_cmd2 & 0x01) << 1) | (_cmd1 & 0x01);
        _position.current =  binara_value & 0x03;
        
        hrt_abstime last_update_time = hrt_absolute_time();
        // if(_device_id == 5) {
        //     os::lowsyslog(" [modbus_motor %d ] %llu.%03llu s, speed: %d, torque: %d, encoder: %ld\n", 
        //         _device_id, 
        //         hrt_absolute_time_to_s(last_update_time), 
        //         hrt_absolute_time_to_ms(last_update_time) % 1000, 
        //         _speed.current, 
        //         _torque.current, 
        //         _encoder.current);
        // }
        return true;
    }

    _error_count++;
    return false;
}

bool ModbusMotorController::updateEnableStatus() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, ENABLE_REGISTER, 1);
    if(read_buffer[0] == _device_id) {
        _enable_motor.current = (read_buffer[3] << 8) | read_buffer[4];
        // hrt_abstime last_update_time = hrt_absolute_time();
        // if(_device_id == 5) {
        //     os::lowsyslog(" [modbus_motor %d ] %llu.%03llu s, enable_motor: %u\n", _device_id, hrt_absolute_time_to_s(last_update_time), hrt_absolute_time_to_ms(last_update_time) % 1000, _enable_motor.current);
        // }
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return false;
}

bool ModbusMotorController::getMultiPositionStatus() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, MULTI_POS_REGISTER, 0x01);
    if(read_buffer[0] == _device_id) {
        _multi_position.current = read_buffer[3] << 8;
        _multi_position.current |= read_buffer[4];
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return false;
}

bool ModbusMotorController::getEmergencyStatus() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, EMERGENCY_REGISTER, 0x01);
    if(read_buffer[0] == _device_id) {
        _emergency_stop.current = read_buffer[3] << 8;
        _emergency_stop.current |= read_buffer[4];
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return true;
}

bool ModbusMotorController::updatePositionStatus() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, CMD1_REGISTER, 0x01);
    if(read_buffer[0] == _device_id) {
        _cmd1 = read_buffer[3] << 8;
        _cmd1 |= read_buffer[4];
        // return true;
    }

    read_buffer = _task.syncRead(_device_id, CMD2_REGISTER, 0x01);
    if(read_buffer[0] == _device_id) {
        _cmd2 = read_buffer[3] << 8;
        _cmd2 |= read_buffer[4];

        // 格雷码转二进制算法
        // uint8_t gray_value = ((_cmd2 & 0x01) << 1) | (_cmd1 & 0x01);
        // uint8_t binary_value = gray_value ^ (gray_value >> 1);
        uint8_t binary_value = ((_cmd2 & 0x01) << 1) | (_cmd1 & 0x01);
        uint8_t final_value = binary_value & 0x03; // 确保结果在0-3范围内

        _position.current = final_value;

        return true;
    }

    _error_count++;
    if(_device_id == 2) os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return true;
}

// bool ModbusMotorController::getEncoder() {
//     const uint8_t* read_buffer = _task.syncRead(_device_id, ENCODER_REGISTER, 0x02);
//     if(read_buffer[0] == _device_id) {
//         _encoder.current = read_buffer[3] << 8;
//         _encoder.current |= read_buffer[4];
//         _encoder.current |= read_buffer[5] << 24;
//         _encoder.current |= read_buffer[6] << 16;
//         return true;
//     }

//     _error_count++;
//     // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
//     return false;
// }

bool ModbusMotorController::getVoltage() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, VOLTAGE_REGISTER, 0x01);
    if(read_buffer[0] == _device_id) {
        _voltage.current = read_buffer[3] << 8;
        _voltage.current |= read_buffer[4];
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return false;
}

bool ModbusMotorController::getErrorCode() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, ERROR_REGISTER, 0x01);
    if(read_buffer[0] == _device_id) {
        _error.current = read_buffer[3] << 8;
        _error.current |= read_buffer[4];
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return false;
}

bool ModbusMotorController::updateSpeedTorqueEncoder() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, MONITOR_REGISTER, 0x0C);
    if(read_buffer[0] == _device_id) {
        uint16_t data[40];
        // 将字节数组重构为uint16_t数组
        const uint16_t* registers = (const uint16_t*)(read_buffer + 3);
        
        // 输出所有32个寄存器值
        for(int i = 0; i < 24; i++) {
            // 注意：可能需要处理字节序（大端序转小端序）
            data[i] = __builtin_bswap16(registers[i]);  // 大端序转小端序
            // os::lowsyslog("Reg[%02d] 0x%04X: 0x%04X (%d)\n", i, 0x0b00 + i, data[i], data[i]);
        }

        _speed.current = (int16_t)data[0];
        _torque.current = (int16_t)data[1];
        _encoder.current = (int32_t)(data[5] | (data[6] << 16));
        // 编码器是int32_t，需要组合两个寄存器
        // 假设编码器存储在 0x0B05 和 0x0B06（高16位和低16位）
        
        hrt_abstime last_update_time = hrt_absolute_time();
        // if(_device_id == 5) {
        //     os::lowsyslog(" [modbus_motor %d ] %llu.%03llu s, speed: %d, torque: %d, encoder: %ld\n", 
        //         _device_id, 
        //         hrt_absolute_time_to_s(last_update_time), 
        //         hrt_absolute_time_to_ms(last_update_time) % 1000, 
        //         _speed.current, 
        //         _torque.current, 
        //         _encoder.current);
        // }
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return false;
}

bool ModbusMotorController::getCurVolTem() {
    const uint8_t* read_buffer = _task.syncRead(_device_id, CURRENT_REGISTER, 0x10);
    if(read_buffer[0] == _device_id) {
        uint16_t data[40];
        // 将字节数组重构为uint16_t数组
        const uint16_t* registers = (const uint16_t*)(read_buffer + 3);
        
        // 输出所有32个寄存器值
        for(int i = 0; i < 16; i++) {
            // 注意：可能需要处理字节序（大端序转小端序）
            data[i] = __builtin_bswap16(registers[i]);  // 大端序转小端序
            // os::lowsyslog("Reg[%02d] 0x%04X: 0x%04X (%d)\n", i, 0x0b00 + i, data[i], data[i]);
        }
        _current.current = (int16_t)data[0];
        _voltage.current = data[2];
        // 0x0b1b 对应温度值（第27个寄存器）
        _temperature.current = data[3];
        
        // hrt_abstime last_update_time = hrt_absolute_time();
        // if(_device_id == 5) {
        //     os::lowsyslog(" [modbus_motor %d ] %llu.%03llu s, cur: %d, vol: %u, tem: %u\n", 
        //         _device_id, 
        //         hrt_absolute_time_to_s(last_update_time), 
        //         hrt_absolute_time_to_ms(last_update_time) % 1000, 
        //         _current.current, 
        //         _voltage.current, 
        //         _temperature.current);
        // }
        return true;
    }

    _error_count++;
    // os::lowsyslog(" [modbus_motor %d] [%s] failed!\n", _device_id, __func__);
    return false;
}

bool ModbusMotorController::enableMotor(bool enable) {
    modbus_task::WriteCmd cmd;
    uint16_t value = enable ? ENABLE_CMD : DISABLE_CMD;
    cmd.device_id = _device_id;
    cmd.reg = ENABLE_REGISTER;
    cmd.reg_num = 1;
    cmd.data_length = 2;
    cmd.data[0] = value;

    _error_count = 0;
    _connected = true;

    return _task.enqueueWrite(cmd);
}

bool ModbusMotorController::enableMultiPosition(bool enable) {
    modbus_task::WriteCmd cmd;
    uint16_t value = enable ? MULTI_ENABLE : MULTI_DISABLE;
    cmd.device_id = _device_id;
    cmd.reg = MULTI_POS_REGISTER;
    cmd.reg_num = 1;
    cmd.data_length = 2;
    cmd.data[0] = value;

    _error_count = 0;
    _connected = true;

    return _task.enqueueWrite(cmd);
}


bool ModbusMotorController::emergencyStop(bool stop) {
    modbus_task::WriteCmd cmd;
    uint16_t value = stop ? ENABLE_CMD : DISABLE_CMD;
    cmd.device_id = _device_id;
    cmd.reg = EMERGENCY_REGISTER;
    cmd.reg_num = 1;
    cmd.data_length = 2;
    cmd.data[0] = value;
    return _task.enqueueWrite(cmd);
}

/**
 * @brief 设置位置
 * @param point 位置 0-3
 * @return 命令帧，包含CRC校验码
 */
bool ModbusMotorController::setPosition(uint8_t point) {
    // 生成格雷码：格雷码 = 普通二进制码 ^ (普通二进制码 右移一位)
    // 这里 point 是普通二进制码，cmd1 和 cmd2 分别取格雷码的高位和低位
    // uint8_t gray = point ^ (point >> 1);
    // uint8_t cmd1 = gray & 0x01;
    // uint8_t cmd2 = (gray >> 1) & 0x01;
    // 二进制
    uint8_t cmd1 = point & 0x01;
    uint8_t cmd2 = (point >> 1) & 0x01;

    modbus_task::WriteCmd cmd;

    cmd.device_id = _device_id;
    cmd.reg_num = 1;
    cmd.data_length = 2;

    // 第一个命令：禁用多位置模式
    cmd.reg = MULTI_POS_REGISTER;
    cmd.data[0] = DISABLE_CMD;
    _task.enqueueWrite(cmd);

    // 第二个命令：设置CMD1
    cmd.reg = CMD1_REGISTER;
    cmd.data[0] = cmd1;
    _task.enqueueWrite(cmd);

    // 第三个命令：设置CMD2
    cmd.reg = CMD2_REGISTER;
    cmd.data[0] = cmd2;
    _task.enqueueWrite(cmd);

    // 第四个命令：启用多位置模式
    cmd.reg = MULTI_POS_REGISTER;
    cmd.data[0] = ENABLE_CMD;
    _task.enqueueWrite(cmd);
    return true;
}

void ModbusMotorController::setID(uint8_t id) {
    _device_id = id;
}

// Get encoder target value for a specific position segment
int32_t ModbusMotorController::getEncoderTargetForPosition(int16_t position) const {
    if (position > 3) {
        return _position_encoder_map[3]; // Default to position 3 if invalid
    }
    return _position_encoder_map[position];
}

// Set encoder position mapping for this motor
void ModbusMotorController::setPositionEncoderMap(const int32_t map[4]) {
    for (int i = 0; i < 4; i++) {
        _position_encoder_map[i] = map[i];
    }
}

/**
 * @brief 构建写入命令
 * @param reg 寄存器地址
 * @param value 写入值，16位
 * @return 命令帧，包含CRC校验码
 */
const uint8_t* ModbusMotorController::buildWriteCommand(uint16_t reg, uint16_t value) {
    _write_buffer[0] = _device_id;
    _write_buffer[1] = CMD_WRITE;       // 功能码 10 写多个寄存器
    _write_buffer[2] = static_cast<uint8_t>(reg >> 8);
    _write_buffer[3] = static_cast<uint8_t>(reg & 0xFF);
    _write_buffer[4] = 0x00;            // 寄存器数量高位
    _write_buffer[5] = 0x01;            // 寄存器数量低位
    _write_buffer[6] = 0x02;            // 数据字节数
    _write_buffer[7] = static_cast<uint8_t>(value >> 8);
    _write_buffer[8] = static_cast<uint8_t>(value & 0xFF);

    // auto crc = calculateCRC(frame.data(), frame.size());
    auto crc = lookupTableCRC(_write_buffer, CMD_WRITE_SIZE);
    _write_buffer[9] = crc >> 8;
    _write_buffer[10] = crc & 0xFF;
    
    #if defined(STM32F407xx)
        os::lowsyslog("send write command\n");
        uart_status[_uart_num] = Write;
        serialWrite(_uart_num, _write_buffer, CMD_W_FRAME_SIZE);

        int count = 0;
        while(count < TIME_OUT_COUNT) {
            size_t ack_write_length = serialRead(_uart_num, ack_write_buffer, ACK_WRITE_BUFFER_SIZE);
            
            if(ack_write_length > ACK_WRITE_FRAME_SIZE - 1) {

                uint16_t crc_of_right = lookupTableCRC(_write_buffer, ACK_WRITE_SIZE);

                uint8_t ack_type = checkWriteResponse(ack_write_buffer, ACK_WRITE_BUFFER_SIZE, _device_id, crc_of_right);
                if(ack_type != WRITE_ACK_OK) {
                    os::lowsyslog("checkWriteResponse failed, ack_type: %d\n", ack_type);
                }
                else {
                    os::lowsyslog("ack ok\n");
                    uart_status[_uart_num] = Idle;
                    return _write_buffer;
                }
            }
            count++;
        }

        os::lowsyslog("checkWriteResponse maximum number of count %d\n", count);
        
    #endif
        
    return _write_buffer;
}

/**
 * @brief 构建读取命令
 * @param reg 寄存器地址
 * @param num 寄存器数量
 * @return 命令帧
 */
const uint8_t* ModbusMotorController::buildReadCommand(uint16_t reg, uint16_t num) {
    _read_buffer[0] = _device_id;
    _read_buffer[1] = CMD_READ;       // 功能码 03 读多个寄存器
    _read_buffer[2] = static_cast<uint8_t>(reg >> 8); // 寄存器地址高字节
    _read_buffer[3] = static_cast<uint8_t>(reg & 0xFF); // 寄存器地址低字节
    _read_buffer[4] = static_cast<uint8_t>(num >> 8); // 寄存器数量高字节
    _read_buffer[5] = static_cast<uint8_t>(num & 0xFF); // 寄存器数量低字节
    
    auto crc = lookupTableCRC(_read_buffer, CMD_READ_SIZE);
    _read_buffer[6] = crc >> 8;
    _read_buffer[7] = crc & 0xFF;

    #if defined(STM32F407xx)
        #ifdef ENABLE_DEBUG_LOG
            os::lowsyslog("read reg: 0x%04X, num: %d\n", reg, num);
        #endif
        if (uart_status[_uart_num] != Idle) {
            os::lowsyslog("uart_status[_uart_num] != Idle\n");
            return _read_buffer;
        }
        uart_status[_uart_num] = Read;
        serialWrite(_uart_num, _read_buffer, CMD_R_FRAME_SIZE);

        int count = 0;
        while(count < TIME_OUT_COUNT) {
            size_t ack_read_length = serialRead(_uart_num, ack_read_buffer, ACK_READ_BUFFER_SIZE);
            
            if(ack_read_length > ACK_READ_FRAME_SIZE - 1) {
                uint8_t ack_type = checkReadResponse(ack_read_buffer, ACK_READ_BUFFER_SIZE, _device_id);
                if(ack_type != READ_ACK_OK) {
                    os::lowsyslog("check read response failed, ack_type: %d\n", ack_type);
                }
                else {
                    #ifdef ENABLE_DEBUG_LOG
                        os::lowsyslog("ack reg: 0x%04X, num: %d\n", reg, num);
                    #endif
                    uart_status[_uart_num] = Idle;
                    return ack_read_buffer;
                }
            }
            count++;
            serialWrite(_uart_num, _read_buffer, CMD_R_FRAME_SIZE);
        }

        uart_status[_uart_num] = Idle;
        ack_read_buffer[0] = 0;
        os::lowsyslog("check read response maximum number of count %d\n", count);
        
    #endif

    return ack_read_buffer;
}

void mprint(const char* format, ...) {
    #if defined(STM32F407xx)
        // os::lowsyslog(format);
        char buffer[256];
        va_list args;
        va_start(args, format);
        // Format the string into buffer using vsnprintf
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        // Use os::lowsyslog with a fixed format string for security
        os::lowsyslog("%s", buffer);
    #else
        va_list args;
        va_start(args, format);
        vprintf(format, args);
        va_end(args);  
    #endif
}

/**
 * @brief Build Modbus RTU write command frame for motor control
 *        构建电机控制Modbus RTU写命令帧
 * @param device_id 从机地址 (Device address)
 * @param start_addr 起始地址 (Start address)
 * @param reg_count 写入寄存器个数 (Number of registers to write)
 * @param value 写入数值 (Value to write, 16-bit)
 * @param buffer 输出缓冲区 (Output buffer, must be at least 11 bytes)
 * @param frame_length 输出帧长度 (Output frame length)
 * @return 指向命令帧的指针 (Pointer to command frame)
 * 
 * Frame format: [从机地址|功能码|起始地址|写入个数|字节数|写入数值|CRC校验]
 * Example: {0x03, 0x10, 0x03, 0x07, 0x00, 0x01, 0x02, 0x00, 0x01, 0x4C, 0x47}
 */
uint8_t* buildMotorControlFrame(uint8_t device_id, uint16_t start_addr, 
                                 uint16_t reg_count, uint16_t value, 
                                 uint8_t* buffer, uint16_t* frame_length) {
    // 从机地址
    buffer[0] = device_id;
    
    // 功能码 (Function code: 0x10 = Write Multiple Registers)
    buffer[1] = CMD_WRITE;
    
    // 起始地址 (Start address, high byte first)
    buffer[2] = static_cast<uint8_t>(start_addr >> 8);
    buffer[3] = static_cast<uint8_t>(start_addr & 0xFF);
    
    // 写入个数 (Number of registers, high byte first)
    buffer[4] = static_cast<uint8_t>(reg_count >> 8);
    buffer[5] = static_cast<uint8_t>(reg_count & 0xFF);
    
    // 字节数 (Byte count: 2 bytes per register)
    buffer[6] = static_cast<uint8_t>(reg_count * 2);
    
    // 写入数值 (Value, high byte first)
    buffer[7] = static_cast<uint8_t>(value >> 8);
    buffer[8] = static_cast<uint8_t>(value & 0xFF);
    
    // 计算CRC校验 (Calculate CRC)
    uint16_t data_length = 9;  // 从机地址到数据结束的长度
    uint16_t crc = lookupTableCRC(buffer, data_length);
    
    // CRC校验 (CRC, low byte first in Modbus RTU)
    // Note: lookupTableCRC swaps bytes if LittlEndian is true
    // For Modbus RTU, CRC should be stored as: [low byte, high byte]
    // If lookupTableCRC returned swapped CRC (0x4C47 from 0x474C), we need to swap back
    // 如果lookupTableCRC返回了交换后的CRC（0x474C变成0x4C47），我们需要再交换回来
    if(LittlEndian) {
        crc = (crc >> 8) | (crc << 8);  // Swap back to get original CRC value
    }
    buffer[9] = static_cast<uint8_t>(crc & 0xFF);   // Low byte
    buffer[10] = static_cast<uint8_t>(crc >> 8);    // High byte
    
    // 总帧长度: 11 bytes (从机地址 + 功能码 + 起始地址 + 写入个数 + 字节数 + 数据 + CRC)
    *frame_length = 11;
    
    return buffer;
}

/**
 * @brief 构建写入命令
 * @param port 串口编号
 * @param device_id 设备ID
 * @param reg 寄存器地址
 * @param reg_num 寄存器数量
 * @param data_length 数据长度
 * @param data 数据
 * @return 命令帧，包含CRC校验码
 */
const uint8_t* buildWLongCmd(uint8_t port, uint8_t device_id, uint16_t reg, 
                                uint16_t reg_num, uint8_t data_length, uint16_t* data) {
    write_buffer[0] = device_id;
    write_buffer[1] = CMD_WRITE;                                    // 功能码 10 写多个寄存器
    write_buffer[2] = static_cast<uint8_t>(reg >> 8);               // 寄存器地址高字节
    write_buffer[3] = static_cast<uint8_t>(reg & 0xFF);             // 寄存器地址低字节
    write_buffer[4] = static_cast<uint8_t>(reg_num >> 8);           // 寄存器数量高位
    write_buffer[5] = static_cast<uint8_t>(reg_num & 0xFF);         // 寄存器数量低位
    write_buffer[6] = data_length;                                  // 数据字节数
    uint8_t* data_ptr = write_buffer + 7;                            // 指向数据开始位置
    uint8_t data_num = data_length / 2;
    for(int i = 0; i < data_num; i++) {
        *data_ptr++ = static_cast<uint8_t>(data[i] >> 8);           // 数据高位
        *data_ptr++ = static_cast<uint8_t>(data[i] & 0xFF);         // 数据低位
    }

    // auto crc = calculateCRC(frame.data(), frame.size());
    auto crc = lookupTableCRC(write_buffer, 7+data_length);
    write_buffer[7+data_length] = crc >> 8;
    write_buffer[8+data_length] = crc & 0xFF;
    
    #if defined(STM32F407xx)
        os::lowsyslog("send write command\n");
        write_pending = true;  // 设置写标志
        // os::lowsyslog("[WRITE] Trying to lock mutex at %lu\n", chVTGetSystemTimeX());
        // chMtxLock(&serial_mutex);
        // os::lowsyslog("[WRITE] Lock acquired at %lu\n", chVTGetSystemTimeX());
        serialWrite(port, write_buffer, CMD_WRITE_SIZE + data_length);

        int count = 0;
        while(count < TIME_OUT_COUNT) {
            size_t ack_write_length = serialRead(port, ack_write_buffer, ACK_WRITE_BUFFER_SIZE);
            
            if(ack_write_length > ACK_WRITE_FRAME_SIZE - 1) {

                uint16_t crc_of_right = lookupTableCRC(write_buffer, ACK_WRITE_SIZE);

                uint8_t ack_type = checkWriteResponse(ack_write_buffer, ACK_WRITE_BUFFER_SIZE, device_id, crc_of_right);
                if(ack_type != WRITE_ACK_OK) {
                    os::lowsyslog("checkWriteResponse failed, ack_type: %d\n", ack_type);
                }
                else {
                    // chMtxUnlock(&serial_mutex);  // 正常退出解锁
                    write_pending = false;  // 清除写标志
                    os::lowsyslog("ack ok\n");
                    return write_buffer;
                }
            }
            count++;
            serialWrite(port, write_buffer, CMD_WRITE_SIZE + data_length);
        }

        // chMtxUnlock(&serial_mutex); // 循环结束必须解锁  // 新增
        write_pending = false;  // 清除写标志

        os::lowsyslog("checkWriteResponse maximum number of count %d\n", count);
        
    #endif
        
    return write_buffer;
}

/**
 * @brief 构建读取命令
 * @param port 串口编号
 * @param device_id 设备ID
 * @param reg 寄存器地址
 * @param num 寄存器数量
 * @return 命令帧
 */
const uint8_t* buildRLongCmd(uint8_t port, uint8_t device_id, uint16_t reg, uint16_t num) {
    read_buffer[0] = device_id;
    read_buffer[1] = CMD_READ;       // 功能码 03 读多个寄存器
    read_buffer[2] = static_cast<uint8_t>(reg >> 8); // 寄存器地址高字节
    read_buffer[3] = static_cast<uint8_t>(reg & 0xFF); // 寄存器地址低字节
    read_buffer[4] = static_cast<uint8_t>(num >> 8); // 寄存器数量高字节
    read_buffer[5] = static_cast<uint8_t>(num & 0xFF); // 寄存器数量低字节
    
    auto crc = lookupTableCRC(read_buffer, CMD_READ_SIZE);
    read_buffer[6] = crc >> 8;
    read_buffer[7] = crc & 0xFF;

    #if defined(STM32F407xx)
        // os::lowsyslog("[READ] Trying to lock mutex at %lu\n", chVTGetSystemTimeX());
        // chMtxLock(&serial_mutex);
        // os::lowsyslog("read reg: 0x%04X, num: %d\n", reg, num);

        // 检查写标志，最多等待10ms
        systime_t start = chVTGetSystemTimeX();
        while(write_pending && (chVTTimeElapsedSinceX(start) < MS2ST(10))) {
            chThdSleepMilliseconds(1);
        }
        if(write_pending) {
            ack_read_buffer[0] = 0;
            return ack_read_buffer; // 超时后放弃本次读操作
        }

        serialWrite(port, read_buffer, CMD_R_FRAME_SIZE);


        int count = 0;
        while(count < TIME_OUT_COUNT) {
            size_t ack_read_length = serialRead(port, ack_read_buffer, ACK_READ_BUFFER_SIZE);
            
            if(ack_read_length > ACK_READ_FRAME_SIZE - 1) {
                uint8_t ack_type = checkReadResponse(ack_read_buffer, ACK_READ_BUFFER_SIZE, device_id);
                if(ack_type != READ_ACK_OK) {
                    os::lowsyslog("check read response failed, ack_type: %d\n", ack_type);
                }
                else {
                    #if defined(ENABLE_DEBUG_LOG)
                        os::lowsyslog("ack reg: 0x%04X, num: %d\n", reg, num);
                    #endif
                    // chMtxUnlock(&serial_mutex); // 正常退出解锁
                    return ack_read_buffer;
                }
            }
            count++;

            // 检查写标志，最多等待10ms
            systime_t start = chVTGetSystemTimeX();
            while(write_pending && (chVTTimeElapsedSinceX(start) < MS2ST(10))) {
                chThdSleepMilliseconds(1);
            }
            if(write_pending) {
                return nullptr; // 超时后放弃本次读操作
            }

            serialWrite(port, read_buffer, CMD_R_FRAME_SIZE);
        }
        // os::lowsyslog("[READ] Releasing lock at %lu\n", chVTGetSystemTimeX());
        // chMtxUnlock(&serial_mutex); // 循环结束必须解锁  // 新增

        ack_read_buffer[0] = 0;
        os::lowsyslog("check read response maximum number of count %d\n", count);
        
    #endif

    return ack_read_buffer;
}

/**
 * @brief 
 * 
 * @param buffer 
 * @param length 
 * @param device_id 
 * @param crc_of_right 
 * @return WriteACKType 
 */
WriteACKType checkWriteResponse(uint8_t* buffer, uint16_t length, uint8_t device_id, uint16_t crc_of_right) {
    if (length < ACK_WRITE_FRAME_SIZE) return WRITE_ACK_ERROR_LENGTH;

    uint8_t* ptr = buffer;

    while(!(*ptr == device_id && *(ptr + 1) == CMD_WRITE)){
        ptr++;
        if(ptr > buffer + length - ACK_WRITE_FRAME_SIZE) return WRITE_ACK_ERROR_FRAME;
    }

    uint8_t ack_device_id = *ptr++;
    if(ack_device_id != device_id) return WRITE_ACK_ERROR_ID;
    
    uint8_t function_code = *ptr++;
    if (function_code != CMD_WRITE) return WRITE_ACK_ERROR_FUNCTION;
    // ptr+=1;
    // 直接使用指针读取寄存器地址和值
    uint16_t reg_address = (*ptr++ << 8);
    reg_address |= *ptr++;
    
    uint16_t reg_value = (*ptr++ << 8);
    reg_value |= *ptr++;
    
    // 读取CRC
    uint16_t received_crc = (*ptr++ << 8);
    received_crc |= *ptr;
    
    // 计算CRC
    uint16_t calc_crc = lookupTableCRC((ptr-ACK_WRITE_FRAME_SIZE+1), 6);
    
    if(received_crc != calc_crc) return WRITE_ACK_ERROR_FRAME;

    if(received_crc != crc_of_right) return WRITE_ACK_ERROR_CRC;

    return WRITE_ACK_OK;
}

/**
 * @brief 
 * 
 * @param buffer 
 * @param length 
 * @param device_id 
 * @param function_code 
 * @param crc_of_right 
 * @return ReadACKType 
 */
ReadACKType checkReadResponse(uint8_t* buffer, uint16_t length, uint8_t device_id) {
    if (length < ACK_READ_FRAME_SIZE) return READ_ACK_ERROR_LENGTH;

    uint8_t* ptr = buffer;

    while(!(*ptr == device_id && *(ptr + 1) == CMD_READ)){
        ptr++;
        if(ptr > buffer + length - ACK_READ_FRAME_SIZE) return READ_ACK_ERROR_LENGTH;
    }

    uint8_t ack_device_id = *ptr++;
    if(ack_device_id != device_id) return READ_ACK_ERROR_ID;
    
    uint8_t ack_function_code = *ptr++;
    if (ack_function_code != CMD_READ) return READ_ACK_ERROR_FUNCTION;

    uint8_t data_length = *ptr++;

    ptr += data_length;

    // 计算CRC
    uint16_t calc_crc = lookupTableCRC(buffer, 3 + data_length);

    // 读取CRC
    uint16_t received_crc = (*ptr++ << 8);
    received_crc |= *ptr;
    
    if(received_crc != calc_crc) return READ_ACK_ERROR_FRAME;

    return READ_ACK_OK;
}

/**
 * @brief 
 * 
 * @param buffer 数据缓存区
 * @param length 缓存区长度
 * @return CmdTYPE 解析类型
 */
CmdTYPE parseResponse(uint8_t* buffer, uint16_t length) {
    // 快速长度检查
    if (length < 7) return CMD_ERROR;

    // 使用指针直接访问数据
    uint8_t* ptr = buffer;
    uint8_t device_id = *ptr++;
    mprint("device_id: %02X\n", device_id);
    uint8_t function_code = *ptr++;
    
    switch(function_code) {
        case CMD_WRITE: {
            if (length < 8) return CMD_ERROR;

            // 直接使用指针读取寄存器地址和值
            uint16_t reg_address = (*ptr++ << 8);
            reg_address |= *ptr++;
            
            uint16_t reg_value = (*ptr++ << 8);
            reg_value |= *ptr++;
            
            // 读取CRC
            uint16_t received_crc = (*ptr++ << 8);
            received_crc |= *ptr;
            
            // 计算CRC
            uint16_t calc_crc = lookupTableCRC(buffer, 6);
            
            return (received_crc == calc_crc) ? CMD_WRITE : CMD_ERROR;
        }
        
        case CMD_READ: {
            uint8_t* data_length = ptr++;
            
            // 检查长度是否合理
            if (length < 5 + *data_length) return CMD_ERROR;
            
            // data 数据
            uint16_t data = 0;
            while(ptr < data_length + *data_length) {
                data = (*ptr++ << 8);
                data |= *ptr++;
                mprint("data: %04X\n", data);
            }

            // 跳过数据部分，直接到CRC位置
            // ptr += data_length;
            
            // 读取CRC
            uint16_t received_crc = (*ptr++ << 8);
            received_crc |= *ptr;
            
            // 计算CRC
            uint16_t calc_crc = lookupTableCRC(buffer, 3 + *data_length);
            
            return (received_crc == calc_crc) ? CMD_READ : CMD_ERROR;
        }
    }
    
    return CMD_ERROR;
}

/**
 * @brief CRC计算实现（内存占用小，速度慢）
 * 
 * @param data 
 * @param length 
 * @return uint16_t 
 */
uint16_t calculateCRC(const uint8_t* data, uint16_t length) {
    // 这里需要实现Modbus CRC16计算算法
    uint16_t crc = 0xFFFF;
    for(uint16_t i = 0; i < length; ++i) {
        crc ^= data[i];
        for(int j = 0; j < 8; ++j) {
            if(crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

/**
 * @brief CRC计算实现（使用查表法，更高效）
 * 
 * @param data 
 * @param length 
 * @return uint16_t 
 */
uint16_t lookupTableCRC(const uint8_t* data, uint16_t length) {
    // https://www.modbustools.com/modbus_motor.html#crc
    static const uint16_t crc_table[] = {
        0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
        0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
        0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
        0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
        0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
        0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
        0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
        0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
        0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
        0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
        0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
        0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
        0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
        0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
        0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
        0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
        0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
        0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
        0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
        0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
        0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
        0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
        0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
        0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
        0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
        0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
        0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
        0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
        0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
        0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
        0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
        0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
    };
    
    uint16_t crc = 0xFFFF;
    
    while (length--) {
        uint8_t temp = *data++ ^ crc;
        crc >>= 8;
        crc ^= crc_table[temp];
    }

    if(LittlEndian) {
        crc = (crc >> 8) | (crc << 8);
    }

    return crc;
}
}