#!/bin/bash
#
# JLink Erase Script
# Usage: ./tools/erase_jlink.sh
#

# Get the script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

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

# Create temporary JLink erase script
TEMP_SCRIPT=$(mktemp)
cat > "$TEMP_SCRIPT" <<EOF
si swd
speed 1000
device STM32F407VE
r
h
erase
exit
EOF

echo "====================================="
echo "JLink 擦除工具"
echo "====================================="
echo "设备: STM32F407VE"
echo "JLink路径: $JLINK_PATH"
echo "====================================="
echo "警告: 这将擦除整个Flash！"
echo "按 Ctrl+C 取消，或等待5秒后继续..."
echo ""

sleep 5

# Erase the flash using CommanderScript
"$JLINK_PATH" -CommanderScript "$TEMP_SCRIPT"

# Clean up
rm -f "$TEMP_SCRIPT"

echo ""
echo "擦除完成!"

