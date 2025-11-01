#!/bin/bash

echo "🚀 快速修复并运行前端项目"

# 进入项目目录
cd /home/tby/桌面/tank-turbulence/front-end/cpp/TankTurbulenceQT

# 清理旧文件
echo "清理旧文件..."
rm -rf build
mkdir build
cd build

# 尝试 Qt6
echo "尝试使用 Qt6..."
cmake .. -DCMAKE_BUILD_TYPE=Release

if make -j$(nproc) 2>/dev/null; then
    echo "✅ Qt6 编译成功！"
    echo "运行游戏..."
    ./TankTurbulence
    exit 0
fi

echo "Qt6 编译失败，尝试 Qt5..."
cd ..
rm -rf build
mkdir build
cd build

# 尝试 Qt5
cmake .. -DCMAKE_BUILD_TYPE=Release -DQT_VERSION_MAJOR=5

if make -j$(nproc) 2>/dev/null; then
    echo "✅ Qt5 编译成功！"
    echo "运行游戏..."
    ./TankTurbulence
    exit 0
fi

echo "❌ 编译失败，请安装必要的依赖："
echo ""
echo "Ubuntu/Debian:"
echo "sudo apt update"
echo "sudo apt install qt6-base-dev qt6-multimedia-dev cmake build-essential"
echo ""
echo "或者使用 Qt5:"
echo "sudo apt install qt5-default qtmultimedia5-dev cmake build-essential"


