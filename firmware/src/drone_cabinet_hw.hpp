#pragma once

#include "drone_task.hpp"
#include "drone_motor.hpp"

/**
 * 硬件资源封装：供 drone_cabinet_controller 使用的全局对象
 *
 * 注意：
 * - 这些对象的定义在 drone_cabinet_hw.cpp 中
 * - 旧的 express_cabinet 模块也可以复用同一个 modbus_task1/m3_x_test
 */

// 全局 Modbus 任务（UART6，用于电机）
extern drone_task::ModbusTask modbus_task1;

// X 轴测试电机，供新快递柜和（可选）旧模块使用
extern drone_motor::ModbusMotorController m3_x_test;

