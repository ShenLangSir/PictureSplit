#!/bin/bash
# 获取脚本所在目录
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# 上一级目录
PARENT_DIR="$(dirname "$SCRIPT_DIR")"

# 定义文件路径
FILE1="$SCRIPT_DIR/AltitSystem.sh"
FILE2="$SCRIPT_DIR/AltitSystem.ini"
FILE3="$PARENT_DIR/bin/unix/Release/AltitSystem"
FILE4="$SCRIPT_DIR/配置开机启动和桌面快捷方式.sh"
FILE5="$SCRIPT_DIR/icon.png"

# 检查文件是否存在
for f in "$FILE1" "$FILE2" "$FILE3" "$FILE4" "$FILE5"; do
    if [ ! -f "$f" ]; then
        echo "[Error] 文件不存在: $f"
        exit 1
    fi
done

# 复制 AltitSystem 到当前目录，避免打包路径层级
cp "$FILE3" "$SCRIPT_DIR/AltitSystem"

# 进入脚本目录
cd "$SCRIPT_DIR" || exit 1

# 打包为 zip，只包含三个文件
zip -r altitLogin.zip \
    "AltitSystem.sh" \
    "AltitSystem.ini" \
    "配置开机启动和桌面快捷方式.sh" \
    "icon.png" \
    "AltitSystem"

# 删除临时复制的文件
rm -f "$SCRIPT_DIR/AltitSystem"

# 完成提示
if [ $? -eq 0 ]; then
    echo "[OK] 打包完成 -> $SCRIPT_DIR/altitLogin.zip"
else
    echo "[Error] 打包失败"
fi
