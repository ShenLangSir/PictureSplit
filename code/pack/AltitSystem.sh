#!/bin/bash
appname=`basename $0 | sed s,\.sh$,,`

dirname=`dirname $0`
tmp="${dirname#?}"

if [ "${dirname%$tmp}" != "/" ]; then
    dirname=$PWD/$dirname
fi

export QT_QPA_PLATFORM_PLUGIN_PATH=$dirname/../plugins/platforms
export LD_LIBRARY_PATH=$dirname:$dirname/../lib:$LD_LIBRARY_PATH

cd $dirname
# 启动 AltitSystem 程序
./AltitSystem "$@"
