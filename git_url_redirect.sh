#!/bin/bash
# 内外网切换脚本
REPO_NAME="ua_pci"
TARGET_URL="ssh://git@localhost:8899/"
ORIGIN_PREFIX="git@192.168.0.233:"


# 检查当前配置
CURRENT_CONFIG=$(git config --global --get url."$TARGET_URL".insteadOf)

if [ -z "$CURRENT_CONFIG" ]; then
    # 切换到外网模式
    echo "切换到外网穿透模式"
    git config --global url."$TARGET_URL".insteadOf "$ORIGIN_PREFIX"
    
    # 更新主仓库URL
    git remote set-url origin "${TARGET_URL}vehicle_software/${REPO_NAME}.git"
    
    # 同步子模块
    git submodule sync --recursive
    git submodule update --init --recursive --force
else
    # 切换回内网模式
    echo "切换回内网直连模式"
    git config --global --unset url."$TARGET_URL".insteadOf
    
    # 恢复主仓库URL
    git remote set-url origin "${ORIGIN_PREFIX}vehicle_software/${REPO_NAME}.git"
    
    # 同步子模块
    git submodule sync --recursive
    git submodule update --init --recursive --force
fi

# 验证配置
echo -e "\n\033[34m当前配置状态：\033[0m"
if [ -z "$CURRENT_CONFIG" ]; then
    echo -e "\033[32m模式：外网穿透模式\033[0m"
else
    echo -e "\033[32m模式：内网直连模式\033[0m"
fi

echo -e "\n\033[34m全局URL重定向:\033[0m"
git config --global --get-regexp url\..*\.insteadOf || echo "无"
echo -e "\n\033[34m主仓库远程地址:\033[0m"
git remote -v