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
 */

#include "ScheduledWorkItem.hpp"
#include "drv_hrt.hpp"

namespace scheduler {

void SensorScheduler::main() {
    setName("sensor_scheduler");
    
    hrt_abstime start = hrt_absolute_time();

    os::lowsyslog("SensorScheduler: Thread started, start: %llu.%03llu s\n", hrt_absolute_time_to_s(start), hrt_absolute_time_to_ms(start) % 1000);
    os::lowsyslog("BASE_PERIOD = %lu ticks (should be 1ms)\n", BASE_PERIOD);
    
    // 时序验证变量
    uint32_t loop_counter = 0;
    // uint32_t loop_counter_last = 0; 
    hrt_abstime last_check_time = chVTGetSystemTime();
    // hrt_abstime update_time = 0;
    hrt_abstime total_time;
    
    while (_running && !shouldTerminate()) {
        // hrt_abstime elapsed = hrt_elapsed_time(start);

        if(hrt_elapsed_time(last_check_time) > 100_ms) {
            hrt_abstime elapsed = hrt_elapsed_time(last_check_time);
            last_check_time = hrt_absolute_time();
            // os::lowsyslog("[sensor_scheduler]: %llu.%03llu s, %lu loops\n",
            //     hrt_absolute_time_to_s(last_check_time), hrt_absolute_time_to_ms(last_check_time) % 1000, loop_counter);
            loop_counter = 0;
        }

        // 增加循环计数器
        loop_counter++;
        
        // total_time = hrt_absolute_time();
        // 遍历所有传感器
        for (size_t i = 0; i < _sensor_count; i++) {
            if (_sensors[i].sensor == nullptr) continue;
            
            // 检查是否达到更新周期
            if (_tick_counters[i] >= _sensors[i].period_ms) {
                // 获取更新前时间
                hrt_abstime now = hrt_absolute_time();

                // 更新传感器
                _sensors[i].sensor->update();

                // 更新最后更新时间
                _sensors[i].sensor->updateLastUpdateTime();
                _sensors[i].last_update_ms = hrt_absolute_time_to_ms(_sensors[i].sensor->lastUpdateTime());

                // update_time = hrt_elapsed_time(now);
                
                // 重置计数器
                _tick_counters[i] = 0;
                
                // 调试信息
                // os::lowsyslog("[%s] updated: freq=%luHz, period=%lu ms, time=%03llu ms\n", 
                //     _sensors[i].sensor->getName(),
                //     _sensors[i].frequency, 
                //     _sensors[i].period_ms,
                //     hrt_absolute_time_to_ms(update_time));
            }

            // 计算距离之后更新的时间
            // _tick_counters[i] = _tick_counters[i] + BASE_PERIOD + (uint32_t)(hrt_absolute_time_to_ms(update_time)); 
            hrt_abstime elapsed = hrt_absolute_time() / 1000 - _sensors[i].last_update_ms;
            _tick_counters[i] = (uint32_t)( elapsed ); 
        }

        // os::lowsyslog("[sensor_scheduler] total_time: %03llu s\n", hrt_elapsed_time(total_time)/1000);

        // 固定周期运行
        chThdSleepMilliseconds(45);
    }
    
    os::lowsyslog("SensorScheduler: Thread terminated\n");
}

} // namespace scheduler
