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

// linear_motor.cpp
#include "linear_motor.hpp"
#include "zubax_chibios/sys/sys.hpp"
#include <algorithm>
#include <stdio.h>
#include <stdlib.h> 

namespace linear_motor {

void init(uint8_t uart_num) {
    os::lowsyslog("[linear_motor] init, uart num: %d\n", uart_num);
}

void LinearMotor::init(ioportid_t port_a, uint16_t pad_a, ioportid_t port_b, uint16_t pad_b) {
    os::lowsyslog("[linear_motor %s] init\n", getName());

    _putter_state = Putter_State::None;
    // 保存霍尔传感器配置
    _hall_port_a = port_a;
    _hall_pad_a = pad_a;
    _hall_port_b = port_b;
    _hall_pad_b = pad_b;
    palSetPadMode(port_a, pad_a, PAL_MODE_INPUT);
    palSetPadMode(port_b, pad_b, PAL_MODE_INPUT);
    // os::lowsyslog("Hall sensors initialized: \nPortA=%p, PadA=%d, \nPortB=%p, PadB=%d\n", 
        // port_a, pad_a, port_b, pad_b);
    
    _hall_state.curr = 0;
    _hall_state.prev = 0;
    _hall_count = 0;
    _direction = CLOCKWISE;
    _dir_reverse = 0;

    _position_max = 900;
}

void LinearMotor::update() {
    uint16_t state_p = 0;
    uint16_t state_n = 0;

    const uint8_t* read_buffer = _task.syncRead(_device_id, _p, 1);
    if(read_buffer[0] == _device_id) {
        state_p = read_buffer[3] << 8;
        state_p |= read_buffer[4];
    }
    read_buffer = _task.syncRead(_device_id, _n, 1);
    if(read_buffer[0] == _device_id) {
        state_n = read_buffer[3] << 8;
        state_n |= read_buffer[4];
        setValid(true);
    }

    if(state_p == 0 && state_n == 1) {
        _putter_state = Putter_State::Pull;
    }
    else if(state_p == 1 && state_n == 0) {
        _putter_state = Putter_State::Push;
    }
    else {
        _putter_state = Putter_State::None;
    }
    
    // os::lowsyslog("--------->\n");
    // os::lowsyslog("[%s] P: %d, N: %d, putter state: %d\n", getName(), state_p, state_n, _putter_state);
}

bool LinearMotor::isValid() const {
    return getValid();
}

void LinearMotor::setPN(uint16_t p, uint16_t n) {
    _p = p;
    _n = n;
}

void LinearMotor::setPosition(uint16_t position) {
    position = std::max(uint16_t(0), std::min(position, uint16_t(2)));
    uint16_t data[2] = {0, 0};
    data[0] = (position >> 1) & 0x01;
    data[1] = position & 0x01;

    modbus_task::WriteCmd cmd_p;
    cmd_p.device_id = _device_id;
    cmd_p.reg = _p;
    cmd_p.reg_num = 1;
    cmd_p.data_length = 2;
    cmd_p.data[0] = data[0];

    modbus_task::WriteCmd cmd_n;
    cmd_n.device_id = _device_id;
    cmd_n.reg = _n;
    cmd_n.reg_num = 1;
    cmd_n.data_length = 2;
    cmd_n.data[0] = data[1];

    if(position == 2) {
        _task.enqueueWrite(cmd_p);
        _task.enqueueWrite(cmd_n);
        _putter_state = Putter_State::Push;
        _hall_count = 0;
    }
    else if(position == 1) {
        _task.enqueueWrite(cmd_p);
        _task.enqueueWrite(cmd_n);
        _putter_state = Putter_State::Pull;
    }
    else {
        _task.enqueueWrite(cmd_p);
        _task.enqueueWrite(cmd_n);
        _putter_state = Putter_State::None;
    }
}

void LinearMotor::readHallSensors() {
    // 直接读取GPIO寄存器
    uint32_t idr_a = _hall_port_a->IDR;
    uint32_t idr_b = _hall_port_b->IDR;
    
    _hall_a = (uint8_t)((idr_a >> _hall_pad_a) & 1U);
    _hall_b = (uint8_t)((idr_b >> _hall_pad_b) & 1U);
    
    // 打印霍尔传感器值
    // os::lowsyslog("Hall A: %d, Hall B: %d\n", _hall_a, _hall_b);
    // os::lowsyslog("Hall A: %u, Hall B: %u\n", _hall_a, _hall_b);
}

void LinearMotor::updateHallState() {
/**
 * @brief 顺时针
 *  Hall A: 0, Hall B: 0
 *  Hall A: 0, Hall B: 1
 *  Hall A: 1, Hall B: 1
 *  Hall A: 1, Hall B: 0
 *  Hall A: 0, Hall B: 0
 *  Hall A: 0, Hall B: 1
 *  Hall A: 1, Hall B: 1
 *  Hall A: 1, Hall B: 0
 *  Hall A: 0, Hall B: 0
 * 
 * @brief 逆时针
 *  Hall A: 0, Hall B: 0
 *  Hall A: 1, Hall B: 0
 *  Hall A: 1, Hall B: 1
 *  Hall A: 0, Hall B: 1
 *  Hall A: 0, Hall B: 0
 *  Hall A: 0, Hall B: 0
 *  Hall A: 1, Hall B: 0
 *  Hall A: 1, Hall B: 1
 *  Hall A: 0, Hall B: 1
 *  Hall A: 0, Hall B: 0
 */
    // 读取霍尔传感器值
    readHallSensors();
    _hall_state.curr = (_hall_a << 1) | _hall_b;
    if(_hall_state.curr != _hall_state.prev) {
        // char curr_str[10];
        // char prev_str[10];
        // itoa(_hall_state.curr, curr_str, 2);
        // itoa(_hall_state.prev, prev_str, 2);
        // os::lowsyslog("Hall state changed: %s -> %s\n", prev_str, curr_str);

        // 方向判断核心逻辑
        // if((_hall_state.prev == 0b00 && _hall_state.curr == 0b01) || 
        //    (_hall_state.prev == 0b01 && _hall_state.curr == 0b11) ||
        //    (_hall_state.prev == 0b11 && _hall_state.curr == 0b10) || 
        //    (_hall_state.prev == 0b10 && _hall_state.curr == 0b00)) {
        //     _direction = CLOCKWISE;
        //     _hall_count++;
        // } else {
        //     _direction = COUNTER_CLOCKWISE;
        //     _hall_count--;
        // }

        // 使用命令判断方向
        if(_putter_state == Putter_State::Push) {
            _direction = CLOCKWISE;
            _hall_count++;
        }
        else if(_putter_state == Putter_State::Pull) {
            _direction = COUNTER_CLOCKWISE;
            _hall_count--;
        }
        
        // if(_hall_count < -2 && _position_init == 0) {
        //     _position_init = 1600;
        // }

        // _position = _position_init + _hall_count;
        if(_hall_count % 50 == 0 && _hall_count != 0) {
            // os::lowsyslog("Direction: %d, Hall count: %d, Position: %d\n", _direction, _hall_count, _position);
        }
        _hall_state.prev = _hall_state.curr;
    }

    if(_hall_count > _position_max) {
        // setPosition(0);
        _hall_count = _position_max - 1;
    }

}

void SwitchMotor::init() {
    os::lowsyslog("[switch %s] uart num: %d, device id: %d, port: %d\n", getName(), _uart_num, _device_id, _port);
}

void SwitchMotor::update() {
    uint16_t switch_state = 0;

    const uint8_t* read_buffer = _task.syncRead(_device_id, _port, 1);
    if(read_buffer[0] == _device_id) {
        switch_state = read_buffer[3] << 8;
        switch_state |= read_buffer[4];
    }
    if(switch_state == 0) {
        _state = SwitchMotor_State::OFF;
    }
    else {
        _state = SwitchMotor_State::ON;
    }
    setValid(true);

    // os::lowsyslog("[switch_motor %d] state: %d, delay_ms: %llu\n", _port, _state, _delay_ms/1000);
}

bool SwitchMotor::isValid() const {
    return getValid();
}

void SwitchMotor::setPort(uint16_t port) {
    _port = port;
}

void SwitchMotor::setState(SwitchMotor_State state) {
    modbus_task::WriteCmd cmd;
    cmd.device_id = _device_id;
    cmd.reg = _port;
    cmd.reg_num = 1;
    cmd.data_length = 2;
    cmd.data[0] = 0;

    if(state == SwitchMotor_State::ON) {
        cmd.data[0] = 1;
        _task.enqueueWrite(cmd);
    }
    else {
        cmd.data[0] = 0;
        _task.enqueueWrite(cmd);
    }

    if (_delay_ms > 0) {
        usleep(_delay_ms*1000);
        cmd.data[0] = 0;
        _task.enqueueWrite(cmd);
        // os::lowsyslog("delay %llu", _delay_ms);
    }

    _state = state;
}

// void SwitchMotor::setState(SwitchMotor_State state, uint16_t time_ms) {
//     modbus_task::WriteCmd cmd;
//     cmd.device_id = _device_id;
//     cmd.reg = _port;
//     cmd.reg_num = 1;
//     cmd.data_length = 2;
//     cmd.data[0] = 0;
    
//     if(state == SwitchMotor_State::ON) {
//         cmd.data[0] = 1;
//         _task.enqueueWrite(cmd);
//     }
//     else {
//         cmd.data[0] = 0;
//         _task.enqueueWrite(cmd);
//     }
//     _task.enqueueWrite(cmd);

//     {
//         usleep(time_ms*1000);
//         cmd.data[0] = 0;
//         _task.enqueueWrite(cmd);
//     }

//     _state = state;
// }
}