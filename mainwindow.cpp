#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>
#include <QDateTime>
#include <QLabel>
#include <QTimer>
#include <QSoundEffect>
#include <QRandomGenerator>
#include <QListWidgetItem>
#include <QListWidget>
#include <QInputDialog>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QDir>
#include <QFile>
#include "somename.h"
#include "deception.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //创建并连接信息管理界面
    Toinformation = new Std_data();
    Toinformation -> hide();
    connect(this,&MainWindow::mysignaltoinformation,Toinformation,&Std_data::from_mainwindow_1);//向子界面发送信号

    Toscore = new Std_score();
    Toscore -> hide();
    connect(this,&MainWindow::mysignaltoscore,Toscore,&Std_score::from_mainwindow_2);//向子界面发送信号

    ui->setupUi(this);
    this->setWindowIcon(QPixmap(":/res/logo.png"));
    Login.show();

    timer2 = nullptr;
    total = 1;//初始为1，避免后面出现负数的情况
    count = 0;
    id_checked = 0;

    rollSound = new QSoundEffect;
    rollSound->setSource(QUrl::fromLocalFile(":/res/Rolling sound.wav"));
    rollSound->setLoopCount(QSoundEffect::Infinite);

    ui->label_7->setText("授课教师："+teachername);
    QFont font_1;
    font_1.setPointSize(16);
    font_1.setBold(true);
    ui->note_show->setAlignment(Qt::AlignCenter);
    ui->note_show->setWordWrap(true);
    ui->note_show->setFont(font_1);
    ui->note_show->hide();

    ui->fun_show->hide();
    ui->manual->hide();
    ui->scorewidget->hide();
    ui->widget_4->hide();
    time_alter();

    connect(&Login,&Page_login::sendLoginSuccess,this,[=]()
    {
        Vector_clear();
        ui->label_7->setText("授课教师："+teachername);
        ui->note_show->hide();
        ui->fun_show->hide();
        ui->scorewidget->hide();
        ui->manual->hide();
        ui->widget_4->hide();
        ui->name_show->setText("随机点名");
        ui->History->clear();
        ui->widget_4->hide();
        on_restore_clicked();
        this->show();
        init();
        time_show();
        listwidget_History();
        tablewidget_ranking();
        manual();
        cnt = 0;

    });
    connect(Toinformation,&Std_data::sendLoginSuccess,this,[=]()
    {
        this->setGeometry(Toinformation->geometry());
        this->show();
        qDebug()<<"返回信号已接收";
        Vector_clear();
        ui->note_show->hide();
        ui->fun_show->hide();
        ui->scorewidget->hide();
        ui->manual->hide();
        ui->widget_4->hide();
        ui->name_show->setText("随机点名");
        ui->History->clear();
        ui->widget_4->hide();
        on_restore_clicked();
        init();
        time_show();
        listwidget_History();
        tablewidget_ranking();
        manual();
        cnt = 0;
    });

    connect(Toscore,&Std_score::sendLoginSuccess,this,[=]()
    {
        this->setGeometry(Toscore->geometry());
        this->show();
        qDebug()<<"返回信号已接收";
        Vector_clear();
        ui->note_show->hide();
        ui->fun_show->hide();
        ui->scorewidget->hide();
        ui->manual->hide();
        ui->widget_4->hide();
        ui->name_show->setText("随机点名");
        ui->History->clear();
        ui->widget_4->hide();
        on_restore_clicked();
        init();
        time_show();
        listwidget_History();
        tablewidget_ranking();
        manual();
        cnt = 0;
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_change_class_clicked()
{
    Login.show();
    this->hide();
}


void MainWindow::init()
{
    ui->class_show->setText("班级："+class_mark);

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
            total = num_query.value(0).toInt();
            std_total = total;
            qDebug() << "读取到总人数为：" << total;
        }
    }
    QString resultStr = QString("人数：%1人 ").arg(total);
    ui->num_show->setText(resultStr);

    QSqlQuery id_query;
    idVector.clear();
    id_query.prepare("SELECT id FROM "+class_mark_string);
    if (!id_query.exec())
    {
        qDebug() << "id_query execution failed.";
    }
    while (id_query.next())
    {
        int value = id_query.value(0).toInt();
        idVector.push_back(value);
        qDebug() << "id:"<<value;
    }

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


    QSqlQuery Name_query;
    NameVector.clear();
    Name_query.prepare("SELECT name FROM "+class_mark_string);
    if (!Name_query.exec())
    {
        qDebug() << "Name_query execution failed: " << Name_query.lastError().text();
    }
    while (Name_query.next())
    {
        QString value = Name_query.value(0).toString();
        NameVector.append(value);
        qDebug() << "name:"<< value;
    }


    QSqlQuery Position_query;
    PositionVector.clear();
    Position_query.prepare("SELECT position FROM "+class_mark_string);
    if (!Position_query.exec())
    {
        qDebug() << "Position_query execution failed: " << Position_query.lastError().text();
    }
    while (Position_query.next())
    {
        QString value = Position_query.value(0).toString();
        PositionVector.append(value);
        qDebug() << "班委:"<< value;
    }


    QSqlQuery Gender_query;
    GenderVector.clear();
    Gender_query.prepare("SELECT gender FROM "+class_mark_string);
    if (!Gender_query.exec())
    {
        qDebug() << "Gender_query execution failed: " << Gender_query.lastError().text();
    }
    while (Gender_query.next())
    {
        QString value = Gender_query.value(0).toString();
        GenderVector.append(value);
        qDebug() << "性别:"<< value;
    }


    QSqlQuery Abbr_query;
    AbbrVector.clear();
    Abbr_query.prepare("SELECT abbr FROM "+class_mark_string);
    if (!Abbr_query.exec())
    {
        qDebug() << "Abbr_query execution failed: " << Abbr_query.lastError().text();
    }
    while (Abbr_query.next())
    {
        QString value = Abbr_query.value(0).toString();
        AbbrVector.append(value);
        qDebug() << "拼写"<< value;
    }

    // dbMYSQL.close();
    // if(!dbMYSQL.isOpen())
    //     qDebug()<<"MySQL已关闭";
    // else
    //     qDebug()<<"MySQL未关闭";

}


void MainWindow::time_show()
{
    QTimer *timer1 = new QTimer(this);
    connect(timer1, &QTimer::timeout, this, [=]()
    {
        QDateTime currentTime = QDateTime::currentDateTime();
        QString timeString = currentTime.toString("yyyy-MM-dd hh:mm:ss");
        ui->time_now->setText(timeString);
    });
    timer1->start(100); // 每 100 毫秒触发一次定时器
}

void MainWindow::time_alter()
{
    timer2 = new QTimer(this);
    connect(timer2, &QTimer::timeout, [=]()
    {
        if (count == total - 1)
            count = 0;
        else
            count++;
        QString TemporaryName = QString("<center>%1</center>").arg(NameVector[count]);
        ui->name_show->setText(TemporaryName);
    });
}
void MainWindow::on_begin_clicked()
{
    ui->scorewidget->hide();
    if(cnt == 50)
        cnt = 0;
    if(NameVector.empty())
    {
        mypop(0,"错误！","学生数据为空！\n错误代码：#2.01");
        return;
    }

    if(cnt %2 == 0)
    {
        get();
        ui->begin->setText("暂停");
        timer2->start(40);
        rollSound->play();
        //停用其他按钮
        ui->change_class->setEnabled(false);
        ui->student_data->setEnabled(false);
        ui->student_score->setEnabled(false);
        ui->history_clear->setEnabled(false);
        ui->restore->setEnabled(false);
        ui->sure->setEnabled(false);
    }
    else
    {
        ui->begin->setText("开始抽取");
        rollSound->stop();
        timer2->stop();
        disconnect(timer2, &QTimer::timeout, this, nullptr);
        for(int i=0;i<FromVector.size();i++)
        {
            qDebug()<<FromVector[i]<<NameVector[FromVector[i]-1]<<PositionVector[FromVector[i]-1]<<GenderVector[FromVector[i]-1]<<notesVector[FromVector[i]-1]<<AbbrVector[FromVector[i]-1];
        }
        qDebug()<<"FromVector.size():"<<FromVector.size();
        if(index_5)
            lastshow_2();
        else
            lastshow_1();
        //解除其他按钮
        ui->change_class->setEnabled(true);
        ui->student_data->setEnabled(true);
        ui->student_score->setEnabled(true);
        ui->history_clear->setEnabled(true);
        ui->restore->setEnabled(true);
        ui->sure->setEnabled(true);
    }
    cnt++;
}

void MainWindow::on_restore_clicked()
{
    index_1 = 0;
    index_2 = 0;
    index_3 = 0;
    index_4 = false;
    index_6 = false;
    index_5 = false;
    ui->funBox->setChecked(false);
    ui->genderBox->setCurrentIndex(0);
    ui->nameBox->setCurrentIndex(0);
    ui->idBox->setCurrentIndex(0);
    ui->positionBox->setChecked(false);
    ui->timeBox->setChecked(false);
}
void MainWindow::get_1()
{
    if(index_1 != 0 ||index_2 != 0||index_3 != 0||index_4 == true||index_6 == true)
    {
        QMessageBox questionerrorBox;
        questionerrorBox.setIcon(QMessageBox::Question);
        questionerrorBox.setWindowIcon(QIcon(":/res/logo.png"));
        questionerrorBox.setWindowTitle("提醒！");
        questionerrorBox.setText("花式点名与其他条件无法叠加，确定选择花式点名吗？");
        questionerrorBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);

        // 获取按钮并设置文本
        QList<QAbstractButton*> buttons = questionerrorBox.buttons();
        for (QAbstractButton* button : buttons)
        {
            if (button->text() == "OK")
                button->setText("确定");
            else if (button->text() == "Cancel")
                button->setText("取消");
        }
        int result = questionerrorBox.exec();
        if (result == QMessageBox::Ok)
        {
            index_1 = 0;
            index_2 = 0;
            index_3 = 0;
            index_4 = false;
            index_6 = false;
            ui->genderBox->setCurrentIndex(0);
            ui->nameBox->setCurrentIndex(0);
            ui->idBox->setCurrentIndex(0);
            ui->positionBox->setChecked(false);
            ui->timeBox->setChecked(false);
        }
        else
        {
            index_5 = false;
            ui->funBox->setChecked(false);
            get_2();
            return;
        }
    }

    //花样写法：
    FromVector = idVector;
}
void MainWindow::get_2()
{
    //依据时间选择预处理
    QString ymdhmString = ui->time_now->text();
    qDebug()<<"time_now"<<ymdhmString;
    QDate weekDate = QDate::currentDate();
    int year_now = ymdhmString.mid(2,2).toInt();
    int month_now = ymdhmString.mid(5,2).toInt();
    int day_now= ymdhmString.mid(8,2).toInt();
    int hour_now = ymdhmString.mid(11,2).toInt();
    int minute_now = ymdhmString.mid(14,2).toInt();
    int week_now = weekDate.dayOfWeek();


    qDebug()<<"时间读取"<<year_now<<month_now<<day_now<<hour_now<<minute_now<<week_now;


    for(int i=0;i<total;i++)//人数少，暴力遍历
    {
        //1.性别筛选
        if(index_1 == 1 && GenderVector[i].compare("男")!= 0)//选择男生但是该学生并非男生
            continue;
        else if(index_1 == 2 && GenderVector[i].compare("女")!= 0)//选择女生但是该学生并非女生
            continue;

        //2.学号筛选
        if(index_3 != 0)//选择数字了
        {
            if(index_3 == 1 )//存疑，下面的if不能直接用&&写在这里，会崩溃
            {
                if(idVector[i]%10 != 0)//选择0,但该学生学号不含0
                    continue;
                else
                    notesVector[i] = QString::number(idVector[i]);
            }
            else if(index_3 == 2 && !num_determine(idVector[i],1))//选择1，不考虑备注，只考虑是否含有1
                continue;
            else if(idVector[i] % (index_3 - 1)!=0 && !num_determine(idVector[i],(index_3 - 1)))//其他数字，不是倍数，也不包含
                continue;
            else
                notesVector[i] = QString::number(idVector[i]);
        }

        //3.班委筛选
        if(index_4 && PositionVector[i].compare("无")==0)//选择班委但是该学生并非班委
            continue;
        else if(index_4)//如果是班委
            notesVector[i] = "恭喜"+PositionVector[i]+"被选中！";

        //4.拼写筛选
        if(index_2 != 0)//选择姓名拼写了
        {
            notesVector[i] = "";
            bool findletter = false;
            char letter_1 = (char)index_2+64;
            char letter_2 = (char)index_2+96;
            //qDebug() <<letter_1<<letter_2;
            for (QChar letter_name : AbbrVector[i])
            {
                QString currentCharStr = QString(letter_name);   
                if (letter_name == letter_1 || letter_name == letter_2)
                {
                    findletter = true;
                    notesVector[i] += "<span style='color:red'>" + currentCharStr + "</span>";
                }
                else
                    notesVector[i] += currentCharStr;
            }

            if(!findletter)//不含有选定的字母
            {
                notesVector[i] = "";
                continue;
            }

        }

        //5.日期与时间筛选
        if(index_6)//选择依据时间,符合的话加进去
        {
            notesVector[i] = "";
            if(idVector[i] == minute_now)
            {
                for(int cnt = 0;cnt<numerators[i];cnt++)
                {
                    FromVector.push_back(idVector[i]);
                    notesVector[i] = "开始抽取时间是"+ QString::number(minute_now)+"分，学号为"+QString::number(minute_now)+"的同学被被选中！";
                }
                continue;
            }
            else if(idVector[i] == hour_now)
            {
                for(int cnt = 0;cnt<numerators[i];cnt++)
                {
                    FromVector.push_back(idVector[i]);
                    notesVector[i] = "恭喜学号为"+ QString::number(hour_now)+"的同学在"+QString::number(hour_now)+"点被选中！";
                }
                continue;
            }
            else if(idVector[i] == day_now)
            {
                for(int cnt = 0;cnt<numerators[i];cnt++)
                {
                    FromVector.push_back(idVector[i]);
                    notesVector[i] = "今天是"+ QString::number(day_now)+"号，那就选"+QString::number(day_now)+"号啦！";
                }
                continue;
            }
            else if(idVector[i] == month_now)
            {
                for(int cnt = 0;cnt<numerators[i];cnt++)
                {
                    FromVector.push_back(idVector[i]);
                    notesVector[i] = "现在是"+ QString::number(month_now)+"月哦！那就选"+ QString::number(month_now)+"号";
                }
                continue;
            }
            else if(idVector[i] == year_now)
            {
                for(int cnt = 0;cnt<numerators[i];cnt++)
                {
                    FromVector.push_back(idVector[i]);
                    notesVector[i] = QString::number(year_now)+"年，当然选"+ QString::number(year_now)+"号同学啦！";
                }
                continue;
            }
            else if(num_determine(idVector[i],week_now))
            {
                for(int cnt = 0;cnt<numerators[i];cnt++)
                    FromVector.push_back(idVector[i]);
                if(week_now < 7)
                {
                    for(int cnt = 0;cnt<numerators[i];cnt++)
                        notesVector[i] = "今天是周"+ QString::number(week_now)+"，你学号中有"+QString::number(week_now);
                }
                else
                {
                    for(int cnt = 0;cnt<numerators[i];cnt++)
                        notesVector[i] = "今天是周日,那就选7号吧！";
                }

                continue;
            }
        }
        else//不选择依据时间，直接加入
        {
            for(int cnt = 0;cnt<numerators[i];cnt++)
                FromVector.push_back(idVector[i]);
        }

    }
}
void MainWindow::get()
{
    Vector_clear();
    ui->note_show->hide();
    ui->fun_show->hide();
    ui->manual->hide();
    ui->widget_4->hide();
    index_1 = ui->genderBox->currentIndex();
    index_2 = ui->nameBox->currentIndex();
    index_3 = ui->idBox->currentIndex();
    index_4 = ui->positionBox->isChecked();
    index_5 = ui->funBox->isChecked();
    index_6 = ui->timeBox->isChecked();
    qDebug() <<"选取状态"<< index_1<<index_2<<index_3;
    qDebug() << index_4<<index_5<<index_6;

    if(index_5 == true)
        get_1();

    else
        get_2();
}

bool MainWindow::num_determine(int a,int b)//a为id,b为需要判断是否包含的数字（b<10）
{
    while(a>0)
    {
        if(b == a%10)
            return true;
        a /=10;
    }
        return false;
}

void  MainWindow::Vector_clear()
{
    notesVector.clear();
    FromVector.clear();
    for (int i = 0; i < total; i++)
    {
        notesVector.append("");
    }
}

void MainWindow::lastshow_1()
{
    if(FromVector.empty())
    {
        ui->name_show->setText("<center>请重试</center>");
        mypop(0,"错误！","没有同时满足条件的学生，请修改抽取条件后重试\n错误代码：#2.02");
        return;
    }
    qDebug()<<"lastshow()已调用";
    int randomInt = QRandomGenerator::global()->bounded(100);
    int lastid =  randomInt%FromVector.size();//随机选择
    int id = FromVector[lastid];
    qDebug()<<"FromVector.size():"<<FromVector.size()<<"lastid"<<lastid;
    QString TemporaryName = QString("<center>%1</center>").arg(NameVector[id-1]);
    ui->name_show->setText(TemporaryName);
    qDebug()<<"已获取,id:"<<id<<"姓名："<<NameVector[id-1];
    if(notesVector[id-1] != "")
    {
        ui->note_show->setText(notesVector[id-1]);
        ui->note_show->show();
        ui->note_show->raise();
    }

    ui->scorewidget->show();
    ui->addBox->setCurrentIndex(0);
    ui->subrBox->setCurrentIndex(0);
    id_checked = id;
}

void MainWindow::lastshow_2()
{
    ui->begin->setEnabled(false);//禁用按钮，进行完了再解除
    int randomInt_1 = QRandomGenerator::global()->bounded(200);
    int lastid_1 =  randomInt_1 % 10;//随机选择


    QFont font_2;
    font_2.setBold(true);
    font_2.setPointSize(40);
    ui->fun_show->setAlignment(Qt::AlignCenter);
    ui->fun_show->setWordWrap(true);
    ui->fun_show->setFont(font_2);
    ui->manual->show();
    ui->widget_4->show();
    switch(lastid_1)
    {
        case 0:
            time_delay(1000);
            ui->fun_show->setText("的同桌");
            ui->fun_show->show();
            ui->fun_show->raise();
        break;

        case 1:
            time_delay(1000);
            ui->fun_show->setText("的前桌");
            ui->fun_show->show();
            ui->fun_show->raise();
            break;

        case 2:
            time_delay(1000);
            ui->fun_show->setText("的后桌");
            ui->fun_show->show();
            ui->fun_show->raise();
            break;

        case 3:
            time_delay(1000);
            ui->fun_show->setText("你来挑一个人");
            ui->fun_show->show();
            ui->fun_show->raise();
            break;

        case 4:
            time_delay(1000);
            ui->fun_show->setText("的同桌");
            ui->fun_show->show();
            ui->fun_show->raise();
            time_delay(1000);
            font_2.setPointSize(30);
            ui->fun_show->setFont(font_2);
            ui->fun_show->setText("骗你的，是你自己!");
            break;

        case 5:
            ui->name_show->setText("<center>上一个</center>");
            ui->fun_show->setText("被选中的人");
            ui->fun_show->show();
            ui->fun_show->raise();
            time_delay(1000);
            ui->name_show->setText("<center>没错</center>");
            ui->fun_show->setText("还是你!");
            break;

        case 6:
            font_2.setPointSize(18);
            ui->fun_show->setFont(font_2);
            ui->fun_show->setText("从这位同学开始，往后依次提问");
            ui->fun_show->show();
            ui->fun_show->raise();
            break;

        case 7:
            time_delay(1000);
            ui->fun_show->setText("的前桌");
            ui->fun_show->show();
            ui->fun_show->raise();
            time_delay(1000);
            font_2.setPointSize(30);
            ui->fun_show->setFont(font_2);
            ui->fun_show->setText("骗你的，是你自己!");
            break;

        case 8:
            time_delay(1000);
            ui->fun_show->setText("的后桌");
            ui->fun_show->show();
            ui->fun_show->raise();
            time_delay(1000);
            font_2.setPointSize(30);
            ui->fun_show->setFont(font_2);
            ui->fun_show->setText("骗你的，是你自己!");
            break;

        case 9:
            time_delay(2000);
            font_2.setPointSize(25);
            ui->fun_show->setFont(font_2);
            ui->fun_show->setText("你在等什么？就是你！");
            ui->fun_show->show();
            ui->fun_show->raise();
            break;
    }
    ui->begin->setEnabled(true);
}

void MainWindow::time_delay(int duration)
{
    QEventLoop loop;
    QTimer::singleShot(duration, &loop, SLOT(quit()));
    loop.exec();
}


void MainWindow::on_add1_clicked()
{
    score_change(true,1);
}

void MainWindow::on_add2_clicked()
{
    score_change(true,2);
}
void MainWindow::on_add3_clicked()
{
    score_change(true,3);
}
void MainWindow::on_add5_clicked()
{
    score_change(true,5);
}
void MainWindow::on_sub1_clicked()
{
    score_change(false,1);
}
void MainWindow::on_sub2_clicked()
{
    score_change(false,2);
}
void MainWindow::on_sub3_clicked()
{
    score_change(false,3);
}
void MainWindow::on_sub5_clicked()
{
    score_change(false,5);
}
void MainWindow::on_other_sub_clicked()
{
    score_change(false,ui->subrBox->currentIndex());
}
void MainWindow::on_other_add_clicked()
{
    score_change(true,ui->addBox->currentIndex());
}
void MainWindow::score_change(bool a,int b)//a加减分，b分值
{
    QString sql = "SELECT score FROM "+class_mark_string+" WHERE id = "+QString::number(id_checked);
    QSqlQuery query(sql);

    int Score = 0;
    QString Scorehistory;
    if (query.next())
        Score = query.value(0).toInt();
    else
        mypop(0,"错误！","请重试\n错误代码：#2.03");

    if(a)
    {
        Score +=b;
        Scorehistory = "+" + QString("%1").arg(b);
    }
    else
    {
        Score -=b;
        Scorehistory = "-" + QString("%1").arg(b);
    }
    qDebug()<<"Scorehistory:"<<Scorehistory;
    QString updateQueryStr =
        "UPDATE "+class_mark_string+" SET score = " + QString::number(Score) + " WHERE id = "+QString::number(id_checked);
    qDebug()<<Score;
    //更改数据库历史记录
    QSqlQuery queryhistory;
    QString historysql = QString("INSERT INTO %1 (name, time, operate,gender,abbr,id,position,fun,timebox,way,score) VALUES (?,?,?,?,?,?,?,?,?,?,?)").arg(history_mark_string);
    queryhistory.prepare(historysql);
    // 添加绑定值
    queryhistory.addBindValue(NameVector[id_checked - 1]);
    queryhistory.addBindValue(ui->time_now->text());
    queryhistory.addBindValue(Scorehistory);
    queryhistory.addBindValue(index_1);
    queryhistory.addBindValue(index_2);
    queryhistory.addBindValue(index_3);
    queryhistory.addBindValue(index_4);
    queryhistory.addBindValue(index_5);
    queryhistory.addBindValue(index_6);
    queryhistory.addBindValue(1);
    queryhistory.addBindValue(QString::number(Score));
    bool execSuccess = queryhistory.exec();
    if (!execSuccess)
        mypop(0,"错误！","请重试\n错误代码：#2.04");
    else
        qDebug() << "Insertion successful.";



    //更改当前listwidget
    QSqlQuery updateQuery(updateQueryStr);
    if (!updateQuery.isActive())
        mypop(0,"错误！","请重试\n错误代码：#2.05");
    qDebug() << "score更改成功！";

    QListWidgetItem* item1 = new QListWidgetItem();
    item1->setText(ui->time_now->text());
    QBrush Brush_1(QColor(230, 230, 230));
    item1->setBackground(Brush_1);

    QListWidgetItem* item2 = new QListWidgetItem();
    QBrush Brush_2;
    if (a)
        Brush_2 = QBrush(QColor("Green"));
    else
        Brush_2 = QBrush(QColor("Red"));
    item2->setForeground(Brush_2);

    item2->setText(NameVector[id_checked - 1]+"         "+Scorehistory);
    ui->History->insertItem(0,item2);
    ui->History->insertItem(0,item1);

    //更改分数排名
    tablewidget_ranking();
}

void MainWindow::listwidget_History()
{
    QSqlQuery query;

        if (!query.exec("SELECT  way,name, time, operate FROM "+history_mark_string))
            qDebug() << "查询失败: " << query.lastError().text();
    while (query.next())
    {
        int way = query.value(0).value<int>();
        if(way == 0)
            continue;
        QString name = query.value(1).value<QString>();
        QString time = query.value(2).value<QString>();
        QString operate = query.value(3).value<QString>();

        //名字和记录
        QListWidgetItem* item2 = new QListWidgetItem();
        QBrush Brush_2;
        if (operate[0] == '-')
            Brush_2 = QBrush(QColor("red"));
        else
            Brush_2 = QBrush(QColor("Green"));
        item2->setForeground(Brush_2);

        item2->setText(name+"         "+operate);
        ui->History->insertItem(0,item2);//加在第一行，实现倒序效果

        //时间
        QListWidgetItem* item1 = new QListWidgetItem();
        item1->setText(time);
        QBrush Brush_1(QColor(230, 230, 230));
        item1->setBackground(Brush_1);
        ui->History->insertItem(0,item1);
    }
}

int MainWindow::password_verify()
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

void MainWindow::on_history_clear_clicked()
{
    mypop(2,"提醒！","建议清除前导出加减分明细表。清除后将无法查看、导出加减分明细，但不会影响学生当前总分及排名。");
    int returnvalue = password_verify();
    if(returnvalue == 0)
    {
        QSqlQuery clear_query;
        QString deleteQuery = "DELETE FROM "+history_mark_string;
        clear_query.exec(deleteQuery);
        ui->History->clear();
    }
    else if(returnvalue == 1)
    {
        mypop(0,"错误！","密码错误，请重试\n错误代码：#0.01");
    }
}



void MainWindow::tablewidget_ranking()
{
    //清空单元格
    int total = ui->ranking->rowCount();
    int columnCount = ui->ranking->columnCount();

    for (int i = total - 1; i >= 0; --i)
        ui->ranking->removeRow(i);


    for (int j = columnCount - 1; j >= 0; --j)
        ui->ranking->removeColumn(j);
    //设置表头
    ui->ranking ->setColumnCount(4);
    QFont boldFont;
    boldFont.setBold(true);
    ui->ranking->verticalHeader()->setVisible(false);
    ui->ranking->setHorizontalHeaderItem(0, new QTableWidgetItem("排名"));
    ui->ranking->horizontalHeaderItem(0)->setFont(boldFont);
    ui->ranking->setHorizontalHeaderItem(1, new QTableWidgetItem("姓名"));
    ui->ranking->horizontalHeaderItem(1)->setFont(boldFont);
    ui->ranking->setHorizontalHeaderItem(2, new QTableWidgetItem("总分"));
    ui->ranking->horizontalHeaderItem(2)->setFont(boldFont);
    ui->ranking->setHorizontalHeaderItem(3, new QTableWidgetItem("等级"));
    ui->ranking->horizontalHeaderItem(3)->setFont(boldFont);
    ui->ranking ->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // ui->ranging ->horizontalHeader()->setSectionResizeMode(0,QHeaderView::ResizeToContents);
    ui->ranking ->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //初始化
    int cntthis =1;
    int RGB_1 =255;
    int RGB_2 =0;
    int RGB_3 =255;
    struct StudentInfo
    {
        QString name;
        int id;
        int score;
    };
    QSqlQuery query("SELECT id, name, score FROM "+class_mark_string);
    QList<StudentInfo> students;
    while (query.next())
    {
        StudentInfo info;
        info.id = query.value(0).toInt();
        info.name = query.value(1).toString();
        info.score = query.value(2).toInt();
        students.append(info);
    }
    std::sort(students.begin(), students.end(), [](const StudentInfo& s1, const StudentInfo& s2)
    {
        return s1.score > s2.score;
    });

    //设置属性后放入数据
    for (const StudentInfo& student : students)
    {
        int rowtotal = ui->ranking->rowCount();
        ui->ranking->insertRow(rowtotal);
        QTableWidgetItem *itemA = new QTableWidgetItem(QString::number(cntthis));
        QTableWidgetItem *itemB = new QTableWidgetItem(student.name);
        QTableWidgetItem *itemC = new QTableWidgetItem(QString::number(student.score));
        QTableWidgetItem *itemD = new QTableWidgetItem();
        if(cntthis >=1 && cntthis<=3 && student.score >= 0)
        {
            QFont boldFont;
            boldFont.setBold(true);
            itemA->setFont(boldFont);
            itemB->setFont(boldFont);
            itemC->setFont(boldFont);
            itemD->setFont(boldFont);
        }
        if(cntthis == 1 && student.score >= 0)
            itemD->setText("王者");
        else if(cntthis >=2 && cntthis<=3 && student.score >= 0)
            itemD->setText("星耀");
        else if(cntthis >=4 && cntthis<=6 && student.score >= 0)
            itemD->setText("钻石");
        else if(cntthis >=7 && cntthis<=10 && student.score >= 0)
            itemD->setText("铂金");
        else if(cntthis >=11 && cntthis<=15 && student.score >= 0)
            itemD->setText("黄金");
        else if(cntthis >=16 && cntthis<=21 && student.score >= 0)
            itemD->setText("白银");
        else if(student.score >= 0)
            itemD->setText("青铜");
        else
            itemD->setText("废铁");

        itemA->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemB->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemC->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        itemD->setFlags(itemA->flags() & ~Qt::ItemIsEditable);//设置不可编辑
        QColor color(RGB_1, RGB_2, RGB_3);
        if(RGB_1 > 20)
            RGB_1 -=20;
        if(RGB_3 > 195)
            RGB_3 -=15;
        if(RGB_2 < 245)
            RGB_2 +=5;
        QBrush brush(color);
        itemA->setForeground(brush);
        itemB->setForeground(brush);
        itemC->setForeground(brush);
        itemD->setForeground(brush);
        if(student.name.size() > 3)
        {
            QFont font = itemB->font();
            font.setPointSize(7);
            itemB->setFont(font);
        }
        ui->ranking->setItem(rowtotal, 0, itemA);
        ui->ranking->setItem(rowtotal, 1, itemB);
        ui->ranking->setItem(rowtotal, 2, itemC);
        ui->ranking->setItem(rowtotal, 3, itemD);
        cntthis++;
    }
    QHeaderView *horizontalHeader = ui->ranking->horizontalHeader();
    // 设置禁止选中表头区域
    horizontalHeader->setSectionsClickable(false);
}

void MainWindow::manual()//设置手动选择
{
    ui->allname->clear();
    ui->allname->addItem("请选择");
    for(int i=0;i<total;i++)//人数少，暴力遍历
    {
        ui->allname->addItem(NameVector[i]);
    }
}
void MainWindow::on_sure_clicked()
{
    int index = 0;
    index = ui->allname->currentIndex();
    if(index == 0)
    {
        mypop(0,"错误！","未选择\n错误代码：#2.06");
        return;
    }
    else
    {
        int id = index;
        QString TemporaryName = QString("<center>%1</center>").arg(NameVector[id-1]);
        ui->name_show->setText(TemporaryName);
        qDebug()<<"已获取,id:"<<id<<"姓名："<<NameVector[id-1];

        ui->scorewidget->show();
        ui->addBox->setCurrentIndex(0);
        ui->subrBox->setCurrentIndex(0);
        id_checked = id;
        ui->widget_4->hide();
        ui->manual->hide();
        ui->note_show->hide();
        ui->fun_show->hide();
        ui->allname->setCurrentIndex(0);
    }
}

void MainWindow::on_student_data_clicked()
{
    this->hide();
    emit mysignaltoinformation();
    Toinformation->setGeometry(this->geometry());
    Toinformation->setFixedSize(this->width(),this->height());
    Toinformation->show();
}

void MainWindow::on_student_score_clicked()
{
    this->hide();
    emit mysignaltoscore();
    Toscore->setGeometry(this->geometry());
    Toscore->setFixedSize(this->width(),this->height());
    Toscore->show();
}

void MainWindow::mypop(int type,QString title,QString text)//自定义弹窗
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
void MainWindow::on_deception_clicked()
{
    deceptionWindow->show();
}





