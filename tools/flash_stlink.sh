#!/bin/bash
#
# ST-Link Flash Script
# Usage: ./tools/flash_stlink.sh [firmware_path]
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

# Check if firmware file exists
if [ ! -f "$FIRMWARE_BIN" ]; then
    echo "错误: 固件文件不存在: $FIRMWARE_BIN"
    echo "请先编译项目: cd build && cmake .. && cmake --build ."
    exit 1
fi

echo "====================================="
echo "ST-Link 烧录工具"
echo "====================================="
echo "固件文件: $FIRMWARE_BIN"
echo "====================================="
echo ""

# Check if st-flash is available
if ! command -v st-flash &> /dev/null; then
    echo "错误: st-flash 未找到"
    echo "请安装 STLink tools: sudo apt install stlink-tools"
    exit 1
fi

# Flash the firmware
st-flash write "$FIRMWARE_BIN" 0x8000000

echo ""
echo "烧录完成!"

