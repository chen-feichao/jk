# 固件烧录指南

本项目支持多种烧录方式，您可以根据您拥有的烧录器选择合适的方式。

## 快速开始

**最简单的方式 - 自动检测烧录工具:**
```bash
./tools/flash.sh
```

这个脚本会自动检测您系统上可用的烧录工具（JLink、ST-Link 或 OpenOCD）并使用它来烧录固件。

## 前置条件

1. **确保固件已编译**
   ```bash
   cd build
   cmake ..
   cmake --build .
   ```

2. **编译后的固件位置**
   - CMake构建: `build/firmware/compound.bin`
   - Makefile构建: `firmware/build/compound.bin`

## 烧录方式

### 方法1: 使用 JLink (推荐)

**前提条件:**
- JLink 已安装在 `~/work/tools/JLink_Linux_V*` 目录
- 连接 JLink 调试器到目标板

**使用方法:**
```bash
# 使用默认固件路径烧录
./tools/flash_jlink.sh

# 指定固件路径
./tools/flash_jlink.sh build/firmware/compound.bin

# 擦除Flash
./tools/erase_jlink.sh

# 擦除并烧录（推荐，先擦除后烧录）
./tools/flash_and_erase_jlink.sh
```

**或在 VSCode 中:**
- 按 `Ctrl+Shift+P` 打开命令面板
- 选择 `Tasks: Run Task`
- 选择 `flash firmware` (CMake构建) 或 `flash firmware make` (Makefile构建)

### 方法2: 使用 ST-Link

**前提条件:**
- 安装 STLink tools: `sudo apt install stlink-tools` (Ubuntu/Debian)
- 连接 ST-Link 调试器到目标板

**使用方法:**
```bash
# 使用默认固件路径
./tools/flash_stlink.sh

# 指定固件路径
./tools/flash_stlink.sh build/firmware/compound.bin
```

**直接使用 st-flash:**
```bash
st-flash write build/firmware/compound.bin 0x8000000
```

### 方法3: 使用 OpenOCD

**前提条件:**
- 安装 OpenOCD
- 连接调试器 (JLink 或 ST-Link) 到目标板

**使用方法:**
```bash
# 使用 ST-Link (默认)
./tools/flash_openocd.sh

# 使用 JLink
./tools/flash_openocd.sh build/firmware/compound.bin jlink

# 指定固件路径和适配器
./tools/flash_openocd.sh build/firmware/compound.bin stlink
```

### 方法4: 串口 Bootloader

**前提条件:**
- 设备支持串口 Bootloader
- 安装 `lrzsz` 工具: `sudo apt install lrzsz`

**使用方法:**
```bash
# 使用串口 Bootloader 烧录
./zubax_chibios/tools/flash_via_serial_bootloader.sh \
    build/firmware/UAT.ExpressCabinet-v5.9.1-*.application.bin \
    [设备UID或串口名称]
```

## 故障排除

### JLink 相关问题

1. **找不到 JLinkExe**
   - 确保已安装 SEGGER J-Link Software
   - 检查 PATH 环境变量

2. **无法连接设备**
   - 检查 SWD 连接 (SWDIO, SWCLK, GND)
   - 检查目标板供电
   - 尝试降低通信速率

### ST-Link 相关问题

1. **找不到 st-flash**
   ```bash
   sudo apt update
   sudo apt install stlink-tools
   ```

2. **权限问题**
   ```bash
   # 添加当前用户到 dialout 组
   sudo usermod -a -G dialout $USER
   # 重新登录后生效
   ```

### OpenOCD 相关问题

1. **找不到配置文件**
   - 检查 `openocd/stm32f4x.cfg` 和 `openocd/jlink.cfg` 是否存在
   - 如果使用系统安装的 OpenOCD，可能需要调整路径

2. **无法连接设备**
   - 检查调试器连接
   - 检查配置文件中的适配器设置

## 验证烧录

烧录完成后，您可以通过以下方式验证:

1. **串口输出**: 连接串口查看设备启动信息
2. **LED指示**: 观察设备上的 LED 指示灯
3. **UAVCAN通信**: 检查设备是否在 UAVCAN 总线上响应

## 注意事项

- ⚠️ 烧录前确保目标板供电正常
- ⚠️ 烧录过程中不要断开调试器连接
- ⚠️ 首次烧录或更新 Bootloader 后，可能需要重新烧录固件
- ⚠️ `compound.bin` 包含 Bootloader 和应用程序，`*.application.bin` 仅包含应用程序

