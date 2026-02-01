# 无人机柜子控制系统 使用说明

## 概述

无人机柜子控制系统（Drone Cabinet Controller）是一个用于管理无人机降落、货物回收和存储操作的嵌入式控制系统。该系统实现了三层状态机架构，能够自动完成从无人机降落到货物存储的全流程操作。

## 系统架构

### 硬件接口

#### GPIO引脚定义

**X轴电机限位开关：**
- 起始位置：PD0
- 终点位置：PE12

**Y轴电机限位开关：**
- 起始位置：PE14
- 终点位置：PE15

**光栅传感器（低电平有效）：**
- 上柜子：PC4
- 中柜子：PA7
- 下柜子：PA8

**串口定义：**
- UART6：XY轴控制
- UART3：门控制

### 软件架构

系统采用三层状态机设计：

#### 第一层状态机：无人机与柜子交互
```
IDLE                    // 空闲状态
DRONE_BINDING           // 预留：无人机绑定
CABINET_SPACE_CHECK     // 预留：检查柜子空位
DRONE_LANDING           // 预留：无人机降落
DRONE_LANDED            // 无人机完成降落（当前实现的入口）
ERROR                   // 错误状态
```

#### 第二层状态机：柜子存货
```
// 步骤1：回收无人机
RETRIEVE_INIT           // 初始化回收流程
RETRIEVE_XY_TO_START    // XY轴回到起始位
RETRIEVE_XY_TO_END      // XY轴移动到终点（夹取货物）

// 步骤2：下料
UNLOAD_OPEN_DOOR        // 打开下料门
UNLOAD_WAIT_CARGO       // 等待货物下落

// 步骤3：收纳货物
STORE_CHECK_UPPER       // 检查上柜子是否有货
STORE_CHECK_MIDDLE      // 检查中柜子是否有货
STORE_CHECK_LOWER       // 检查下柜子是否有货
STORE_OPEN_xxx_DOOR     // 打开对应柜子门
STORE_WAIT_xxx          // 等待货物进入对应柜子
STORE_CLOSE_DOOR        // 关闭柜子门

COMPLETED               // 存储完成
ERROR                   // 错误状态
```

#### 第三层状态机：用户取货（预留）
```
IDLE                    // 空闲状态
SELECT_CABINET          // 预留：用户选择柜子
OPEN_SELECTED_DOOR      // 预留：打开选定柜子
WAIT_USER_RETRIEVE      // 预留：等待用户取货
CLOSE_SELECTED_DOOR     // 预留：关闭柜子门
COMPLETED               // 预留：取货完成
ERROR                   // 错误状态
```

## 工作流程

### 自动存货流程

1. **回收无人机及货物**
   - 系统检测到无人机降落完成
   - XY轴移动到起始位置
   - XY轴移动到终点位置，夹取货物

2. **下料操作**
   - 通过UART6控制打开下料门
   - 等待货物掉落

3. **智能存储**
   - 检查上柜子光栅：如果无货，直接存入上柜子
   - 如果上柜子有货，检查中柜子：
     - 中柜子无货：打开上柜子门，货物下落到中柜子
   - 如果上、中柜子都有货，检查下柜子：
     - 下柜子无货：依次打开上、中柜子门，货物下落到下柜子
   - 如果所有柜子都满，报错

4. **完成存储**
   - 关闭对应柜子门
   - 系统返回空闲状态，准备下一次操作

## 宏定义说明

### GPIO相关宏
```cpp
// X轴限位开关
X_AXIS_LIMIT_START_PORT/PIN     // X轴起始位置
X_AXIS_LIMIT_END_PORT/PIN       // X轴终点位置

// Y轴限位开关
Y_AXIS_LIMIT_START_PORT/PIN     // Y轴起始位置
Y_AXIS_LIMIT_END_PORT/PIN       // Y轴终点位置

// 光栅传感器
GRATING_UPPER_PORT/PIN          // 上柜子传感器
GRATING_MIDDLE_PORT/PIN         // 中柜子传感器
GRATING_LOWER_PORT/PIN          // 下柜子传感器
```

### 超时时间宏
```cpp
TIMEOUT_MOTOR_MOVEMENT      // 电机移动超时（30秒）
TIMEOUT_DOOR_OPERATION      // 门操作超时（10秒）
TIMEOUT_GRATING_CHECK       // 光栅检查超时（5秒）
TIMEOUT_STATE_GENERAL       // 通用状态超时（60秒）
```

### 测试命令
```cpp
TEST_CMD_DATA               // 测试命令数据 = 1234
TEST_CMD_SIZE               // 命令大小 = 2字节
```

## API接口

### 初始化和控制
```cpp
namespace drone_cabinet_controller {
    // 初始化系统
    void init();
    
    // 停止系统
    void stop();
}
```

### 控制器类接口
```cpp
class DroneCabinetController {
public:
    // 初始化控制器
    void init();
    
    // 主更新函数（周期调用）
    void update();
    
    // 手动设置状态（用于测试/调试）
    void setLevel1State(Level1State state);
    void setLevel2State(Level2State state);
    
    // 获取当前状态
    Level1State getLevel1State() const;
    Level2State getLevel2State() const;
    Level3State getLevel3State() const;
    
    // 获取状态时间信息
    uint32_t getTimeInCurrentState() const;
    
    // 调试功能
    void printStatus();
};
```

### GPIO读取函数
```cpp
// 限位开关
bool readXAxisStartLimit();     // 读取X轴起始限位
bool readXAxisEndLimit();       // 读取X轴终点限位
bool readYAxisStartLimit();     // 读取Y轴起始限位
bool readYAxisEndLimit();       // 读取Y轴终点限位

// 光栅传感器
bool readGratingUpper();        // 读取上柜子光栅
bool readGratingMiddle();       // 读取中柜子光栅
bool readGratingLower();        // 读取下柜子光栅
```

## 调试方法

### 串口日志
系统通过 `os::lowsyslog()` 输出详细的状态转换和操作日志，包括：
- 状态机转换信息
- GPIO状态读取
- 超时警告
- 错误信息

### 状态查看
可以调用 `printStatus()` 函数查看当前系统状态：
```
=== Drone Cabinet Controller Status ===
L1 State: X
L2 State: Y
L3 State: Z
Time in state: XXX ms

--- GPIO Status ---
X Start Limit: X
X End Limit: X
Y Start Limit: X
Y End Limit: X
Grating Upper: X
Grating Middle: X
Grating Lower: X
=====================================
```

## 注意事项

1. **GPIO配置**：所有GPIO引脚已配置为输入上拉模式
2. **光栅信号**：光栅传感器为低电平有效
3. **限位开关**：限位开关触发时为低电平
4. **串口通信**：目前发送测试数据1234（uint16_t，2字节）
5. **线程优先级**：控制器线程运行在NORMALPRIO优先级
6. **更新频率**：控制器以50ms周期更新（20Hz）
7. **看门狗**：系统配置了2秒看门狗定时器

## 后续扩展

### 需要实现的功能

1. **串口协议**：
   - 定义完整的XY轴控制协议
   - 定义完整的门控制协议
   
2. **第三层状态机**：
   - 实现用户选择柜子的逻辑
   - 实现取货流程
   - 添加必要的互锁机制

3. **安全保护**：
   - 添加急停功能
   - 添加限位保护
   - 添加门状态检测

4. **故障恢复**：
   - 添加错误恢复机制
   - 添加断电恢复功能

## 文件说明

- `drone_cabinet_controller.hpp`：头文件，包含所有宏定义、枚举和类声明
- `drone_cabinet_controller.cpp`：实现文件，包含所有状态机逻辑和功能实现
- `main.cpp`：主程序，调用 `drone_cabinet_controller::init()` 初始化系统

## 编译和运行

系统已集成到主工程中，编译后自动启动控制器线程。

默认情况下：
- `express_cabinet::init()` 已被注释
- `drone_cabinet_controller::init()` 已启用
- 系统启动时自动进入 `DRONE_LANDED` 状态，开始执行存货流程

## 版本信息

- 初始版本：v1.0
- 创建日期：2025-10-31
- 作者：Based on Zubax framework

