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

#pragma once

#include <ch.hpp>
#include <hal.h>

#include "../UA_UAVCAN/dsdl/generated/ua/VboardState.hpp"
#include "../UA_UAVCAN/dsdl/generated/ua/VehicleState1Hz.hpp"
#include "../UA_UAVCAN/dsdl/generated/ua/CommonCMD.hpp"

#include <uavcan/equipment/indication/LightsCommand.hpp>
#include <uavcan/equipment/indication/SingleLightCommand.hpp>
//#include <uavcan/transport/can_acceptance_filter_configurator.hpp>

#include "board/board.hpp"

extern uint16_t blink_freq;
namespace NP_control
{
static constexpr float MIN_FAN_SPEED = 0.2f;
static constexpr float MAX_FAN_SPEED = 1.0f;
static constexpr float DEFAULT_FAN_SPEED = 0.6f;
static constexpr uint8_t ADC1_GRP_BUF_DEPTH = 8;
static constexpr float max_current_limit = 10.0f;
static constexpr uint32_t overload_time = 100000;
enum BODY_DIRECTION
{
	FRONT,
	RIGHT,
	BACK,
	LEFT,
	TOP,
	BOTTOM

};
inline void state_led_back_r(uint8_t value) {palWritePad(GPIOB, 2, ((float)value / 0b11111) > 0.5f ? 1 : 0);}
inline void state_led_back_g(uint8_t value) {palWritePad(GPIOA, 15,((float)value / 0b111111) > 0.5f ? 1 : 0);}
inline void state_led_back_b(uint8_t value) {palWritePad(GPIOB, 3, ((float)value / 0b11111) > 0.5f ? 1 : 0);}

inline void topfan_speed_set(float value) {pwmEnableChannel(&PWMD12, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, value*10000));}
inline void botfan_speed_set(float value) {pwmEnableChannel(&PWMD12, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, value*10000));}

inline void fill_led_left_set(float value) {pwmEnableChannel(&PWMD3, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, value*10000));}
inline void fill_led_right_set(float value) {pwmEnableChannel(&PWMD14, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD14, value*10000));}
inline void fill_led_top_set(float value) {pwmEnableChannel(&PWMD3, 2, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, value*10000));}
inline void fill_led_bot_set(float value) {pwmEnableChannel(&PWMD3, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, value*10000));}

inline void led_force_red() {state_led_back_r(32);state_led_back_g(0);state_led_back_b(0);}
inline void led_force_white() {state_led_back_r(32);state_led_back_g(64);state_led_back_b(32);}
inline void led_force_yellow() {state_led_back_r(32);state_led_back_g(64);state_led_back_b(0);}

template<typename _Tp>
constexpr _Tp constrain(_Tp val, _Tp min_val, _Tp max_val)
{
	return (val < min_val) ? min_val : ((val > max_val) ? max_val : val);
}

void init();

void stop();

}
