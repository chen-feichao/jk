# 自动化柜子控制系统 - 快速开始指南

## 系统概述

本系统实现了一个三层状态机的自动化柜子控制系统，用于无人机货物的自动收纳和管理。

## 硬件连接

### GPIO输入引脚（所有输入低电平有效）

| 引脚 | 功能 |
|------|------|
| PD0  | X轴起始限位开关 |
| PE12 | X轴终点限位开关 |
| PE14 | Y轴起始限位开关 |
| PE15 | Y轴终点限位开关 |
| PC4  | 上柜子光栅传感器 |
| PA7  | 中柜子光栅传感器 |
| PA8  | 下柜子光栅传感器 |

### 串口通信

- **UART6** (115200): 控制XY轴电机和下料门
- **UART3** (38400): 控制上中下三个柜门

## 编译和烧录

```bash
cd firmware
make clean
make -j4

# 烧录固件（根据您的工具选择）
# 使用JLink
./tools/flash_jlink.sh

# 或使用STLink  
./tools/flash_stlink.sh
```

## 工作流程

系统启动后自动运行以下流程：

```
1. 系统初始化
   ↓
2. 假设飞机已降落 (Layer 1状态)
   ↓
3. 自动触发存货流程 (Layer 2)
   ├─ 回收无人机 (XY轴移动到起始→终点)
   ├─ 打开下料门卸货
   ├─ 检测光栅传感器确定存储位置
   ├─ 打开目标柜门
   ├─ 等待货物落入
   └─ 关闭柜门
   ↓
4. 存储完成
```

## 日志调试

系统会通过UART1 (115200) 输出详细日志：

```
[CabinetController] Initializing...
[CabinetController] GPIO configuration complete
[CabinetController] Layer2 State: 0 -> 1
[CabinetController] Moving XY axis to start position
[CabinetController] UART6 TX: 1234
...
```

## 存储逻辑

货物优先存放到最低的空柜子：

- 下柜子空 → 存入下柜子
- 下柜子满，中柜子空 → 存入中柜子
- 下中都满，上柜子空 → 存入上柜子
- 全满 → 报错

## 状态监控

可以在代码中查询系统状态：

```cpp
auto& controller = cabinet_controller::getInstance();
const auto& status = controller.getStatus();

// 查看当前状态
CargoStorageState layer2_state = status.layer2_state;

// 查看柜子占用情况
bool upper_has_cargo = status.cabinets[0].has_cargo;
bool middle_has_cargo = status.cabinets[1].has_cargo;
bool lower_has_cargo = status.cabinets[2].has_cargo;
```

## 常见问题

### Q: 系统不工作？
A: 检查日志输出，确认GPIO引脚连接正确，限位开关是否正常。

### Q: 限位开关不响应？
A: 确认限位开关为常开触点，触发时低电平。系统内部已配置上拉。

### Q: 光栅传感器检测不到货物？
A: 确认传感器输出为低电平有效，货物遮挡时输出低电平。

### Q: 串口控制命令需要修改？
A: 当前使用测试数据"1234"，请修改 `cabinet_controller.cpp` 中的 `sendUart6Command()` 和 `sendUart3Command()` 函数。

## 注意事项

1. ⚠️ **安全第一**: 在硬件测试时确保人员安全，XY轴运动范围清空障碍物
2. ⚠️ **限位保护**: 务必正确连接限位开关，防止电机超程
3. ⚠️ **电源要求**: 确保电源能够同时驱动XY轴电机和柜门电机
4. ⚠️ **串口协议**: 根据实际电机控制器协议修改通信命令

## 技术支持

详细技术文档请参考：
- `firmware/src/CABINET_CONTROLLER_README.md` - 完整技术文档
- `work_report.md` - 开发日报

## 许可证

GNU General Public License v3.0

