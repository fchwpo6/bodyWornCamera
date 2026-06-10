#include "playwin.h"

Playwin::Playwin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("录像回放界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    this->decordervideo=new DecorderVideoToRGB32();
    this->decordervideo2=new DecorderVideoToRGB32();
    this->video=new Video(-1,"","");

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->titel=new QLabel("录像回放界面",this->titelbox);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(1);

    this->backbox=new QWidget(this);
    this->backlayout=new QHBoxLayout(this->backbox);
    this->backbox->setLayout(this->backlayout);
    this->back=new QPushButton("←",this->backbox);
    this->backlayout->addWidget(this->back);
    this->backlayout->addStretch(3);

    this->contentbox=new QWidget(this);
    this->contentlayout=new QHBoxLayout(this->contentbox);
    this->contentbox->setLayout(this->contentlayout);
    this->content=new QLabel(this->contentbox);
    this->content->setPixmap(QPixmap(":/image/测试图片.png").scaled(550,308));
    this->contentlayout->addStretch(1);
    this->contentlayout->addWidget(this->content);
    this->contentlayout->addStretch(1);

    this->schedulebox=new QWidget(this);
    this->schedulelayout=new QHBoxLayout(this->schedulebox);
    this->schedulebox->setLayout(this->schedulelayout);
    this->schedule=new QProgressBar(this);
    this->schedule->setRange(0,100);
    schedule->setStyleSheet("QProgressBar::chunk { background-color: blue; }");
    this->schedulelayout->addWidget(this->schedule);


    this->buttonbox=new QWidget(this);
    this->buttonlayout=new QHBoxLayout(this->buttonbox);
    this->buttonbox->setLayout(this->buttonlayout);
    this->play=new QPushButton("▶",this->buttonbox);
    this->last=new QPushButton("▎◀",this->buttonbox);
    this->next=new QPushButton("▶▎",this->buttonbox);
    this->speed=new QComboBox(this->buttonbox);
    this->speed->setCurrentText("1倍速");
    this->speed->addItem("1倍速");
    this->speed->addItem("1.5倍速");
    this->speed->addItem("2倍速");
    this->getphoto=new QPushButton("✄",this->buttonbox);
    this->buttonlayout->addWidget(this->play);
    this->buttonlayout->addWidget(this->last);
    this->buttonlayout->addWidget(this->next);
    this->buttonlayout->addStretch(1);
    this->buttonlayout->addWidget(this->speed);
    this->buttonlayout->addWidget(this->getphoto);

    this->mainlayout->addWidget(this->titelbox);
    this->mainlayout->addWidget(this->backbox);
    this->mainlayout->addWidget(this->contentbox);
    this->mainlayout->addWidget(this->schedulebox);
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
    connect(this->back,SIGNAL(clicked()),this,SLOT(backtovideo()));
    connect(this->play,SIGNAL(clicked()),this,SLOT(playandstop()));
    connect(this->decordervideo,SIGNAL(sendImg(QImage)),this,SLOT(updateImage(QImage)));
    connect(this->decordervideo,SIGNAL(currentcount(int)),this,SLOT(updateschedule(int)));
    connect(this->last,SIGNAL(clicked()),this,SLOT(lastvideo()));
    connect(this->next,SIGNAL(clicked()),this,SLOT(nextvideo()));
    connect(this->speed,SIGNAL(currentIndexChanged(int)),this,SLOT(changespeed(int)));
    connect(this->getphoto,SIGNAL(clicked()),this,SLOT(takingphoto()));
}

void Playwin::backtovideo()
{
    this->play->setText("▶");
    this->schedule->setValue(0);
    this->decordervideo->changestatus(1);
    this->decordervideo->end=1;                               //播放中途退出即结束该线程
    this->decordervideo->wait();
    this->img=emptyimg;
    emit backtovideowin();
}

void Playwin::playandstop()
{
    if(this->play->text()=="▶")
    {
        if(this->schedule->value()==0)
        {
            this->doplay(this->video->getVideopath()+"/"+this->video->getVideoname()+".h264");         //播放完成后可以进行重播
        }
        this->decordervideo->changestatus(0);
        this->play->setText("▎▎");
    }
    else {
        this->decordervideo->changestatus(1);
        this->play->setText("▶");
    }
}
void Playwin::paintEvent(QPaintEvent *event)
{
    if(!this->img.isNull())
        this->content->setPixmap(QPixmap::fromImage(img).scaled(550,308).scaledToWidth(this->content->width()));
}

void Playwin::doplay(QString videopath)
{
    this->decordervideo->openVideoFile(videopath);
    this->decordervideo->end=0;                  //开启线程
    this->decordervideo->start();
}

void Playwin::clearcontent()
{
    QPixmap blankPixmap;
    this->content->setPixmap(blankPixmap);
}
void Playwin::updateImage(QImage img)
{
    this->content->setPixmap(QPixmap::fromImage(img).scaled(550,308));
    this->img=img;
    repaint();
}

void Playwin::updateschedule(int count)
{
    qDebug()<<"-----------------------"<<count<<"---------------"<<this->totalcount;
    double data=count/this->totalcount*100;
    qDebug()<<"-----------------------"<<data;
    this->schedule->setValue(data);
    if(this->schedule->value()==99)
    {
        this->decordervideo->end=1;
        this->decordervideo->wait();
        this->schedule->setValue(0);
        this->play->setText("▶");
        this->img=emptyimg;
        this->content->setPixmap(QPixmap(this->video->getVideopath()+"/"+this->video->getVideoname()+"封面.png").scaled(550,308));
    }
}

void Playwin::lastvideo()
{
    if(this->video->getId()==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("已经是第一个视频了");
        empty.exec();
        return;
    }
    this->decordervideo->end=1;
    this->decordervideo->wait();
    this->video=this->videolist.at(this->video->getId()-1);
    this->img=emptyimg;
    this->schedule->setValue(0);
    this->content->setPixmap(QPixmap(this->video->getVideopath()+"/"+this->video->getVideoname()+"封面.png").scaled(550,308));
    this->play->setText("▶");
}

void Playwin::nextvideo()
{
    if(this->video->getId()==this->videolist.back()->getId())
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("已经是最后一个视频了");
        empty.exec();
        return;
    }
    this->decordervideo->end=1;
    this->decordervideo->wait();
    this->video=this->videolist.at(this->video->getId()+1);
    this->img=emptyimg;
    this->schedule->setValue(0);
    this->content->setPixmap(QPixmap(this->video->getVideopath()+"/"+this->video->getVideoname()+"封面.png").scaled(550,308));
    this->play->setText("▶");
}

void Playwin::changespeed(int speed)
{
    switch(speed)
    {
    case 0:this->decordervideo->setSpeed(1);
        break;
    case 1:this->decordervideo->setSpeed(2);
        break;
    case 2:this->decordervideo->setSpeed(3);
        break;
    }
}
void Playwin::takingphoto()
{
    Deviceservice deviceservice;
    QString now=QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    QString imgpath=deviceservice.getphotopath()+"/"+now+".png";
    if(!this->img.isNull())
    {
        this->img.save(imgpath);
        Photoservice photoservice;
        Userservice userservice;
        //保存照片信息到文件中
        photoservice.setPhotoinfo(now,deviceservice.getdeviceid().toInt(),deviceservice.getphotopath(),userservice.getusernum());
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("照片已保存");
        empty.exec();
    }
    else {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("该状态不可截图");
        empty.exec();
    }
}


