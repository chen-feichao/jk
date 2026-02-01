# Main.cpp 模块启动信息

## 当前启动的模块列表

### 1. 核心系统模块（按启动顺序）

#### 1.1 板级初始化
```cpp
auto wdt = board::init(2000);
```
- **模块**: `board` (board/board.hpp)
- **功能**: 硬件板级初始化，配置看门狗
- **参数**: 2000ms 看门狗超时时间
- **优先级**: 最先初始化

#### 1.2 CLI命令行接口
```cpp
cli::init();
```
- **模块**: `cli` (cli.hpp)
- **功能**: 命令行接口，用于调试和配置
- **优先级**: 第二初始化

#### 1.3 UAVCAN节点
```cpp
node::init(can_bus_speed, node_id, version, crc, commit, callback);
```
- **模块**: `node` (node.hpp)
- **功能**: UAVCAN通信节点初始化
- **参数**: 
  - CAN总线速率
  - 节点ID
  - 固件版本信息
  - 固件更新回调函数
- **优先级**: 第三初始化

#### 1.4 无人机柜子控制器（当前启用）
```cpp
drone_cabinet_controller::init();
```
- **模块**: `drone_cabinet_controller` (drone_cabinet_controller.hpp)
- **功能**: 无人机柜子自动化交互控制系统
- **状态**: ✅ **已启用**
- **优先级**: 第四初始化

---

### 2. 已禁用/注释的模块

#### 2.1 快递柜控制器（已注释）
```cpp
// express_cabinet::init();
```
- **模块**: `express_cabinet` (express_cabinet.hpp)
- **功能**: 原有快递柜控制系统
- **状态**: ❌ **已注释** (被drone_cabinet_controller替代)

---

## 已引入但未在main()中初始化的模块

这些模块已被include，但未在main()中直接调用init()：

### 3.1 TFmini测距传感器
- **头文件**: `tfminis.hpp`
- **状态**: 未在main()中初始化
- **可能用途**: 可能被其他模块内部使用

### 3.2 风扇LED ADC控制
- **头文件**: `fanledadcctrl.hpp`
- **状态**: 未在main()中初始化
- **可能用途**: 可能被其他模块内部使用

### 3.3 控制模块
- **头文件**: `control.hpp`
- **状态**: 未在main()中初始化
- **可能用途**: 可能被其他模块内部使用

### 3.4 SDK模块
- **头文件**: `sdk.hpp`
- **状态**: 未在main()中初始化
- **可能用途**: 可能被其他模块内部使用

### 3.5 SBUS接收机
- **头文件**: `sbus.hpp`
- **状态**: 未在main()中初始化
- **可能用途**: 可能被其他模块内部使用或通过配置参数启用

---

## 模块启动顺序图

```
系统启动
   ↓
1. board::init(2000)           ← 板级硬件初始化
   ↓
2. cli::init()                 ← 命令行接口
   ↓
3. bootloader_interface        ← 引导加载器接口读取
   ↓
4. node::init(...)             ← UAVCAN节点初始化
   ↓
5. drone_cabinet_controller::init()  ← 无人机柜子控制器 ✅
   ↓
6. 主循环开始
```

---

## 当前系统启动日志示例

系统启动后，会看到类似以下的日志输出：

```
[系统启动信息]
Bootloader struct is NOT present

[UAVCAN节点初始化]
...

[无人机柜子控制器启动]
[drone_cabinet] Thread starting, waiting for system...
[drone_cabinet] Thread started
[drone_cabinet] Thread priority: NORMALPRIO
[drone_cabinet] Update rate: 20 Hz (50ms)
[drone_cabinet] Watchdog timeout: 2000 ms

========================================
  Drone Cabinet Controller v1.0
========================================
[drone_cabinet] Initializing controller...
[drone_cabinet] GPIO Configuration:
  X-axis limits: PD0 (start), PE12 (end)
  Y-axis limits: PE14 (start), PE15 (end)
  Grating sensors:
    Upper:  PC4 (active low)
    Middle: PA7 (active low)
    Lower:  PA8 (active low)
[drone_cabinet] Serial Port Configuration:
  UART6: XY-axis control & unload door
  UART3: Cabinet door control
[drone_cabinet] Configuring GPIO pins...
[drone_cabinet] GPIO pins configured (all input pull-up)
[drone_cabinet] Initial GPIO States:
  X-start: 1, X-end: 1
  Y-start: 1, Y-end: 1
  Gratings - Upper: 1, Middle: 1, Lower: 1
[drone_cabinet] Timeout Configuration:
  Motor movement: 30000 ms
  Door operation: 10000 ms
  Grating check:  5000 ms
[drone_cabinet] State Machine Initialized:
  Level 1: DRONE_LANDED (auto start)
  Level 2: IDLE (waiting for trigger)
  Level 3: IDLE (reserved)
[drone_cabinet] Controller initialized successfully!
========================================

[drone_cabinet] Starting cargo storage process
[drone_cabinet] L2 State: 0 -> 1
[drone_cabinet] L2: RETRIEVE_INIT
...
```

---

## 修改模块启动配置

### 如何禁用drone_cabinet_controller
在 `firmware/src/main.cpp` 中：
```cpp
// drone_cabinet_controller::init();  // 注释此行
```

### 如何重新启用express_cabinet
在 `firmware/src/main.cpp` 中：
```cpp
// drone_cabinet_controller::init();  // 禁用新模块
express_cabinet::init();               // 启用原模块
```

### 如何同时运行两个模块（不推荐）
```cpp
drone_cabinet_controller::init();
express_cabinet::init();
```
⚠️ **警告**: 两个模块可能会冲突，因为它们控制相同的硬件资源

---

## 总结

### 当前活跃模块（4个）
1. ✅ **board** - 板级硬件
2. ✅ **cli** - 命令行接口
3. ✅ **node** - UAVCAN通信节点
4. ✅ **drone_cabinet_controller** - 无人机柜子控制器

### 已禁用模块（1个）
1. ❌ **express_cabinet** - 原快递柜控制器

### 已引入但未使用（5个）
1. ⏸️ **tfminis** - 激光测距
2. ⏸️ **fanledadcctrl** - 风扇LED ADC
3. ⏸️ **control** - 控制模块
4. ⏸️ **sdk** - SDK模块
5. ⏸️ **sbus** - SBUS接收机

### 系统资源使用
- **Flash使用**: 266981 B / 489472 B (54.54%)
- **RAM使用**: 111785 B / 261888 B (42.68%)
- **线程数**: 至少包含drone_cabinet控制线程
- **看门狗超时**: 2000 ms
- **更新频率**: 20 Hz (50ms周期)

