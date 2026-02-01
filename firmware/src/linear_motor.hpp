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

// linear_motor.hpp
#pragma once

#include <cstring>
#include <cstdarg>  // 添加这行来支持可变参数
#include <cstdint>
#include <math.h>
#include <unistd.h>

#include <hal.h>
#include <zubax_chibios/os.hpp>

#include "drv_hrt.hpp"
#include "modbus_task.hpp"
#include "sensor.hpp"

namespace linear_motor {

// #define ON 0x0001
// #define OFF 0x0000

struct HallState {
    uint8_t curr;
    uint8_t prev;
};

enum Direction {
    CLOCKWISE = 1,
    COUNTER_CLOCKWISE = 0
};

enum Putter_State {
    None = 0,
    Pull = 1,
    Push = 2,
};

void init(uint8_t uart_num);

class LinearMotor : public sensor::SensorBase {
public:
    LinearMotor(const char* name, uint8_t uart_num, uint8_t device_id, modbus_task::ModbusTask& task, uint16_t p, uint16_t n)
        : sensor::SensorBase(name)
        , _uart_num(uart_num)
        , _device_id(device_id)
        , _task(task)
        , _p(p)
        , _n(n)
    { 
        // setPeriod(100);
    }

    void init(ioportid_t port_a, uint16_t pad_a, ioportid_t port_b, uint16_t pad_b);
    void setPN(uint16_t p, uint16_t n);
    void setPosition(uint16_t position);

    // 实现传感器基类的纯虚函数
    void update() override;
    bool isValid() const override;
    
    // 添加获取霍尔传感器值的函数
    uint16_t getHallValueA() const { return _hall_a; }
    uint16_t getHallValueB() const { return _hall_b; }
    void readHallSensors();  // 读取霍尔传感器值
    void updateHallState();  // 更新霍尔传感器状态

    Putter_State getState() const { return _putter_state; }

private:
    const std::string _name;
    uint8_t _uart_num;
    uint8_t _device_id;
    modbus_task::ModbusTask& _task;
    uint16_t _p;
    uint16_t _n;
    Putter_State _putter_state;
    int16_t _position_init;
    int16_t _position;
    int16_t _position_max;

    ioportid_t _hall_port_a;    // 霍尔传感器A的端口
    uint16_t _hall_pad_a;       // 霍尔传感器A的引脚
    ioportid_t _hall_port_b;    // 霍尔传感器B的端口
    uint16_t _hall_pad_b;       // 霍尔传感器B的引脚

    uint8_t _hall_a;            // 霍尔传感器A的值
    uint8_t _hall_b;            // 霍尔传感器B的值

    HallState _hall_state;      // 霍尔传感器状态
    int16_t _hall_count;        // 霍尔传感器计数
    uint8_t _direction;         // 方向
    uint8_t _dir_reverse;       // 方向反转
};

enum SwitchMotor_State {
    OFF = 0,
    ON = 1
};

class SwitchMotor : public sensor::SensorBase {
public:
    SwitchMotor(const char* name, uint8_t uart_num, uint8_t device_id, modbus_task::ModbusTask& task, uint16_t port, hrt_abstime delay_ms = 0)
        : sensor::SensorBase(name)
        , _uart_num(uart_num)
        , _device_id(device_id)
        , _task(task)
        , _port(port)
        , _delay_ms(delay_ms)
    { }

    void init();

    // 实现传感器基类的纯虚函数
    void update() override;
    bool isValid() const override;

    void setPort(uint16_t port);
    void setState(SwitchMotor_State state);
    // void setState(SwitchMotor_State state, uint16_t time_ms);
    SwitchMotor_State getState() const { return _state; }

private:
    const std::string _name;
    uint8_t _uart_num;
    uint8_t _device_id;
    modbus_task::ModbusTask& _task;
    uint16_t _port;
    hrt_abstime _delay_ms;
    SwitchMotor_State _state;
};

}