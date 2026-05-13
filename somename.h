#ifndef SOMENAME_H
#define SOMENAME_H
#include <QString>
#include <QVector>
#include "OddsSpinBox.h"

class Somename
{
public:
    Somename();
};

extern int std_total;//班级总人数
extern int denominator;//实时的分母
extern QVector<OddsSpinBox*> spinBoxes;//spinbox地址
extern QVector<int> numerators;//存放概率分子
extern QString mypassword;//密码
extern QString teachername;//教师名
extern QString class_mark;//班级名
extern QVector<int> idVector;//储存学号信息，同时作为信息索引
extern QVector<QString> NameVector;//储存姓名信息
extern QVector<QString> PositionVector;//储存职位信息
extern QVector<QString> GenderVector;//储存性别信息
extern QVector<QString> AbbrVector;//储存姓名拼写信息
extern QString class_mark_string;//信息表名
extern QString history_mark_string;//历史记录表名

#endif // SOMENAME_H
