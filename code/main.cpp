#include "App/mainwindow.h"
#include <QSurfaceFormat>
#include <QApplication>
#include <QDebug>
#include <QIcon>
#include <QDebug>
#include <QFontDatabase>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setWindowIcon(QIcon(":/icon/software.png"));


    QFile file(":/style.qss"); // 或者本地路径 "./style.qss"
    if(file.open(QFile::ReadOnly)) {
        QString style = QString::fromUtf8(file.readAll());
        a.setStyleSheet(style);
    }


    MainWindow aa;
    aa.show();
    return a.exec();
}
