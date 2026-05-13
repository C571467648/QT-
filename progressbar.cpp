#include "progressbar.h"
#include "ui_progressbar.h"

ProgressBar::ProgressBar(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ProgressBar)
{
    ui->setupUi(this);
    this->setWindowIcon(QPixmap(":/res/logo.png"));
    ui->progressBar->show();
    ui->label->show();
    ui->progressBar->show();
    ui->progressBar->setMinimum(0);  // 设置进度条最小值，通常为 0
    ui->progressBar->setMaximum(100); // 设置进度条最大值，比如表示 0% - 100% 的进度范围
}

ProgressBar::~ProgressBar()
{
    delete ui;
}
void ProgressBar::setProgress(int value)
{
    show();
    // 判断传入的进度值是否在进度条允许的最小值和最大值范围内
    if (value >= ui->progressBar->minimum() && value <= ui->progressBar->maximum()) {
        ui->progressBar->setValue(value); // 如果在范围内，更新进度条的值
    }
}
