#!/bin/bash
#
# OpenOCD Flash Script
# Usage: ./tools/flash_openocd.sh [firmware_path] [adapter_type]
# adapter_type: jlink or stlink (default: stlink)
#

# Get the script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

# Default firmware path
if [ -z "$1" ]; then
    FIRMWARE_BIN="${PROJECT_ROOT}/build/firmware/compound.bin"
else
    FIRMWARE_BIN="$1"
fi

# Adapter type (jlink or stlink)
ADAPTER_TYPE="${2:-stlink}"

# Check if firmware file exists
if [ ! -f "$FIRMWARE_BIN" ]; then
    echo "错误: 固件文件不存在: $FIRMWARE_BIN"
    echo "请先编译项目: cd build && cmake .. && cmake --build ."
    exit 1
fi

echo "====================================="
echo "OpenOCD 烧录工具"
echo "====================================="
echo "固件文件: $FIRMWARE_BIN"
echo "适配器类型: $ADAPTER_TYPE"
echo "====================================="
echo ""

# Check if openocd is available
if ! command -v openocd &> /dev/null; then
    echo "错误: openocd 未找到"
    echo "请安装 OpenOCD"
    exit 1
fi

# Determine adapter config file
if [ "$ADAPTER_TYPE" = "jlink" ]; then
    ADAPTER_CFG="${PROJECT_ROOT}/openocd/jlink.cfg"
else
    ADAPTER_CFG="interface/stlink.cfg"
fi

TARGET_CFG="${PROJECT_ROOT}/openocd/stm32f4x.cfg"

# Create temporary OpenOCD script
TEMP_SCRIPT=$(mktemp)
cat > "$TEMP_SCRIPT" <<EOF
source $ADAPTER_CFG
source $TARGET_CFG
init
reset halt
flash write_image erase $FIRMWARE_BIN 0x08000000
reset run
shutdown
EOF

# Flash the firmware
openocd -f "$TEMP_SCRIPT"

# Clean up
rm -f "$TEMP_SCRIPT"

echo ""
echo "烧录完成!"

