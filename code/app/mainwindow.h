#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QKeySequence>
#include <QMap>
#include "pathsettingwidget.h"

namespace Ui {
class MainWindow;
}

class FileLoader;
class FileMoveThread;
class MediaWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void selectSourceFolder();
    void addPathSetting();
    void removePathSetting(PathSettingWidget* widget);
    void onFileLoaded(const QString &filePath);
    void onFilesLoaded(const QStringList &fileList);
    void onFileMoveStarted(const QString &filePath, const QString &destPath);
    void onFileMoveFinished(const QString &filePath, const QString &destPath, bool success);
    void onFileMoveError(const QString &error);
    void onShortcutTriggered(const QString &path, const QKeySequence &shortcut);
    void loadNextFile();
    void updateStatus(const QString &message);

    void on_pushButton_clicked();

private:
    void setupConnections();
    void loadFilesFromFolder(const QString &folderPath);
    bool eventFilter(QObject *obj, QEvent *event) override;

    Ui::MainWindow *ui;

    FileLoader *fileLoader;
    FileMoveThread *moveThread;
    MediaWidget *mediaWidget;

    QList<PathSettingWidget*> pathSettings;

    QString currentFolder;
    QStringList fileQueue;
    QString currentFile;
    QMap<QKeySequence, QString> shortcutMap;
};

#endif // MAINWINDOW_H
