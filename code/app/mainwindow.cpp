#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "fileloader.h"
#include "filemovethread.h"
#include "mediawidget.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QKeyEvent>
#include <QApplication>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , fileLoader(new FileLoader(this))
    , moveThread(new FileMoveThread(this))
{
    ui->setupUi(this);

    // 创建媒体显示部件并添加到UI中的占位widget
    mediaWidget = new MediaWidget(this);
    QLayout *mediaLayout = new QVBoxLayout(ui->mediaContainer);
    mediaLayout->setContentsMargins(0, 0, 0, 0);
    mediaLayout->addWidget(mediaWidget);

    setupConnections();

    // 安装事件过滤器以捕获快捷键
    qApp->installEventFilter(this);

    // 初始添加一个路径设置
    addPathSetting();
}

MainWindow::~MainWindow()
{
    delete ui;
    moveThread->quit();
    moveThread->wait();
}

void MainWindow::setupConnections()
{
    connect(ui->sourceFolderButton, &QPushButton::clicked, this, &MainWindow::selectSourceFolder);
    connect(ui->addPathButton, &QPushButton::clicked, this, &MainWindow::addPathSetting);
    connect(fileLoader, &FileLoader::fileLoaded, this, &MainWindow::onFileLoaded);
    connect(fileLoader, &FileLoader::filesLoaded, this, &MainWindow::onFilesLoaded);
    connect(moveThread, &FileMoveThread::moveStarted, this, &MainWindow::onFileMoveStarted);
    connect(moveThread, &FileMoveThread::moveFinished, this, &MainWindow::onFileMoveFinished);
    connect(moveThread, &FileMoveThread::errorOccurred, this, &MainWindow::onFileMoveError);
}

void MainWindow::selectSourceFolder()
{
    QString folderPath = QFileDialog::getExistingDirectory(this, "选择源文件夹", QDir::homePath());
    if (!folderPath.isEmpty()) {
        currentFolder = folderPath;
        ui->sourceFolderLabel->setText(folderPath);
        loadFilesFromFolder(folderPath);
    }
}

void MainWindow::addPathSetting()
{
    PathSettingWidget *widget = new PathSettingWidget(pathSettings.size() + 1, this);
    connect(widget, &PathSettingWidget::shortcutSet, this, &MainWindow::onShortcutTriggered);
    connect(widget, &PathSettingWidget::removeRequested, this, &MainWindow::removePathSetting);

    pathSettings.append(widget);
    ui->pathSettingsLayout->addWidget(widget);
}

void MainWindow::removePathSetting(PathSettingWidget* widget)
{
    QKeySequence shortcut = widget->getShortcut();
    if (!shortcut.isEmpty()) {
        shortcutMap.remove(shortcut);
    }

    pathSettings.removeOne(widget);
    ui->pathSettingsLayout->removeWidget(widget);
    widget->deleteLater();

    for (int i = 0; i < pathSettings.size(); i++) {
        pathSettings[i]->setIndex(i + 1);
    }
}

void MainWindow::onFileLoaded(const QString &filePath)
{
    mediaWidget->loadMedia(filePath);
    currentFile = filePath;

    QString fileName = QFileInfo(filePath).fileName();
    ui->logOutput->append("加载文件: " + filePath);
}

void MainWindow::onFilesLoaded(const QStringList &fileList)
{
    fileQueue = fileList;
    if (!fileQueue.isEmpty()) {
        fileLoader->loadFile(fileQueue.first());
    } else {
        ui->logOutput->append("文件夹为空或没有支持的媒体文件");
    }
}

void MainWindow::onFileMoveStarted(const QString &filePath, const QString &destPath)
{
    ui->logOutput->append(QString("开始移动文件: %1 -> %2").arg(filePath).arg(destPath));
}

void MainWindow::onFileMoveFinished(const QString &filePath, const QString &destPath, bool success)
{
    if (success) {
        ui->logOutput->append(QString("成功移动文件: %1 -> %2").arg(filePath).arg(destPath));

        if (!fileQueue.isEmpty() && fileQueue.first() == currentFile) {
            fileQueue.removeFirst();
        }

        loadNextFile();
    }
}

void MainWindow::onFileMoveError(const QString &error)
{
    ui->logOutput->append("移动文件错误: " + error);
    QMessageBox::warning(this, "错误", "移动文件时发生错误: " + error);
}

void MainWindow::onShortcutTriggered(const QString &path, const QKeySequence &shortcut)
{
    shortcutMap[shortcut] = path;
    ui->logOutput->append(QString("设置快捷键: %1 -> %2").arg(shortcut.toString()).arg(path));
}

void MainWindow::loadNextFile()
{
    if (!fileQueue.isEmpty()) {
        fileLoader->loadFile(fileQueue.first());
    } else {
        mediaWidget->clear();
        currentFile.clear();
        ui->logOutput->append("---------所有文件已处理完成，文件夹为空---------");

        QMessageBox *box = new QMessageBox(QMessageBox::Information, "提示", "所有文件已处理完成", QMessageBox::NoButton, this);
        box->show();
        QTimer::singleShot(3000, box, &QMessageBox::accept);
    }
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::KeyPress && !currentFile.isEmpty() && !fileQueue.isEmpty()) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        QKeySequence keySeq(keyEvent->key() | keyEvent->modifiers());

        if (shortcutMap.contains(keySeq)) {
            QString destPath = shortcutMap.value(keySeq);

            if (destPath.isEmpty() || destPath == "未选择路径") {
                ui->logOutput->append("错误：目标路径未设置，无法移动文件");
                QMessageBox::warning(this, "错误", "请先设置目标路径再使用快捷键");
                return true;
            }

            QDir destDir(destPath);
            if (!destDir.exists()) {
                ui->logOutput->append("错误：目标路径不存在，无法移动文件");
                QMessageBox::warning(this, "错误", "目标路径不存在，请检查路径设置");
                return true;
            }

            moveThread->moveFile(currentFile, destPath);
            return true;
        }
    }

    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::on_pushButton_clicked()
{
    ui->logOutput->clear();
}

void MainWindow::updateStatus(const QString &message)
{
    // 状态栏提示已取消，不再更新
    Q_UNUSED(message);
}

void MainWindow::loadFilesFromFolder(const QString &folderPath)
{
    fileLoader->loadFilesFromFolder(folderPath);
    ui->logOutput->append("开始加载文件夹: " + folderPath);
}
