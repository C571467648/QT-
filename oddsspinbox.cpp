#include "OddsSpinBox.h"
#include "somename.h"
#include <QString>
#include <QKeyEvent>
#include <QHBoxLayout>

OddsSpinBox::OddsSpinBox(QWidget *parent) : QSpinBox(parent)
{
    connect(this, &OddsSpinBox::valueChanged, this, &OddsSpinBox::updateValue);
}

// textFromValue函数实现，将内部存储值转换为分数文本格式显示
QString OddsSpinBox::textFromValue(int value) const
{
    int numerator = value;
    return buildFractionText(numerator);
}

// valueFromText函数实现，将输入的分数文本转换为内部处理的整数值
int OddsSpinBox::valueFromText(const QString &text) const
{
    int numerator;
    parseFraction(text, numerator);
    return numerator;//返回分子值
}

// stepBy函数实现，按照分数的增减逻辑改变数值，分母固定为全局变量值
void OddsSpinBox::stepBy(int steps)
{
    int currentValue = value();//获取分子值
    int numerator = currentValue;

    numerator += steps;//更新分子值
    if(numerator <= 1)
        numerator = 1;
    else if(numerator >=50)
        numerator = 50;

    denominator += (numerator - currentValue);//更新分母值，根据我的概率变化逻辑，分母也应当同步加减
    setValue(valueFromText(buildFractionText(numerator)));//更新显示内容

}

// 辅助函数，解析分数文本为分子（分母使用全局变量，不再传入分母参数）
void OddsSpinBox::parseFraction(const QString &text, int &numerator) const
{
    QStringList parts = text.split('/');
    numerator = parts[0].toInt();
}

// 辅助函数，根据分子构建分数文本（使用全局变量分母）
QString OddsSpinBox::buildFractionText(int numerator) const
{
    return QString("%1/%2").arg(numerator).arg(denominator);
}

//重写 keyPressEvent 函数,禁止手动输入
void OddsSpinBox::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Up || event->key() == Qt::Key_Down)
    {
        // 如果按下的是上下箭头键，执行默认的stepBy操作（按照分数规则增减数值）
        stepBy(event->key() == Qt::Key_Up? 1 : -1);
        qDebug()<<"通过键盘上下键点击改动！";
        updateValue();//更新其他spinbox
    } else
    {
        // 对于其他按键，直接忽略，不做任何处理，从而禁用手动输入
        return;
    }
}
void OddsSpinBox::updateValue()//槽函数
{
    //更新其他spinbox
    for (OddsSpinBox* spinBox : spinBoxes)
    {
        spinBox->stepBy(0);
    }
}



