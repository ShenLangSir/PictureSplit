#!/bin/bash
# 确保脚本目录正确
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
APP_DIR="$SCRIPT_DIR/App"
mkdir -p "$APP_DIR"

########################################
# MainWindow.h
########################################
cat > "$APP_DIR/MainWindow.h" <<'EOF'
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Controller;
class MediaViewerWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSelectSourceDir();
    void onAddTargetRow();
    void logMessage(const QString &msg);

private:
    Ui::MainWindow *ui;
    Controller *controller;
    MediaViewerWidget *mediaViewer;
    void setupConnections();
};

#endif // MAINWINDOW_H
EOF

########################################
# MainWindow.cpp
########################################
cat > "$APP_DIR/MainWindow.cpp" <<'EOF'
#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "Controller.h"
#include "MediaViewerWidget.h"

#include <QFileDialog>
#include <QKeySequenceEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      controller(new Controller(this)),
      mediaViewer(new MediaViewerWidget(this))
{
    ui->setupUi(this);

    // 把 MediaViewer 插入到 UI 中
    ui->mediaLayout->addWidget(mediaViewer);

    // 告诉 Controller 使用哪个 viewer
    controller->setMediaViewer(mediaViewer);

    setupConnections();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(ui->btnSelectSource, &QPushButton::clicked,
            this, &MainWindow::onSelectSourceDir);
    connect(ui->btnAddTarget, &QPushButton::clicked,
            this, &MainWindow::onAddTargetRow);
    connect(controller, &Controller::logMessage,
            this, &MainWindow::logMessage);
}

void MainWindow::onSelectSourceDir()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择源文件夹"));
    if (!dir.isEmpty()) {
        ui->labelSource->setText(dir);
        controller->loadSourceDir(dir);
    }
}

void MainWindow::onAddTargetRow()
{
    QWidget *row = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(row);

    QLabel *lbl = new QLabel(tr("未选择"), row);
    QPushButton *btn = new QPushButton(tr("选择目标"), row);
    QKeySequenceEdit *keyEdit = new QKeySequenceEdit(row);

    layout->addWidget(lbl);
    layout->addWidget(btn);
    layout->addWidget(keyEdit);
    row->setLayout(layout);
    ui->targetLayout->addWidget(row);

    connect(btn, &QPushButton::clicked, this, [=]() {
        QString dir = QFileDialog::getExistingDirectory(this, tr("选择目标文件夹"));
        if (!dir.isEmpty()) {
            lbl->setText(dir);
            controller->addTarget(dir, keyEdit->keySequence());
        }
    });

    connect(keyEdit, &QKeySequenceEdit::keySequenceChanged,
            this, [=](const QKeySequence &seq) {
        controller->updateShortcut(lbl->text(), seq);
    });
}

void MainWindow::logMessage(const QString &msg)
{
    ui->textLog->append(msg);
}
EOF

########################################
# MainWindow.ui
########################################
cat > "$APP_DIR/MainWindow.ui" <<'EOF'
<?xml version="1.0" encoding="UTF-8"?>
<ui version="4.0">
 <class>MainWindow</class>
 <widget class="QMainWindow" name="MainWindow">
  <property name="geometry">
   <rect><x>0</x><y>0</y><width>800</width><height>600</height></rect>
  </property>
  <widget class="QWidget" name="centralwidget">
   <layout class="QVBoxLayout" name="verticalLayout">
    <item>
     <layout class="QHBoxLayout" name="srcLayout">
      <item><widget class="QPushButton" name="btnSelectSource"><property name="text"><string>选择源文件夹</string></property></widget></item>
      <item><widget class="QLabel" name="labelSource"><property name="text"><string>未选择</string></property></widget></item>
     </layout>
    </item>
    <item><widget class="QPushButton" name="btnAddTarget"><property name="text"><string>添加目标路径</string></property></widget></item>
    <item><widget class="QWidget" name="targets"><layout class="QVBoxLayout" name="targetLayout"/></widget></item>
    <item>
     <widget class="QWidget" name="mediaContainer">
      <layout class="QVBoxLayout" name="mediaLayout"/>
     </widget>
    </item>
    <item><widget class="QTextEdit" name="textLog"><property name="readOnly"><bool>true</bool></property></widget></item>
   </layout>
  </widget>
 </widget>
 <resources/>
 <connections/>
</ui>
EOF

########################################
# Controller.h
########################################
cat > "$APP_DIR/Controller.h" <<'EOF'
#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QKeySequence>
#include <QQueue>
#include <QMap>

class FileMover;
class MediaViewerWidget;

class Controller : public QObject
{
    Q_OBJECT
public:
    explicit Controller(QObject *parent = nullptr);

    void loadSourceDir(const QString &dir);
    void addTarget(const QString &dir, const QKeySequence &shortcut);
    void updateShortcut(const QString &dir, const QKeySequence &shortcut);
    void setMediaViewer(MediaViewerWidget *viewer);

signals:
    void logMessage(const QString &msg);

private:
    QString sourceDir;
    QQueue<QString> files;
    QMap<int, QString> shortcutMap;
    FileMover *mover;
    MediaViewerWidget *mediaViewer = nullptr;

    void loadNext();
    void handleShortcut(int key);
};

#endif // CONTROLLER_H
EOF

########################################
# Controller.cpp
########################################
cat > "$APP_DIR/Controller.cpp" <<'EOF'
#include "Controller.h"
#include "FileMover.h"
#include "MediaViewerWidget.h"

#include <QDir>
#include <QFileInfo>

Controller::Controller(QObject *parent)
    : QObject(parent),
      mover(new FileMover(this))
{
    connect(mover, &FileMover::logMessage,
            this, &Controller::logMessage);
}

void Controller::setMediaViewer(MediaViewerWidget *viewer)
{
    mediaViewer = viewer;
}

void Controller::loadSourceDir(const QString &dir)
{
    sourceDir = dir;
    files.clear();

    QDir d(dir);
    QStringList filters;
    filters << "*.jpg" << "*.png" << "*.bmp" << "*.jpeg"
            << "*.mp4" << "*.avi" << "*.mkv";
    QFileInfoList list = d.entryInfoList(filters, QDir::Files);

    for (const QFileInfo &fi : list) {
        files.enqueue(fi.absoluteFilePath());
    }
    emit logMessage(tr("加载文件 %1 个").arg(files.size()));
    loadNext();
}

void Controller::addTarget(const QString &dir, const QKeySequence &shortcut)
{
    if (!shortcut.isEmpty()) {
        shortcutMap[shortcut[0]] = dir;
        emit logMessage(tr("添加目标 %1 绑定到 %2").arg(dir, shortcut.toString()));
    }
}

void Controller::updateShortcut(const QString &dir, const QKeySequence &shortcut)
{
    if (!shortcut.isEmpty()) {
        shortcutMap[shortcut[0]] = dir;
        emit logMessage(tr("更新目标 %1 绑定到 %2").arg(dir, shortcut.toString()));
    }
}

void Controller::loadNext()
{
    if (files.isEmpty()) {
        emit logMessage("源文件夹已空");
        return;
    }
    QString current = files.dequeue();
    emit logMessage(tr("准备处理: %1").arg(current));
    if (mediaViewer) {
        mediaViewer->showMedia(current);
    }
}

void Controller::handleShortcut(int key)
{
    if (files.isEmpty() || !shortcutMap.contains(key))
        return;

    QString current = files.dequeue();
    QString targetDir = shortcutMap[key];
    mover->moveFile(current, targetDir);
    loadNext();
}
EOF

########################################
# 其余类 (FileMover, MediaViewerWidget, utils) 保持不变
# 只修改 MediaViewerWidget.cpp 用 Qt5 API
########################################
cat > "$APP_DIR/MediaViewerWidget.cpp" <<'EOF'
#include "MediaViewerWidget.h"
#include <QVBoxLayout>
#include <QFileInfo>
#include <QPixmap>

MediaViewerWidget::MediaViewerWidget(QWidget *parent)
    : QWidget(parent),
      player(new QMediaPlayer(this)),
      videoWidget(new QVideoWidget(this)),
      imageLabel(new QLabel(this))
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(videoWidget);
    layout->addWidget(imageLabel);

    player->setVideoOutput(videoWidget);
    imageLabel->setAlignment(Qt::AlignCenter);
    setLayout(layout);
}

void MediaViewerWidget::showMedia(const QString &file)
{
    QFileInfo fi(file);
    QString suffix = fi.suffix().toLower();

    if (suffix == "jpg" || suffix == "png" || suffix == "bmp" || suffix == "jpeg") {
        player->stop();
        videoWidget->hide();
        imageLabel->show();
        imageLabel->setPixmap(QPixmap(file).scaled(size(), Qt::KeepAspectRatio));
    } else {
        imageLabel->hide();
        videoWidget->show();
        player->setMedia(QUrl::fromLocalFile(file));  // ✅ Qt5 API
        player->play();
    }
}
EOF

echo "✅ 所有 App 源码文件已更新到 $APP_DIR"
