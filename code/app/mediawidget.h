#ifndef MEDIAWIDGET_H
#define MEDIAWIDGET_H

#include <QWidget>
#include <QMediaPlayer>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsVideoItem>

QT_BEGIN_NAMESPACE
namespace Ui { class MediaWidget; }
QT_END_NAMESPACE


class MyVideoItem : public QGraphicsVideoItem {
        Q_OBJECT
public:
    using QGraphicsVideoItem::QGraphicsVideoItem;
    bool firstPainted = false;
protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override {
        QGraphicsVideoItem::paint(painter, option, widget);
        if (!firstPainted && boundingRect().isValid()) {
            firstPainted = true;
            emit firstFrameReady();
        }
    }
signals:
    void firstFrameReady();
};

// videoview.h
#pragma once
#include <QGraphicsView>
#include <QWheelEvent>

class VideoView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit VideoView(QWidget *parent = nullptr) : QGraphicsView(parent)
    {
        setDragMode(QGraphicsView::ScrollHandDrag);
        setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        setResizeAnchor(QGraphicsView::AnchorViewCenter);
    }

protected:
    void wheelEvent(QWheelEvent *event) override
    {
        constexpr double scaleFactor = 1.15; // 缩放因子
        if (event->angleDelta().y() > 0) {
            scale(scaleFactor, scaleFactor); // 放大
        } else {
            scale(1.0 / scaleFactor, 1.0 / scaleFactor); // 缩小
        }
    }
};



class MediaWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MediaWidget(QWidget *parent = nullptr);
    ~MediaWidget();

    void loadMedia(const QString &filePath);
    void clear();

signals:
    void playStateChanged(bool isPlaying);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    bool isVideoFile(const QString &filePath);
    QString formatTime(qint64 milliseconds);

private slots:
    void playPause();
    void seekForward();
    void seekBackward();
    void setPlaybackRate(double rate);
    void updatePosition(qint64 position);
    void updateDuration(qint64 duration);
    void setPosition(int position);
    void mediaStateChanged(QMediaPlayer::State state);

private:
    Ui::MediaWidget *ui;
    bool isVideo;
    QString currentFile;

    QMediaPlayer *mediaPlayer;
    QGraphicsScene *scene;
    MyVideoItem *videoItem;
};

#endif // MEDIAWIDGET_H
