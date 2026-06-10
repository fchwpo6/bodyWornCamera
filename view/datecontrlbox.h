#ifndef DATECONTRLBOX_H
#define DATECONTRLBOX_H

#include <QWidget>
#include <QCalendarWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <Qdate>
#include <QDebug>

class Datecontrlbox : public QWidget
{
    Q_OBJECT
public:
    explicit Datecontrlbox(QWidget *parent = nullptr);
private:
    QHBoxLayout *mainlayout;
    QLabel *remind;
    QCalendarWidget *datecontrl;
    QPushButton *change;
    int tag;

signals:
    void senddate(QString);                    //发送用户选择的日期给照片显示界面
public slots:
    void changeshowmodel();             //改变日期空间的显示模式
    void getdate(QDate date);                     //获取用户选择的日期
};

#endif // DATECONTRLBOX_H
