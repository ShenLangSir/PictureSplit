#include "mediawidget.h"
#include "ui_mediawidget.h"
#include <QFileInfo>
#include <QPixmap>
#include <QStyle>
#include <QDebug>
#include <QTimer>

MediaWidget::MediaWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MediaWidget)
    , isVideo(false)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(ui->videoView);
    ui->videoView->setScene(scene);
    videoItem = new MyVideoItem();
    scene->addItem(videoItem);
    connect(videoItem, &MyVideoItem::firstFrameReady, this, [=]{
        ui->videoView->fitInView(videoItem, Qt::KeepAspectRatio);
    });
    mediaPlayer = new QMediaPlayer(this);
    mediaPlayer->setVideoOutput(videoItem);

    // 信号连接
    connect(mediaPlayer, &QMediaPlayer::positionChanged, this, &MediaWidget::updatePosition);
    connect(mediaPlayer, &QMediaPlayer::durationChanged, this, &MediaWidget::updateDuration);
    connect(mediaPlayer, &QMediaPlayer::stateChanged, this, &MediaWidget::mediaStateChanged);

    connect(ui->playButton, &QPushButton::clicked, this, &MediaWidget::playPause);
    connect(ui->backwardButton, &QPushButton::clicked, this, &MediaWidget::seekBackward);
    connect(ui->forwardButton, &QPushButton::clicked, this, &MediaWidget::seekForward);
    connect(ui->rateSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MediaWidget::setPlaybackRate);
    connect(ui->positionSlider, &QSlider::sliderMoved, this, &MediaWidget::setPosition);

    connect(ui->rateSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [=](double val){
        if(val >= 1.5)
            ui->rateSpinBox->setSingleStep(0.5);
        else
            ui->rateSpinBox->setSingleStep(0.1);

        setPlaybackRate(val); // 原来的倍速处理函数
    });

}

MediaWidget::~MediaWidget()
{
    delete ui;
}

void MediaWidget::loadMedia(const QString &filePath)
{
    currentFile = filePath;
    isVideo = isVideoFile(filePath);

    if(isVideo)
    {
        ui->stackedWidget->setCurrentIndex(0);
        mediaPlayer->stop();
        mediaPlayer->setMedia(QUrl::fromLocalFile(filePath));

        mediaPlayer->play();


        ui->playButton->setEnabled(true);
        ui->forwardButton->setEnabled(true);
        ui->backwardButton->setEnabled(true);
        ui->positionSlider->setEnabled(true);
        ui->rateSpinBox->setEnabled(true);
        ui->timeLabel->setEnabled(true);
        connect(mediaPlayer, &QMediaPlayer::videoAvailableChanged, this, [=](bool available){
            if (available) {
                ui->videoView->fitInView(videoItem, Qt::KeepAspectRatio);
            }
        });

    }
    else
    {
        ui->stackedWidget->setCurrentIndex(1);
        mediaPlayer->stop();
        ui->timeLabel->setText("00:00 / 00:00");

        QPixmap pix(filePath);
        if(!pix.isNull())
            ui->imageLabel->setPixmap(pix.scaled(ui->imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        else
            ui->imageLabel->setText("无法加载图片");

        ui->playButton->setEnabled(false);
        ui->forwardButton->setEnabled(false);
        ui->backwardButton->setEnabled(false);
        ui->positionSlider->setEnabled(false);
        ui->rateSpinBox->setEnabled(false);
        ui->timeLabel->setEnabled(false);
    }
}

void MediaWidget::clear()
{
    currentFile.clear();
    ui->imageLabel->clear();
    ui->imageLabel->setText("无媒体内容");
    mediaPlayer->stop();
    ui->timeLabel->setText("00:00 / 00:00");
}

bool MediaWidget::isVideoFile(const QString &filePath)
{
    QFileInfo fi(filePath);
    QStringList videoFormats = {"mp4","avi","mkv","mov","wmv","flv","webm","m4v"};
    return videoFormats.contains(fi.suffix().toLower());
}

QString MediaWidget::formatTime(qint64 ms)
{
    qint64 s = ms/1000;
    qint64 m = s/60;
    s %= 60;
    return QString("%1:%2").arg(m,2,10,QLatin1Char('0')).arg(s,2,10,QLatin1Char('0'));
}

void MediaWidget::playPause()
{
    if(mediaPlayer->state()==QMediaPlayer::PlayingState) mediaPlayer->pause();
    else mediaPlayer->play();
}

void MediaWidget::seekForward() { mediaPlayer->setPosition(mediaPlayer->position()+5000); }
void MediaWidget::seekBackward() { mediaPlayer->setPosition(mediaPlayer->position()-5000); }
void MediaWidget::setPlaybackRate(double rate) { mediaPlayer->setPlaybackRate(rate); }

void MediaWidget::updatePosition(qint64 pos)
{
    ui->positionSlider->setValue(pos);
    if(mediaPlayer->duration()>0)
        ui->timeLabel->setText(QString("%1 / %2").arg(formatTime(pos)).arg(formatTime(mediaPlayer->duration())));
}

void MediaWidget::updateDuration(qint64 dur)
{
    ui->positionSlider->setRange(0,dur);
    if(dur>0)
        ui->timeLabel->setText(QString("%1 / %2").arg(formatTime(mediaPlayer->position())).arg(formatTime(dur)));
}

void MediaWidget::setPosition(int pos) { mediaPlayer->setPosition(pos); }

void MediaWidget::mediaStateChanged(QMediaPlayer::State state)
{
    ui->playButton->setIcon(style()->standardIcon(
        state==QMediaPlayer::PlayingState ? QStyle::SP_MediaPause : QStyle::SP_MediaPlay));
    emit playStateChanged(state==QMediaPlayer::PlayingState);
}

void MediaWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (!videoItem || ui->videoView->isHidden()) return;

    // 只依赖 QGraphicsView 的自适应缩放
    ui->videoView->fitInView(videoItem, Qt::KeepAspectRatio);
}
