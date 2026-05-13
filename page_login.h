#ifndef PAGE_LOGIN_H
#define PAGE_LOGIN_H

#include <QWidget>
#include <QSqlError>//数据库错误相关
#include <QSqlDatabase>//连接数据库相关
#include <QSqlQuery>//执行sql语句相关

namespace Ui {
class Page_login;
}

class Page_login : public QWidget
{
    Q_OBJECT

public:
    explicit Page_login(QWidget *parent = nullptr);
    ~Page_login();


private slots:
    void on_add_class_clicked();
    void on_sub_class_clicked();
    void on_add_teacher_clicked();
    void on_sub_teacher_clicked();
    void on_in_clicked();
    void on_out_clicked();
    void on_hideButton_clicked();

signals:
    void sendLoginSuccess();


private:
    Ui::Page_login *ui;
    QSqlDatabase dbMYSQL;//数据库
    void init();
    int password_verify();
    void mypop(int type,QString title,QString text);//自定义弹窗
    void update_combobox();
    void change_password();
};

#endif // PAGE_LOGIN_H
