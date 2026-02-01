#!/bin/bash

# 脚本：修复 compile_commands.json 中的路径 (bash版本)
# 用法：./fix_compile_commands_bash.sh [compile_commands.json路径]

# 默认路径
WORKSPACE_DIR="$(pwd)"
COMPILE_COMMANDS_FILE="${1:-firmware/build/compile_commands.json}"

echo "正在修复编译数据库文件: $COMPILE_COMMANDS_FILE"
echo "工作目录: $WORKSPACE_DIR"

# 检查文件是否存在
if [ ! -f "$COMPILE_COMMANDS_FILE" ]; then
    echo "错误: 文件 $COMPILE_COMMANDS_FILE 不存在"
    exit 1
fi

# 创建备份
cp "$COMPILE_COMMANDS_FILE" "${COMPILE_COMMANDS_FILE}.backup"
echo "已创建备份文件: ${COMPILE_COMMANDS_FILE}.backup"

# 使用 sed 修复路径
# 将 // 替换为 /
sed -i "s|///|/|g" "$COMPILE_COMMANDS_FILE"
sed -i "s|//|/|g" "$COMPILE_COMMANDS_FILE"

echo "路径修复完成！"
echo "修复后的文件: $COMPILE_COMMANDS_FILE"