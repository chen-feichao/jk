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

namespace fanledadcctrl
{
//#define MAX_SPEED_FAN1 5830   /* 5V up fan*/
//#define MIN_SPEED_FAN1 700
#define MAX_SPEED_FAN1 6150   /* 5V up fan*/
#define MIN_SPEED_FAN1 1100
#define MAX_SPEED_FAN1_U8 255
#define MIN_SPEED_FAN1_U8 (MIN_SPEED_FAN1 * 255 / MAX_SPEED_FAN1)

//#define MAX_SPEED_FAN2 4950   /* 12V bottom fan*/
//#define MIN_SPEED_FAN2 550
#define MAX_SPEED_FAN2 5730   /* 12V bottom fan*/
#define MIN_SPEED_FAN2 850
#define MAX_SPEED_FAN2_U8 255
#define MIN_SPEED_FAN2_U8 (MIN_SPEED_FAN2 * 255/ MAX_SPEED_FAN2)

#define NO_CAPTURE_DETECT_TIMES   20

#define MAX_BRIGHTNESS_LED 255
#define MAX_BRIGHTNESS_LED5 255
#define MAX_BRIGHTNESS_LED6 255

#define THR_BRIGHTNESS_OFF 10
#define THR_BRIGHTNESS_ON  240

#define ADC_GRP1_NUM_CHANNELS   1
#define ADC_GRP1_BUF_DEPTH      8

void init();

void stop();

}
