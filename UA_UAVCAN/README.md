# UAT_UAVCAN说明



## 各模块所涉及到的uavcan消息帧

|          | 发出                                                         | 接收         |
| -------- | ------------------------------------------------------------ | ------------ |
| 飞控     | 201.BatteryCMD.uavcan<br />202.MountControl.uavcan           | 总线所有数据 |
| 智能电池 | 1092.Batteryinfo.uavcan<br />201.BatteryCMD.uavcan           |              |
| 导航     | 1063.Fix2.uavcan<br />1061.Auxiliary.uavcan<br />1001.MagneticFieldStrength2.uavcan<br /> | 无           |

CAN ID域描述

![](doc/can_id_field.png)

## ID分配

### 消息类型

*消息类型ID*的有效范围是0到65535（包括0和65535。范围细分如下：

| ID范围          | 目的                 |
| :-------------- | :------------------- |
| [0，20000）     | 标准消息类型         |
| [20000，21000） | 供应商特定的消息类型 |
| [21000，65536） | 保留以备将来使用     |

### 服务类型

*服务类型ID*的有效范围是0到255（包括0和255）。范围细分如下：

| ID范围      | 目的                 |
| :---------- | :------------------- |
| [0，100）   | 标准服务类型         |
| [100，200） | 保留以备将来使用     |
| [200，256） | 供应商特定的服务类型 |



### 节点编号

*节点ID*的有效范围是1到127（包括1和127）

值126和127保留用于调试工具，不应用于实际节点。



### 节点分配

| ID                                                       | 设备                                                         | dsds id分配 |
| -------------------------------------------------------- | ------------------------------------------------------------ | ----------- |
| [1,5] <br />[7,9]<br />[12,14]<br />[16,18]<br />[21,29] | 保留<br />保留<br />姿态相关传感器保留<br />导航相关传感器保留<br />测距相关（避障定高等） |             |
| 6                                                        | 飞控                                                         |             |
| 11                                                       | 导航                                                         |             |
| 20 21                                                    | 左右智能电池                                                 |             |
| 25                                                       | 视觉底板                                                     |             |
| 50-100                                                   | 载荷设备                                                     |             |



## UAVCAN基本功能说明

### 时间同步

本地时钟与网络时间同步。 

### 节点状态

**341.NodeStatus.uavcan**

为了各模块间协议使用的一致性，对NodeStatus这帧做统一要求。

**uint3 mode** 

uint3 MODE_OPERATIONAL = 0

uint3 MODE_INITIALIZATION = 1

uint3 MODE_MAINTENANCE = 2

uint3 MODE_SOFTWARE_UPDATE  = 3 

uint3 MODE_OFFLINE = 7



mode：所有模块初始化完成才能转变为MODE_OPERATIONAL ，上电默认为MODE_INITIALIZATION ，通过can节点升级时切换为MODE_SOFTWARE_UPDATE  

**uint2 health**

uint2 HEALTH_OK = 0
uint2 HEALTH_WARNING = 1
uint2 HEALTH_ERROR = 2
uint2 HEALTH_CRITICAL = 3

节点每个功能自检正常工作后置为HEALTH_OK ，否则根据异常情况改变。



**uint16 vendor_specific_status_code** 

用户自定义部分代码，按bit区分为不同的异常情况。由各模块自定义异常bit长度



对于节点功能单一的，这里可以加入按bit表示的某些状态信息。

### 节点基本信息

**1.GetNodeInfo.uavcan**

至少包含以下信息

**节点硬件版本**

**节点软件版本**

### 节点重启

### 节点升级

要求所有节点可通过can总线进行固件升级。

### 节点参数

要求所有节点本地可以保存参数，且可以通过总线进行参数修改。

### 

## DEVICEID

外设节点消息中应包含长度为32bit的device_id定义。此定义目的在于区分消息详细来源，对于外挂多个同种设备场景必须要求使用。

举例，多个雷达、多个任务载荷等

在此对载荷device_id做统一规范定义

结构体说明

```c++
enum DeviceBusType {
		DeviceBusType_UNKNOWN = 0,
		DeviceBusType_I2C     = 1,
		DeviceBusType_SPI     = 2,
		DeviceBusType_UAVCAN  = 3,
		DeviceBusType_SIMULATION = 4,
		DeviceBusType_SERIAL = 5,
		DeviceBusType_MAVLINK = 6,
	};

struct DeviceStructure {
	DeviceBusType bus_type : 3;
	uint8_t bus: 5;
	uint8_t address;
	uint8_t devtype; 
};

union DeviceId {
	struct DeviceStructure devid_s;
	uint32_t devid;
};
```

相关字段说明



bus_type： DeviceBusType_UAVCAN  = 3（由于此文档针对UAVCAN节点）

bus：根据can接口数量定义，可忽略。

address：节点分类：用于区分吊舱、厂家、SENSOR等，

devtype：具体分类下的具体型号



| 吊舱类型   | address    | devtype |
| ---------- | ---------- | ------- |
| A30TR 三光 | 0x3A(品灵) | 0x01    |
| A10T 双光  | 0x3A       | 0x02    |
|            |            |         |



## 自用DSDL说明：

### 201.BatteryCMD.uavcan

用于智能电池相关指令控制



```cmake
uint40 MAGIC_NUMBER = 0xACCE55A5A5
uint40 magic_number

uint8 TYPE_ACTIVE_POWER = 0x01
uint8 TYPE_PRE_ACTIVE = 0x02

uint8 VALUE_ENABLE = 0x5A
uint8 VALUE_DISABLE = 0xA5

uint8 cmd_type
uint8 cmd_value
---

bool ok
uint8 res_type


uint40 MAGIC_NUMBER = 0xACCE55A5A5
uint40 magic_number #必须判定为对应MAGIC_NUMBER指令有效


uint8 TYPE_ACTIVE_POWER = 0X01　#电池mos开关
uint8 TYPE_PRE_ACTIVE = 0x02 #预放保持模式控制

uint8 VALUE_ENABLE = 0X5A　#使能开
uint8 VALUE_DISABLE = 0XA5 #使能关

uint8 cmd_type  #区分指令类型
uint8 cmd_value #指令内容

---

bool ok #标识指令是否正常收到执行
uint8 res_type #标示回复指令类型 

```

预放保持模式：电池收到该使能指令后，开启预放并持续保持该状态。

飞控需要开关机时发送此指令,电池收到指令根据实际情况反馈。

举例:开机操作

飞控发送 cmd_type = TYPE_ACTIVE_POWER ; cmd_value = VALUE_ENABLE

电池收到指令后且执行开机 反馈 res_type = TYPE_ACTIVE_POWER ; ok = true ;

(电池开机后需将 1092 中 STATUS_FLAG_IN_USE）



模式切换逻辑参考下表：

纵轴为当前模式 ，横轴为目标切换模式

--:当前状态，不予描述

×:不允许切换

|          | 关                                  | 预放                                   | 预放保持     | MOS开    |
| -------- | ----------------------------------- | -------------------------------------- | ------------ | -------- |
| 关       | --                                  | 开机按键                               | ×            | ×        |
| 预放     | 关机指令/动作                       | --                                     | 预放保持指令 | 开机指令 |
| 预放保持 | 关机指令/动作                       | 与飞机断开硬件连接持续时间大于判定阈值 | --           | 开机指令 |
| MOS开    | 实时电流小于阈值条件下关机指令/动作 | ×                                      | 预放保持指令 | --       |





### 203.AgroControl.uavcan （作业系统控制指令）

#### #1 CMD_SET_SPARY  设置喷洒系统

| 关键条目              | 说明        |
| --------------------- | ----------- |
| param1 spray_mode     | 喷洒模式    |
| param4 = droplet_size | 雾化等级    |
| param5 = flow_are     | 亩用量/流量 |



```xml

#sequence of [4]: [0]front_right [1]rear_left [2]front_left [3]rear_right
#sequence of [2]: [0]left [1]right

# <entry value="1" name="CMD_SET_SPRAY">
# param1 = spray_mode 
# param2 = 
# param3 = 
# param4 = droplet_size
# param5 = flow_are
# param6 = 
# param7 = 

uint8 cmd 
int32 param1
int32 param2
int32 param3
float32 param4
float32 param5
float32 param6
float32 param7

---

uint8 res_cmd
int32 param1
int32 param2
int32 param3
float32 param4
float32 param5
float32 param6
float32 param7
```





### 1092.BatteryInfo.uavcan

智能电池对外消息发布

```cmake
float16 temperature             #温度
float16 voltage                 #电压
float16 current                 #电流
float16 average_power_10sec     # 10s内平均功耗
float16 remaining_capacity_wh   #剩余电量
float16 full_charge_capacity_wh #总电量
uint11 STATUS_FLAG_IN_USE       = 1     # The battery is currently used as a power supply
uint11 STATUS_FLAG_CHARGING     = 2     # Charger is active
uint11 STATUS_FLAG_CHARGED      = 4     # Charging complete, but the charger is still active
uint11 STATUS_FLAG_TEMP_HOT     = 8     # Battery temperature is above normal
uint11 STATUS_FLAG_TEMP_COLD    = 16    # Battery temperature is below normal
uint11 STATUS_FLAG_OVERLOAD     = 32    # Safe operating area violation
uint11 STATUS_FLAG_BAD_BATTERY  = 64    # This battery should not be used anymore (e.g. low SOH)
uint11 STATUS_FLAG_NEED_SERVICE = 128   # This battery requires maintenance (e.g. balancing, full recharge)
uint11 STATUS_FLAG_BMS_ERROR    = 256   # Battery management system/controller error, smart battery interface error
uint11 STATUS_FLAG_RESERVED_A   = 512   # Keep zero
uint11 STATUS_FLAG_RESERVED_B   = 1024  # Keep zero
uint11 status_flags				＃电池状态标志位
uint7 state_of_health_pct  		＃电池健康状态百分比
uint8 battery_id                        # 电池ｉｄ
uint32 model_instance_id                # Set to zero if not applicable
uint8[<32] model_name                   # 电池类型名称（区分适配机型，电池型号等）
```

状态标志位使用定义如下

| BIT位                    | 说明                                                         |
| ------------------------ | ------------------------------------------------------------ |
| STATUS_FLAG_IN_USE       | 电池处于满足飞行条件标志位                                   |
| STATUS_FLAG_CHARGING     | 电池处于充电状态标志位                                       |
| STATUS_FLAG_CHARGED      | 电池充电完成标志位                                           |
| STATUS_FLAG_TEMP_HOT     | 电池温度过高标志位                                           |
| STATUS_FLAG_TEMP_COLD    | 电池温度过低标志位                                           |
| STATUS_FLAG_OVERLOAD     | 过压 欠压标志位                                              |
| STATUS_FLAG_BAD_BATTERY  | 电芯损坏标志位（例如单节电过冲 过放且bms判断无法恢复）       |
| STATUS_FLAG_NEED_SERVICE | bms判断电池当前条件无法满足正常飞行，但可通过外置手段恢复正常使用 |
| STATUS_FLAG_BMS_ERROR    | bms自身自检异常，例如电量计、模拟前端等ic通信异常            |



### 20008.BatteryExtra.uavcan 电池附加消息定义

用于标识单节电芯电压、总循环次数、当前电池所属状态

```cmake
uavcan.Timestamp timestamp


int16[14] cells                     # [milliVolt]
uint16 bat_cycle_count              # [Times]

uint8 STATE_PRE_ACTIVE = 0x01 #预放模式
uint8 STATE_PRE_EVER = 0x02 #预放保持模式
uint8 STATE_POWER_ACTIVE = 0x03 #主MOS开启
uint8 STATE_POWER_INACTIVE = 0x04 #关机状态

uint8 state  
```

### 20013.SparySystemState.uavcan （喷洒作业系统状态反馈）

| 关键条目         | 说明                                |
| ---------------- | ----------------------------------- |
| arm_lock         | 机臂锁扣自检状态，bit位表示 1为正常 |
| spary_tray_rate  | 喷盘转速                            |
| Pump_rate        | 水泵转速                            |
| liquid_remaining | 液位检测                            |
| flow_vel         | 流量计实时数值                      |
| weigth_remaining | 剩余重量                            |
| tempratue        | 灯板温度                            |
| power_check_flag | 电源自检状态 bit位表示              |

其中涉及数组为4参考顺序与机臂顺序一致：右前 左后 左前 右后。

数组为2 参考顺序 前后  左右 下上

```xml
uavcan.Timestamp timestamp
uint32 devid

#sequence of arm [0]front_right [1]rear_left [2]front_left [3]rear_right

uint4 arm_lock #true if lock done bit mask reference sequence
uint16[4] spary_tray_rate #reference sequence 
uint16[2] Pump_rate
uint8 liquid_remaining #0-100
uint16[2] flow_vel #ml/t?
uint16 weigth_remaining # g
int8[2] tempratue #Celsius

uint4 M4_Valve1_PWR_FLT_N = 0          
uint4 M4_Valve2_PWR_FLT_N = 1  
uint4 M4_Valve3_PWR_FLT_N = 2  
uint4 M4_Valve4_PWR_FLT_N = 3  
uint4 M4_Pump1_PWR_FLT_N = 4 
uint4 M4_Pump2_PWR_FLT_N = 5 
uint4 M4_LED_PWR_FLT_N = 6 
uint4 M4_Flow_FLT_N = 7 
uint4 M4_RotRadar_PWR_FLT_N = 8 
uint4 M4_Radar_PWR_FLT_N = 9
uint4 M4_SDK_PWR_FLT_N = 10 

uint16 power_check_flag #flag of all power state


```

