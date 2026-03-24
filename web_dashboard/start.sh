#!/bin/bash

echo "============================================"
echo "STM32 舵机控制系统 - Web监控面板启动器"
echo "============================================"
echo ""

# 检查Python环境
echo "正在检查Python环境..."
if command -v python3 &> /dev/null; then
    PYTHON_CMD="python3"
    echo "[成功] Python3环境已检测"
    $PYTHON_CMD --version
elif command -v python &> /dev/null; then
    PYTHON_CMD="python"
    echo "[成功] Python环境已检测"
    $PYTHON_CMD --version
else
    echo "[错误] 未检测到Python环境"
    echo ""
    echo "请选择启动方式："
    echo "1. 安装Python后重试"
    echo "2. 直接用浏览器打开 index.html 文件"
    echo "3. 使用其他HTTP服务器"
    echo ""
    exit 1
fi

echo ""
echo "正在启动HTTP服务器..."
echo "访问地址: http://localhost:8000"
echo ""
echo "按 Ctrl+C 停止服务器"
echo ""

# 切换到脚本所在目录
cd "$(dirname "$0")"

# 启动HTTP服务器
$PYTHON_CMD -m http.server 8000
