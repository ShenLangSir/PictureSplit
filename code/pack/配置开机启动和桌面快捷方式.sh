#!/bin/bash

# 脚本名称：一键配置开机启动和快捷方式（增强版）

# 获取脚本所在目录（绝对路径）
script_dir="$(cd "$(dirname "$0")" && pwd)"

# 生成 desktop 文件路径
desktop_file="$script_dir/AltitLogin.desktop"

# --- 1. 生成 .desktop 文件 ---
cat > "$desktop_file" <<EOL
[Desktop Entry]
Type=Application
Name=AltitSystem
Exec=sh $script_dir/AltitSystem.sh
Icon=$script_dir/icon.png
Terminal=false
Comment=启动 AltitSystem 程序
EOL

# 给 desktop 文件添加可执行权限
chmod +x "$desktop_file"
echo "已生成 $desktop_file 并设置可执行权限。"

# --- 2. 创建 autostart 文件夹 ---
mkdir -p ~/.config/autostart
echo "已创建 ~/.config/autostart 文件夹（如果不存在）。"

# --- 3. 拷贝 desktop 文件到 autostart ---
cp -f "$desktop_file" ~/.config/autostart/
echo "已将 $desktop_file 拷贝到 ~/.config/autostart/"

# --- 4. 可选：拷贝到桌面 ---
desktop_path="$HOME/桌面/AltitSystem.desktop"
cp -f "$desktop_file" "$desktop_path"
chmod +x "$desktop_path"
echo "已将快捷方式拷贝到桌面：$desktop_path"

echo "配置完成！AltitSystem 将在开机时自动启动，并在桌面创建快捷方式。"
