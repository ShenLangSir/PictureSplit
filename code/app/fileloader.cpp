#include "fileloader.h"
#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QMediaPlayer>

FileLoader::FileLoader(QObject *parent) : QObject(parent)
{
}

void FileLoader::loadFilesFromFolder(const QString &folderPath)
{
    QDir dir(folderPath);
    if (!dir.exists()) {
        return;
    }

    QStringList supportedFormats = getSupportedFormats();
    QStringList filters;
    foreach (const QString &format, supportedFormats) {
        filters << "*." + format;
    }

    QStringList files = dir.entryList(filters, QDir::Files, QDir::Name);
    QStringList fullPaths;
    foreach (const QString &file, files) {
        fullPaths << dir.absoluteFilePath(file);
    }

    emit filesLoaded(fullPaths);
}

void FileLoader::loadFile(const QString &filePath)
{
    emit fileLoaded(filePath);
}

QStringList FileLoader::getSupportedFormats()
{
    QStringList formats;

    // 获取支持的图片格式
    QList<QByteArray> imageFormats = QImageReader::supportedImageFormats();
    foreach (const QByteArray &format, imageFormats) {
        formats << QString::fromLatin1(format);
    }

    // 获取支持的视频格式
    QList<QByteArray> videoFormats = {"mp4", "avi", "mkv", "mov", "wmv", "flv", "webm", "m4v"};
    foreach (const QByteArray &format, videoFormats) {
        if (!formats.contains(QString::fromLatin1(format))) {
            formats << QString::fromLatin1(format);
        }
    }

    return formats;
}
