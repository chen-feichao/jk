#!/bin/bash
#
# Universal Flash Script
# Automatically detects available flash tools and flashes the firmware
# Usage: ./tools/flash.sh [firmware_path]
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
echo "自动检测烧录工具"
echo "====================================="
echo "固件文件: $FIRMWARE_BIN"
echo ""

# Detect available flash tools (in order of preference)
# Check for local JLink installation first
if [ -f ~/work/tools/JLink_Linux_V690_x86_64/JLinkExe ] || [ -f ~/work/tools/JLink_Linux_V600g_x86_64/JLinkExe ] || command -v JLinkExe &> /dev/null; then
    echo "检测到 JLink，使用 JLink 烧录..."
    echo ""
    "${SCRIPT_DIR}/flash_jlink.sh" "$FIRMWARE_BIN"
elif command -v st-flash &> /dev/null; then
    echo "检测到 ST-Link，使用 ST-Link 烧录..."
    echo ""
    "${SCRIPT_DIR}/flash_stlink.sh" "$FIRMWARE_BIN"
elif command -v openocd &> /dev/null; then
    echo "检测到 OpenOCD，使用 OpenOCD 烧录..."
    echo ""
    "${SCRIPT_DIR}/flash_openocd.sh" "$FIRMWARE_BIN"
else
    echo "错误: 未找到任何烧录工具"
    echo ""
    echo "请安装以下工具之一:"
    echo "  - JLink: SEGGER J-Link Software"
    echo "  - ST-Link: sudo apt install stlink-tools"
    echo "  - OpenOCD: sudo apt install openocd"
    exit 1
fi

