#ifndef FILEMOVETHREAD_H
#define FILEMOVETHREAD_H

#include <QThread>
#include <QString>

class FileMoveThread : public QThread
{
    Q_OBJECT

public:
    explicit FileMoveThread(QObject *parent = nullptr);
    
    void moveFile(const QString &sourcePath, const QString &destDir);

signals:
    void moveStarted(const QString &filePath, const QString &destPath);
    void moveFinished(const QString &filePath, const QString &destPath, bool success);
    void errorOccurred(const QString &error);

protected:
    void run() override;

private:
    QString m_sourcePath;
    QString m_destDir;
};

#endif // FILEMOVETHREAD_H