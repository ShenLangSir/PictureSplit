#ifndef FILELOADER_H
#define FILELOADER_H

#include <QObject>
#include <QStringList>

class FileLoader : public QObject
{
    Q_OBJECT

public:
    explicit FileLoader(QObject *parent = nullptr);

    void loadFilesFromFolder(const QString &folderPath);
    void loadFile(const QString &filePath);

signals:
    void fileLoaded(const QString &filePath);
    void filesLoaded(const QStringList &fileList);

private:
    QStringList getSupportedFormats();
};

#endif // FILELOADER_H
