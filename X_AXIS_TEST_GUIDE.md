# X轴多位置测试指南

## ⚠️ 重要说明

### 串口功能区分

**串口6 (UART6)** - 电机控制通道
- 用途：发送 Modbus 命令控制 X 轴电机
- 数据格式：二进制 Modbus 协议数据（不可读）
- 波特率：115200
- **❌ 不会显示测试日志**

**调试串口** - 日志输出通道
- 用途：输出系统日志和测试信息
- 数据格式：可读文本
- 通常是：UART1 或 USB 虚拟串口
- **✅ 在这里查看测试日志**

---

## 📋 测试流程

### 1. 编译并烧录固件
```bash
cd /home/cfc/PX4/UA_PCI_F4/UA_PCI_JK
cd build
make
# 烧录到设备
```

### 2. 连接调试串口
- 找到调试串口（通常标注为 DEBUG 或 UART1）
- 使用串口工具连接（minicom, screen, PuTTY 等）
- 波特率通常为 115200

### 3. 连接电机到串口6
- 确保 X 轴电机（设备ID: 0x03）连接到 UART6
- 检查电源和通信线

### 4. 上电启动

系统启动后，你会在**调试串口**看到：

```
[drone_cabinet] Init start
[drone_cabinet] Initializing X-axis test motor...
[drone_cabinet] X-axis motor initialized with position map [0, -10000, -20000, -31320]
[drone_cabinet] Init done
[drone_cabinet] *** ENTERING X-AXIS TEST MODE ***
[drone_cabinet] Motor control via UART6 (Modbus)
[drone_cabinet] Debug logs via this serial port

========================================
X-AXIS TEST MODE STARTED (UART6)
========================================
Test will cycle through 4 positions:
  Pos 0: Encoder 0
  Pos 1: Encoder -10000
  Pos 2: Encoder -20000
  Pos 3: Encoder -31320
Hold time: 3 seconds per position
========================================

[X-axis Test] Moving to position 0 (encoder target: 0)
[X-axis Test] Reached position 0 (encoder: 15)
[X-axis Test] Motor state - Enable: 1, Position: 0, Speed: 80, Encoder: 15

[X-axis Test] Moving to position 1 (encoder target: -10000)
[X-axis Test] Reached position 1 (encoder: -9985)
[X-axis Test] Motor state - Enable: 1, Position: 1, Speed: 120, Encoder: -9985

[X-axis Test] Current position: 1, Encoder: -9985, Test running...

[X-axis Test] Moving to position 2 (encoder target: -20000)
...
```

---

## 🔍 检查串口6的Modbus通信

如果你想验证串口6有数据发送，可以用**逻辑分析仪或示波器**查看：

### Modbus写命令格式 (功能码 0x10)
```
[设备ID] [0x10] [寄存器高] [寄存器低] [数量高] [数量低] [字节数] [数据高] [数据低] [CRC高] [CRC低]
```

例如：设置位置0
```
03 10 03 05 00 01 02 00 00 [CRC] [CRC]
```

---

## 🐛 故障排查

### 问题1: 调试串口没有日志输出
✅ **检查项**:
- 调试串口连接是否正确
- 波特率设置是否匹配（通常115200）
- 设备是否正常上电启动

### 问题2: 串口6 (TTL) 没有数据输出
✅ **检查项**:
- 用示波器或逻辑分析仪监测串口6的TX引脚
- 检查初始化日志是否显示 `modbus_task1 started`
- 波特率：115200, 8N1
- 预期看到周期性的Modbus数据包（约每50ms一次）

### 问题3: 电机不动作
✅ **检查项**:
- 串口6连接是否正确
- 电机设备ID是否为 0x03
- 电机电源是否接通
- 检查电机使能状态
- 查看日志中是否有 Modbus 错误信息

### 问题4: 编码器值不变化
✅ **检查项**:
- 检查 Modbus 通信是否正常
- 查看日志中的编码器值
- 确认电机驱动器工作正常
- 检查电机是否正确响应位置命令

---

## 🛑 停止测试

测试会**无限循环**运行，要停止测试：

1. **重启设备**
2. **修改代码恢复原功能**后重新编译

---

## 📊 预期行为

- 电机循环移动：位置0 → 1 → 2 → 3 → 0 → ...
- 每个位置停留 3 秒
- 每 5 秒打印一次当前状态
- 移动到新位置时打印详细信息

---

## 🔧 修改测试参数

在 `drone_cabinet_controller.cpp` 中修改：

```cpp
// 位置映射（第122行）
const int32_t x_test_encoder_map[4] = {0, -10000, -20000, -31320};

// 停留时间（第399行）
const uint32_t HOLD_TIME_MS = 3000;  // 改为你想要的毫秒数

// 位置容差（第400行）
const int32_t POSITION_THRESHOLD = 500;  // 改为你的容差值
```

---

## 📞 技术支持

如果测试无法正常运行，请提供：
1. 调试串口的完整日志输出
2. 电机型号和设备ID
3. 硬件连接示意图

---

**最后更新**: 2025-11-02

