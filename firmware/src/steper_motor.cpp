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

// steper_motor.cpp
#include "steper_motor.hpp"
#include <algorithm>
#include <stdio.h>
#include <stdlib.h> 

#define STM32F407xx

namespace steper_motor {

// uint32_t pwm_frequency = 84000000;
// uint32_t pwm_period = 8400;
uint32_t pwm_frequency = 1000000;
uint32_t pwm_period = 100;
uint32_t pwm_duty_cycle = 4200;
uint32_t pwm_percent = pwm_period / 100;

static PWMConfig pwm3cfg = {
    pwm_frequency,                                   /* 10kHz PWM clock frequency.  */
    pwm_period,                                      /* PWM period is 100 cycles.    */
    NULL,
    {
        {PWM_OUTPUT_ACTIVE_HIGH, NULL},            /* PB4 */
        {PWM_OUTPUT_ACTIVE_HIGH, NULL},         /* PB5 */
        {PWM_OUTPUT_DISABLED, NULL},
        {PWM_OUTPUT_ACTIVE_HIGH, NULL}          /* PB1 */
    },
    /* HW dependent part.*/
    0,  //cr2
    0,  //bdtr
    0   //dier
    };

static PWMConfig pwm4cfg = {
    pwm_frequency,                                   /* 10kHz PWM clock frequency.  */
    pwm_period,                                      /* PWM period is 100 cycles.    */
    NULL,
    {
        {PWM_OUTPUT_DISABLED, NULL},
        {PWM_OUTPUT_DISABLED, NULL},
        {PWM_OUTPUT_DISABLED, NULL},
        {PWM_OUTPUT_ACTIVE_HIGH, NULL}         /* PD15 */
    },
    /* HW dependent part.*/
    0,  //cr2
    0,  //bdtr
    0   //dier
    };


void init() {
    os::lowsyslog("[steper_motor] init.\n");
    // 初始化定时器pwm
    pwmStart(&PWMD3, &pwm3cfg); 
    pwmStart(&PWMD4, &pwm4cfg);

    palSetPadMode(GPIOD, 15, PAL_MODE_ALTERNATE(2) 
                            | PAL_STM32_OTYPE_PUSHPULL 
                            | PAL_STM32_OSPEED_HIGHEST);

    palSetPadMode(GPIOB, 1, PAL_MODE_ALTERNATE(2) 
                            | PAL_STM32_OTYPE_PUSHPULL 
                            | PAL_STM32_OSPEED_HIGHEST);
    palSetPadMode(GPIOB, 4, PAL_MODE_ALTERNATE(2) 
                            | PAL_STM32_OTYPE_PUSHPULL 
                            | PAL_STM32_OSPEED_HIGHEST);

    palSetPadMode(GPIOB, 5, PAL_MODE_ALTERNATE(2) 
                            | PAL_STM32_OTYPE_PUSHPULL 
                            | PAL_STM32_OSPEED_HIGHEST);

    pwmEnableChannel(&PWMD3, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, pwm_duty_cycle));	//T3C4	PB1
    pwmEnableChannel(&PWMD3, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, pwm_duty_cycle));	//T3C1	PB4
    pwmEnableChannel(&PWMD3, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, pwm_duty_cycle));	//T3C2	PB5

    pwmEnableChannel(&PWMD4, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD4, pwm_duty_cycle));	//T4C2	PD15

}


void step(uint32_t pulse_count) {
    // 配置PWM为脉冲模式（频率=1MHz，周期=1000对应1ms周期）
    // pwm4cfg.frequency = 1000000;  // 1MHz时钟
    // pwm4cfg.period    = 1000;     // 1ms周期（1kHz频率）
    // pwmStop(&PWMD4);
    // pwmStart(&PWMD4, &pwm4cfg);
    // // 生成指定数量的脉冲（每个脉冲高电平500ns，低电平500ns）
    // pwmEnableChannel(&PWMD4, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD4, 50)); // 50%占空比
    // chThdSleepMicroseconds(pulse_count * 1000); // 每个脉冲1ms
    // pwmDisableChannel(&PWMD4, 1);

    pwmEnableChannel(&PWMD4, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD4, pwm_duty_cycle)); // 50%占空比
    chThdSleepMilliseconds(pulse_count); // 每个脉冲持续1ms
    pwmDisableChannel(&PWMD4, 3);
}

void SteperMotor::init() {
    pwmEnableChannel(_pwmp, _channel, PWM_PERCENTAGE_TO_WIDTH(_pwmp, 0));
    palSetPadMode(_port_dir, _pad_dir, PAL_MODE_OUTPUT_PUSHPULL);
    // 设置方向引脚为低电平
    // palClearPad(_port_dir, _pad_dir);
    setReverse(1);
    setDir(Direction::CLOCKWISE);
    setFreq(10000);
    stop();
}

void SteperMotor::step(uint32_t pulse_count) {
    pwmEnableChannel(_pwmp, _channel, PWM_PERCENTAGE_TO_WIDTH(_pwmp, pwm_duty_cycle));
    chThdSleepMilliseconds(pulse_count);
}

void SteperMotor::setRPM(float rpm) {
    // 限制RPM在有效范围内
    if (rpm < MIN_RPM) {
        rpm = MIN_RPM;
    } else if (rpm > MAX_RPM) {
        rpm = MAX_RPM;
    }
    
    _current_rpm = rpm;
    
    // 计算步进频率 (Hz) = RPM * 步数/转 / 60
    float step_frequency = (rpm * STEPS_PER_REVOLUTION) / 60.0f;
    
    // 动态调整PWM频率来匹配步进频率
    // 方法1：重新配置并重启PWM
    PWMConfig new_pwm4cfg = pwm4cfg;  // 复制原配置
    
    // 根据步进频率计算新的PWM频率
    // PWM频率应该比步进频率高很多倍，确保平滑控制
    float pwm_freq_multiplier = 50.0f;  // 可调整
    uint32_t new_pwm_freq = static_cast<uint32_t>(step_frequency * pwm_freq_multiplier);
    
    // 限制PWM频率范围
    if (new_pwm_freq < 1000) new_pwm_freq = 1000;      // 最小1kHz
    if (new_pwm_freq > 100000) new_pwm_freq = 100000;   // 最大100kHz
    
    new_pwm4cfg.frequency = new_pwm_freq;
    new_pwm4cfg.period = pwm_frequency / new_pwm_freq;
    
    // 停止当前PWM，重新配置，再启动
    pwmStop(&PWMD4);
    pwmStart(&PWMD4, &new_pwm4cfg);
    
    // 重新启用通道
    pwmEnableChannel(&PWMD4, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD4, pwm_duty_cycle));
}

float SteperMotor::getRPM() const {
    return _current_rpm;
}

void SteperMotor::setFreq(uint32_t freq) {
    // 只允许设置1kHz到10kHz之间的频率
    if (freq < 1000) {
        freq = 1000;
    } else if (freq > 50000) {
        freq = 50000;
    }

    PWMConfig new_cfg;

    // 这里假设_pwm4cfg是PWM4的配置结构体，且PWMD4用于控制
    if(_pwmp == &PWMD3) {
        new_cfg = pwm3cfg;
        new_cfg.frequency = freq * 100;
    } else if(_pwmp == &PWMD4) {
        new_cfg = pwm4cfg;
        new_cfg.frequency = freq * 100;
    }
    // 保持period不变，或者根据需要调整
    pwmStop(_pwmp);
    pwmStart(_pwmp, &new_cfg);
    pwmEnableChannel(_pwmp, _channel, PWM_PERCENTAGE_TO_WIDTH(_pwmp, 5000)); // 50%占空比，可根据实际调整
}

void SteperMotor::stop() {
    pwmDisableChannel(_pwmp, _channel);
    _state = Steper_State::STOP;
}

void SteperMotor::start(Direction dir) {
    pwmEnableChannel(_pwmp, _channel, PWM_PERCENTAGE_TO_WIDTH(_pwmp, 5000)); // 50%占空比，可根据实际调整
    setDir(dir);
    if((_dir * _reverse) == Direction::CLOCKWISE) {
        _state = Steper_State::START;
    }
    else {
        _state = Steper_State::REVERSE;
    }
}

void SteperMotor::setDir(Direction dir) {
    _dir = static_cast<Direction>(dir * _reverse);
    if (_dir == Direction::CLOCKWISE) {
        palSetPad(_port_dir, _pad_dir);
    } else {
        palClearPad(_port_dir, _pad_dir);
    }
}

void SteperMotor::setReverse(int8_t reverse) {
    _reverse = reverse;
    setDir(_dir);
}

Steper_State SteperMotor::getState() {
    return _state;
}
}