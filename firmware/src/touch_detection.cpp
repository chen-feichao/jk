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

// touch_detection.cpp
#include "touch_detection.hpp"
#include "zubax_chibios/sys/sys.hpp"
#include <stdlib.h> 

namespace touch_detection {

void init() {
    os::lowsyslog("touch_detection init.");
}

void TouchDetection::init() {
    palSetPadMode(_port, _pad, PAL_MODE_INPUT_PULLUP);
    _state = TouchState::None;
    _state_pre = TouchState::None;
    _toggle_ms = 0;
    setPeriod(1000);
    os::lowsyslog("[touch_detection %s] port: %p, pad: %u, period: %lu\n", getName(), _port, _pad, getPeriod());
}

void TouchDetection::update() {
    _state_pre = _state;
    if(palReadPad(_port, _pad)) {
        _state = TouchState::Touch;
    } else {
        _state = TouchState::Leave;
    }
    setValid(true);
    updateLastUpdateTime();

    if(_state == TouchState::Touch && _state_pre == TouchState::Leave) {
        _toggle_ms = hrt_absolute_time();
    }
    // os::lowsyslog("[touch_detection %s] last_update_time: %llu, state: %s\n", getName(), lastUpdateTime(), _state == TouchState::Touch ? "Touch" : "Leave");
}

bool TouchDetection::isValid() const {
    return getValid();
}

void TouchDetection::resetToggleTime() {
    _toggle_ms = 0;
}

hrt_abstime TouchDetection::getToggleTime() const {
    return _toggle_ms;
}

}