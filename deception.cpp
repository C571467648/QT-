#include "deception.h"
#include "ui_deception.h"

Deception::Deception(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Deception)
{
    ui->setupUi(this);
    this->setWindowIcon(QPixmap(":/res/logo.png"));
    //this->hide();
}

Deception::~Deception()
{
    delete ui;
}
