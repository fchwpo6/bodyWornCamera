#include "loginwin.h"

Loginwin::Loginwin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("登录界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->titel=new QLabel("登录界面",this->titelbox);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(1);

    this->deviceidbox=new QWidget(this);
    this->deviceidlayout=new QHBoxLayout(this->deviceidbox);
    this->deviceidbox->setLayout(this->deviceidlayout);
    this->deviceid=new QLabel("设备编号",this->deviceidbox);
    this->deviceidedit=new QLineEdit(this->deviceidbox);
    this->deviceidedit->setReadOnly(true);
    this->deviceidedit->setFixedWidth(245);
    this->deviceidlayout->addStretch(1);
    this->deviceidlayout->addWidget(this->deviceid);
    this->deviceidlayout->addWidget(this->deviceidedit);
    this->deviceidlayout->addStretch(1);

    this->useridbox=new QWidget(this);
    this->useridlayout=new QHBoxLayout(this->useridbox);
    this->useridbox->setLayout(this->useridlayout);
    this->userid=new QLabel("警员编号",this->useridbox);
    this->useridedit=new QLineEdit(this->useridbox);
    this->useridedit->setFixedWidth(245);
    this->useridlayout->addStretch(1);
    this->useridlayout->addWidget(this->userid);
    this->useridlayout->addWidget(this->useridedit);
    this->useridlayout->addStretch(1);

    this->pwdbox=new QWidget(this);
    this->pwdlayout=new QHBoxLayout(this->pwdbox);
    this->pwdbox->setLayout(this->pwdlayout);
    this->pwd=new QLabel("密    码",this->pwdbox);
    this->pwdedit=new QLineEdit(this->pwdbox);
    this->pwdedit->setFixedWidth(210);
    this->changebutton=new QToolButton(this->pwdbox);
    this->changebutton->setIcon(QIcon(":/image/密文.png"));
    pwdedit->setEchoMode(QLineEdit::Password);
    this->tag=0;
    this->pwdlayout->addStretch(1);
    this->pwdlayout->addWidget(this->pwd);
    this->pwdlayout->addWidget(this->pwdedit);
    this->pwdlayout->addWidget(this->changebutton);
    this->pwdlayout->addStretch(1);

    this->checkbox=new QWidget(this);
    this->checklayout=new QHBoxLayout(this->checkbox);
    this->checkbox->setLayout(this->checklayout);
    this->check=new QLabel("验 证 码",this->checkbox);
    this->checkedit=new QLineEdit(this->checkbox);
    this->checkedit->setFixedWidth(110);
    this->thecheck=new verify();
    this->checklayout->addStretch(1);
    this->checklayout->addWidget(this->check);
    this->checklayout->addWidget(this->checkedit);
    this->checklayout->addWidget(thecheck);
    this->checklayout->addStretch(1);

    this->buttonbox=new QWidget(this);
    this->buttonlayout=new QHBoxLayout(this->buttonbox);
    this->buttonbox->setLayout(this->buttonlayout);
    this->enter=new QPushButton("确定",this->buttonbox);
    this->cancel=new QPushButton("取消",this->buttonbox);
    this->buttonlayout->addStretch(1);
    this->buttonlayout->addWidget(this->enter);
    this->buttonlayout->addStretch(1);
    this->buttonlayout->addWidget(this->cancel);
    this->buttonlayout->addStretch(1);

    this->mainlayout->addWidget(this->titelbox);
    this->mainlayout->addWidget(this->deviceidbox);
    this->mainlayout->addWidget(this->useridbox);
    this->mainlayout->addWidget(this->pwdbox);
    this->mainlayout->addWidget(this->checkbox);
    this->mainlayout->addWidget(this->buttonbox);
    //引入外部样式文件
    QFile file(":/qss/setwin.qss");
    if(file.exists())                       //判断文件是否存在
    {
        file.open(QFile::ReadOnly);            //以只读的方式打开
        QString styleSheet =QLatin1String(file.readAll());        //读取文件，以字符串形式存储
        this->setStyleSheet(styleSheet);           //为当前窗口设置全局模式
        file.close();              //关闭文件
    }
    connect(this->cancel,SIGNAL(clicked()),this,SLOT(backtomain()));
    connect(this->enter,SIGNAL(clicked()),this,SLOT(dologin()));
    connect(this->changebutton,SIGNAL(clicked()),this,SLOT(changepwdtype()));
}

void Loginwin::setdeviceid()
{
    Deviceservice deviceservice;
    this->deviceidedit->setText(deviceservice.getdeviceid());
}

void Loginwin::clearedit()
{
    this->useridedit->clear();
    this->pwdedit->clear();
    this->checkedit->clear();
}

void Loginwin::backtomain()
{
    emit backtomainwin();
    this->thecheck->updataCode();
    this->clearedit();
}

void Loginwin::dologin()
{
    if(this->useridedit->text().isEmpty()||this->pwdedit->text().isEmpty())          //表单验证
    {
        this->checkedit->clear();
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("警员编号或密码不能为空");
        empty.exec();
        this->thecheck->updataCode();
        return;
    }
    else if(this->thecheck->getCode()!=this->checkedit->text())                      //刷新验证码
    {
        this->thecheck->updataCode();
        this->checkedit->clear();
        return;
    }
    Userservice userservice;
    int res=userservice.searchuserBynum(this->useridedit->text(),this->pwdedit->text());       //编号或密码错误
    if(res==-1||res==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("警员编号或密码错误");
        empty.exec();
        this->thecheck->updataCode();
        this->checkedit->clear();
        this->clearedit();
        return;
    }
    else                                               //登录成功
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("登录成功");
        empty.exec();
        emit backtomainwin(1);
        this->clearedit();
        this->thecheck->updataCode();
        return;
    }
}

void Loginwin::changepwdtype()
{
    if(this->tag)
    {
        pwdedit->setEchoMode(QLineEdit::Password);
        this->changebutton->setIcon(QIcon(":/image/密文.png"));
        this->tag=0;
        return;
    }
     pwdedit->setEchoMode(QLineEdit::Normal);
     this->changebutton->setIcon(QIcon(":/image/明文.png"));
     this->tag=1;
}
