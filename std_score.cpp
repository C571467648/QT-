#include "std_score.h"
#include "ui_std_score.h"
#include "somename.h"
#include <QSqlQuery>
#include <QDebug>
#include <QMessageBox>
#include <QInputDialog>
#include <QSqlError>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDateTime>
#include <QRadioButton>
#include <QFileDialog>
#include <QAxObject>
#include <QStandardPaths>

#include <QtSql>
#include <QtWidgets>
#include <algorithm>
#include <QString>
#include <QVariant>
#include <QVariantList>
#include <shlobj.h>
#include <windows.h>

Std_score::Std_score(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Std_score)
{
    ui->setupUi(this);
    this->setWindowIcon(QPixmap(":/res/logo.png"));
}

Std_score::~Std_score()
{
    delete ui;
}

void Std_score::from_mainwindow_2()
{
    this->show();
    //界面初始化
    init();
}
void Std_score::init()
{
    ui->collation->hide();
    ui->backtoscore->hide();
    ui->nameBox->hide();
    ui->table_4->hide();
    ui->table_1->show();
    ui->table_2->show();
    ui->table_3->show();
    ui->widget_3->show();
    ui->details->show();
    ui->change->show();
    ui->out_1->show();
    ui->out_2->hide();
    //设置连接单选框和选择框
    radio1 = ui->collation_time;
    combobox = ui->nameBox;

    ui->nameBox->clear();
    ui->nameBox->addItem("全部");
    int n = NameVector.size();
    for(int i=0;i<n;i++)//人数少，暴力遍历
    {
        ui->nameBox->addItem(NameVector[i]);
    }
    connect(radio1, &QRadioButton::toggled, this, &Std_score::checkSlot1);
    connect(combobox, &QComboBox::currentTextChanged,this, &Std_score::checkSlot2);

    //确定人数
    QSqlQuery num_query;
    num_query.prepare("SELECT COUNT(*) FROM "+class_mark_string);
    if (!num_query.exec())
    {
        qDebug() << "num_query execution failed.";
    }
    else
    {
        if (num_query.next())
        {
            std_total = num_query.value(0).toInt();
            qDebug() << "读取到总人数为：" << std_total;
        }
    }
    ui->save->setVisible(false);
    ui->cancel->setVisible(false);
    ui->out_1->setVisible(true);
    ui->out_2->setVisible(false);
    ui->change->setVisible(true);
    ui->details->setVisible(true);
    ui->data_class->setText("班级："+class_mark);
    ui->data_num->setText("人数："+QString::number(std_total)+"人");

    //清空单元格
    int rowCount_1 = ui->table_1->rowCount();
    int columnCount_1 = ui->table_1->columnCount();
    int rowCount_2 = ui->table_2->rowCount();
    int columnCount_2 = ui->table_2->columnCount();
    int rowCount_3 = ui->table_3->rowCount();
    int columnCount_3 = ui->table_3->columnCount();
    for (int i = rowCount_1 - 1; i >= 0; --i)
        ui->table_1->removeRow(i);
    for (int j = columnCount_1 - 1; j >= 0; --j)
        ui->table_1->removeColumn(j);

    for (int i = rowCount_2 - 1; i >= 0; --i)
        ui->table_2->removeRow(i);
    for (int j = columnCount_2 - 1; j >= 0; --j)
        ui->table_2->removeColumn(j);

    for (int i = rowCount_3 - 1; i >= 0; --i)
        ui->table_3->removeRow(i);
    for (int j = columnCount_3 - 1; j >= 0; --j)
        ui->table_3->removeColumn(j);
    //设置表头
    ui->table_1 ->setColumnCount(2);
    ui->table_2 ->setColumnCount(2);
    ui->table_3 ->setColumnCount(2);
    QFont boldFont;
    boldFont.setBold(true);

    ui->table_1->verticalHeader()->setVisible(false);
    ui->table_1->setHorizontalHeaderItem(0, new QTableWidgetItem("姓名"));
    ui->table_1->horizontalHeaderItem(0)->setFont(boldFont);
    ui->table_1->setHorizontalHeaderItem(1, new QTableWidgetItem("分数"));
    ui->table_1->horizontalHeaderItem(1)->setFont(boldFont);
    ui->table_1 ->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->table_1 ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->table_2->verticalHeader()->setVisible(false);
    ui->table_2->setHorizontalHeaderItem(0, new QTableWidgetItem("姓名"));
    ui->table_2->horizontalHeaderItem(0)->setFont(boldFont);
    ui->table_2->setHorizontalHeaderItem(1, new QTableWidgetItem("分数"));
    ui->table_2->horizontalHeaderItem(1)->setFont(boldFont);
    ui->table_2 ->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->table_2 ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->table_3->verticalHeader()->setVisible(false);
    ui->table_3->setHorizontalHeaderItem(0, new QTableWidgetItem("姓名"));
    ui->table_3->horizontalHeaderItem(0)->setFont(boldFont);
    ui->table_3->setHorizontalHeaderItem(1, new QTableWidgetItem("分数"));
    ui->table_3->horizontalHeaderItem(1)->setFont(boldFont);
    ui->table_3 ->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->table_3 ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //设置属性后放入数据
    int cnt = 0;
    int trisection = std_total/3;
    struct StudentInfo
    {
        QString name;
        int id;
        int score;
    };
    QSqlQuery query("SELECT name, score FROM "+class_mark_string);
    QList<StudentInfo> students;
    while (query.next())
    {
        StudentInfo info;
        info.name = query.value(0).toString();
        info.score = query.value(1).toInt();
        students.append(info);
    }
    std::sort(students.begin(), students.end(), [](const StudentInfo& s1, const StudentInfo& s2)
    {
        return s1.score > s2.score;
    });

    //设置属性后放入数据
    for (const StudentInfo& student : students)
    {
        QTableWidgetItem *itemA = new QTableWidgetItem(student.name);
        QTableWidgetItem *itemB = new QTableWidgetItem(QString::number(student.score));

        itemA->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemB->setFlags(itemB->flags() & ~Qt::ItemIsEditable);//设置不可编辑

        itemA->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemB->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐

        int rowtotal;
        if(cnt <= trisection)
        {
            rowtotal= ui->table_1->rowCount();
            ui->table_1->insertRow(rowtotal);
            ui->table_1->setItem(rowtotal, 0, itemA);
            ui->table_1->setItem(rowtotal, 1, itemB);
        }
        else if(cnt > trisection && cnt <= 2*trisection)
        {
            rowtotal= ui->table_2->rowCount();
            ui->table_2->insertRow(rowtotal);
            ui->table_2->setItem(rowtotal, 0, itemA);
            ui->table_2->setItem(rowtotal, 1, itemB);
        }
        else
        {
            rowtotal= ui->table_3->rowCount();
            ui->table_3->insertRow(rowtotal);
            ui->table_3->setItem(rowtotal, 0, itemA);
            ui->table_3->setItem(rowtotal, 1, itemB);
        }
        cnt++;
    }
    QHeaderView *horizontalHeader_1 = ui->table_1->horizontalHeader();
    QHeaderView *horizontalHeader_2 = ui->table_2->horizontalHeader();
    QHeaderView *horizontalHeader_3 = ui->table_3->horizontalHeader();
    // 设置禁止选中表头区域
    horizontalHeader_1->setSectionsClickable(false);
    horizontalHeader_2->setSectionsClickable(false);
    horizontalHeader_3->setSectionsClickable(false);

    ui->collation->hide();//这里按理说不用再隐藏，但是如果不隐藏，第二次打开时候会莫名其妙的出现
}

void Std_score::on_back_clicked()
{
    this->hide();
    sendLoginSuccess();
    qDebug()<<"返回信号已发送！";
}

void Std_score::on_change_clicked()
{
    //确认密码
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        ui->save->setVisible(true);
        ui->cancel->setVisible(true);
        ui->out_1->setVisible(false);
        ui->out_2->setVisible(false);
        ui->change->setVisible(false);
        ui->details->setVisible(false);
        table_edit(true);
    }
    else if(returnvalue == 1)
    {
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
}
int Std_score::password_verify()
{
    //创建 QInputDialog 对象
    QInputDialog dialog(nullptr);
    dialog.setWindowTitle("密码验证");
    dialog.setLabelText("请输入密码：");
    dialog.setTextEchoMode(QLineEdit::Password);
    dialog.setInputMode(QInputDialog::TextInput);
    dialog.setOkButtonText("确认");
    dialog.setCancelButtonText("取消");
    QIcon customIcon(":/res/logo.png");
    dialog.setWindowIcon(customIcon);
    int result = dialog.exec();
    if (result == QDialog::Accepted)
    {
        QString inputtext = dialog.textValue();
        if (!inputtext.isEmpty())
        {
            if(inputtext == mypassword)
                return 0;
            else
                return 1;
        }
        else
            return 2;
    }
    else
    {
        return 2;
    }
}

void Std_score::mypop(int type,QString title,QString text)//自定义弹窗
{
    if(type == 0)//错误信息框
    {
        QMessageBox criticalBox;
        criticalBox.setIcon(QMessageBox::Critical);
        criticalBox.setWindowIcon(QIcon(":/res/logo.png"));
        criticalBox.setText(text);
        criticalBox.setWindowTitle(title);
        criticalBox.exec();
        return;
    }
    else if(type == 1)//警告信息框
    {
        QMessageBox warningBox;
        warningBox.setIcon(QMessageBox::Warning);
        warningBox.setWindowIcon(QIcon(":/res/logo.png"));
        warningBox.setText(text);
        warningBox.setWindowTitle(title);
        warningBox.exec();
        return;
    }
    else if(type == 2)//提示信息框
    {
        QMessageBox informationBox;
        informationBox.setIcon(QMessageBox::Information);
        informationBox.setWindowIcon(QIcon(":/res/logo.png"));
        informationBox.setText(text);
        informationBox.setWindowTitle(title);
        informationBox.exec();
        return;
    }
}

void Std_score::table_edit(bool a)
{
    int row_1 = ui->table_1->rowCount();
    int row_2 = ui->table_2->rowCount();
    int row_3 = ui->table_3->rowCount();
    if(a)//允许编辑
    {
        for(int i = 0;i < row_1;i++)
            ui->table_1->item(i, 1)->setFlags(ui->table_1->item(i, 1)->flags() | Qt::ItemIsEditable);
        for(int i = 0;i < row_2;i++)
            ui->table_2->item(i, 1)->setFlags(ui->table_2->item(i, 1)->flags() | Qt::ItemIsEditable);
        for(int i = 0;i < row_3;i++)
            ui->table_3->item(i, 1)->setFlags(ui->table_3->item(i, 1)->flags() | Qt::ItemIsEditable);
    }
    else
    {
        for(int i = 0;i < row_1;i++)
            ui->table_1->item(i, 1)->setFlags(ui->table_1->item(i, 1)->flags() & ~Qt::ItemIsEditable);
        for(int i = 0;i < row_2;i++)
            ui->table_2->item(i, 1)->setFlags(ui->table_2->item(i, 1)->flags() & ~Qt::ItemIsEditable);
        for(int i = 0;i < row_3;i++)
            ui->table_3->item(i, 1)->setFlags(ui->table_3->item(i, 1)->flags() & ~Qt::ItemIsEditable);
    }
}

void Std_score::on_cancel_clicked()
{
    ui->save->setVisible(false);
    ui->cancel->setVisible(false);
    ui->out_1->setVisible(true);
    ui->out_2->setVisible(false);
    ui->change->setVisible(true);
    ui->details->setVisible(true);
    table_edit(false);
    init();
}

void Std_score::on_save_clicked()
{
    int total_1 = ui->table_1->rowCount();
    int total_2 = ui->table_2->rowCount();
    int total_3 = ui->table_3->rowCount();
    for (int i = 0; i < total_1; i++)
    {
        QString name = ui->table_1->item(i, 0)->text();
        QString score = ui->table_1->item(i, 1)->text();
        if(score.isEmpty())
        {
            mypop(0,"错误！","分数不能为空\n错误代码：#4.01");
            return;
        }
        if(!Number(score))
        {
            mypop(0,"错误！","分数必须为数字\n错误代码：#4.02");
            return;
        }
    }
    for (int i = 0; i < total_2; i++)
    {
        QString name = ui->table_2->item(i, 0)->text();
        QString score = ui->table_2->item(i, 1)->text();
        if(score.isEmpty())
        {
            mypop(0,"错误！","分数不能为空\n错误代码：#4.01");
            return;
        }
        if(!Number(score))
        {
            mypop(0,"错误！","分数必须为数字\n错误代码：#4.02");
            return;
        }
    }
    for (int i = 0; i < total_3; i++)
    {
        QString name = ui->table_3->item(i, 0)->text();
        QString score = ui->table_3->item(i, 1)->text();
        if(score.isEmpty())
        {
            mypop(0,"错误！","分数不能为空\n错误代码：#4.01");
            return;
        }
        if(!Number(score))
        {
            mypop(0,"错误！","分数必须为数字\n错误代码：#4.02");
            return;
        }
    }
    QSqlQuery changequery_1;
    QSqlQuery changequery_2;
    QSqlQuery findquery;
    QString scoreindata;

    for (int i = 0; i < total_1; i++)
    {
        QString name = ui->table_1->item(i, 0)->text();
        QString score = ui->table_1->item(i, 1)->text();

        findquery.prepare("SELECT score FROM " + class_mark_string + " WHERE name =?");
        findquery.bindValue(0, name);
        if (!findquery.exec())
        {
            qDebug() << "数据库查询失败";
            mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
            return;
        }
        while (findquery.next())
            scoreindata = findquery.value(0).toString();
        qDebug()<<"scoreindata"<<scoreindata;

        if(score != scoreindata)
        {
            QDateTime currentTime = QDateTime::currentDateTime();
            QString timeString = currentTime.toString("yyyy-MM-dd hh:mm:ss");
            QString historysql = QString("INSERT INTO %1 (way, name , time, score) VALUES (?,?,?,?)").arg(history_mark_string);
            changequery_2.prepare(historysql);
            changequery_2.addBindValue(0);
            changequery_2.addBindValue(name);
            changequery_2.addBindValue(timeString);
            changequery_2.addBindValue(score);


            if (!changequery_2.exec())
            {
                mypop(1,"历史记录添加失败！",changequery_2.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "历史记录成功";

            changequery_1.prepare("UPDATE " + class_mark_string + " SET score = :score WHERE name = :name");
            changequery_1.bindValue(":score", score);
            changequery_1.bindValue(":name", name);
            if (!changequery_1.exec())
            {
                mypop(1,"保存失败！",changequery_1.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "保存成功";
        }
    }

    for (int i = 0; i < total_2; i++)
    {
        QString name = ui->table_2->item(i, 0)->text();
        QString score = ui->table_2->item(i, 1)->text();

        findquery.prepare("SELECT score FROM " + class_mark_string + " WHERE name =?");

        findquery.bindValue(0, name);
        if (!findquery.exec())
        {
            qDebug() << "数据库查询失败";
            mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
            return;
        }
        while (findquery.next())
            scoreindata = findquery.value(0).toString();
        qDebug()<<"scoreindata"<<scoreindata;

        if(score != scoreindata)
        {
            QDateTime currentTime = QDateTime::currentDateTime();
            QString timeString = currentTime.toString("yyyy-MM-dd hh:mm:ss");
            QString historysql = QString("INSERT INTO %1 (way, name , time, score) VALUES (?,?,?,?)").arg(history_mark_string);
            changequery_2.prepare(historysql);
            changequery_2.addBindValue(0);
            changequery_2.addBindValue(name);
            changequery_2.addBindValue(timeString);
            changequery_2.addBindValue(score);

            if (!changequery_2.exec())
            {
                mypop(1,"历史记录添加失败！",changequery_2.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "历史记录成功";

            changequery_1.prepare("UPDATE " + class_mark_string + " SET score = :score WHERE name = :name");
            changequery_1.bindValue(":score", score);
            changequery_1.bindValue(":name", name);
            if (!changequery_1.exec())
            {
                mypop(1,"保存失败！",changequery_1.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "保存成功";
        }
    }

    for (int i = 0; i < total_3; i++)
    {
        QString name = ui->table_3->item(i, 0)->text();
        QString score = ui->table_3->item(i, 1)->text();

        findquery.prepare("SELECT score FROM " + class_mark_string + " WHERE name =?");

        findquery.bindValue(0, name);
        if (!findquery.exec())
        {
            qDebug() << "数据库查询失败";
            mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
            return;
        }
        while (findquery.next())
            scoreindata = findquery.value(0).toString();
        qDebug()<<"scoreindata"<<scoreindata;

        if(score != scoreindata)
        {
            QDateTime currentTime = QDateTime::currentDateTime();
            QString timeString = currentTime.toString("yyyy-MM-dd hh:mm:ss");
            QString historysql = QString("INSERT INTO %1 (way, name , time, score) VALUES (?,?,?,?)").arg(history_mark_string);
            changequery_2.prepare(historysql);
            changequery_2.addBindValue(0);
            changequery_2.addBindValue(name);
            changequery_2.addBindValue(timeString);
            changequery_2.addBindValue(score);

            if (!changequery_2.exec())
            {
                mypop(1,"历史记录添加失败！",changequery_2.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "历史记录成功";

            changequery_1.prepare("UPDATE " + class_mark_string + " SET score = :score WHERE name = :name");
            changequery_1.bindValue(":score", score);
            changequery_1.bindValue(":name", name);
            if (!changequery_1.exec())
            {
                mypop(1,"保存失败！",changequery_1.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "保存成功";
        }
    }
    mypop(2,"成功！","您已成功更新部分成绩！");
    on_cancel_clicked();
}

void Std_score::on_backtoscore_clicked()
{
    ui->backtoscore->hide();
    ui->nameBox->hide();
    ui->table_4->hide();
    ui->table_1->show();
    ui->table_2->show();
    ui->table_3->show();
    ui->widget_3->show();
    ui->details->show();
    ui->change->show();
    ui->out_2->hide();
    ui->out_1->show();
    ui->collation->hide();
}
void Std_score::on_details_clicked()
{
    //界面初始化
    ui->backtoscore->show();
    ui->nameBox->show();
    ui->table_4->show();
    ui->table_1->hide();
    ui->table_2->hide();
    ui->table_3->hide();
    ui->widget_3->hide();
    ui->details->hide();
    ui->change->hide();
    ui->out_1->hide();
    ui->out_2->show();
    ui->collation->show();

    ui->collation_time->setProperty("checked", true);


    //清空单元格
    int rowCount_1 = ui->table_4->rowCount();
    int columnCount_1 = ui->table_4->columnCount();
    for (int i = rowCount_1 - 1; i >= 0; --i)
        ui->table_4->removeRow(i);
    for (int j = columnCount_1 - 1; j >= 0; --j)
        ui->table_4->removeColumn(j);
    //设置表头
    ui->table_4 ->setColumnCount(10);
    QFont boldFont;
    boldFont.setBold(true);

    ui->table_4->verticalHeader()->setVisible(false);
    ui->table_4->setHorizontalHeaderItem(0, new QTableWidgetItem("时间"));
    ui->table_4->horizontalHeaderItem(0)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(1, new QTableWidgetItem("姓名"));
    ui->table_4->horizontalHeaderItem(1)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(2, new QTableWidgetItem("操作"));
    ui->table_4->horizontalHeaderItem(2)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(3, new QTableWidgetItem("当前得分"));
    ui->table_4->horizontalHeaderItem(3)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(4, new QTableWidgetItem("性别抽取"));
    ui->table_4->horizontalHeaderItem(4)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(5, new QTableWidgetItem("班委抽取"));
    ui->table_4->horizontalHeaderItem(5)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(6, new QTableWidgetItem("拼写抽取"));
    ui->table_4->horizontalHeaderItem(6)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(7, new QTableWidgetItem("时间抽取"));
    ui->table_4->horizontalHeaderItem(7)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(8, new QTableWidgetItem("学号抽取"));
    ui->table_4->horizontalHeaderItem(8)->setFont(boldFont);
    ui->table_4->setHorizontalHeaderItem(9, new QTableWidgetItem("花样抽取"));
    ui->table_4->horizontalHeaderItem(9)->setFont(boldFont);


    //表格比例调整
    ui->table_4->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->table_4 ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    QHeaderView* horizontalHeader = ui->table_4->horizontalHeader();
    int visibleWidth = ui->table_4->viewport()->width();
    int columnCount = ui->table_4->columnCount();
    int equalWidth = visibleWidth / columnCount;
    for (int i = 0; i < columnCount; ++i)
        horizontalHeader->resizeSection(i, equalWidth);

    int firstColumnWidth = horizontalHeader->sectionSize(0);
    int thirdColumnWidth = horizontalHeader->sectionSize(2);
    int tenthColumnWidth = horizontalHeader->sectionSize(9);


    int adjustedFirstColumnWidth = static_cast<int>(firstColumnWidth * 1.6);
    int adjustedthirdColumnWidth = static_cast<int>(thirdColumnWidth * 1.2);
    int adjustedtenthColumnWidth = static_cast<int>(thirdColumnWidth * 1.15);

    int extraWidth = firstColumnWidth+thirdColumnWidth+tenthColumnWidth - (adjustedFirstColumnWidth + adjustedthirdColumnWidth+adjustedtenthColumnWidth);
    int otherColumnsWidthReduction = extraWidth / (columnCount - 3);
    horizontalHeader->resizeSection(0, adjustedFirstColumnWidth);
    horizontalHeader->resizeSection(2, adjustedthirdColumnWidth);
    horizontalHeader->resizeSection(9, adjustedthirdColumnWidth);
    for (int i = 1; i < columnCount-1; ++i)
    {
        if(i==2)
            continue;
        int newOtherColumnWidth = horizontalHeader->sectionSize(i) + otherColumnsWidthReduction;
        horizontalHeader->resizeSection(i, newOtherColumnWidth);
    }

    horizontalHeader->setSectionsClickable(false);//禁止选中表头

    table_4_time();
}
bool Std_score::Number(const QString& string)//数字判断
{
    QRegularExpression re("^-?\\d+(\\.\\d+)?$");
    QRegularExpressionMatch match = re.match(string);
    return match.hasMatch();
}

void Std_score::table_4_time()
{
    //清空单元格
    int rowCount = ui->table_4->rowCount();
    int columnCount = ui->table_4->columnCount();

    for (int i = rowCount - 1; i >= 0; --i)
        ui->table_4->removeRow(i);

    ui->table_4 ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //设置属性后放入数据
    QSqlQuery query("SELECT way, time, name, operate, score,gender,abbr,position,timebox,fun,id FROM "+history_mark_string);
    QString score,name,time,operate;
    int way,gender,abbr,position,timebox,fun,id;
    while (query.next())
    {
        way = query.value(0).toInt();
        time = query.value(1).toString();
        name = query.value(2).toString();
        operate = query.value(3).toString();
        score = query.value(4).toString();
        gender = query.value(5).toInt();
        abbr = query.value(6).toInt();
        position = query.value(7).toInt();
        timebox = query.value(8).toInt();
        fun = query.value(9).toInt();
        id = query.value(10).toInt();


        QTableWidgetItem *itemA = new QTableWidgetItem(time);//时间
        QTableWidgetItem *itemB = new QTableWidgetItem(name);//姓名
        QTableWidgetItem *itemC;
        QTableWidgetItem *itemD;
        QTableWidgetItem *itemE;
        QTableWidgetItem *itemF;
        QTableWidgetItem *itemG;
        QTableWidgetItem *itemH;
        QTableWidgetItem *itemI;
        QTableWidgetItem *itemJ;
        if(way)
            itemC = new QTableWidgetItem(operate);//操作
        else
            itemC = new QTableWidgetItem(QString("更改为 %1分").arg(score));//操作

        itemD = new QTableWidgetItem(score);//当前得分
        if(gender == 0)
            itemE = new QTableWidgetItem("-");//性别
        else
            itemE = new QTableWidgetItem("✓");//性别
        if(position == 0)
            itemF = new QTableWidgetItem("-");//班委
        else
            itemF = new QTableWidgetItem("✓");//班委
        if(abbr == 0)
            itemG = new QTableWidgetItem("-");//拼写
        else
        {
            char ch = 'A' + abbr - 1;
            itemG = new QTableWidgetItem(QString("%1").arg(ch));//拼写
        }
        if(timebox == 0)
            itemH = new QTableWidgetItem("-");//时间
        else
            itemH = new QTableWidgetItem("✓");//时间
        if(id == 0)
            itemI = new QTableWidgetItem("-");//学号
        else
        {
            itemI = new QTableWidgetItem(QString("%1").arg(id-1));//学号
        }
        if(fun == 0)
            itemJ = new QTableWidgetItem("-");//花样
        else
            itemJ = new QTableWidgetItem("✓");//花样

        ui->table_4->insertRow(0);
        itemA->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemB->setFlags(itemB->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemC->setFlags(itemC->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemD->setFlags(itemD->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemE->setFlags(itemE->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemF->setFlags(itemF->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemG->setFlags(itemG->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemH->setFlags(itemH->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemI->setFlags(itemI->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemJ->setFlags(itemJ->flags() & ~Qt::ItemIsEditable);//设置不可编辑

        itemA->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemB->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemC->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemD->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemE->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemF->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemG->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemH->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemI->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemJ->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐

        ui->table_4->setItem(0, 0, itemA);
        ui->table_4->setItem(0, 1, itemB);
        ui->table_4->setItem(0, 2, itemC);
        ui->table_4->setItem(0, 3, itemD);
        ui->table_4->setItem(0, 4, itemE);
        ui->table_4->setItem(0, 5, itemF);
        ui->table_4->setItem(0, 6, itemG);
        ui->table_4->setItem(0, 7, itemH);
        ui->table_4->setItem(0, 8, itemI);
        ui->table_4->setItem(0, 9, itemJ);
    }

}
void Std_score::table_4_name()
{
    //清空单元格
    int rowCount = ui->table_4->rowCount();
    int columnCount = ui->table_4->columnCount();

    for (int i = rowCount - 1; i >= 0; --i)
        ui->table_4->removeRow(i);

    ui->table_4 ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    int n =NameVector.size();
    for (int i = 0; i < n; i++)
    {
        qDebug()<<"待查找："<<NameVector[i];
        QSqlQuery query;
        query.prepare("SELECT way, time, operate, score,gender,abbr,position,timebox,fun,id FROM " + history_mark_string + " WHERE name = :Name");
        query.bindValue(":Name", NameVector[i]);
        query.exec();
        QString score,name,time,operate;
        int way,gender,abbr,position,timebox,fun,id;
        while (query.next())
        {
            way = query.value(0).toInt();
            time = query.value(1).toString();
            name = NameVector[i];
            operate = query.value(2).toString();
            score = query.value(3).toString();
            gender = query.value(4).toInt();
            abbr = query.value(5).toInt();
            position = query.value(6).toInt();
            timebox = query.value(7).toInt();
            fun = query.value(8).toInt();
            id = query.value(9).toInt();
            qDebug()<<"查找到："<<id<<" "<<name;
            QTableWidgetItem *itemA = new QTableWidgetItem(time);//时间
            QTableWidgetItem *itemB = new QTableWidgetItem(name);//姓名
            QTableWidgetItem *itemC;
            QTableWidgetItem *itemD;
            QTableWidgetItem *itemE;
            QTableWidgetItem *itemF;
            QTableWidgetItem *itemG;
            QTableWidgetItem *itemH;
            QTableWidgetItem *itemI;
            QTableWidgetItem *itemJ;
            if(way)
                itemC = new QTableWidgetItem(operate);//操作
            else
                itemC = new QTableWidgetItem(QString("更改为 %1分").arg(score));//操作

            itemD = new QTableWidgetItem(score);//当前得分
            if(gender == 0)
                itemE = new QTableWidgetItem("-");//性别
            else
                itemE = new QTableWidgetItem("✓");//性别
            if(position == 0)
                itemF = new QTableWidgetItem("-");//班委
            else
                itemF = new QTableWidgetItem("✓");//班委
            if(abbr == 0)
                itemG = new QTableWidgetItem("-");//拼写
            else
            {
                char ch = 'A' + abbr - 1;
                itemG = new QTableWidgetItem(QString("%1").arg(ch));//拼写
            }
            if(timebox == 0)
                itemH = new QTableWidgetItem("-");//时间
            else
                itemH = new QTableWidgetItem("✓");//时间
            if(id == 0)
                itemI = new QTableWidgetItem("-");//学号
            else
            {
                itemI = new QTableWidgetItem(QString("%1").arg(id-1));//学号
            }
            if(fun == 0)
                itemJ = new QTableWidgetItem("-");//花样
            else
                itemJ = new QTableWidgetItem("✓");//花样

            ui->table_4->insertRow(0);
            itemA->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemB->setFlags(itemB->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemC->setFlags(itemC->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemD->setFlags(itemD->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemE->setFlags(itemE->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemF->setFlags(itemF->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemG->setFlags(itemG->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemH->setFlags(itemH->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemI->setFlags(itemI->flags() & ~Qt::ItemIsEditable);//设置不可编辑
            itemJ->setFlags(itemJ->flags() & ~Qt::ItemIsEditable);//设置不可编辑

            itemA->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemB->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemC->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemD->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemE->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemF->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemG->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemH->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemI->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
            itemJ->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐

            ui->table_4->setItem(0, 0, itemA);
            ui->table_4->setItem(0, 1, itemB);
            ui->table_4->setItem(0, 2, itemC);
            ui->table_4->setItem(0, 3, itemD);
            ui->table_4->setItem(0, 4, itemE);
            ui->table_4->setItem(0, 5, itemF);
            ui->table_4->setItem(0, 6, itemG);
            ui->table_4->setItem(0, 7, itemH);
            ui->table_4->setItem(0, 8, itemI);
            ui->table_4->setItem(0, 9, itemJ);
        }

    }
}

void Std_score::checkSlot1(bool flag)//单选框槽函数
{
    if (flag == true)
    {
        table_4_time();
        qDebug()<<"time";
    }
    else
    {
        table_4_name();
        qDebug()<<"name";
    }
}
void Std_score::checkSlot2(QString name_2)
{
    if(name_2 =="全部")
    {
        ui->collation->show();
        ui->collation_time->setProperty("checked", true);
        table_4_time();
        return;
    }
    ui->collation->hide();
    //清空单元格
    int rowCount = ui->table_4->rowCount();
    int columnCount = ui->table_4->columnCount();

    for (int i = rowCount - 1; i >= 0; --i)
        ui->table_4->removeRow(i);

    ui->table_4->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    QSqlQuery query;
    query.prepare("SELECT way, time, operate, score,gender,abbr,position,timebox,fun,id FROM " + history_mark_string + " WHERE name = :Name");
    query.bindValue(":Name", name_2);
    query.exec();
    QString score,name,time,operate;
    int way,gender,abbr,position,timebox,fun,id;
    while (query.next())
    {
        way = query.value(0).toInt();
        time = query.value(1).toString();
        name = name_2;
        operate = query.value(2).toString();
        score = query.value(3).toString();
        gender = query.value(4).toInt();
        abbr = query.value(5).toInt();
        position = query.value(6).toInt();
        timebox = query.value(7).toInt();
        fun = query.value(8).toInt();
        id = query.value(9).toInt();

        QTableWidgetItem *itemA = new QTableWidgetItem(time);//时间
        QTableWidgetItem *itemB = new QTableWidgetItem(name);//姓名
        QTableWidgetItem *itemC;
        QTableWidgetItem *itemD;
        QTableWidgetItem *itemE;
        QTableWidgetItem *itemF;
        QTableWidgetItem *itemG;
        QTableWidgetItem *itemH;
        QTableWidgetItem *itemI;
        QTableWidgetItem *itemJ;
        if(way)
            itemC = new QTableWidgetItem(operate);//操作
        else
            itemC = new QTableWidgetItem(QString("更改为 %1分").arg(score));//操作

        itemD = new QTableWidgetItem(score);//当前得分
        if(gender == 0)
            itemE = new QTableWidgetItem("-");//性别
        else
            itemE = new QTableWidgetItem("✓");//性别
        if(position == 0)
            itemF = new QTableWidgetItem("-");//班委
        else
            itemF = new QTableWidgetItem("✓");//班委
        if(abbr == 0)
            itemG = new QTableWidgetItem("-");//拼写
        else
        {
            char ch = 'A' + abbr - 1;
            itemG = new QTableWidgetItem(QString("%1").arg(ch));//拼写
        }
        if(timebox == 0)
            itemH = new QTableWidgetItem("-");//时间
        else
            itemH = new QTableWidgetItem("✓");//时间
        if(id == 0)
            itemI = new QTableWidgetItem("-");//学号
        else
        {
            itemI = new QTableWidgetItem(QString("%1").arg(id-1));//学号
        }
        if(fun == 0)
            itemJ = new QTableWidgetItem("-");//花样
        else
            itemJ = new QTableWidgetItem("✓");//花样

        ui->table_4->insertRow(0);
        itemA->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemB->setFlags(itemB->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemC->setFlags(itemC->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemD->setFlags(itemD->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemE->setFlags(itemE->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemF->setFlags(itemF->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemG->setFlags(itemG->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemH->setFlags(itemH->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemI->setFlags(itemI->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemJ->setFlags(itemJ->flags() & ~Qt::ItemIsEditable);//设置不可编辑

        itemA->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemB->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemC->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemD->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemE->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemF->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemG->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemH->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemI->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemJ->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐

        ui->table_4->setItem(0, 0, itemA);
        ui->table_4->setItem(0, 1, itemB);
        ui->table_4->setItem(0, 2, itemC);
        ui->table_4->setItem(0, 3, itemD);
        ui->table_4->setItem(0, 4, itemE);
        ui->table_4->setItem(0, 5, itemF);
        ui->table_4->setItem(0, 6, itemG);
        ui->table_4->setItem(0, 7, itemH);
        ui->table_4->setItem(0, 8, itemI);
        ui->table_4->setItem(0, 9, itemJ);
    }

}
void Std_score::on_out_1_clicked()
{
    // 获取Windows系统下桌面路径
    TCHAR desktopPath[MAX_PATH];
    SHGetFolderPath(NULL, CSIDL_DESKTOP, NULL, 0, desktopPath);
    QString desktopFolderPath = QString::fromWCharArray(desktopPath);

    // 设置默认文件名
    QString defaultFileName = "总分表_"+class_mark;
    // 拼接出包含默认文件名的完整默认路径
    QString defaultFilePath = desktopFolderPath + "/" + defaultFileName;

    // 弹出文件保存对话框，设置默认地址和默认文件名
    QString saveFilePath = QFileDialog::getSaveFileName(this, tr("导出总分表"), defaultFilePath, tr("Excel Files (*.xlsx *.xls)"));
    if (saveFilePath!= "")
    {
        int row = ui->table_1->rowCount();
        int col = ui->table_1->columnCount();
        QList<QString> list;
        //添加列标题
        QString HeaderRow;
        for (int i = 0; i < col; i++)
        {
            HeaderRow.append(ui->table_1->horizontalHeaderItem(i)->text() + "\t");
        }
        list.push_back(HeaderRow);

        for (int i = 0; i < row; i++)
        {
            QString rowStr = "";
            for (int j = 0; j < col; j++){
                rowStr += ui->table_1->item(i, j)->text() + "\t";
            }
            list.push_back(rowStr);
        }
        row = ui->table_2->rowCount();
        col = ui->table_2->columnCount();
        for (int i = 0; i < row; i++)
        {
            QString rowStr = "";
            for (int j = 0; j < col; j++){
                rowStr += ui->table_2->item(i, j)->text() + "\t";
            }
            list.push_back(rowStr);
        }
        row = ui->table_3->rowCount();
        col = ui->table_3->columnCount();
        for (int i = 0; i < row; i++)
        {
            QString rowStr = "";
            for (int j = 0; j < col; j++){
                rowStr += ui->table_3->item(i, j)->text() + "\t";
            }
            list.push_back(rowStr);
        }
        QTextEdit textEdit;
        for (int i = 0; i < list.size(); i++)
        {
            textEdit.append(list.at(i));
        }

        bool exportSuccess = false; // 用于标记导出是否成功

        QFile file(saveFilePath);
        if (file.open(QFile::WriteOnly | QIODevice::Text))
        {
            QTextStream ts(&file);
            ts << textEdit.document()->toPlainText();
            file.close();

            // 如果文件关闭成功，且文件大小大于0，可认为导出成功
            if (!file.error() && file.size() > 0)
            {
                exportSuccess = true;
            }
        }

        if (exportSuccess)
        {
            mypop(2,"导出成功！","文件存储在：" + saveFilePath);
        }
        else
        {
            mypop(0,"导出失败！","请检查相关设置或文件路径是否正确。\n错误代码：#4.03");
        }
    }
}
void Std_score::on_out_2_clicked()
{
    // 获取Windows系统下桌面路径
    TCHAR desktopPath[MAX_PATH];
    SHGetFolderPath(NULL, CSIDL_DESKTOP, NULL, 0, desktopPath);
    QString desktopFolderPath = QString::fromWCharArray(desktopPath);

    // 设置默认文件名
    QString defaultFileName = "分数明细表_"+class_mark;
    // 拼接出包含默认文件名的完整默认路径
    QString defaultFilePath = desktopFolderPath + "/" + defaultFileName;

    // 弹出文件保存对话框，设置默认地址和默认文件名
    QString saveFilePath = QFileDialog::getSaveFileName(this, tr("导出分数明细表"), defaultFilePath, tr("Excel Files (*.xlsx *.xls)"));

    if (saveFilePath!= "")
    {
        int row = ui->table_4->rowCount();
        int col = ui->table_4->columnCount();
        QList<QString> list;
        //添加列标题
        QString HeaderRow;
        for (int i = 0; i < col; i++)
        {
            HeaderRow.append(ui->table_4->horizontalHeaderItem(i)->text() + "\t");
        }
        list.push_back(HeaderRow);
        qDebug()<<list;
        for (int i = 0; i < row; i++)
        {
            QString rowStr = "";
            for (int j = 0; j < col; j++){
                rowStr += ui->table_4->item(i, j)->text() + "\t";
            }
            list.push_back(rowStr);
        }
        QTextEdit textEdit;
        for (int i = 0; i < list.size(); i++)
        {
            textEdit.append(list.at(i));
        }

        bool exportSuccess = false; // 用于标记导出是否成功

        QFile file(saveFilePath);
        if (file.open(QFile::WriteOnly | QIODevice::Text))
        {
            QTextStream ts(&file);
            ts << textEdit.document()->toPlainText();
            file.close();

            // 如果文件关闭成功，且文件大小大于0，可认为导出成功
            if (!file.error() && file.size() > 0)
            {
                exportSuccess = true;
            }
        }

        if (exportSuccess)
        {
            mypop(2,"导出成功！","文件存储在：" + saveFilePath);
        }
        else
        {
            mypop(0,"导出失败！","请检查相关设置或文件路径是否正确。\n错误代码：#4.03");
        }
    }
}
