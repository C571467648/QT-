#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "page_login.h"
#include "std_data.h"
#include "std_score.h"
#include "deception.h"
#include <QSqlError>//数据库错误相关
#include <QSqlDatabase>//连接数据库相关
#include <QSqlQuery>//执行sql语句相关
#include <QMessageBox>
#include <QSoundEffect>



QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    //QSoundEffect * rollSound;//存疑,为什么放到private:最下面就会报错ASSERT failure in QList::operator[]: "index out of range"
    Std_data * Toinformation;//信息管理界面
    Std_score * Toscore;//成绩管理界面

    Deception *deceptionWindow = new Deception;


private:
    QSoundEffect * rollSound;//设置滚动声音
    Ui::MainWindow *ui;
    Page_login Login;//登陆界面
    QDialog* imagePopupDialog;//钓鱼弹窗
    void init();//初始化：链接数据库，导入不同班级数据
    void time_show();//显示当前时间
    void time_alter();//姓名变化计时器
    void get();//获取被选中的姓名
    void get_1();//选择了花样点名
    void get_2();//未选择花样点名
    bool num_determine(int a,int b);//判断学号是否包含选中的数字
    int count;//姓名闪烁计数
    int cnt;//开始按钮计数
    int id_checked;//当前显示的学生id
    QVector<int> FromVector;//储存符合条件的学生id
    QVector<QString> notesVector;//储存备注信息
    void Vector_clear();//初始化notesVector和FromVector
    void lastshow_1();//其他条件点名抽取并显示
    void lastshow_2();//花样点名抽取并显示
    void time_delay(int duration);//延时函数
    void score_change(bool a,int b);//a为加减，b为数值
    void listwidget_History();//左侧历史记录
    void tablewidget_ranking();//右侧排名
    void manual();//手动选择
    void mypop(int type,QString title,QString text);//自定义弹窗
    QTimer *timer2;
    //检测选项
    int index_1;
    int index_2;
    int index_3;
    bool index_4;
    bool index_5;
    bool index_6;
    int password_verify();
    int total;



private slots:
    void on_change_class_clicked();
    void on_begin_clicked();
    void on_add1_clicked();
    void on_add2_clicked();
    void on_add3_clicked();
    void on_add5_clicked();
    void on_sub1_clicked();
    void on_sub2_clicked();
    void on_sub3_clicked();
    void on_sub5_clicked();
    void on_other_sub_clicked();
    void on_other_add_clicked();
    void on_restore_clicked();
    void on_history_clear_clicked();
    void on_sure_clicked();
    void on_student_data_clicked();
    void on_student_score_clicked();
    void on_deception_clicked();

signals:
    void mysignaltoinformation();//发送给信息管理界面的信号
    void mysignaltoscore();
};

#endif // MAINWINDOW_H

