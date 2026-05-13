#ifndef DECEPTION_H
#define DECEPTION_H

#include <QWidget>

namespace Ui {
class Deception;
}

class Deception : public QWidget
{
    Q_OBJECT

public:
    explicit Deception(QWidget *parent = nullptr);
    ~Deception();


private:
    Ui::Deception *ui;
};

#endif // DECEPTION_H
