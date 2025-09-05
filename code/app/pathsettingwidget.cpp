#include "pathsettingwidget.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFileDialog>
#include <QKeyEvent>
#include <QMessageBox>

PathSettingWidget::PathSettingWidget(int index, QWidget *parent)
    : QWidget(parent), m_index(index), isRecording(false)
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    pathButton = new QPushButton(QString("选择路径 %1").arg(index), this);
    connect(pathButton, &QPushButton::clicked, this, &PathSettingWidget::selectPath);

    pathLabel = new QLabel("未选择路径", this);
    pathLabel->setWordWrap(1);
    pathLabel->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    pathLabel->setMinimumWidth(200);

    shortcutButton = new QPushButton(this);
    shortcutButton->installEventFilter(this);
    connect(shortcutButton, &QPushButton::clicked, this, &PathSettingWidget::startRecording);

    // 设置默认快捷键：从 1 开始
    if(index >= 1 && index <= 9) { // 支持 1~9
        m_shortcut = QKeySequence(Qt::Key_0 + index); // Qt::Key_1 = 49, Qt::Key_0 = 48
        shortcutButton->setText(m_shortcut.toString());
    } else {
        shortcutButton->setText("点击设置快捷键");
    }

    removeButton = new QPushButton("删除", this);
    connect(removeButton, &QPushButton::clicked, [this]() {
        emit removeRequested(this);
    });

    layout->addWidget(pathButton);
    layout->addWidget(pathLabel, 1);
    layout->addWidget(shortcutButton);
    layout->addWidget(removeButton);
}


void PathSettingWidget::setIndex(int index)
{
    m_index = index;
    pathButton->setText(QString("选择路径 %1").arg(index));
}

QKeySequence PathSettingWidget::getShortcut() const
{
    return m_shortcut;
}

QString PathSettingWidget::getPath() const
{
    return pathLabel->text();
}

void PathSettingWidget::selectPath()
{
    QString path = QFileDialog::getExistingDirectory(this, QString("选择路径 %1").arg(m_index), QDir::homePath());
    if (!path.isEmpty()) {
        pathLabel->setText(path);
        
        // 如果已经设置了快捷键，发送信号
        if (!m_shortcut.isEmpty()) {
            emit shortcutSet(path, m_shortcut);
        }
    }
}

void PathSettingWidget::startRecording()
{
    isRecording = true;
    shortcutButton->setText("按下快捷键...");
    shortcutButton->setFocus();
}

void PathSettingWidget::stopRecording()
{
    isRecording = false;
    if (!m_shortcut.isEmpty()) {
        shortcutButton->setText(m_shortcut.toString());
        emit shortcutSet(pathLabel->text(), m_shortcut);
    } else {
        shortcutButton->setText("点击设置快捷键");
    }
}

bool PathSettingWidget::eventFilter(QObject *obj, QEvent *event)
{
    if (isRecording && obj == shortcutButton) {
        if (event->type() == QEvent::KeyPress) {
            QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
            
            // 忽略修饰键单独按下
            if (keyEvent->key() == Qt::Key_Control ||
                keyEvent->key() == Qt::Key_Shift ||
                keyEvent->key() == Qt::Key_Alt ||
                keyEvent->key() == Qt::Key_Meta) {
                return true;
            }
            
            // 创建快捷键
            int key = keyEvent->key();
            Qt::KeyboardModifiers modifiers = keyEvent->modifiers();
            
            // 处理数字键和功能键的特殊情况
            if (key >= Qt::Key_0 && key <= Qt::Key_9) {
                // 数字键
                key = key;
            } else if (key >= Qt::Key_F1 && key <= Qt::Key_F35) {
                // 功能键
                key = key;
            } else if (key >= Qt::Key_A && key <= Qt::Key_Z) {
                // 字母键
                key = key;
            } else {
                // 其他键（方向键、特殊键等）
                switch (key) {
                    case Qt::Key_Left:
                    case Qt::Key_Right:
                    case Qt::Key_Up:
                    case Qt::Key_Down:
                    case Qt::Key_Space:
                    case Qt::Key_Enter:
                    case Qt::Key_Return:
                    case Qt::Key_Delete:
                    case Qt::Key_Backspace:
                    case Qt::Key_Home:
                    case Qt::Key_End:
                    case Qt::Key_PageUp:
                    case Qt::Key_PageDown:
                    case Qt::Key_Escape:
                    case Qt::Key_Tab:
                    case Qt::Key_Backtab:
                        // 这些键可以直接使用
                        break;
                    default:
                        // 不支持的键
                        QMessageBox::warning(this, "不支持的快捷键", "不支持此按键作为快捷键");
                        stopRecording();
                        return true;
                }
            }
            
            m_shortcut = QKeySequence(key | modifiers);
            stopRecording();
            return true;
        }
    }
    
    return QWidget::eventFilter(obj, event);
}
