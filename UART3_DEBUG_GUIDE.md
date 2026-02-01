# UART3 Modbus 调试指南

## 问题描述
向串口三（UART3）发送Modbus数据，但没有收到响应。

## 已实施的调试改进

### 1. 发送数据调试（发送前）
```
[Modbus Queue DEBUG] TX Data (HEX): 01 03 00 00 00 0A
[Modbus TX] 01 03 00 00 00 0A C4 0D
[Modbus TX DEBUG] UART3 not ready! State: X  (如果串口未就绪)
[Modbus TX DEBUG] Sent 8/8 bytes via UART3
[Modbus Queue] Sent: XXX | Queue remaining: N | Expect response: YES/NO
```

### 2. 接收数据调试
```
[Modbus RX DEBUG] No data available (attempt #10)  (每10次尝试记录一次)
[Modbus RX DEBUG] 8 bytes available in buffer
[Modbus RX DEBUG] Read 8 bytes from UART
[Modbus RX] 8 bytes: 01 03 14 00 00 ...
[Modbus Queue] Response received (8 bytes)
[Modbus Queue DEBUG] RX Data (HEX): 01 03 14 00 00 ...
[Modbus Queue DEBUG] RX Data (DEC):   1   3  20   0   0 ...
[Modbus Queue DEBUG] RX Data (ASCII): .....
```

### 3. 超时调试
```
[Modbus Queue WARNING] Response timeout (205 ms >= 200 ms)
[Modbus Queue WARNING] No response received from device
[Modbus Queue WARNING] 3 bytes still in RX buffer (possible partial response)
```

## 配置参数

### UART3 配置（drone_cabinet_controller.cpp:206-210）
- **波特率**: 9600
- **数据位**: 8
- **停止位**: 1
- **校验位**: 无

### 超时配置（drone_cabinet_controller.hpp:84-85）
- **发送间隔**: 100ms (MODBUS_SEND_INTERVAL_MS)
- **响应超时**: 200ms (MODBUS_RESPONSE_TIMEOUT_MS) - **已从50ms增加到200ms**

## 排查步骤

### 步骤1：检查UART状态
查看调试输出中是否有：
```
[Modbus TX ERROR] UART3 not ready! State: X
```
如果有此错误，说明UART3未正确初始化。

### 步骤2：确认数据发送
查看是否有：
```
[Modbus TX DEBUG] Sent 8/8 bytes via UART3
```
确认发送的字节数是否等于期望值。

### 步骤3：检查硬件连接
- 确认TX3和RX3引脚连接正确
- 使用示波器或逻辑分析仪检查TX3引脚是否有数据输出
- 如果是RS485，确认DE/RE引脚控制正确

### 步骤4：检查从机地址和波特率
- 确认从机设备地址正确（代码中：0x02=门控制器，0xFF=气象站）
- 确认从机波特率也是9600
- 确认从机工作正常（供电、指示灯等）

### 步骤5：分析接收超时
如果看到：
```
[Modbus Queue WARNING] Response timeout (XXX ms >= 200 ms)
```
说明：
- 命令已发送
- 但在200ms内未收到响应
- 可能的原因：
  1. 从机未响应（地址错误、命令错误、从机故障）
  2. 硬件连接问题（RX3未连接或断开）
  3. 波特率不匹配
  4. RS485收发控制有问题

### 步骤6：检查CRC校验
发送的数据包含CRC校验码（最后2字节）：
```
[Modbus TX] 01 03 00 00 00 0A C4 0D
                            ^^^ ^^^
                            CRC-L CRC-H
```
确认CRC计算正确（使用标准Modbus CRC16）。

## 常见问题和解决方案

### 问题1：完全收不到数据
**现象**: 只看到 "No data available"
**可能原因**:
- RX3引脚未连接或连接错误
- 从机未响应（地址错误、从机故障）
- RS485方向控制错误（一直处于发送模式）

**解决方法**:
1. 用示波器检查RX3引脚是否有信号
2. 确认从机地址和波特率
3. 检查RS485的DE/RE控制逻辑

### 问题2：收到部分数据
**现象**: 
```
[Modbus Queue WARNING] 3 bytes still in RX buffer (possible partial response)
```
**可能原因**:
- 波特率不匹配
- 数据传输中有干扰
- 接收缓冲区处理太慢

**解决方法**:
1. 确认波特率设置正确
2. 检查线缆质量和屏蔽
3. 增加超时时间

### 问题3：发送失败
**现象**: 
```
[Modbus TX DEBUG] Sent 0/8 bytes via UART3
```
**可能原因**:
- UART3未正确初始化
- 硬件故障

**解决方法**:
1. 检查UART初始化代码
2. 重启设备
3. 检查硬件

## 测试建议

### 1. 回环测试
将TX3和RX3短接，发送数据应该能收到相同的数据。

### 2. 逐步测试
1. 先测试单个命令
2. 确认能正常收发后，再测试队列
3. 逐步增加发送频率

### 3. 使用逻辑分析仪
监控TX3和RX3引脚，分析：
- 发送的数据格式是否正确
- 是否有接收到数据
- 时序是否符合Modbus标准

## 代码修改位置

1. **drone_cabinet_controller.cpp**:
   - Line 1295-1354: `sendModbusCommandWithCRC()` - 添加发送调试
   - Line 1207-1256: `readModbusResponse()` - 添加接收调试
   - Line 1109-1124: `processModbusQueue()` - 添加超时调试
   - Line 1126-1161: `processModbusQueue()` - 添加接收数据详细打印

2. **drone_cabinet_controller.hpp**:
   - Line 85: 超时时间从50ms增加到200ms

## 下一步行动

编译并烧录固件后，通过调试串口观察输出，根据上述调试信息判断问题所在。

