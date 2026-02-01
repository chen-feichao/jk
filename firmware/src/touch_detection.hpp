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

// touch_detection.hpp
#pragma once

#include <cstring>
#include <cstdint>
#include <math.h>
#include <unistd.h>

#include <hal.h>
#include <zubax_chibios/os.hpp>

#include "drv_hrt.hpp"
#include "sensor.hpp"

namespace touch_detection {

enum TouchState {
    None = 0,
    Touch = 1,
    Leave = 2,
};

void init();

class TouchDetection : public sensor::SensorBase {
public:
    TouchDetection(const char* name, ioportid_t port, uint16_t pad) 
        : sensor::SensorBase(name)
        , _port(port)
        , _pad(pad) { }

    void init();
    // TouchState getState();
    void update() override;
    bool isValid() const override;
    TouchState _state;
    TouchState _state_pre;
        
    void resetToggleTime();
    hrt_abstime getToggleTime() const;
    
private:
    ioportid_t _port;
    uint16_t _pad;
    hrt_abstime _toggle_ms;
};
}