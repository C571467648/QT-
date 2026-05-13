#include "somename.h"
#include <QString>
#include <QVector>

//定义以下全局变量

int std_total=0;//班级总人数
int denominator =0;//动态分母
QString class_mark= "班级名";//班级名
QString mypassword = "c0207";//密码
QString teachername = "张三";
QVector<int> idVector;//储存学号信息，同时作为信息索引
QVector<QString> NameVector;//储存姓名信息
QVector<QString> PositionVector;//储存职位信息
QVector<QString> GenderVector;//储存性别信息
QVector<QString> AbbrVector;//储存姓名拼写信息
QVector<int> numerators;//存放概率分子
QVector<OddsSpinBox*> spinBoxes;//spinbox地址
QString class_mark_string = "A";
QString history_mark_string = "AA";


Somename::Somename() {}
