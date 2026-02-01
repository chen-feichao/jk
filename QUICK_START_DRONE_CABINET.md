# 无人机柜子控制系统 - 快速入门

## 快速开始

### 1. 编译固件
```bash
cd /home/cfc/PX4/UA_PCI_F4/UA_PCI_JK
cd build
make
```

### 2. 烧录固件
```bash
cd /home/cfc/PX4/UA_PCI_F4/UA_PCI_JK
./tools/flash_jlink.sh
# 或
./tools/flash_stlink.sh
```

### 3. 查看日志
系统启动后会自动输出日志，通过串口工具查看：
```
[drone_cabinet] Starting controller thread
[drone_cabinet] Initializing controller
[drone_cabinet] GPIO initialized
[drone_cabinet] Controller initialized
[drone_cabinet] Starting cargo storage process
```

## 硬件连接

### GPIO引脚连接

| 功能 | 引脚 | 说明 |
|------|------|------|
| X轴起始限位 | PD0 | 低电平触发 |
| X轴终点限位 | PE12 | 低电平触发 |
| Y轴起始限位 | PE14 | 低电平触发 |
| Y轴终点限位 | PE15 | 低电平触发 |
| 上柜子光栅 | PC4 | 低电平有效 |
| 中柜子光栅 | PA7 | 低电平有效 |
| 下柜子光栅 | PA8 | 低电平有效 |

### 串口连接

| 串口 | 功能 | 波特率 |
|------|------|--------|
| UART6 | XY轴控制和下料门 | 已配置 |
| UART3 | 柜门控制 | 已配置 |

## 工作流程示意

```
1. 系统启动 → 初始化GPIO和串口

2. 无人机降落完成（默认状态）
   ↓
3. [回收无人机]
   - XY轴移动到起始位（检测PD0和PE14限位）
   - XY轴移动到终点位（检测PE12和PE15限位）
   ↓
4. [下料]
   - 通过UART6打开下料门
   - 等待货物下落
   ↓
5. [智能存储]
   - 检查上柜子PC4光栅
     └─ 无货 → 存入上柜子 → 结束
     └─ 有货 → 继续检查
   - 检查中柜子PA7光栅
     └─ 无货 → 打开上柜门，货物下落到中柜 → 结束
     └─ 有货 → 继续检查
   - 检查下柜子PA8光栅
     └─ 无货 → 打开上、中柜门，货物下落到下柜 → 结束
     └─ 有货 → 报错（柜子已满）
   ↓
6. 完成存储，返回空闲状态
```

## 状态监控

### 查看当前状态
系统日志会显示详细的状态信息：
```
[drone_cabinet] L2 State: 1 -> 2    // 状态转换
[drone_cabinet] L2: RETRIEVE_INIT   // 当前状态
[drone_cabinet] XY axes at start position  // 位置信息
```

### 状态编号对照表

**Level 2 状态编号：**
- 0: IDLE（空闲）
- 1: RETRIEVE_INIT（初始化回收）
- 2: RETRIEVE_XY_TO_START（移动到起始位）
- 3: RETRIEVE_XY_TO_END（移动到终点位）
- 4: UNLOAD_OPEN_DOOR（打开下料门）
- 5: UNLOAD_WAIT_CARGO（等待货物下落）
- 6: STORE_CHECK_UPPER（检查上柜子）
- 7: STORE_CHECK_MIDDLE（检查中柜子）
- 8: STORE_CHECK_LOWER（检查下柜子）
- 9-14: 柜门打开和等待状态
- 15: COMPLETED（完成）
- 16: ERROR（错误）

## 调试技巧

### 1. GPIO状态检查
观察日志中的GPIO状态：
```
--- GPIO Status ---
X Start Limit: 1    // 1=触发，0=未触发
X End Limit: 0
...
```

### 2. 超时调整
如果系统经常超时，可以在头文件中调整超时时间：
```cpp
#define TIMEOUT_MOTOR_MOVEMENT  30000  // 增加到更大的值
```

### 3. 串口命令修改
目前发送的是测试数据1234，修改方法：
```cpp
// 在 drone_cabinet_controller.cpp 中修改
#define TEST_CMD_DATA  1234  // 改为实际命令
```

### 4. 手动控制状态
可以添加CLI命令手动切换状态（需要额外实现）

## 常见问题

### Q1: 系统启动后没有反应？
**A:** 检查日志输出，确认初始化是否成功。默认状态机会自动进入DRONE_LANDED状态。

### Q2: XY轴一直无法到达限位？
**A:** 
- 检查限位开关是否正确连接
- 检查引脚定义是否正确
- 增加超时时间

### Q3: 光栅传感器读取不正确？
**A:**
- 确认光栅传感器是低电平有效
- 检查GPIO上拉配置
- 使用printStatus()查看实时GPIO状态

### Q4: 所有柜子都满了怎么办？
**A:** 系统会进入ERROR状态并记录日志。需要手动清空柜子后重启系统。

### Q5: 如何禁用自动运行？
**A:** 修改初始状态：
```cpp
// 在 DroneCabinetController::init() 中
level1_state_ = Level1State::IDLE;  // 改为IDLE不自动运行
```

## 下一步开发

1. **实现真实的串口协议**
   - 替换TEST_CMD_DATA为实际命令
   - 添加命令应答处理
   - 添加CRC校验

2. **完善Level 1状态机**
   - 实现无人机绑定逻辑
   - 实现柜子空位检测
   - 实现降落引导

3. **实现Level 3状态机**
   - 添加用户界面
   - 实现柜子选择
   - 实现取货流程

4. **安全保护**
   - 添加急停按钮
   - 添加门锁检测
   - 添加货物重量检测

## 技术支持

- 详细文档：`DRONE_CABINET_README.md`
- 工作日报：`work_report.md`
- 源代码：`firmware/src/drone_cabinet_controller.*`

## 注意事项

⚠️ **重要提示：**
1. 当前使用测试数据1234，实际使用前需要替换为真实协议
2. 系统默认自动运行，请确保硬件连接正确
3. 首次运行建议在无负载情况下测试
4. 注意观察日志输出，及时发现问题

