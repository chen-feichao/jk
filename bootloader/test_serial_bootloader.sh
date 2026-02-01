#!/bin/bash
# 串口Bootloader测试脚本

# 配置
SERIAL_PORT="/dev/ttyUSB0"  # CP2102 USB转串口
BAUD_RATE="115200"
FIRMWARE_FILE="build/ch.bin"  # 修改为你的固件路径

# 如果需要使用J-Link的串口，改为: SERIAL_PORT="/dev/ttyACM0"

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}=== 串口Bootloader测试工具 ===${NC}"
echo ""

# 检查串口设备
if [ ! -e "$SERIAL_PORT" ]; then
    echo -e "${RED}错误: 串口设备 $SERIAL_PORT 不存在${NC}"
    echo "可用的串口设备:"
    ls -l /dev/ttyUSB* /dev/ttyACM* 2>/dev/null || echo "  未找到串口设备"
    exit 1
fi

# 检查权限
if [ ! -r "$SERIAL_PORT" ] || [ ! -w "$SERIAL_PORT" ]; then
    echo -e "${YELLOW}警告: 没有串口权限，尝试添加用户到dialout组${NC}"
    echo "执行: sudo usermod -a -G dialout $USER"
    echo "然后重新登录"
    exit 1
fi

# 菜单
echo "请选择操作:"
echo "1) 打开串口终端 (minicom)"
echo "2) 打开串口终端 (picocom)"
echo "3) 发送命令: zubax_id"
echo "4) 发送命令: wait"
echo "5) 升级固件 (YModem)"
echo "6) 监听串口输出"
echo ""
read -p "选择 [1-6]: " choice

case $choice in
    1)
        echo -e "${GREEN}启动minicom...${NC}"
        echo "提示: Ctrl+A Z 显示帮助, Ctrl+A X 退出"
        minicom -D $SERIAL_PORT -b $BAUD_RATE
        ;;
    2)
        echo -e "${GREEN}启动picocom...${NC}"
        echo "提示: Ctrl+A Ctrl+X 退出"
        picocom -b $BAUD_RATE $SERIAL_PORT
        ;;
    3)
        echo -e "${GREEN}发送命令: zubax_id${NC}"
        echo "zubax_id" > $SERIAL_PORT
        sleep 1
        cat $SERIAL_PORT &
        sleep 2
        killall cat 2>/dev/null
        ;;
    4)
        echo -e "${GREEN}发送命令: wait (取消自动启动)${NC}"
        echo "wait" > $SERIAL_PORT
        echo "Bootloader将停留在命令行模式"
        ;;
    5)
        if [ ! -f "$FIRMWARE_FILE" ]; then
            echo -e "${RED}错误: 固件文件不存在: $FIRMWARE_FILE${NC}"
            exit 1
        fi
        
        echo -e "${GREEN}准备升级固件...${NC}"
        echo "固件文件: $FIRMWARE_FILE"
        echo "文件大小: $(ls -lh $FIRMWARE_FILE | awk '{print $5}')"
        echo ""
        echo "步骤:"
        echo "1. 发送 'download' 命令"
        echo "2. 使用YModem发送固件"
        echo ""
        read -p "按Enter继续..."
        
        # 发送download命令
        echo "download" > $SERIAL_PORT
        sleep 1
        
        # 使用sz发送文件
        if command -v sz &> /dev/null; then
            echo -e "${GREEN}使用sz发送固件...${NC}"
            sz --ymodem $FIRMWARE_FILE > $SERIAL_PORT < $SERIAL_PORT
        else
            echo -e "${YELLOW}未安装sz工具，请手动使用minicom发送${NC}"
            echo "安装: sudo apt-get install lrzsz"
        fi
        ;;
    6)
        echo -e "${GREEN}监听串口输出 (Ctrl+C退出)...${NC}"
        cat $SERIAL_PORT
        ;;
    *)
        echo -e "${RED}无效选择${NC}"
        exit 1
        ;;
esac
