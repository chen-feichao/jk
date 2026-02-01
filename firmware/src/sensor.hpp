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
#include <string>
#include <zubax_chibios/os.hpp>
#include <hal.h>
#include <drv_hrt.hpp>

namespace sensor {

/**
 * @brief 传感器基类
 * 定义了所有传感器必须实现的基本接口
 */
class SensorBase {
public:
    /**
     * @brief 构造函数
     * @param period_ms 更新间隔（毫秒）
     */
    SensorBase(const char* name, uint32_t period_ms = 100) 
        : _period_ms(period_ms)
        , _last_update_time(0)
        , _is_valid(false)
    {
        // 使用 strncpy 安全复制字符串，确保以 null 结尾
        if (name) {
            strncpy(_name, name, sizeof(_name) - 1);
            _name[sizeof(_name) - 1] = '\0';  // 确保字符串以 null 结尾
        } else {
            strncpy(_name, "Unknown", sizeof(_name) - 1);
            _name[sizeof(_name) - 1] = '\0';
        }
    }

    /**
     * @brief 虚析构函数
     */
    virtual ~SensorBase() = default;

    /**
     * @brief 更新传感器数据（纯虚函数）
     * 子类必须实现具体的数据更新逻辑
     */
    virtual void update() = 0;

    /**
     * @brief 检查传感器数据是否有效（纯虚函数）
     * @return true 数据有效，false 数据无效
     */
    virtual bool isValid() const = 0;

    /**
     * @brief 获取最后更新时间（纯虚函数）
     * @return 最后更新的系统时间
     */
    hrt_abstime lastUpdateTime() const {
        return _last_update_time;
    }

    /**
     * @brief 检查是否需要更新
     * @return true 需要更新，false 不需要更新
     */
    bool needsUpdate() const {
        // #if defined(STM32F407xx)
        //     systime_t current_time = chVTGetSystemTimeX();
        //     return chVTTimeElapsedSinceX(_last_update_time) >= MS2ST(_period_ms);
        // #else
        //     return true; // 非STM32平台总是返回true
        // #endif
        return true;
    }

    /**
     * @brief 获取更新间隔
     * @return 更新间隔（毫秒）
     */
    uint32_t getPeriod() const {
        return _period_ms;
    }

    /**
     * @brief 设置更新间隔
     * @param interval_ms 新的更新间隔（毫秒）
     */
    void setPeriod(uint32_t interval_ms) {
        _period_ms = interval_ms;
    }
    
    /**
     * @brief 获取传感器名称
     * @return 传感器名称
     */
     const char* getName() const {
        return _name;
    }

    /**
     * @brief 更新最后更新时间
     * 在子类的update()函数中调用
     */
     void updateLastUpdateTime() {
        #if defined(STM32F407xx)
            _last_update_time = hrt_absolute_time();
        #endif
    }

protected:
    /**
     * @brief 设置数据有效性
     * @param valid 数据是否有效
     */
    void setValid(bool valid) {
        _is_valid = valid;
    }

    /**
     * @brief 获取数据有效性（供子类使用）
     * @return 数据是否有效
     */
    bool getValid() const {
        return _is_valid;
    }
    
private:
    static constexpr size_t MAX_NAME_LENGTH = 32;  // 定义最大名称长度
    char _name[MAX_NAME_LENGTH];                   // 使用固定长度字符数组代替 std::string
    uint32_t _period_ms;   ///< 更新间隔（毫秒）
    hrt_abstime _last_update_time;    ///< 最后更新时间
    bool _is_valid;                 ///< 数据有效性标志
};

} // namespace sensor
