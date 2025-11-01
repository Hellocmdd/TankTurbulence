#!/bin/bash

echo "🔧 修复 CMake 配置问题..."

# 清理构建目录
echo "清理旧的构建文件..."
rm -rf build
mkdir build
cd build

echo "配置 CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

echo "编译项目..."
make -j$(nproc)

if [ $? -eq 0 ]; then
    echo "✅ 编译成功！"
    echo "运行游戏..."
    ./TankTurbulence
else
    echo "❌ 编译失败，请检查以下解决方案："
    echo ""
    echo "🔍 常见问题解决方案："
    echo "1. 确保安装了 Qt6 开发包："
    echo "   sudo apt install qt6-base-dev qt6-multimedia-dev"
    echo ""
    echo "2. 如果仍有 qrand 错误，请检查 Qt 版本："
    echo "   qmake --version"
    echo ""
    echo "3. 尝试使用 Qt5："
    echo "   sudo apt install qt5-default qtmultimedia5-dev"
    echo "   cmake .. -DQT_VERSION_MAJOR=5"
    echo ""
    echo "4. 检查编译器版本："
    echo "   g++ --version"
    echo ""
    exit 1
fi
