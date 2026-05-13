#ifndef ODDSSPINBOX_H
#define ODDSSPINBOX_H

#include <QSpinBox>

class OddsSpinBox : public QSpinBox
{
    Q_OBJECT
public:
    OddsSpinBox(QWidget *parent = nullptr);

    // 重写textFromValue函数，用于定义显示的文本格式
    QString textFromValue(int value) const override;

    // 重写valueFromText函数，用于将输入的文本转换为对应整数值
    int valueFromText(const QString &text) const override;

    // 重写stepBy函数，用于按照我们设定的格式（分数的增减逻辑）来改变数值
    void stepBy(int steps) override;

    //重写 keyPressEvent 函数,禁止手动输入
    void keyPressEvent(QKeyEvent *event) override;

    void updateValue();


private:
    // 辅助函数，解析分数文本为分子分母（这里分母使用全局变量，不再需要传入分母参数了）
    void parseFraction(const QString &text, int &numerator) const;
    // 辅助函数，根据分子构建分数文本（使用全局变量分母）
    QString buildFractionText(int numerator) const;


public slots:




};

#endif // ODDSSPINBOX_H
