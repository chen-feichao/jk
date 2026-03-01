#include "drone_cabinet_hw.hpp"

/**
 * 这里给出与旧 express_cabinet 相同的初始化参数，
 * 这样可以在不依赖 express_cabinet 的前提下复用硬件资源。
 */

// UART6, 115200, 周期参数沿用旧工程设置
drone_task::ModbusTask modbus_task1{6, 115200, 50, 20};

// X 轴测试用电机控制器
drone_motor::ModbusMotorController m3_x_test(
    "m3_x_test",
    6,       // UART6
    0x03,    // 从机地址
    modbus_task1);

