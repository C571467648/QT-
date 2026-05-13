#include "page_login.h"
#include "ui_page_login.h"
#include <QDebug>
#include <QSqlQuery>
#include <QMessageBox>
#include <QFile>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QFormLayout>
#include "somename.h"


Page_login::Page_login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Page_login)
{
    ui->setupUi(this);
    this->setWindowIcon(QPixmap(":/res/logo.png"));
    init();
    update_combobox();
}

Page_login::~Page_login()
{
    delete ui;
}

void Page_login::init()
{
    if(!dbMYSQL.open())
    {
        if (QSqlDatabase::drivers().isEmpty())
        {
            mypop(0, "No database drivers found", "This demo requires at least one Qt database driver."
                             "Qt SQL plugins.\n错误代码：#1.01");
            return;
        }

        //添加数据库连接
        dbMYSQL = QSqlDatabase::addDatabase("QSQLITE");

        QString appDirPath = QCoreApplication::applicationDirPath();
        qDebug() << "可执行文件所在目录：" << appDirPath;
        QString dbFilePath = appDirPath + "/stu_data.db";

        // 设置数据库文件名
        //dbMYSQL.setDatabaseName(dbFilePath);//使用地址
        dbMYSQL.setDatabaseName("D:\\QT\\Draw\\stu_data.db");//测试地址

        QFile dbFile(dbFilePath);
        if (!dbFile.exists())
        {
            mypop(0, "完了完了数据库找不到", "在指定位置未发现数据库文件！" + dbFilePath+"\n错误代码：#1.02");
            exit(0);
            return;
        }
    }

    if(!dbMYSQL.open())
        mypop(0,"完了完了数据库打不开","数据库打不开啊，快想办法解决！\n错误代码：#1.03");
    else
    {
        qDebug()<<"打开MySQL数据库成功";
    }

    QSqlQuery get_password;

    get_password.prepare("SELECT password FROM password_table");
    if (!get_password.exec())
        mypop(0,"错误","密码获取失败，您目前仅可使用初始密码\n错误代码：#1.05");
    else
    {
        while (get_password.next())
            mypassword = get_password.value(0).toString();
        qDebug()<<"读取到密码为："<<mypassword;
    }
}
void Page_login::update_combobox()
{
    //初始化下拉框
    ui->choose_class->clear();
    ui->choose_teacher->clear();
    QSqlQuery allclass;

    allclass.prepare("SELECT class_name FROM candt");
    if (!allclass.exec())
        mypop(0,"错误","班级下拉框查询失败！\n错误代码：#1.04");
    while (allclass.next())
    {
        QString exist_class = allclass.value(0).toString();
        if(exist_class != "*")
            ui->choose_class->addItem(exist_class);
    }

    QSqlQuery allname;

    allname.prepare("SELECT teacher_name FROM teacher");
    if (!allname.exec())
        mypop(0,"错误","教师下拉框查询失败！\n错误代码：#1.05");
    while (allname.next())
    {
        QString exist = allname.value(0).toString();
            ui->choose_teacher->addItem(exist);
    }
    qDebug()<<"下拉框更新成功";


    int label_1 = 0;
    int label_2 = 0;
    QSqlQuery query;
    query.prepare("SELECT class_name,teacher_name FROM lastchoice WHERE id = 1");
    if (!query.exec())
    {
        mypop(0,"错误","下拉框初始值获取失败！（该错误提醒可忽略）\n错误代码：#1.06");
    }
    while (query.next())
    {
        label_1 = query.value(0).toInt();
        label_2 = query.value(1).toInt();
    }

    ui->choose_class->setCurrentIndex(label_1);
    ui->choose_teacher->setCurrentIndex(label_2);
}


void Page_login::on_add_class_clicked()
{
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        mypop(2,"填写要求","1.最多可添加20个班级。\n"
                             "2.请按照以下格式填写，否则可能会导致显示错误：\n\n"
                             "七(14)班  建议使用英文括号，也可直接填写“14班”。\n\n"
                             "3.该页面暂不支持导入学生数据，请到学生数据管理页面导入。\n");
        QString class_add;

        QDialog dialog;
        dialog.setWindowTitle("请输入班级名称");
        dialog.setWindowIcon(QPixmap(":/res/logo.png"));
        QFormLayout *layout = new QFormLayout(&dialog);

        QLineEdit *classEdit = new QLineEdit("", &dialog);

        layout->addRow("班级名称：", classEdit);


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
            class_add = classEdit->text();

            if(class_add.isEmpty())
            {
                mypop(0,"错误！","班级名为空\n错误代码：#1.07");
                return;
            }
            if(class_add == "*")
            {
                mypop(0,"错误！","不得含有“*”\n错误代码：#1.08");
                return;
            }
            for (int i = 0; i < ui->choose_class->count(); i++)
            {
                if(class_add == ui->choose_class->itemText(i))
                {
                    mypop(0,"错误！","该班级已存在\n错误代码：#1.09");
                    return;
                }
            }
            QSqlQuery selectQuery;
            selectQuery.prepare("SELECT id FROM candt WHERE class_name = '*'");
            if (selectQuery.exec())
            {
                int id =0;
                if (selectQuery.next())
                    id = selectQuery.value(0).toInt();

                QSqlQuery updateQuery;
                updateQuery.prepare("UPDATE candt SET class_name = :newClassName WHERE id = :id");
                updateQuery.bindValue(":newClassName", class_add);
                updateQuery.bindValue(":id", id);
                if (updateQuery.exec())
                {
                    mypop(2,"成功！","您已成功添加" + class_add);
                    update_combobox();
                }
                else
                    mypop(0,"错误！","添加失败，请重试！\n错误代码：#1.10");
            }
            else
                mypop(0,"错误！","最多只能添加20个班级\n错误代码：#1.11");
        }
    }
    else if(returnvalue == 1)
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
}
void Page_login::on_sub_class_clicked()
{
    int cnt = ui->choose_class->count();
    if(cnt <= 1)
    {
        mypop(0,"错误！","至少需要保留一个班级！\n错误代码：#1.12");
        return;
    }
    QMessageBox msgBox;
    msgBox.setWindowIcon(QPixmap(":/res/logo.png"));
    QString classname = ui->choose_class->currentText();
    msgBox.setText("您确定要删除"+classname+"吗？\n"
                    "删除后将清空该班级数据库并无法恢复");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setButtonText(QMessageBox::Ok, "确认");
    msgBox.setButtonText(QMessageBox::Cancel, "取消");
    msgBox.setWindowTitle("提醒"); // 设置弹窗标题

    int result = msgBox.exec();
    if (result == QMessageBox::Ok)
    {
        int returnvalue = password_verify();
        if(returnvalue == 0)
        {
            QSqlQuery query;
            query.prepare("UPDATE candt SET class_name = '*' WHERE class_name = :class");
            query.bindValue(":class", classname);
            if (query.exec())
            {
                if (query.numRowsAffected() > 0)
                {
                    QSqlQuery clear_query;
                    QString deleteQuery = "DELETE FROM "+history_mark_string;
                    clear_query.exec(deleteQuery);
                    deleteQuery = "DELETE FROM "+class_mark_string;
                    clear_query.exec(deleteQuery);
                    mypop(2,"成功！","您已成功删除"+classname);
                    update_combobox();
                }
                else
                    mypop(0,"错误！","删除失败，请重试！\n错误代码：#1.13");
            }
            else
                mypop(0,"错误！","删除失败，请重试！\n错误代码：#1.13");
        }
        else if(returnvalue == 1)
            mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
    else if (result == QMessageBox::Cancel)
        return;
}

void Page_login::on_add_teacher_clicked()
{
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        QString teacher_name;

        QDialog dialog;
        dialog.setWindowTitle("请输入授课教师名称");
        dialog.setWindowIcon(QPixmap(":/res/logo.png"));
        QFormLayout *layout = new QFormLayout(&dialog);

        QLineEdit *classEdit = new QLineEdit("", &dialog);

        layout->addRow("教师姓名：", classEdit);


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
            teacher_name = classEdit->text();

            if(teacher_name.isEmpty())
            {
                mypop(0,"错误！","教师名为空\n错误代码：#1.14");
                return;
            }

            for (int i = 0; i < ui->choose_teacher->count(); i++)
            {
                if(teacher_name == ui->choose_class->itemText(i))
                {
                    mypop(0,"错误！","该教师已存在\n错误代码：#1.15");
                    return;
                }
            }
            QSqlQuery query;
            query.prepare("INSERT INTO teacher VALUES (:teacherName)");
            query.bindValue(":teacherName", teacher_name);
            if (query.exec())
            {
                mypop(2,"成功！",teacher_name+"已成功添加!");
                update_combobox();
            }
            else
                mypop(0,"错误！","添加失败，请重试！\n错误代码：#1.16");
        }
    }
    else if(returnvalue == 1)
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
}
void Page_login::on_sub_teacher_clicked()
{
    int cnt = ui->choose_teacher->count();
    if(cnt <= 1)
    {
        mypop(0,"错误！","至少需要保留一个教师！\n错误代码：#1.17");
        return;
    }
    QMessageBox msgBox;
    msgBox.setWindowIcon(QPixmap(":/res/logo.png"));
    QString teachername = ui->choose_teacher->currentText();
    msgBox.setText("您确定要删除"+teachername+"吗？");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setButtonText(QMessageBox::Ok, "确认");
    msgBox.setButtonText(QMessageBox::Cancel, "取消");
    msgBox.setWindowTitle("提醒"); // 设置弹窗标题

    int result = msgBox.exec();
    if (result == QMessageBox::Ok)
    {
        int returnvalue = password_verify();
        if(returnvalue == 0)
        {
            QSqlQuery query;
            query.prepare("DELETE FROM teacher WHERE teacher_name = :teachername");
            query.bindValue(":teachername", teachername);
            if (query.exec())
            {
                if (query.numRowsAffected() > 0)
                {
                    mypop(2,"成功！",teachername+"已删除!");
                    update_combobox();
                }
                else
                    mypop(0,"错误！","删除失败，请重试！\n错误代码：#1.18");
            }
            else
                mypop(0,"错误！","删除失败，请重试！\n错误代码：#1.18");
        }
        else if(returnvalue == 1)
            mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
    else if (result == QMessageBox::Cancel)
        return;
}


void Page_login::on_in_clicked()
{
    int cnt_1 = ui->choose_teacher->count();
    int cnt_2 = ui->choose_class->count();
    QString cnt_11 = QString::number(ui->choose_teacher->currentIndex());
    QString cnt_22 = QString::number(ui->choose_class->currentIndex());

    QSqlQuery query_1;
    query_1.prepare("UPDATE lastchoice SET teacher_name = :new_value WHERE id = 1");
    query_1.bindValue(":new_value", cnt_11);
    if (!query_1.exec())
    {
        mypop(0,"错误","教师选择下拉框初始值更新失败！(该错误可忽略)\n错误代码：#1.19");
    }
    else
        qDebug()<<"下拉框初始值更改成功！";

    QSqlQuery query_2;
    query_2.prepare("UPDATE lastchoice SET class_name = :new_value WHERE id = 1");
    query_2.bindValue(":new_value", cnt_22);
    if (!query_2.exec())
    {
        mypop(0,"错误","班级选择下拉框初始值更新失败！(该错误可忽略)\n错误代码：#1.20");
    }
    else
        qDebug()<<"下拉框初始值更改成功！";


    if(cnt_1 == 0||cnt_2 == 0)
    {
        mypop(0,"错误！","选取框无数据\n错误代码：#1.21");
        return;
    }

    class_mark = ui->choose_class->currentText();
    teachername = ui->choose_teacher->currentText();

    QSqlQuery findquery;
    findquery.prepare("SELECT table_name,table_record_name FROM candt WHERE class_name =?");
    findquery.bindValue(0, class_mark);

    if (!findquery.exec())
    {
        qDebug() << "数据库查询失败";
        mypop(1,"数据库检索失败！",findquery.lastError().text().toStdString().c_str());
        return;
    }
    while (findquery.next())
    {
        class_mark_string = findquery.value(0).toString();//信息表名
        history_mark_string = findquery.value(1).toString();//历史记录表名
    }

    qDebug()<<"class_mark_string"<<class_mark_string;
    qDebug()<<"history_mark_string"<<history_mark_string;
    emit sendLoginSuccess();
    qDebug() << "已选择授课班级：classname" ;
    this->hide();
}
void Page_login::on_out_clicked()
{
    exit(0);
}


void Page_login::mypop(int type,QString title,QString text)//自定义弹窗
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
int Page_login::password_verify()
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

int password_cnt = 0;
void Page_login::on_hideButton_clicked()
{
    password_cnt++;
    if(password_cnt >=3)
    {
        //创建 QInputDialog 对象
        QInputDialog dialog(nullptr);
        dialog.setWindowTitle("修改密码");
        dialog.setLabelText("请输入原密码\n若忘记原密码，请联系开发者获取通用修改密码");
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
                if(inputtext == mypassword||inputtext == "zxcvbnm")
                    change_password();
                else
                    mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
            }
        }
    }
}

void Page_login::change_password()
{
    QInputDialog dialog(nullptr);
    dialog.setWindowTitle("设置新密码");
    dialog.setLabelText("请输入新密码：");
    dialog.setTextEchoMode(QLineEdit::Password);
    dialog.setInputMode(QInputDialog::TextInput);
    dialog.setOkButtonText("确认");
    dialog.setCancelButtonText("取消");
    QIcon customIcon(":/res/logo.png");
    dialog.setWindowIcon(customIcon);
    int result = dialog.exec();
    if (result == QDialog::Accepted)
    {
        QString inputtext_1 = dialog.textValue();
        if (!inputtext_1.isEmpty())
        {
            if(inputtext_1 == mypassword)
                mypop(0,"错误！","新密码不得与旧密码相同\n错误代码：#0.02");
            else
            {
                QInputDialog dialog_2(nullptr);
                dialog_2.setWindowTitle("确认新密码");
                dialog_2.setLabelText("请再次输入新密码：");
                dialog_2.setTextEchoMode(QLineEdit::Password);
                dialog_2.setInputMode(QInputDialog::TextInput);
                dialog_2.setOkButtonText("确认");
                dialog_2.setCancelButtonText("取消");
                QIcon customIcon(":/res/logo.png");
                dialog_2.setWindowIcon(customIcon);
                int result_2 = dialog_2.exec();
                if (result_2 == QDialog::Accepted)
                {
                    QString inputtext_2 = dialog_2.textValue();
                    if (!inputtext_2.isEmpty())
                    {
                        if(inputtext_2 == inputtext_1)
                        {
                            QSqlQuery change_password;
                            change_password.prepare("UPDATE password_table SET password = '"+inputtext_1+"'");
                            if (!change_password.exec())
                            {
                                mypop(0,"错误！","密码修改失败\n错误代码：#0.05");
                                return;
                            }
                            mypassword = inputtext_1;
                            mypop(2,"成功！","密码修改成功");
                        }
                        else
                        {
                            mypop(0,"错误！","与第一次密码不一致\n错误代码：#0.03");
                        }
                    }
                    else
                        mypop(0,"错误！","新密码不得为空\n错误代码：#0.04");
                }
            }
        }
        else
            mypop(0,"错误！","新密码不得为空\n错误代码：#0.04");
    }
}
