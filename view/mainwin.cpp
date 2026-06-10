#include "mainwin.h"

Mainwin::Mainwin(QWidget *parent): QWidget(parent)
{
    this->setWindowTitle("主界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    this->decodervideo=new DecodertoYUV420P();
    this->logwin=new Loginwin();
    this->tag=0;
    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);
    this->storevideo=new Storvideo();
    this->photowin=new Photowin();
    this->videowin=new Videowin();
    this->trancewin=new Trancodewin();
    this->log=new Logwin();

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->titel=new QLabel("执法记录仪主界面",this);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(1);

    this->contentbox=new QWidget(this);
    contentlayout=new QHBoxLayout(this->contentbox);
    this->contentbox->setLayout(this->contentlayout);
    this->content=new QLabel(this);
    this->content->setPixmap(QPixmap(":/image/测试图片.png").scaled(550,308));
    this->contentlayout->addStretch(1);
    this->contentlayout->addWidget(this->content);
    this->contentlayout->addStretch(1);

    this->firstbox=new QWidget(this);
    this->firstlayout=new QHBoxLayout(this->firstbox);
    this->firstbox->setLayout(this->firstlayout);
    this->takephoto=new QPushButton("现场拍照",this->firstbox);
    this->playvideo=new QPushButton("录像回放",this->firstbox);
    this->thephoto=new QPushButton("现场图片",this->firstbox);
    this->firstlayout->addStretch(1);
    this->firstlayout->addWidget(this->takephoto);
    this->firstlayout->addWidget(this->playvideo);
    this->firstlayout->addWidget(this->thephoto);
    this->firstlayout->addStretch(1);

    this->secondbox=new QWidget(this);
    this->secondlayout=new QHBoxLayout(this->secondbox);
    this->secondbox->setLayout(this->secondlayout);
    this->taketag=new QPushButton("查看日志",this->secondbox);
    this->secondlayout->addStretch(1);
    this->secondlayout->addWidget(this->taketag);
    this->secondlayout->addStretch(1);

    this->thirdbox=new QWidget(this);
    this->thirdlayout=new QHBoxLayout(this->thirdbox);
    this->thirdbox->setLayout(this->thirdlayout);
    this->trancevideo=new QPushButton("录像转码",this->thirdbox);
    this->theset=new QPushButton("系统设置",this->thirdbox);
    this->out=new QPushButton("登    录",this->thirdbox);
    this->thirdlayout->addStretch(1);
    this->thirdlayout->addWidget(this->trancevideo);
    this->thirdlayout->addWidget(this->theset);
    this->thirdlayout->addWidget(this->out);
    this->thirdlayout->addStretch(1);

    this->mainlayout->addWidget(titelbox);
    this->mainlayout->addWidget(contentbox);
    this->mainlayout->addWidget(firstbox);
    this->mainlayout->addWidget(secondbox);
    this->mainlayout->addWidget(thirdbox);
    //引入外部样式文件
    QFile file(":/qss/setwin.qss");
    if(file.exists())                       //判断文件是否存在
    {
        file.open(QFile::ReadOnly);            //以只读的方式打开
        QString styleSheet =QLatin1String(file.readAll());        //读取文件，以字符串形式存储
        this->setStyleSheet(styleSheet);           //为当前窗口设置全局模式
        file.close();              //关闭文件
    }
    connect(this->decodervideo,SIGNAL(sendImg(QImage)),this,SLOT(updateImage(QImage)));
    connect(this->takephoto,SIGNAL(clicked()),this,SLOT(toTakephoto()));
    connect(this->playvideo,SIGNAL(clicked()),this,SLOT(toPlayvideo()));
    connect(this->thephoto,SIGNAL(clicked()),this,SLOT(toThephoto()));
    connect(this->taketag,SIGNAL(clicked()),this,SLOT(toTaketag()));
    connect(this->theset,SIGNAL(clicked()),this,SLOT(toTheset()));
    connect(this->out,SIGNAL(clicked()),this,SLOT(getOut()));
    connect(this->trancevideo,SIGNAL(clicked()),this,SLOT(toTrancevideo()));
    connect(this->logwin,SIGNAL(backtomainwin()),this,SLOT(logtomain()));
    connect(this->logwin,SIGNAL(backtomainwin(int)),this,SLOT(logtomain(int)));
    connect(this->storevideo,SIGNAL(keepvideo(QString)),this,SLOT(keepvideo(QString)));
    connect(this->storevideo,SIGNAL(head(QString)),this,SLOT(keephead(QString)));
    this->doplay();                  //开启播放线程
    this->storevideo->start();       //开启视频录制线程
    connect(this->photowin,SIGNAL(backtomain()),this,SLOT(photowinback()));
    connect(this->videowin,SIGNAL(backtomain()),this,SLOT(videowinback()));
    connect(this->trancewin,SIGNAL(backtomain()),this,SLOT(trancewinback()));
    connect(this->log,SIGNAL(backtomain()),this,SLOT(logwinback()));
}

void Mainwin::paintEvent(QPaintEvent *event)
{
    if(!this->img.isNull())
    {
        this->content->setPixmap(QPixmap::fromImage(img).scaled(550,308).scaledToWidth(this->content->width()));
    }
}

void Mainwin::taketage(int type)
{
    Deviceservice deviceservice;
    Logservice logservice;
    Userservice userservice;
    QString now=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    logservice.addlog(now,deviceservice.getdeviceid().toInt(),userservice.getusernum(),type);
}

void Mainwin::updateImage(QImage img)
{
    this->img=img;
    repaint();
}

void Mainwin::doplay()
{
    decodervideo->openVideoFile("");
    decodervideo->start();             //开启视频播放的进程
}

void Mainwin::toTakephoto()
{
    if(this->tag==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先完成登录");
        empty.exec();
        this->decodervideo->end=1;
        this->logwin->show();
        this->logwin->setdeviceid();
        this->hide();
    }
    else {
        this->takingphoto();
    }
}

void Mainwin::toPlayvideo()
{
    if(this->tag==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先完成登录");
        empty.exec();
        this->decodervideo->end=1;
        this->logwin->show();
        this->logwin->setdeviceid();
        this->hide();
    }
    else {
        this->decodervideo->end=1;
        this->videowin->showvideo();
        this->videowin->show();
        this->hide();
        this->taketage(3);
    }
}

void Mainwin::toThephoto()
{
    if(this->tag==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先完成登录");
        empty.exec();
        this->decodervideo->end=1;
        this->logwin->show();
        this->logwin->setdeviceid();
        this->hide();
    }
    else {
        this->decodervideo->end=1;
        this->photowin->showphoto();              //先更新图片信息
        this->photowin->show();
        this->hide();
        this->taketage(4);
    }
}

void Mainwin::toTaketag()
{
    if(this->tag==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先完成登录");
        empty.exec();
        this->decodervideo->end=1;
        this->logwin->show();
        this->logwin->setdeviceid();
        this->hide();
    }
    else {
        this->log->searchlog();
        this->log->show();
        this->hide();
    }
}

void Mainwin::toTrancevideo()
{
    if(this->tag==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先完成登录");
        empty.exec();
        this->decodervideo->end=1;
        this->logwin->show();
        this->logwin->setdeviceid();
        this->hide();
    }
    else {
        this->decodervideo->end=1;
        this->trancewin->showvideo();
        this->trancewin->show();
        this->hide();
        this->taketage(6);
    }
}

void Mainwin::toTheset()
{

    Deviceservice deviceservice;
    int id=QString(deviceservice.getdeviceid()).toInt();
    deviceservice.changestatusbyid(id,0);                          //更改设备的使用状态
    this->decodervideo->end=1;
    emit maintoset();
}

void Mainwin::getOut()
{
    if(this->tag==1)
    {
       int result=QMessageBox::question(nullptr,"","是否要退出登录？",QMessageBox::Yes|QMessageBox::No);
       if(result==QMessageBox::Yes)
       {
           this->taketage(5);              //日志记录
           Userservice userservice;
           userservice.changestatus();                                    //更改当前用户的登录状态
           this->decodervideo->record=0;                                  //解码同时发送图像信息到队列中
           this->decodervideo->end=1;
           this->storevideo->end=1;                                       //退出登录后自动结束录制
           this->tag=0;
           this->out->setText("登    录");
           QMessageBox empty;
           empty.setWindowTitle("提示");
           empty.setText("已自动结束录制");
           empty.exec();
           this->logwin->show();
           this->hide();
       }
   }
   else {
       this->decodervideo->end=1;
       this->logwin->show();
       this->logwin->setdeviceid();
       this->hide();
   }
}

void Mainwin::logtomain()
{
    this->decodervideo->end=0;
    this->show();
    this->logwin->hide();
}

void Mainwin::logtomain(int tag)
{
    this->decodervideo->record=1;
    this->decodervideo->end=0;
    this->show();
    this->logwin->hide();
    this->tag=tag;
    qDebug()<<"开始录制";
    this->out->setText("退    出");
    Deviceservice deviceservice;
    this->storevideo->setVideopath(deviceservice.getvideopath());
    this->storevideo->end=0;                      //改变录制线程的标志位开始录制
    QMessageBox empty;
    empty.setWindowTitle("提示");
    empty.setText("已自动开始录制");
    empty.exec();
    this->taketage(1);            //记录登录操作
}

void Mainwin::keepvideo(QString videoname)
{
    Videoservice videoservice;
    Deviceservice deviceservice;
    Userservice userservice;
    videoservice.setVideoinfo(videoname,deviceservice.getdeviceid().toInt(),deviceservice.getphotopath(),deviceservice.getvideopath(),userservice.getusernum());
}

void Mainwin::takingphoto()
{
    Deviceservice deviceservice;
    QString now=QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    QString imgpath=deviceservice.getphotopath()+"/"+now+".png";
    this->img.save(imgpath);
    Photoservice photoservice;
    Userservice userservice;
    //保存照片信息到文件中
    photoservice.setPhotoinfo(now,deviceservice.getdeviceid().toInt(),deviceservice.getphotopath(),userservice.getusernum());
    QMessageBox empty;
    empty.setWindowTitle("提示");
    empty.setText("照片已保存");
    empty.exec();
    this->taketage(2);                   //记录拍照操作
}

void Mainwin::photowinback()
{
    this->decodervideo->end=0;
    this->show();
    this->photowin->hide();
}

void Mainwin::videowinback()
{
    this->decodervideo->end=0;
    this->show();
    this->videowin->hide();
}

void Mainwin::keephead(QString now)
{
    Deviceservice devicesevice;
    QString imgpath=devicesevice.getvideopath()+"/"+now+"封面.png";
    DecodertoYUV420P::img.save(imgpath);
}

void Mainwin::trancewinback()
{
    this->decodervideo->end=0;
    this->show();
    this->trancewin->hide();
}

void Mainwin::logwinback()
{
    this->show();
    this->log->hide();
}

