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

// steper_motor.hpp
#pragma once

#include <algorithm>
#include <cstring>
#include <cstdarg>  // 添加这行来支持可变参数
#include <cstdint>
#include <vector>
#include <functional>
#include <math.h>
#include <unistd.h>

#include <hal.h>
#include <zubax_chibios/os.hpp>

namespace steper_motor {

// #define ON 0x0001
// #define OFF 0x0000

struct HallState {
    uint8_t curr;
    uint8_t prev;
};

enum Direction {
    CLOCKWISE = 1,
    COUNTER_CLOCKWISE = -1
};

enum Steper_State {
    STOP = 0,
    START = 1,
    REVERSE = -1
};

void init();
void step(uint32_t pulse_count);

class SteperMotor {
public:
    SteperMotor(PWMDriver *pwmp, pwmchannel_t channel, ioportid_t port_dir, uint16_t pad_dir) 
        : _pwmp(pwmp), _channel(channel), _port_dir(port_dir), _pad_dir(pad_dir) { }

    void init();
    void step(uint32_t pulse_count);
    void setDutyCycle(uint32_t duty_cycle);
    void setRPM(float rpm);
    float getRPM() const;
    void setFreq(uint32_t freq);
    void stop();
    void start(Direction dir);
    void setDir(Direction dir);
    void setReverse(int8_t reverse);
    Steper_State getState();
    Steper_State _state;

private:
    PWMDriver *_pwmp;
    pwmchannel_t _channel;
    ioportid_t _port_dir;
    uint16_t _pad_dir;
    Direction _dir;
    int8_t _reverse;

    float _current_rpm;
    static constexpr uint32_t STEPS_PER_REVOLUTION = 200;  // 假设200步/转，可根据实际电机调整
    static constexpr float MIN_RPM = 0.1f;                  // 最小转速
    static constexpr float MAX_RPM = 3000.0f;               // 最大转速  
};
}