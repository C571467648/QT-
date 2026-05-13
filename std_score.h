#ifndef STD_SCORE_H
#define STD_SCORE_H

#include <QWidget>
#include <QSqlDatabase>
#include <QTableWidgetItem>
#include <QRadioButton>
#include <QComboBox>
#include "ui_std_score.h"
namespace Ui {
class Std_score;
}

class Std_score : public QWidget
{
    Q_OBJECT

public:
    explicit Std_score(QWidget *parent = nullptr);
    ~Std_score();
    void from_mainwindow_2();//槽函数，接收主界面信号
    QRadioButton *radio1;
    QComboBox *combobox;
    void checkSlot1(bool flag);
    void checkSlot2(QString name_2);
private:
    Ui::Std_score *ui;


    void init();//初始化
    //QSqlDatabase dbMYSQL;//数据库
    void table_edit(bool a);
    int password_verify();
    void mypop(int type,QString title,QString text);//自定义弹窗
    bool Number(const QString& string);
    void table_4_time();
    void table_4_name();


private slots:
    void on_change_clicked();
    void on_out_1_clicked();
    void on_out_2_clicked();
    void on_backtoscore_clicked();
    void on_details_clicked();
    void on_back_clicked();
    void on_save_clicked();
    void on_cancel_clicked();


signals:
    void sendLoginSuccess();
};

#endif // STD_SCORE_H
