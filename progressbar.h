#ifndef PROGRESSBAR_H
#define PROGRESSBAR_H

#include <QWidget>

namespace Ui {
class ProgressBar;
}

class ProgressBar : public QWidget
{
    Q_OBJECT

public:
    explicit ProgressBar(QWidget *parent = nullptr);
    ~ProgressBar();
    // 用于设置进度条当前进度值的函数
    void setProgress(int value);

private:
    Ui::ProgressBar *ui;
};

#endif // PROGRESSBAR_H
