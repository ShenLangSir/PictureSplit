#ifndef PATHSETTINGWIDGET_H
#define PATHSETTINGWIDGET_H

#include <QWidget>
#include <QKeySequence>

class QPushButton;
class QLabel;

class PathSettingWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PathSettingWidget(int index, QWidget *parent = nullptr);
    
    void setIndex(int index);
    QKeySequence getShortcut() const;
    QString getPath() const;
    
    bool eventFilter(QObject *obj, QEvent *event) override;

signals:
    void shortcutSet(const QString &path, const QKeySequence &shortcut);
    void removeRequested(PathSettingWidget* widget);

private slots:
    void selectPath();
    void startRecording();
    void stopRecording();

private:
    int m_index;
    QPushButton *pathButton;
    QLabel *pathLabel;
    QPushButton *shortcutButton;
    QPushButton *removeButton;
    QKeySequence m_shortcut;
    bool isRecording;
};

#endif // PATHSETTINGWIDGET_H