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

#pragma once

#include <cstdint>
#include <vector>
#include <zubax_chibios/os.hpp>
#include <hal.h>
#include <ch.hpp>
#include "sensor.hpp"
#include "drv_hrt.hpp"

using namespace time_literals;

namespace scheduler {

/**
 * @brief 传感器调度器
 * 支持多个传感器以不同频率并发运行
 */
class SensorScheduler : public chibios_rt::BaseStaticThread<1000> {
public:
    static constexpr size_t MAX_SENSORS = 32;
    static constexpr systime_t BASE_PERIOD = 10; // 1ms基础周期

    #ifdef CH_TIME_SCALE_FACTOR
        static constexpr systime_t BASE_PERIOD_SCALED = MS2ST(BASE_PERIOD) * CH_TIME_SCALE; // 10ms基础周期
    #else
        static constexpr systime_t BASE_PERIOD_SCALED = MS2ST(10); // 10ms基础周期
    #endif

    /**
     * @brief 构造函数
     */
    SensorScheduler() 
        : _sensor_count(0)
        , _running(false)
    {
        // 初始化传感器数组和计数器
        for (size_t i = 0; i < MAX_SENSORS; i++) {
            _sensors[i] = {nullptr, 0, 0, 0};
            _tick_counters[i] = 0;
        }
    }

    /**
     * @brief 注册传感器
     * @param sensor 传感器指针
     * @param frequency 更新频率 (Hz)
     * @return true 注册成功，false 注册失败
     */
    bool registerSensor(sensor::SensorBase* sensor, uint32_t frequency) {
        if (_sensor_count >= MAX_SENSORS || sensor == nullptr || frequency == 0) {
            return false;
        }

        uint32_t period_ms = 1000 / frequency;
        if (period_ms == 0) period_ms = 100; // 确保至少100ms

        // #ifdef CH_TIME_SCALE_FACTOR
        //     period_ms = period_ms / CH_TIME_SCALE_FACTOR;
        // #endif

        _sensors[_sensor_count] = {sensor, frequency, period_ms, 0};
        _tick_counters[_sensor_count] = 0;
        _sensor_count++;

        os::lowsyslog("[SensorScheduler] Registered %s at %luHz, period=%0.2fms, total: %d\n", 
                     sensor->getName(), frequency, period_ms * CH_TIME_SCALE_FACTOR, _sensor_count);
        return true;
    }

    /**
     * @brief 取消注册传感器
     * @param sensor 传感器指针
     * @return true 取消成功，false 未找到传感器
     */
    bool unregisterSensor(sensor::SensorBase* sensor) {
        for (size_t i = 0; i < _sensor_count; i++) {
            if (_sensors[i].sensor == sensor) {
                // 移动后面的元素
                for (size_t j = i; j < _sensor_count - 1; j++) {
                    _sensors[j] = _sensors[j + 1];
                    _tick_counters[j] = _tick_counters[j + 1];
                }
                _sensor_count--;
                _sensors[_sensor_count] = {nullptr, 0, 0, 0};
                _tick_counters[_sensor_count] = 0;

                os::lowsyslog("[SensorScheduler] Unregistered sensor %p, total: %d\n", 
                             sensor, _sensor_count);
                return true;
            }
        }
        return false;
    }

    /**
     * @brief 启动调度器线程
     * @return true 启动成功，false 启动失败
     */
    bool startScheduler() {
        if (_running) {
            os::lowsyslog("[SensorScheduler] Already running\n");
            return false;
        }

        _running = true;
        os::lowsyslog("[SensorScheduler] Starting with %d sensors\n", _sensor_count);
        
        // 启动继承的线程
        start(HIGHPRIO - 10);
        return true;
    }

    /**
     * @brief 停止调度器
     */
    void stopScheduler() {
        if (_running) {
            _running = false;
            os::lowsyslog("SensorScheduler: Stopping\n");
            requestTerminate();
        }
    }

    /**
     * @brief 获取已注册的传感器数量
     * @return 传感器数量
     */
    size_t getSensorCount() const {
        return _sensor_count;
    }

    /**
     * @brief 检查调度器是否运行
     * @return true 运行中，false 未运行
     */
    bool isRunning() const {
        return _running;
    }

private:
    /**
     * @brief 传感器条目结构
     */
    struct SensorEntry {
        sensor::SensorBase* sensor;   ///< 传感器指针
        uint32_t frequency;           ///< 更新频率 (Hz)
        uint32_t period_ms;           ///< 更新周期 (ms)
        uint64_t last_update_ms;    ///< 最后更新时间 (ms)
    };

    SensorEntry _sensors[MAX_SENSORS];          ///< 传感器数组
    uint32_t _tick_counters[MAX_SENSORS];       ///< 每个传感器的计数器
    size_t _sensor_count;                       ///< 已注册的传感器数量
    bool _running;                              ///< 运行状态标志

protected:
    /**
     * @brief 主线程函数（覆盖基类的虚函数）
     */
    void main() override;


};

} // namespace scheduler
