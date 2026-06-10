#ifndef LOGINWIN_H
#define LOGINWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QMessageBox>
#include <QFile>
#include "verify.h"
#include "service/userservice.h"
#include "service/deviceservice.h"
#include <QToolButton>

class Loginwin : public QWidget
{
    Q_OBJECT
public:
    explicit Loginwin(QWidget *parent = nullptr);
    void setdeviceid();
    void clearedit();
private:
    QLabel *titel,*deviceid,*userid,*pwd,*check;
    QLineEdit *deviceidedit,*useridedit,*pwdedit,*checkedit;
    QPushButton *enter,*cancel;
    QWidget *titelbox,*deviceidbox,*useridbox,*pwdbox,*checkbox,*buttonbox;
    QVBoxLayout *mainlayout;
    QHBoxLayout *titellayout,*deviceidlayout,*useridlayout,*pwdlayout,*checklayout,*buttonlayout;
    verify *thecheck;
    QToolButton *changebutton;
    int tag;            //显示模式  0-密文  1-明文

signals:
    void backtomainwin();            //点击取消返回主界面
    void backtomainwin(int);         //登录成功时发此信号
public slots:
    void backtomain();            //点击取消返回到主界面
    void dologin();               //登录函数
    void changepwdtype();          //改变密码输入的回显方式
};

#endif // LOGINWIN_H
