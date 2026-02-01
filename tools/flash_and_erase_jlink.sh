#!/bin/bash
#
# JLink Flash and Erase Script
# First erases the flash, then flashes the firmware
# Usage: ./tools/flash_and_erase_jlink.sh [firmware_path]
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

# JLink path - try multiple possible locations
JLINK_PATH=""
if [ -f ~/work/tools/JLink_Linux_V690_x86_64/JLinkExe ]; then
    JLINK_PATH=~/work/tools/JLink_Linux_V690_x86_64/JLinkExe
elif [ -f ~/work/tools/JLink_Linux_V600g_x86_64/JLinkExe ]; then
    JLINK_PATH=~/work/tools/JLink_Linux_V600g_x86_64/JLinkExe
elif command -v JLinkExe &> /dev/null; then
    JLINK_PATH="JLinkExe"
else
    echo "错误: JLinkExe 未找到"
    echo "请确保 JLink 已安装在 ~/work/tools/JLink_Linux_V* 目录"
    exit 1
fi

echo "====================================="
echo "JLink 擦除并烧录工具"
echo "====================================="
echo "固件文件: $FIRMWARE_BIN"
echo "设备: STM32F407VE"
echo "JLink路径: $JLINK_PATH"
echo "====================================="
echo ""

# Step 1: Erase
echo "步骤 1/2: 擦除Flash..."
TEMP_ERASE_SCRIPT=$(mktemp)
cat > "$TEMP_ERASE_SCRIPT" <<EOF
si swd
speed 1000
device STM32F407VE
r
h
erase
exit
EOF

"$JLINK_PATH" -CommanderScript "$TEMP_ERASE_SCRIPT"
rm -f "$TEMP_ERASE_SCRIPT"

echo ""
echo "步骤 2/2: 烧录固件..."

# Step 2: Flash
TEMP_FLASH_SCRIPT=$(mktemp)
cat > "$TEMP_FLASH_SCRIPT" <<EOF
si swd
speed 1000
device STM32F407VE
r
h
loadbin $FIRMWARE_BIN 0x08000000
r
g
exit
EOF

"$JLINK_PATH" -CommanderScript "$TEMP_FLASH_SCRIPT"
rm -f "$TEMP_FLASH_SCRIPT"

echo ""
echo "擦除并烧录完成!"

