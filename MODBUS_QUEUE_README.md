# UART3 Modbus命令队列使用说明

## 概述

UART3串口被多个Modbus设备共享：
- **门控制器** (地址 0x02)
- **气象站** (地址 0x01)

为避免总线冲突，所有命令必须通过队列系统，以**100ms间隔**依次发送。

## 核心机制

### 1. 命令入队（不直接发送）
所有UART3的Modbus命令都需要先**入队**，由队列处理器统一管理发送时机。

### 2. 自动发送处理
- 队列处理器在 `update()` 中每50ms调用一次
- 每100ms从队列取出一个命令发送
- 如果命令期待响应，等待最多50ms接收设备回复
- 无论是否收到响应，都会继续处理下一个命令

### 3. 响应处理
- 每个命令发送后，系统会自动等待设备响应
- 响应数据会打印到日志中
- 超时时间：50ms

## 使用示例

### 方式1：使用现有门控制函数（推荐）

现有的门控制函数已经自动使用队列，无需修改：

```cpp
// 这些函数已经自动入队，不是直接发送
sendUpperDoorOpen();       // 上层门开门
sendUpperDoorClose();      // 上层门关门
sendMiddleDoorOpen();      // 中层门开门
sendMiddleDoorClose();     // 中层门关门
```

### 方式2：手动创建并入队命令

如果需要发送气象站查询或其他自定义命令：

```cpp
// 创建Modbus命令
ModbusCommand cmd;

// 设置设备地址
cmd.device_addr = MODBUS_ADDR_WEATHER_STATION;  // 0x01 气象站

// 设置命令数据（不含CRC，系统会自动添加）
// 例如：读取寄存器 (功能码03)
cmd.data[0] = 0x01;  // 设备地址
cmd.data[1] = 0x03;  // 功能码：读保持寄存器
cmd.data[2] = 0x00;  // 起始寄存器高字节
cmd.data[3] = 0x00;  // 起始寄存器低字节
cmd.data[4] = 0x00;  // 寄存器数量高字节
cmd.data[5] = 0x0A;  // 寄存器数量低字节 (读取10个寄存器)
cmd.data_len = 6;

// 设置是否期待响应
cmd.expect_response = true;

// 设置调试标签（可选，用于日志）
cmd.debug_label = "Read weather data";

// 将命令加入队列
if (enqueueModbusCommand(cmd)) {
    os::lowsyslog("Weather query command enqueued\n");
} else {
    os::lowsyslog("ERROR: Queue is full!\n");
}
```

### 方式3：批量入队

可以连续入队多个命令，系统会按顺序以100ms间隔发送：

```cpp
// 依次入队3个命令
ModbusCommand cmd1, cmd2, cmd3;

// 配置cmd1: 打开上层门
cmd1.data[0] = 0x02;
cmd1.data[1] = 0x06;
cmd1.data[2] = 0x00;
cmd1.data[3] = 0x01;
cmd1.data[4] = 0x00;
cmd1.data[5] = 0x01;
cmd1.data_len = 6;
cmd1.expect_response = true;
cmd1.debug_label = "Upper door open";

// 配置cmd2: 查询气象站温度
cmd2.data[0] = 0x01;
cmd2.data[1] = 0x03;
cmd2.data[2] = 0x00;
cmd2.data[3] = 0x00;
cmd2.data[4] = 0x00;
cmd2.data[5] = 0x02;
cmd2.data_len = 6;
cmd2.expect_response = true;
cmd2.debug_label = "Read temperature";

// 配置cmd3: 关闭上层门
cmd3.data[0] = 0x02;
cmd3.data[1] = 0x06;
cmd3.data[2] = 0x00;
cmd3.data[3] = 0x01;
cmd3.data[4] = 0x00;
cmd3.data[5] = 0x00;
cmd3.data_len = 6;
cmd3.expect_response = true;
cmd3.debug_label = "Upper door close";

// 入队（总耗时约300ms）
enqueueModbusCommand(cmd1);  // t=0ms 发送
enqueueModbusCommand(cmd2);  // t=100ms 发送
enqueueModbusCommand(cmd3);  // t=200ms 发送
```

## 配置参数

可在头文件中修改这些参数：

```cpp
#define MODBUS_CMD_QUEUE_SIZE       32      // 队列容量（最多32条命令）
#define MODBUS_MAX_DATA_LEN         32      // 单条命令最大长度
#define MODBUS_SEND_INTERVAL_MS     100     // 发送间隔（100ms）
#define MODBUS_RESPONSE_TIMEOUT_MS  50      // 响应超时（50ms）
```

## 日志输出示例

```
[Modbus Queue] Enqueued: Upper door open (queue size: 1)
[Modbus Queue] Sent: Upper door open | Queue remaining: 0
[Modbus TX] 02 06 00 01 00 01 9A 0B
[Modbus RX] 8 bytes: 02 06 00 01 00 01 9A 0B
[Modbus Queue] Response received (8 bytes)
```

## 注意事项

1. **不要直接调用 `sdWrite(SERIAL_PORT_DOOR_CONTROL, ...)`**  
   所有UART3发送必须通过队列，否则会造成总线冲突

2. **队列容量有限（32条）**  
   如果队列满了，`enqueueModbusCommand()` 会返回 `false`

3. **发送时机由系统控制**  
   命令入队后不会立即发送，而是等待100ms间隔轮到它时才发送

4. **响应会自动打印**  
   设备响应会自动打印到日志，应用层暂时无需额外处理

## 后续扩展

如果需要在应用层处理响应数据，可以：
1. 添加回调函数到 `ModbusCommand` 结构体
2. 在 `processModbusQueue()` 中调用回调并传递响应数据
3. 或者添加一个响应队列，由应用层轮询读取

## 迁移指南

### 旧代码（直接发送）
```cpp
uint8_t cmd[] = {0x02, 0x06, 0x00, 0x01, 0x00, 0x01};
sendModbusCommand(cmd, 6);  // 旧方法会自动转为入队
```

### 新代码（显式入队）
```cpp
ModbusCommand cmd;
cmd.data[0] = 0x02;
cmd.data[1] = 0x06;
cmd.data[2] = 0x00;
cmd.data[3] = 0x01;
cmd.data[4] = 0x00;
cmd.data[5] = 0x01;
cmd.data_len = 6;
cmd.expect_response = true;
cmd.debug_label = "My command";
enqueueModbusCommand(cmd);
```

---

**作者**: drone_cabinet_controller  
**版本**: v1.0  
**日期**: 2025-11-03


