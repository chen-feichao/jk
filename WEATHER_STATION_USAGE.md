# 气象站数据查询使用说明

## 概述

气象站通过UART3串口与系统通信，使用Modbus RTU协议。设备地址为 `0xFF`。

## 气象站参数

| 参数     | 说明                 | 单位 | 精度   |
| -------- | -------------------- | ---- | ------ |
| 温度     | 环境温度             | °C   | 0.01°C |
| 湿度     | 相对湿度             | %RH  | 0.01%  |
| 气压     | 大气压强             | hPa  | 0.1hPa |
| 风速     | 风速                 | m/s  | 0.01m/s|
| 风向     | 风向（0-360度）      | °    | 0.1°   |

## 使用方法

### 1. 基本查询（推荐）

直接调用 `queryWeatherStation()` 方法：

```cpp
// 在合适的地方调用（例如在状态机中每隔一段时间查询一次）
controller.queryWeatherStation();

// 命令会自动加入队列，100ms后发送
// 收到响应后会自动解析并打印数据
```

### 2. 获取解析后的数据

查询后可以通过 `getWeatherData()` 获取最新数据：

```cpp
// 查询气象站
controller.queryWeatherStation();

// 等待数据返回（约150ms）
::usleep(150000);

// 获取气象数据
const WeatherStationData& weather = controller.getWeatherData();

if (weather.data_valid) {
    // 数据有效，可以使用
    os::lowsyslog("Temperature: %.2f °C\n", weather.temperature_celsius);
    os::lowsyslog("Humidity: %.2f %%RH\n", weather.humidity_percent);
    os::lowsyslog("Pressure: %.1f hPa\n", weather.pressure_hpa);
    os::lowsyslog("Wind Speed: %.2f m/s\n", weather.wind_speed_ms);
    os::lowsyslog("Wind Direction: %.1f °\n", weather.wind_direction_degrees);
} else {
    os::lowsyslog("Weather data not available yet\n");
}
```

### 3. 周期性查询示例

在状态机中每隔一定时间查询一次：

```cpp
void handleSomeState() {
    static uint64_t last_weather_query_time = 0;
    uint64_t current_time = hrt_absolute_time();
    
    // 每10秒查询一次气象站
    if ((current_time - last_weather_query_time) >= 10000000) {  // 10秒 = 10,000,000微秒
        queryWeatherStation();
        last_weather_query_time = current_time;
    }
    
    // 其他状态处理...
}
```

## 数据结构

```cpp
struct WeatherStationData {
    float temperature_celsius;      // 温度（°C）
    float humidity_percent;         // 湿度（%RH）
    float pressure_hpa;             // 气压（hPa）
    float wind_speed_ms;            // 风速（m/s）
    float wind_direction_degrees;   // 风向（度）
    bool data_valid;                // 数据有效性标志
    uint64_t last_update_time_us;   // 上次更新时间戳（微秒）
};
```

## Modbus通信细节

### 查询命令

| 字节位置 | 内容 | 说明              |
| -------- | ---- | ----------------- |
| 0        | 0xFF | 设备地址          |
| 1        | 0x03 | 功能码（读寄存器）|
| 2        | 0x00 | 起始寄存器高字节  |
| 3        | 0x09 | 起始寄存器低字节  |
| 4        | 0x00 | 寄存器数量高字节  |
| 5        | 0x05 | 寄存器数量低字节  |
| 6-7      | CRC  | CRC16校验码       |

**完整命令**：`FF 03 00 09 00 05 40 15`

### 响应格式

| 字节位置 | 内容 | 说明                      |
| -------- | ---- | ------------------------- |
| 0        | 0xFF | 设备地址                  |
| 1        | 0x03 | 功能码                    |
| 2        | 0x0A | 数据字节数（10字节）      |
| 3-4      | 温度 | 温度原始值（需要转换）    |
| 5-6      | 湿度 | 湿度原始值（需要转换）    |
| 7-8      | 气压 | 气压原始值（需要转换）    |
| 9-10     | 风速 | 风速原始值（需要转换）    |
| 11-12    | 风向 | 风向原始值（需要转换）    |
| 13-14    | CRC  | CRC16校验码               |

**示例响应**：`FF 03 0A 1A 57 0C 5F 27 83 00 11 0C 14 30 1C`

## 数据转换公式

### 温度
```
原始值 = (高字节 × 256) + 低字节
温度(°C) = (原始值 / 100) - 40

示例：0x1A57 = 6743
温度 = (6743 / 100) - 40 = 27.43°C
```

### 湿度
```
原始值 = (高字节 × 256) + 低字节
湿度(%RH) = 原始值 / 100

示例：0x0C5F = 3167
湿度 = 3167 / 100 = 31.67%RH
```

### 气压
```
原始值 = (高字节 × 256) + 低字节
气压(hPa) = 原始值 / 10

示例：0x2783 = 10115
气压 = 10115 / 10 = 1011.5 hPa
```

### 风速
```
原始值 = (高字节 × 256) + 低字节
风速(m/s) = 原始值 / 100

示例：0x0011 = 17
风速 = 17 / 100 = 0.17 m/s
```

### 风向
```
原始值 = (高字节 × 256) + 低字节
风向(度) = 原始值 / 10

示例：0x0C14 = 3092
风向 = 3092 / 10 = 309.2°
```

## 输出示例

当查询气象站并成功解析数据后，会自动打印：

```
[Weather] Query command enqueued
[Modbus Queue] Enqueued: Weather Station Query (queue size: 1)
[Modbus Queue] Sent: Weather Station Query | Queue remaining: 0
[Modbus TX] FF 03 00 09 00 05 40 15
[Modbus RX] 15 bytes: FF 03 0A 1A 57 0C 5F 27 83 00 11 0C 14 30 1C
[Modbus Queue] Response received (15 bytes)

========================================
  Weather Station Data
========================================
Temperature: 27.43 °C
Humidity:    31.67 %RH
Pressure:    1011.5 hPa
Wind Speed:  0.17 m/s
Wind Dir:    309.2 °
========================================
```

## 注意事项

1. **查询间隔**：建议不要过于频繁查询（建议间隔 ≥ 1秒）
2. **队列共享**：气象站和门控制共享UART3，通过队列自动协调
3. **数据有效性**：使用数据前检查 `data_valid` 标志
4. **响应时间**：从查询到收到数据约需 100-150ms

## 集成到现有代码

在 `init()` 中可以启动定时查询：

```cpp
void DroneCabinetController::init()
{
    // ... 现有初始化代码 ...
    
    // 首次查询气象站
    os::lowsyslog("[drone_cabinet] Querying weather station...\n");
    queryWeatherStation();
}
```

在 `update()` 中可以定期查询：

```cpp
void DroneCabinetController::update()
{
    // ... 现有更新代码 ...
    
    // 定期查询气象站（例如每10秒）
    static uint64_t last_weather_query = 0;
    uint64_t now = hrt_absolute_time();
    if ((now - last_weather_query) >= 10000000) {  // 10秒
        queryWeatherStation();
        last_weather_query = now;
    }
}
```

## 故障排查

### 无响应
- 检查UART3接线是否正确
- 检查气象站供电是否正常
- 检查设备地址是否为 0xFF
- 查看是否有 "Response timeout" 日志

### 数据异常
- 检查CRC校验是否通过
- 确认响应长度为15字节
- 查看原始响应数据（[Modbus RX]日志）

### 队列问题
- 如果队列满，会有 "Queue FULL" 日志
- 可增大 `MODBUS_CMD_QUEUE_SIZE` 配置

---

**版本**: v1.0  
**日期**: 2025-11-03


