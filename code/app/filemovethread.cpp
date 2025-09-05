#include "filemovethread.h"
#include <QFile>
#include <QFileInfo>
#include <QDir>

FileMoveThread::FileMoveThread(QObject *parent) : QThread(parent)
{
}

void FileMoveThread::moveFile(const QString &sourcePath, const QString &destDir)
{
    // 检查目标路径是否有效
    if (destDir.isEmpty() || destDir == "未选择路径") {
        emit errorOccurred("目标路径无效，请先设置正确的路径");
        return;
    }
    
    m_sourcePath = sourcePath;
    m_destDir = destDir;
    start();
}

void FileMoveThread::run()
{
    QFileInfo fileInfo(m_sourcePath);
    QString destPath = m_destDir + "/" + fileInfo.fileName();
    
    emit moveStarted(m_sourcePath, destPath);
    
    // 确保目标目录存在
    QDir destDir(m_destDir);
    if (!destDir.exists()) {
        if (!destDir.mkpath(".")) {
            emit errorOccurred(QString("无法创建目标目录: %1").arg(m_destDir));
            emit moveFinished(m_sourcePath, destPath, false);
            return;
        }
    }
    
    // 检查目标文件是否已存在
    if (QFile::exists(destPath)) {
        emit errorOccurred(QString("目标文件已存在: %1").arg(destPath));
        emit moveFinished(m_sourcePath, destPath, false);
        return;
    }
    
    // 移动文件
    QFile file(m_sourcePath);
    bool success = file.rename(destPath);
    
    if (!success) {
        // 如果重命名失败，尝试复制后删除
        success = file.copy(destPath);
        if (success) {
            file.remove();
        } else {
            emit errorOccurred(QString("无法移动文件: %1").arg(file.errorString()));
        }
    }
    
    emit moveFinished(m_sourcePath, destPath, success);
}