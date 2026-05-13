#include "std_data.h"
#include "ui_std_data.h"
#include "somename.h"

#include <QSqlQuery>
#include <QDebug>
#include <QMessageBox>
#include <QInputDialog>
#include <QSqlError>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QAxObject>
#include <shlobj.h>
#include <windows.h>
#include "progressbar.h"
#include "OddsSpinBox.h"


Std_data::Std_data(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Std_data)
{
    ui->setupUi(this);
    this->setWindowIcon(QPixmap(":/res/logo.png"));
    progressDialog = new ProgressBar();
    progressDialog->hide();
}

Std_data::~Std_data()
{
    delete ui;
}

void Std_data::from_mainwindow_1()
{
    this->show();
    init();
}
void Std_data::init()
{
    //先处理之前存放的spinbox
    for (int i = 0; i < spinBoxes.size(); ++i)
    {
        delete spinBoxes.at(i);
    }
    spinBoxes.clear();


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
    ui->change_information->hide();
    ui->save->setVisible(false);
    ui->cancel->setVisible(false);
    ui->rid->setVisible(true);
    ui->change->setVisible(true);
    ui->add->setVisible(true);
    ui->data_class->setText("班级："+class_mark);
    ui->data_num->setText("人数："+QString::number(std_total)+"人");

    //主窗口和这里都写一下，目的是及时更新分子数组
    denominator = 0;//概率总分母，初始0
    QSqlQuery numerator_query;
    numerators.clear();
    numerator_query.prepare("SELECT probability FROM "+class_mark_string);
    if (!numerator_query.exec())
    {
        qDebug() << "numerator_query execution failed.";
    }
    while (numerator_query.next())
    {
        int value = numerator_query.value(0).toInt();
        if(value == 0)
            value = 1;
        denominator += value;
        numerators.push_back(value);
        qDebug() << "numerators"<<value;
    }
    qDebug()<<"denominator初始值："<<denominator;

    //清空单元格
    int rowCount = ui->data_table->rowCount();
    int columnCount = ui->data_table->columnCount();

    for (int i = rowCount - 1; i >= 0; --i)
        ui->data_table->removeRow(i);

    for (int j = columnCount - 1; j >= 0; --j)
        ui->data_table->removeColumn(j);
    //设置表头
    ui->data_table ->setColumnCount(6);
    QFont boldFont;
    boldFont.setBold(true);
    ui->data_table->verticalHeader()->setVisible(false);
    ui->data_table->setHorizontalHeaderItem(0, new QTableWidgetItem("学号"));
    ui->data_table->horizontalHeaderItem(0)->setFont(boldFont);
    ui->data_table->setHorizontalHeaderItem(1, new QTableWidgetItem("姓名"));
    ui->data_table->horizontalHeaderItem(1)->setFont(boldFont);
    ui->data_table->setHorizontalHeaderItem(2, new QTableWidgetItem("职位"));
    ui->data_table->horizontalHeaderItem(2)->setFont(boldFont);
    ui->data_table->setHorizontalHeaderItem(3, new QTableWidgetItem("性别"));
    ui->data_table->horizontalHeaderItem(3)->setFont(boldFont);
    ui->data_table->setHorizontalHeaderItem(4, new QTableWidgetItem("姓名拼写"));
    ui->data_table->horizontalHeaderItem(4)->setFont(boldFont);
    ui->data_table->setHorizontalHeaderItem(5, new QTableWidgetItem("抽中概率"));
    ui->data_table->horizontalHeaderItem(5)->setFont(boldFont);
    ui->data_table ->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //设置属性后放入数据
    QSqlQuery findquery("SELECT id,name, position, gender,abbr FROM "+class_mark_string);
    int numerator_num = numerators.size();
    int i = 0;
    while (findquery.next())
    {
        QString idindata = findquery.value(0).toString();
        QString nameindata = findquery.value(1).toString();
        QString positionindata = findquery.value(2).toString();
        QString genderindata = findquery.value(3).toString();
        QString abbrindata = findquery.value(4).toString();

        int rowtotal = ui->data_table->rowCount();
        QTableWidgetItem *itemA = new QTableWidgetItem(idindata);//学号
        QTableWidgetItem *itemB = new QTableWidgetItem(nameindata);
        QTableWidgetItem *itemC = new QTableWidgetItem(positionindata);
        QTableWidgetItem *itemD = new QTableWidgetItem(genderindata);
        QTableWidgetItem *itemE = new QTableWidgetItem(abbrindata);

        ui->data_table->insertRow(rowtotal);
        itemA->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemB->setFlags(itemB->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemC->setFlags(itemC->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemD->setFlags(itemD->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemE->setFlags(itemE->flags() & ~Qt::ItemIsEditable);//设置不可编辑

        itemA->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemB->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemC->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemD->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        itemE->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);//设置居中对齐
        ui->data_table->setItem(rowtotal, 0, itemA);
        ui->data_table->setItem(rowtotal, 1, itemB);
        ui->data_table->setItem(rowtotal, 2, itemC);
        ui->data_table->setItem(rowtotal, 3, itemD);
        ui->data_table->setItem(rowtotal, 4, itemE);

        //创建OddsSpinBox
        OddsSpinBox *spinBox = new OddsSpinBox(ui->data_table);
        spinBox->setValue(numerators[i]);//初始值，放入分子数组
        ui->data_table->setCellWidget(rowtotal, 5, spinBox);
        spinBoxes.append(spinBox);
        spinBox->setAlignment(Qt::AlignCenter);
        spinBox->setEnabled(false);//设置不可编辑
        i++;
    }

    QHeaderView *horizontalHeader = ui->data_table->horizontalHeader();
    // 设置禁止选中表头区域
    horizontalHeader->setSectionsClickable(false);
}

void Std_data::on_back_clicked()
{
    this->hide();
    sendLoginSuccess();
    qDebug()<<"返回信号已发送！";
}
void Std_data::table_edit(bool a)
{
    int row = ui->data_table->rowCount();
    if(a)//允许编辑
    {
        for(int i = 0;i < row;i++)
        {
            ui->data_table->item(i, 1)->setFlags(ui->data_table->item(i, 1)->flags() | Qt::ItemIsEditable);
            ui->data_table->item(i, 2)->setFlags(ui->data_table->item(i, 2)->flags() | Qt::ItemIsEditable);
            ui->data_table->item(i, 3)->setFlags(ui->data_table->item(i, 3)->flags() | Qt::ItemIsEditable);
            ui->data_table->item(i, 4)->setFlags(ui->data_table->item(i, 4)->flags() | Qt::ItemIsEditable);
            for (OddsSpinBox* spinBox : spinBoxes)
            {
                spinBox->setEnabled(true);//设置可以编辑
            }
        }
    }
    else
    {
        for(int i = 0;i < row;i++)
        {
            ui->data_table->item(i, 1)->setFlags(ui->data_table->item(i, 1)->flags() & ~Qt::ItemIsEditable);
            ui->data_table->item(i, 2)->setFlags(ui->data_table->item(i, 2)->flags() & ~Qt::ItemIsEditable);
            ui->data_table->item(i, 3)->setFlags(ui->data_table->item(i, 3)->flags() & ~Qt::ItemIsEditable);
            ui->data_table->item(i, 4)->setFlags(ui->data_table->item(i, 4)->flags() & ~Qt::ItemIsEditable);
        }
        for (OddsSpinBox* spinBox : spinBoxes)
        {
            spinBox->setEnabled(false);//设置可以编辑
        }
    }
}
void Std_data::on_change_clicked()
{
    //确认密码
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        ui->change_information->show();
        ui->save->setVisible(true);
        ui->cancel->setVisible(true);
        ui->rid->setVisible(false);
        ui->change->setVisible(false);
        ui->leading_in->setVisible(false);
        ui->add->setVisible(false);
        table_edit(true);
    }
    else if(returnvalue == 1)
    {
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
}
void Std_data::on_cancel_clicked()
{
    ui->change_information->hide();
    ui->save->setVisible(false);
    ui->cancel->setVisible(false);
    ui->rid->setVisible(true);
    ui->change->setVisible(true);
    ui->leading_in->setVisible(true);
    ui->add->setVisible(true);
    table_edit(false);
    init();
}
void Std_data::on_save_clicked()
{
    for (int i = 0; i < std_total; i++)
    {
        QString id = ui->data_table->item(i, 0)->text();
        QString name = ui->data_table->item(i, 1)->text();
        QString position = ui->data_table->item(i, 2)->text();
        QString gender = ui->data_table->item(i, 3)->text();
        QString abbr = ui->data_table->item(i, 4)->text();
        if(name.isEmpty())
        {
            mypop(0,"错误！","有同学姓名为空\n错误代码：#3.01");
            return;
        }
        if(name == "全部")
        {
            mypop(0,"错误！","该姓名暂不支持录入\n错误代码：#3.02");
            return;
        }
        if(position.isEmpty())
        {
            mypop(0,"错误！","有同学职位为空（非班委请填“无”）\n错误代码：#3.03");
            return;
        }
        if(position == "没有"||position == "不是"||position == "非班委"||position == "无职位"||position == "无 "||position == "无  "||position == "“无”")
        {
            mypop(0,"错误！","非班委请填“无”,注意不要有多余空格\n错误代码：#3.04");
            return;
        }
        if(gender.isEmpty())
        {
            mypop(0,"错误！","有同学性别为空\n错误代码：#3.05");
            return;
        }
        if(gender != "男" && gender != "女")
        {
            mypop(0,"错误！","请正确填写性别，只填“男”或“女”\n错误代码：#3.06");
            return;
        }
        if(abbr.isEmpty())
        {
            mypop(0,"错误！","有同学姓名拼写为空\n错误代码：#3.07");
            return;
        }
        if(Detecting_duplicates(name,id))//重名
        {
            mypop(1,"错误！","有重名情况，请修改后重试\n错误代码：#3.08");
            return;
        }
    }
    QSqlQuery findquery;
    QSqlQuery changequery;
    int rowcount = ui->data_table->rowCount();
    for (int i = 0; i < rowcount; i++)
    {
        QString id = ui->data_table->item(i, 0)->text();
        QString name = ui->data_table->item(i, 1)->text();
        QString position = ui->data_table->item(i, 2)->text();
        QString gender = ui->data_table->item(i, 3)->text();
        QString abbr = ui->data_table->item(i, 4)->text();
        int probability = spinBoxes[i]->value();
        QString nameindata;
        QString positionindata;
        QString genderindata;
        QString abbrindata;
        int probabilityindata = 1;
        findquery.prepare("SELECT name, position, gender,abbr,probability FROM " + class_mark_string + " WHERE id =?");
        findquery.bindValue(0, id);
        if (!findquery.exec())
        {
            qDebug() << "数据库查询失败";
            mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
            return;
        }
        while (findquery.next())
        {
            nameindata = findquery.value(0).toString();
            positionindata = findquery.value(1).toString();
            genderindata = findquery.value(2).toString();
            abbrindata = findquery.value(3).toString();
            probabilityindata = findquery.value(4).toInt();
        }
        if(name != nameindata)
        {
            changequery.prepare("UPDATE " + class_mark_string + " SET name = '" + name + "' WHERE id = "+id);
            qDebug()<<"发现更改信息：原id:"<<id<<"的同学姓名由"<<nameindata<<"修改为"<<name;
            if (!changequery.exec())
            {
                mypop(1,"保存失败！",changequery.lastError().text().toStdString().c_str());
                return;
            }

            else
                qDebug() << "更新成功";
        }
        if(position != positionindata)
        {
            changequery.prepare("UPDATE " + class_mark_string + " SET position = '" + position + "' WHERE id = "+id);
            qDebug()<<"发现更改信息：原id:"<<id<<"的同学职位由"<<nameindata<<"修改为"<<name;
            if (!changequery.exec())
            {
                mypop(1,"保存失败！",changequery.lastError().text().toStdString().c_str());
                return;
            }

            else
                qDebug() << "更新成功";
        }
        if(gender != genderindata)
        {
            changequery.prepare("UPDATE " + class_mark_string + " SET gender = '" + gender + "' WHERE id = "+id);
            qDebug()<<"发现更改信息：原id:"<<id<<"的同学性别由"<<nameindata<<"修改为"<<name;
            if (!changequery.exec())
            {
                mypop(1,"保存失败！",changequery.lastError().text().toStdString().c_str());
                return;
            }

            else
                qDebug() << "更新成功";
        }
        if(abbr != abbrindata)
        {
            changequery.prepare("UPDATE " + class_mark_string + " SET abbr = '" + abbr + "' WHERE id = "+id);
            qDebug()<<"发现更改信息：原id:"<<id<<"同学的姓名拼写由"<<nameindata<<"修改为"<<name;
            if (!changequery.exec())
            {
                mypop(1,"保存失败！",changequery.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "更新成功";
        }
        if(probability != probabilityindata)
        {
            changequery.prepare("UPDATE " + class_mark_string + " SET probability = :probability WHERE id = "+id);
            changequery.bindValue(":probability", probability);
            qDebug()<<"发现更改信息：原id:"<<id<<"同学的概率分子由"<<probabilityindata<<"修改为"<<probability;
            if (!changequery.exec())
            {
                mypop(1,"保存失败！",changequery.lastError().text().toStdString().c_str());
                return;
            }
            else
                qDebug() << "更新成功";
        }
    }

    mypop(2,"成功！","您已成功修改部分数据！");
    on_cancel_clicked();
}
void Std_data::on_rid_clicked()
{
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        QDialog dialog;
        dialog.setWindowTitle("删除");
        dialog.setWindowIcon(QPixmap(":/res/logo.png"));
        QFormLayout *layout = new QFormLayout(&dialog);

        QLineEdit *erasure = new QLineEdit("", &dialog);
        layout->addRow("姓名/学号：", erasure);

        QPushButton *okButton = new QPushButton("确定", &dialog);
        connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);

        QPushButton *cancelButton = new QPushButton("取消", &dialog);
        connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

        QHBoxLayout *buttonLayout = new QHBoxLayout();
        buttonLayout->addWidget(okButton);
        buttonLayout->addWidget(cancelButton);

        layout->addRow(buttonLayout);


        QString goal;
        QString id;
        QString name;
        QString position;
        QString gender;
        QString abbr;
        QString score;
        bool determine = true;//true为姓名，false为学号；
        bool symbol = false;//判断有没有找到
        int result = dialog.exec();
        if (result == QDialog::Accepted)
        {
            goal = erasure->text();
            QSqlQuery findquery("SELECT id,name FROM "+class_mark_string);
            while (findquery.next())
            {
                QString id;
                QString name;
                id = findquery.value(0).toString();
                name = findquery.value(1).toString();
                if(goal == name)
                {
                    symbol = true;
                    determine = true;
                }
                if(goal == id)
                {
                    symbol = true;
                    determine = false;
                }
            }
            if(!symbol)
            {
                mypop(0,"错误！","未查询到该学生，请重试，注意不要有多余字符及空格。\n错误代码：#3.09");
                return;
            }
            else if(!determine)//使用id查询
            {
                //先查询该学生全部信息
                findquery.prepare("SELECT name, position, gender, abbr,score FROM " + class_mark_string + " WHERE id =?");
                findquery.bindValue(0, goal);
                if (!findquery.exec())
                {
                    qDebug() << "数据库查询失败";
                    mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
                    return;
                }
                while (findquery.next())
                {
                    id = goal;
                    name = findquery.value(0).toString();
                    position = findquery.value(1).toString();
                    gender = findquery.value(2).toString();
                    abbr = findquery.value(3).toString();
                    score = findquery.value(4).toString();
                }
            }
            else
            {
                //先查询该学生全部信息
                findquery.prepare("SELECT id, position, gender, abbr,score FROM " + class_mark_string + " WHERE name =?");
                findquery.bindValue(0, goal);
                if (!findquery.exec())
                {
                    qDebug() << "数据库查询失败";
                    mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
                    return;
                }
                while (findquery.next())
                {
                    id = findquery.value(0).toString();
                    name = goal;
                    position = findquery.value(1).toString();
                    gender = findquery.value(2).toString();
                    abbr = findquery.value(3).toString();
                    score = findquery.value(4).toString();
                }
            }
            QMessageBox msgBox;
            msgBox.setWindowIcon(QPixmap(":/res/logo.png"));
            msgBox.setText("您确定要删除该学生吗？\n同时也将清空该学生成绩及加减分明细。\n"
                           "删除该学生后，其他学生学号依次顺延\n"
                           "学号："+id+"\n"
                                  "姓名："+name+"\n"
                                    "性别："+gender+"\n"
                                      "职位："+position+"\n"
                                        "姓名拼写："+abbr+"\n"
                                    "总分："+score);
            msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
            msgBox.setButtonText(QMessageBox::Ok, "确认");
            msgBox.setButtonText(QMessageBox::Cancel, "取消");
            msgBox.setWindowTitle("提醒"); // 设置弹窗标题

            int result = msgBox.exec();
            if (result == QMessageBox::Ok)
            {
                qDebug() << "用户点击了确认按钮。";
                QSqlQuery deleteQuery;
                deleteQuery.prepare(QString("DELETE FROM %1 WHERE id = :id").arg(class_mark_string));
                deleteQuery.bindValue(":id", id.toInt());
                if (!deleteQuery.exec())
                {
                    mypop(1,"删除失败！",deleteQuery.lastError().text());
                    return;
                }
                else
                {
                    QSqlQuery updateQuery;
                    updateQuery.prepare(QString("UPDATE %1 SET id = id - 1 WHERE id > :id").arg(class_mark_string));
                    updateQuery.bindValue(":id", id);
                    if (!updateQuery.exec())
                        mypop(1,"学号更新失败！","请手动修改学生信息页面，保证学号连续递增");
                    else
                        mypop(2,"删除成功！！","您已成功删除该学生信息！");
                }
                //删除历史记录
                QSqlQuery query;
                query.prepare(QString("DELETE FROM %1 WHERE name = :name").arg(history_mark_string));
                query.bindValue(":name", name);
                query.exec();
                init();
            }
            else if (result == QMessageBox::Cancel)
                return;
        }
    }
    else if(returnvalue == 1)
    {
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
}

void Std_data::on_add_clicked()
{
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        mypop(2,"填写要求","1.学号自动顺延，且不可更改。\n"
                        "2.若不是班委，职位必须填写“无”，且不得含有空格及其他字符。\n"
                        "3.姓名拼写：姓氏和名字首字母需大写，且姓氏和名字中间需含有一个空格。\n"
                        "4.初始分数默认为0，可更改。\n"
                        "5.若新加入学生与其他学生重名，请自行在名字处标记。");
        QString id;
        QString name;
        QString gender;
        QString position;
        QString abbr;
        QString score;

        QDialog dialog;
        dialog.setWindowTitle("请输入新增学生信息");
        dialog.setWindowIcon(QPixmap(":/res/logo.png"));
        QFormLayout *layout = new QFormLayout(&dialog);

        QLineEdit *idEdit = new QLineEdit(QString::number(std_total+1), &dialog);
        idEdit->setReadOnly(true);
        QLineEdit *nameEdit = new QLineEdit("", &dialog);
        QLineEdit *genderEdit = new QLineEdit("", &dialog);
        QLineEdit *positionEdit = new QLineEdit("", &dialog);
        QLineEdit *abbrEdit = new QLineEdit("", &dialog);
        QLineEdit *scoreEdit = new QLineEdit("0", &dialog);

        layout->addRow("学号：", idEdit);
        layout->addRow("姓名：", nameEdit);
        layout->addRow("性别：", genderEdit);
        layout->addRow("职务：", positionEdit);
        layout->addRow("姓名拼写：", abbrEdit);
        layout->addRow("初始分数：", scoreEdit);

        QPushButton *okButton = new QPushButton("确定", &dialog);
        connect(okButton, &QPushButton::clicked, &dialog, &QDialog::accept);

        QPushButton *cancelButton = new QPushButton("取消", &dialog);
        connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

        QHBoxLayout *buttonLayout = new QHBoxLayout();
        buttonLayout->addWidget(okButton);
        buttonLayout->addWidget(cancelButton);

        layout->addRow(buttonLayout);

        int result = dialog.exec();
        if (result == QDialog::Accepted)
        {
            id = idEdit->text();
            name = nameEdit->text();
            gender = genderEdit->text();
            position = positionEdit->text();
            abbr = abbrEdit->text();
            score = scoreEdit->text();

            if(name.isEmpty())
            {
                mypop(0,"错误！","姓名为空\n错误代码：#3.10");
                return;
            }
            if(name == "全部")
            {
                mypop(0,"错误！","该姓名暂不支持录入\n错误代码：#3.11");
                return;
            }
            if(position.isEmpty())
            {
                mypop(0,"错误！","有同学职位为空（非班委请填“无”）\n错误代码：#3.12");
                return;
            }
            if(position == "没有"||position == "不是"||position == "非班委"||position == "无职位"||position == "无 "||position == "无  "||position == "“无”")
            {
                mypop(0,"错误！","非班委请填“无”,注意不要有多余空格\n错误代码：#3.13");
                return;
            }
            if(gender.isEmpty())
            {
                mypop(0,"错误！","有同学性别为空\n错误代码：#3.14");
                return;
            }
            if(gender != "男" && gender != "女")
            {
                mypop(0,"错误！","请正确填写性别，只填“男”或“女”\n错误代码：#3.15");
                return;
            }
            if(abbr.isEmpty())
            {
                mypop(0,"错误！","有同学姓名拼写为空\n错误代码：#3.16");
                return;
            }
            if(Detecting_duplicates(name,id))//重名
            {
                mypop(1,"错误！","该学生已添加，若重名请在名字处标记后重试，如“大张三”，“小张三”\n错误代码：#3.17");
                return;
            }
            QSqlQuery addquery;
            QString addsql = QString("INSERT INTO %1 (id, name, position, gender,abbr,score,probability) VALUES (?,?,?,?,?,?,?)").arg(class_mark_string);
            addquery.prepare(addsql);
            // 添加绑定值
            addquery.addBindValue(id);
            addquery.addBindValue(name);
            addquery.addBindValue(position);
            addquery.addBindValue(gender);
            addquery.addBindValue(abbr);
            addquery.addBindValue(score);
            addquery.addBindValue(1);
            bool execSuccess = addquery.exec();
            if (!execSuccess)
            {
                qDebug() << "Insertion failed: " << addquery.lastError().text();
                mypop(0,"错误",addquery.lastError().text()+"\n错误代码：#3.18");
            }

            else
            {
                qDebug() << "Insertion successful.";
                mypop(2,"成功！","您已成功添加！");
                init();
            }
        }
    }
    else if(returnvalue == 1)
    {
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
}
bool Std_data::empty_inspect()
{
    QSqlQuery emptyquery;
    emptyquery.exec("SELECT COUNT(*) FROM "+class_mark_string);
    if (emptyquery.next())
    {
        int count = emptyquery.value(0).toInt();
        if (count == 0)
            return true;
        else
            return false;
    }
    else
        return false;
}

void Std_data::on_leading_in_clicked()
{
    // 创建一个自定义的QMessageBox
    QMessageBox msgBox;
    msgBox.setWindowTitle("提醒"); // 设置弹窗标题
    msgBox.setWindowIcon(QPixmap(":/res/logo.png"));
    msgBox.setText("请点击下方“下载”按钮，下载名单模板。\n"
                   "请按照名单模板规范填写学生数据后导入。\n"
                   "注意：\n\n"
                   "1.!不得删减及增加表头\n"
                   "2.!!!!!学生学号必须为阿拉伯数字，且必须从1开始编号，连续递增，否则程序无法正常运行\n"
                   "3.!!!!!性别仅可填“男”或“女”，若没有职位，仅可填“无”，不得含有多余字符，否则程序无法正常运行\n\n"
                   "姓名拼写可到该网站转换：\n"
                   "https://www.iamwawa.cn/namepinyin.html\n"
                   "或直接搜索“蛙蛙工具-姓名拼音转换器”\n"
                   "规范填写完毕后，点击下方“上传”按钮开始导入。");

    QPushButton *downloadButton = msgBox.addButton("下载", QMessageBox::AcceptRole);

    connect(downloadButton, &QPushButton::clicked, [&]()
    {
        // 获取Windows系统下桌面路径
        TCHAR desktopPath[MAX_PATH];
        SHGetFolderPath(NULL, CSIDL_DESKTOP, NULL, 0, desktopPath);
        QString desktopFolderPath = QString::fromWCharArray(desktopPath);

        // 设置默认文件名
        QString defaultFileName = "导入模板.xlsx";
        // 拼接出包含默认文件名的完整默认路径
        QString defaultFilePath = desktopFolderPath + "/" + defaultFileName;

        // 弹出文件保存对话框，设置默认地址和默认文件名
        QString saveFilePath = QFileDialog::getSaveFileName(this, tr("下载名单模板"), defaultFilePath, tr("Excel Files (*.xlsx *.xls)"));
        // 弹出文件保存对话框

        if (saveFilePath.isEmpty())
            return;

        // 以只读方式打开Qt资源文件中的Excel文件
        QFile sourceFile(":/res/template.xlsx");
        if (!sourceFile.open(QIODevice::ReadOnly))
        {
            mypop(0, "错误", "未查询到模板文件\n错误代码：#3.19");
            return;
        }

        QFile targetFile(saveFilePath);
        if (!targetFile.open(QIODevice::WriteOnly))
        {
            mypop(0, "错误", "无法创建目标文件，请检查保存路径的权限。\n错误代码：#3.20");
            sourceFile.close();
            return;
        }

        // 进行文件内容的复制，从源文件读取数据并写入到目标文件
        targetFile.write(sourceFile.readAll());

        // 关闭打开的文件，释放资源
        sourceFile.close();
        targetFile.close();

        mypop(2, "下载成功", "模板文件已下载，请规范填写后上传！\n"
                             "文件下载至"+saveFilePath);
        qDebug() << "执行下载操作";
    });
    QPushButton *uploadButton = msgBox.addButton("上传", QMessageBox::RejectRole);

    connect(uploadButton, &QPushButton::clicked, [&]()
    {
        int returnvalue = password_verify();
        if(returnvalue == 0)
        {
            if(!empty_inspect())//如果为空
            {
                QMessageBox msgBox;
                msgBox.setWindowIcon(QPixmap(":/res/logo.png"));
                msgBox.setText("该班级已有学生数据，您确定要替换吗？");
                msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
                msgBox.setButtonText(QMessageBox::Ok, "确认");
                msgBox.setButtonText(QMessageBox::Cancel, "取消");
                msgBox.setWindowTitle("提醒"); // 设置弹窗标题

                int result = msgBox.exec();
                if (result != QMessageBox::Ok)
                    return;
                else//清空
                {
                    QSqlQuery clear_query;
                    QString deleteQuery = "DELETE FROM "+history_mark_string;
                    clear_query.exec(deleteQuery);
                    deleteQuery = "DELETE FROM "+class_mark_string;
                    clear_query.exec(deleteQuery);
                }
            }

            // 获取Windows系统下桌面路径
            TCHAR desktopPath[MAX_PATH];
            SHGetFolderPath(NULL, CSIDL_DESKTOP, NULL, 0, desktopPath);
            QString desktopFolderPath = QString::fromWCharArray(desktopPath);

            // 弹出文件保存对话框，设置默认地址和默认文件名
            QString filePath = QFileDialog::getOpenFileName(this, tr("上传名单"), desktopFolderPath, tr("Excel Files (*.xlsx *.xls)"));
            if (!filePath.isEmpty())
            {
                QFileInfo fileInfo(filePath);
                if (!fileInfo.exists())
                {
                    mypop(0, "错误", "您选择的文件不存在，请重新选择合适的文件！\n错误代码：#3.21");
                    return; // 直接返回，不再继续后续操作
                }
                QCoreApplication::processEvents();  // 处理界面事件，确保后续显示操作能及时生效
                progressDialog->show();
                progressDialog->setProgress(1);
                QCoreApplication::processEvents();  // 处理界面事件，确保后续显示操作能及时生效


                qDebug() << "当前打开的文件路径为"<<filePath;//显示文件路径
                QAxObject *excel = new QAxObject("Excel.Application");
                excel->setProperty("Visible", false);// 不显示 Excel 窗体
                progressDialog->setProgress(5);
                QAxObject *work_books = excel->querySubObject("WorkBooks"); //获取工作簿集合
                work_books->dynamicCall("Open (const QString&)", filePath);//打开已存在的工作簿
                progressDialog->setProgress(10);
                QAxObject *work_book = excel->querySubObject("ActiveWorkBook");//获取当前工作簿
                progressDialog->setProgress(15);
                //QAxObject *work_sheets = work_book->querySubObject("Sheets");
                QAxObject *work_sheet = work_book->querySubObject("Sheets(int)", 1);

                progressDialog->setProgress(20);
                //QString work_sheet_name = work_sheet->property("Name").toString();  //获取工作表名称
                progressDialog->setProgress(22);

                InsertData(work_sheet);

                work_book->dynamicCall("Close()");//关闭工作簿
                excel->dynamicCall("Quit()");//关闭 excel
                delete excel;
                excel = NULL;
            }
        }
        else if(returnvalue == 1)
        {
            mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
        }

    });

    msgBox.exec();

}
void Std_data::InsertData(QAxObject *work_sheet)
{
    int id_inspect = 0;
    //QString work_sheet_name = work_sheet->property("Name").toString();  //获取工作表名称
    QAxObject *used_range = work_sheet->querySubObject("UsedRange");//选取当前页面所有已使用单元格
    QAxObject *rows = used_range->querySubObject("Rows");
    QAxObject *columns = used_range->querySubObject("Columns");
    int row_start = used_range->property("Row").toInt();  //获取起始行
    int column_start = used_range->property("Column").toInt();  //获取起始列
    int row_count = rows->property("Count").toInt();  //获取行数
    //int column_count = columns->property("Count").toInt();  //获取列数,不知道为啥，有时候多获取一倍！
    int column_count = 6;
    qDebug() << "column_count:"<<column_count;
    qDebug() << "row_count:"<<row_count;
    progressDialog->setProgress(25);
    int progress = 25;
    QSqlQuery insertquery;
    bool rowIsEmpty = true;//空行标记
    for(int i = row_start; i < row_count+row_start-1;i++)//从行开始
    {
        QString strSql = QString("insert into %1 values(").arg(class_mark_string);
        for(int j = column_start; j < column_count+column_start;j++)
        {
            QAxObject *cell = work_sheet->querySubObject("Cells(int,int)", i+1, j);//去除第一行表头
            QString Value = cell->dynamicCall("Value2()").toString();
            if (Value.isEmpty())// 判断单元格值是否为空
            {
                rowIsEmpty = true;
                break;
            } else
            {
                rowIsEmpty = false;
                if (j == 4 && Value!= "男" && Value!= "女")
                {
                    mypop(0, "错误", "导入名单填写有误！\n错误代码：#3.22");
                    progressDialog->close();
                    return;
                }

                strSql = strSql + QString("'%1'").arg(Value);
                if(j < column_count )
                {
                    strSql = strSql + QString(",");
                }
                else
                {
                    strSql = strSql + QString(",'1')");//手动添加数据表最后一列，默认为1
                }
            }
        }
        if (rowIsEmpty)//如果该行是空行，跳过插入操作，继续处理下一行
        {
            continue;
        }
        qDebug()<<strSql;
        //调用写数据函数,将一行数据插入数据库
        if(progress<90)
        {
            progress +=2;
            progressDialog->setProgress(progress);
        }
        if (!insertquery.exec(strSql))
        {
            mypop(0,"错误", "导入失败，请检查文件是否缺失\n错误代码：#3.23");
            progressDialog->close();
            return;
        }
    }

    //验证是否缺少行,不缺少则数据导入成功
    progressDialog->setProgress(95);
    QString resuresql=QString("select count(1) from %1").arg(class_mark_string);//获取当前行数
    insertquery.exec(resuresql);
    insertquery.next();
    if(insertquery.value(0).toInt())
    {
        QSqlQuery id_inspect_query;
        id_inspect_query.prepare("SELECT id FROM "+class_mark_string);
        if (!id_inspect_query.exec())
        {
            mypop(0,"错误","学号检索失败，请自行判断是否成功导入\n错误代码：#3.24");
            progressDialog->setProgress(0);
            progressDialog->close();
        }
        while (id_inspect_query.next())
        {
            if(id_inspect != id_inspect_query.value(0).toInt()-1)
            {
                mypop(0,"错误","学号排列错误，请按要求修改导入名单的学号排列后，重新导入！\n错误代码：#3.25");
                QSqlQuery clear_query;
                QString deleteQuery = "DELETE FROM "+history_mark_string;
                clear_query.exec(deleteQuery);
                deleteQuery = "DELETE FROM "+class_mark_string;
                clear_query.exec(deleteQuery);
                progressDialog->setProgress(0);
                progressDialog->close();
                return;
            }
            id_inspect ++;
        }
        id_inspect = 0;
        progressDialog->setProgress(100);
        progressDialog->close();
        mypop(2,"成功","数据导入成功");
        init();
    }
    else
    {
        progressDialog->setProgress(0);
        progressDialog->close();
        mypop(0,"错误","数据缺失，请重新导入\n错误代码：#3.26");
    }
}


int Std_data::password_verify()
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
void Std_data::mypop(int type,QString title,QString text)//自定义弹窗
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
bool Std_data::Detecting_duplicates(QString name,QString id)//检测重复
{
    QSqlQuery findquery("SELECT name,id FROM "+class_mark_string);
    while (findquery.next())
    {
        if(name == findquery.value(0).toString()&&id != findquery.value(1).toString())
            return true;
    }
    return false;
}
