# UART2 串口升级功能说明

## 功能概述
在 `drone_cabinet_controller.cpp` 的 `readMavlinkData()` 函数中添加了串口升级指令检测功能，可以通过UART2接收升级指令并跳转到bootloader，同时不影响原有的MAVLink消息接收功能。

## 升级指令格式
```
kdg_app@update_Request.start:1
```

## 工作原理

### 1. 双重处理机制
- **升级指令检测**：使用64字节循环缓冲区检测特定的升级指令字符串
- **MAVLink消息解析**：继续正常解析MAVLink消息，两者互不干扰

### 2. 检测流程
1. 从UART2读取每个字节
2. 将字节存入循环缓冲区
3. 在缓冲区中搜索升级指令字符串
4. 如果检测到升级指令：
   - 打印日志信息
   - 向主机发送响应：`kdg_boot@update_Answer.start:1\r\n`
   - 设置bootloader共享数据结构（`stay_in_bootloader = true`）
   - 调用 `os::requestReboot()` 请求重启
   - 系统重启后自动进入bootloader模式
5. 同时将字节传递给MAVLink解析器进行正常处理

### 3. 跳转bootloader流程
```
接收升级指令 
    ↓
检测到指令字符串
    ↓
发送响应给主机
    ↓
设置共享内存 (SRAM前256字节)
    ↓
请求系统重启 (os::requestReboot)
    ↓
主循环检测到重启请求
    ↓
执行硬件复位 (NVIC_SystemReset)
    ↓
Bootloader启动并读取共享内存
    ↓
停留在Bootloader模式等待固件升级
```

## 使用方法

### 方法1：使用remote_update.py（推荐）
```bash
# 完整的固件升级流程
python3 bootloader/remote_update.py /dev/ttyUSB0 firmware.bin
```

### 方法2：使用测试脚本
```bash
# 简单测试升级指令
python3 bootloader/test_upgrade_command.py /dev/ttyUSB0

# 或使用更简单的脚本
python3 bootloader/simple_test.py /dev/ttyUSB0
```

### 方法3：手动发送升级指令
```bash
# 使用echo命令发送（Linux）
echo -n "kdg_app@update_Request.start:1\r\n" > /dev/ttyUSB0

# 使用Python发送
python3 -c "import serial; s=serial.Serial('/dev/ttyUSB0', 115200); s.write(b'kdg_app@update_Request.start:1\r\n'); s.close()"
```

## 预期日志输出

### 应用程序端（检测到升级指令）
```
[drone_cabinet] ========================================
[drone_cabinet] *** UPGRADE COMMAND DETECTED ***
[drone_cabinet] Command: kdg_app@update_Request.start:1
[drone_cabinet] Total bytes received: 30
[drone_cabinet] ========================================
[drone_cabinet] Preparing to jump to bootloader...
[drone_cabinet] Response sent to host
[drone_cabinet] Bootloader shared structure written
[drone_cabinet] Reboot requested, system will restart in bootloader mode
[drone_cabinet] ========================================
```

### 主机端（Python脚本）
```
=== Remote Firmware Update ===
Port: /dev/ttyUSB0
Baudrate: 115200
File: firmware.bin
Size: 123456 bytes

=== Step 1: Handshake ===
Sending: kdg_app@update_Request.start:1
Received: kdg_boot@update_Answer.start:1
✓ Handshake successful
```

## 技术细节

### 循环缓冲区
- 大小：64字节
- 用途：存储最近接收的字节，用于模式匹配
- 优点：内存占用小，不影响实时性

### 字符串匹配算法
- 在循环缓冲区中向后查找最近的N个字节
- 时间复杂度：O(m)，m=指令长度
- 每次读取字节后立即检测，响应快速

### 与MAVLink共存
- 升级指令检测在MAVLink解析之前进行
- 两个功能使用相同的字节流，互不干扰
- 升级指令触发后立即返回，不影响后续处理

## 调试功能

如需启用详细的调试日志，可以在 `readMavlinkData()` 函数末尾取消注释调试代码：
```cpp
// Uncomment below lines for detailed debugging
// 取消注释以下行以进行详细调试
/*
os::lowsyslog("[UART2_DEBUG] Received %u bytes in this call:\n", debug_buf_len);
...
*/
```

启用后会显示：
```
[UART2_DEBUG] Received 32 bytes in this call:
[UART2_DEBUG] HEX: 6B 64 67 5F 61 70 70 40 75 70 64 61 74 65 5F 52 65 71 75 65 73 74 2E 73 74 61 72 74 3A 31 0D 0A
[UART2_DEBUG] ASCII: kdg_app@update_Request.start:1..
```

## 安全性考虑

1. **误触发防护**：指令字符串较长且特殊，不易误触发
2. **单次触发**：使用 `upgrade_triggered` 标志防止重复触发
3. **缓冲区清零**：检测到指令后立即清空缓冲区
4. **立即返回**：触发升级后立即退出函数，避免继续处理数据

## 修改的文件
- `firmware/src/drone_cabinet_controller.cpp`
  - 添加了 `#include "bootloader_interface/bootloader_interface.hpp"`
  - 修改了 `readMavlinkData()` 函数，添加升级指令检测和跳转逻辑

## 注意事项
1. 升级指令必须完整且连续发送
2. 指令区分大小写
3. 触发升级后系统会立即重启，请确保当前操作已完成
4. 进入bootloader后需要通过UART2发送固件数据（YModem协议）
5. UART2波特率：115200
