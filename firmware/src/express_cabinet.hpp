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

#include "zubax_chibios/sys/sys.hpp"
#define STM32F407xx

#include <ch.hpp>
#include <hal.h>

#include <board/interface_uart.hpp>
#include "../UA_UAVCAN/dsdl/generated/ua/Ahrs.hpp"
#include "../../UA_UAVCAN/dsdl/generated/ua/VehicleState1Hz.hpp"
#include "modbus_task.hpp"
#include "modbus_motor.hpp"
#include "linear_motor.hpp"
#include "steper_motor.hpp"
#include "touch_detection.hpp"
#include "drv_hrt.hpp"
#include "ScheduledWorkItem.hpp"

using namespace time_literals;

// 改为声明
extern modbus_task::ModbusTask modbus_task1;

extern modbus_motor::ModbusMotorController motor_cli;
extern modbus_motor::ModbusMotorController m3_x_test;  // X axis motor for testing

extern linear_motor::LinearMotor linear_motor_cli;

extern linear_motor::SwitchMotor switch_motor_cli;

extern linear_motor::SwitchMotor door_motor_cli;

namespace express_cabinet
{

extern uint16_t cli_putter_num;
extern uint16_t cli_linear_position;
extern uint16_t cli_express_start;
extern uint16_t cli_express_pull;
extern uint16_t cli_express_push;
extern uint16_t cli_express_stop;
extern uint16_t cli_express_home;

extern uint16_t cli_express_mode;
extern uint16_t cli_express_state;
extern uint16_t cli_express_x;

extern bool cli_express_state_change;
extern uint16_t cli_express_box_release;
extern uint16_t cli_express_box_clamp;
extern uint16_t cli_express_start_pull;

extern uint16_t cli_express_drone_clamp;
extern uint16_t cli_express_drone_release;
extern uint16_t cli_express_return_push;

void init();
void stop();

enum ExpressCabinetState {
    None,
    Init ,
    Running,
    Pull,
    Push,
    Stop,
    Error,
};

enum ExpressCabinetInitState {
    //  start
    Start,

    // ModbusMotorController 
    Roller_door,
    Lift_big ,
    X,
    Y,
    Lift_small,
    Fill ,

    // SteperMotor
    Lift_stepper,
    Upper_stepper,
    Middle_stepper,
    Lower_stepper,

    // LinearMotor
    Upper_putter,
    Middle_putter,
    Lower_putter,

    // SwitchMotor 
    Upper_tray_lock,
    Middle_tray_lock,
    Lower_tray_lock,

    Upper_door_lock,
    Middle_door_lock,
    Lower_door_lock,

    ALL_Open,

    Nothing
};

enum ExpressCabinetPullState {
    Pull_ready,
    Pull_start,
    Pull_roller_door_open,
    Pull_fill_open,
    Pull_x_release,
    Pull_y_release,
    Pull_lift_big_x,
    Pull_lift_small_lower,
    Pull_tray_lock_x_open,
    Pull_stepper_run,
    Pull_stepper_stop,
    Pull_lift_big_max,
    Pull_lift_small_pull,
    Pull_box_clamp,
    Pull_box_clamp_x,
    Pull_box_clamp_y,
    Pull_box_release,
    Pull_box_release_x,
    Pull_box_release_y,
    Pull_start_pull,
    Pull_lift_big_x_again,
    Pull_lift_small_lower_again,
    Pull_roller_door_close,
    Pull_stepper_run_again,
    Pull_putter_push_x,
    Pull_tray_lock_x_off,
    Pull_door_lock_x_off,
    Pull_fill_close,
    Pull_end,
    Pull_Error,
    Pull_Nothing
};

enum ExpressCabinetPushState {
    Push_ready,
    Push_start,
    Push_roller_door_open,
    Push_fill_close,
    Push_x_release,
    Push_y_release,

    Push_drone_clamp,
    Push_drone_clamp_x,
    Push_drone_clamp_y,

    Push_fill_open,
    Push_lift_big_x,
    Push_lift_small_lower,
    Push_tray_lock_x_open,
    Push_stepper_run,
    Push_stepper_stop,
    Push_lift_big_max,
    Push_lift_small_push,
    
    Push_drone_release,
    Push_drone_release_x,
    Push_drone_release_y,
    Push_lift_small_pull = 20,

    Push_return,
    Push_lift_big_x_again,
    Push_lift_small_lower_again,
    Push_roller_door_close,
    Push_stepper_pull,
    Push_stepper_pull_stop,
    Push_lift_big_lower,
    Push_return_fill_close,
    Push_end,

    Push_Error,
    Push_Nothing
};

// Encoder position macros definition
// These macros define the target encoder positions for various motors

// Roller door position segment macros
#define ROLLER_DOOR_POS_CLOSE               0           // Position segment 0: Close
#define ROLLER_DOOR_POS_OPEN                1           // Position segment 1: Open
#define ROLLER_DOOR_POS_2                   2           // Position segment 2: Reserved
#define ROLLER_DOOR_POS_3                   3           // Position segment 3: Reserved
#define ENCODER_POS_ROLLER_DOOR_CLOSE       0           // close for roller door
#define ENCODER_POS_ROLLER_DOOR_OPEN        -475000     // Open position for roller door
#define ENCODER_POS_ROLLER_DOOR_3           0           // 3 for roller door
#define ENCODER_POS_ROLLER_DOOR_4           0           // 4 for roller door
const int32_t roller_door_encoder_map[4] = {
    ENCODER_POS_ROLLER_DOOR_CLOSE, 
    ENCODER_POS_ROLLER_DOOR_OPEN,
    ENCODER_POS_ROLLER_DOOR_OPEN, 
    ENCODER_POS_ROLLER_DOOR_OPEN
};

// Lift big position segment macros  
#define LIFT_BIG_POS_LOWER                 0            // Position segment 0: Lower
#define LIFT_BIG_POS_MIDDLE                1            // Position segment 1: Middle  
#define LIFT_BIG_POS_UPPER                 2            // Position segment 2: Upper
#define LIFT_BIG_POS_MAX                   3            // Position segment 3: Max
#define ENCODER_POS_LIFT_BIG_LOWER         0            // lower for lift big
#define ENCODER_POS_LIFT_BIG_MIDDLE        -10000       // middle for lift big
#define ENCODER_POS_LIFT_BIG_UPPER         -20000            // upper for lift big
#define ENCODER_POS_LIFT_BIG_MAX           -30000            // max for lift big
const int32_t lift_big_encoder_map[4] = {
    ENCODER_POS_LIFT_BIG_LOWER, 
    ENCODER_POS_LIFT_BIG_UPPER,
    ENCODER_POS_LIFT_BIG_UPPER, 
    ENCODER_POS_LIFT_BIG_MAX
};

// X axis position segment macros
#define X_POS_RELEASE                       0           // Position segment 0: Release
#define X_POS_CLAMP                         1           // Position segment 1: Clamp
#define X_POS_3                             2           // Position segment 2: Reserved
#define X_POS_4                             3           // Position segment 3: Reserved
#define ENCODER_POS_X_RELEASE               0           // release for X axis
#define ENCODER_POS_X_CLAMP                 -31320      // clamp for X axis
#define ENCODER_POS_X_3                     0           // 3 for X axis
#define ENCODER_POS_X_4                     0           // 4 for X axis
const int32_t x_encoder_map[4] = {
    ENCODER_POS_X_RELEASE, 
    ENCODER_POS_X_CLAMP,
    ENCODER_POS_X_3, 
    ENCODER_POS_X_4
};

// Y axis position segment macros
#define Y_POS_RELEASE                       0           // Position segment 0: Release
#define Y_POS_CLAMP                         1           // Position segment 1: Clamp
#define Y_POS_RELEASE_AGAIN                 2           // Position segment 2: Release again
#define Y_POS_CLAMP_AGAIN                   3           // Position segment 3: Clamp again
#define ENCODER_POS_Y_RELEASE               0           // Home position for Y axis
#define ENCODER_POS_Y_CLAMP                 18000       // Middle position for Y axis
#define ENCODER_POS_Y_RELEASE_AGAIN         6700        // again release for Y axis
#define ENCODER_POS_Y_CLAMP_AGAIN           23090       // again clamp for Y axis
const int32_t y_encoder_map[4] = {
    ENCODER_POS_Y_RELEASE, 
    ENCODER_POS_Y_CLAMP,
    ENCODER_POS_Y_RELEASE_AGAIN, 
    ENCODER_POS_Y_CLAMP_AGAIN
};

// Lift small position segment macros
#define LIFT_SMALL_POS_LOWER                 0          // Position segment 0: Lower
#define LIFT_SMALL_POS_PULL                  1          // Position segment 1: Pull
#define LIFT_SMALL_POS_PUSH                  2          // Position segment 2: Push
#define LIFT_SMALL_POS_4                     3          // Position segment 3: Reserved
#define ENCODER_POS_LIFT_SMALL_LOWER         0          // lower for lift big
#define ENCODER_POS_LIFT_SMALL_PULL        -108000      // middle for lift big
#define ENCODER_POS_LIFT_SMALL_PUSH         -145500     // upper for lift big
#define ENCODER_POS_LIFT_SMALL_4           -1000        // max for lift big
const int32_t lift_small_encoder_map[4] = {
    ENCODER_POS_LIFT_SMALL_LOWER, 
    ENCODER_POS_LIFT_SMALL_PULL,
    ENCODER_POS_LIFT_SMALL_PUSH, 
    ENCODER_POS_LIFT_SMALL_4
};

// Lift fill position segment macros
#define FILL_POS_CLOSE                      0           // Position segment 0: Close
#define FILL_POS_OPEN                       1           // Position segment 1: Open
#define FILL_POS_3                          2           // Position segment 2: Reserved
#define FILL_POS_4                          3           // Position segment 3: Reserved
#define ENCODER_POS_LIFT_FILL_CLOSE         0           // lower for lift big
#define ENCODER_POS_LIFT_FILL_OPEN          -380000     // middle for lift big
#define ENCODER_POS_LIFT_FILL_3             0           // upper for lift big
#define ENCODER_POS_LIFT_FILL_4             0           // max for lift big
const int32_t lift_fill_encoder_map[4] = {
    ENCODER_POS_LIFT_FILL_CLOSE, 
    ENCODER_POS_LIFT_FILL_OPEN,
    ENCODER_POS_LIFT_FILL_3, 
    ENCODER_POS_LIFT_FILL_4
};

// Simple timed state structure
template<typename StateType>
struct TimedState {
    StateType state;           // Current state
    uint32_t enter_ms;       // Time when entered this state (milliseconds)
    uint32_t action_ms;       // Time when action this state (milliseconds)
    uint32_t timeout_ms;       // Timeout duration for this state (0 = no timeout)
    uint32_t action_count;

    // Initialize state
    void init(StateType initial_state, uint32_t timeout = 0) {
        state = initial_state;
        timeout_ms = timeout;
        enter_ms = hrt_absolute_time() / 1000;
        action_ms = hrt_absolute_time() / 1000;
        action_count = 0;
    }

    // Set new state and update time
    void setState(StateType new_state, uint32_t timeout = 0) {
        if (state != new_state) {
            os::lowsyslog("%d -> %d\n", state, new_state);
            state = new_state;
            timeout_ms = timeout;
            enter_ms = hrt_absolute_time() / 1000;
            action_count = 0;
        }
    }

    void resetTime() {
        enter_ms = hrt_absolute_time() / 1000;
        action_ms = hrt_absolute_time() / 1000;
        action_count = 0;
    }

    StateType get() const {
        return state;
    }

    // Get time elapsed in current state (milliseconds)
    uint32_t getTimeInState() const {
        return hrt_absolute_time() / 1000 - enter_ms;
    }

    // update action time (milliseconds)
    void updateActionTime() {
        action_ms = hrt_absolute_time() / 1000;
        action_count++;
    }

    // Get time elapsed in action (milliseconds)
    uint32_t getTimeInAction() const {
        return hrt_absolute_time() / 1000 - action_ms;
    }

    // Get action count
    uint32_t getActionCount() const {
        return action_count;
    }

    // Check if state has timed out
    bool isTimeout() const {
        return (timeout_ms > 0) && (getTimeInState() >= timeout_ms);
    }
};

// Type definitions for your states
typedef TimedState<ExpressCabinetState> ExpressCabinetTimedState;
typedef TimedState<ExpressCabinetInitState> ExpressCabinetInitTimedState;
typedef TimedState<ExpressCabinetPullState> ExpressCabinetPullTimedState;
typedef TimedState<ExpressCabinetPushState> ExpressCabinetPushTimedState;

}
