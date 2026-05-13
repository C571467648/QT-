#ifndef STD_DATA_H
#define STD_DATA_H

#include <QWidget>
#include <QSqlDatabase>
#include <QTableWidgetItem>
#include <QAxObject>
#include "progressbar.h"

namespace Ui {
class Std_data;
}

class Std_data : public QWidget
{
    Q_OBJECT

public:
    explicit Std_data(QWidget *parent = nullptr);
    ~Std_data();
    void from_mainwindow_1();//槽函数，接收主界面信号
    ProgressBar * progressDialog;
private:
    Ui::Std_data *ui;
    void init();//初始化
    //QSqlDatabase dbMYSQL;//数据库

    void table_edit(bool a);
    int password_verify();
    void mypop(int type,QString title,QString text);//自定义弹窗
    bool Detecting_duplicates(QString name,QString id);
    void InsertData(QAxObject *work_sheet);
    bool empty_inspect();

private slots:
    void on_change_clicked();
    void on_add_clicked();
    void on_rid_clicked();
    void on_back_clicked();
    void on_save_clicked();
    void on_cancel_clicked();
    void on_leading_in_clicked();

signals:
    void sendLoginSuccess();
};

#endif // STD_DATA_H
