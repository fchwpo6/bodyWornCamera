#include "Videowin.h"

Videowin::Videowin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("照片查看界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    this->playwin=new Playwin();
    this->video=new Video(-1,"","");

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->titel=new QLabel("录像选择界面",this->titelbox);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(1);

    this->datebox=new Datecontrlbox(this);

    this->content=new QListWidget(this);
    this->content->setViewMode(QListView::IconMode);              //将链表的显示模式设置为横向
    this->content->setIconSize(QSize(170,98));                   //设置视频图片的大小
    this->content->setGridSize(QSize(260,145));                   //设置视频元素的网格大小
    this->content->setStyleSheet("border:none");                  //去除边框
    this->content->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);         //去除水平滑动条
    this->content->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);           //去除竖直滑动条
    this->content->setMovement(QListWidget::Static);                             //视频图片设置为静态
    this->content->setResizeMode(QListWidget::Adjust);              //该部分可根据窗口大小的改变自动调整

    this->pagebox=new QWidget(this);
    this->pagelayout=new QHBoxLayout(this->pagebox);
    this->pagebox->setLayout(this->pagelayout);
    this->last=new QPushButton("上一页",this->pagebox);
    this->thepage=new QLabel("0/0",this->pagebox);
    this->next=new QPushButton("下一页",this->pagebox);
    this->pagelayout->addStretch(1);
    this->pagelayout->addWidget(this->last);
    this->pagelayout->addWidget(this->thepage);
    this->pagelayout->addWidget(this->next);
    this->pagelayout->addStretch(1);

    this->buttonbox=new QWidget(this);
    this->buttonlayout=new QHBoxLayout(this->buttonbox);
    this->buttonbox->setLayout(this->buttonlayout);
    this->enter=new QPushButton("确  定",this->buttonbox);
    this->cancel=new QPushButton("取消",this->buttonbox);
    this->buttonlayout->addStretch(1);
    this->buttonlayout->addWidget(this->enter);
    this->buttonlayout->addStretch(1);
    this->buttonlayout->addWidget(this->cancel);
    this->buttonlayout->addStretch(1);

    this->mainlayout->addWidget(this->titelbox);
    this->mainlayout->addWidget(this->datebox);
    this->mainlayout->addWidget(this->content);
    this->mainlayout->addWidget(this->pagebox);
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
    connect(this->last,SIGNAL(clicked()),this,SLOT(lastpage()));
    connect(this->next,SIGNAL(clicked()),this,SLOT(nextpage()));
    connect(this->cancel,SIGNAL(clicked()),this,SLOT(back()));
    connect(this->datebox,SIGNAL(senddate(QString)),this,SLOT(searchByDate(QString)));
    connect(this->content,SIGNAL(itemClicked(QListWidgetItem *)),this,SLOT(setvideo(QListWidgetItem *)));
    connect(this->enter,SIGNAL(clicked()),this,SLOT(toplaywin()));
    connect(this->playwin,SIGNAL(backtovideowin()),this,SLOT(playwinback()));
}

void Videowin::showvideo()
{
    Deviceservice deviceservice;
    Videoservice videoservice;
    videoservice.searchvideo(this->videolist,deviceservice.getdeviceid().toInt());
    this->maxpage=this->videolist.size()%4>0?this->videolist.size()/4+1:this->videolist.size()/4;
    if(this->videolist.size()==0)
    {
        this->currentpage=0;
    }
    else {
        this->currentpage=1;
    }
    this->content->clear();
    for(int i=0;i<4;i++)
    {
        if(i==this->videolist.size())
            break;
        QString videocoverpath=videolist.at(i)->getVideopath()+"/"+videolist.at(i)->getVideoname()+"封面.png";
        QListWidgetItem *item=new QListWidgetItem(QIcon(videocoverpath),videolist.at(i)->getVideoname());
        item->setData(Qt::UserRole,i);
        this->content->addItem(item);
    }
    this->thepage->setText(QString::number(this->currentpage)+"/"+QString::number(this->maxpage));
}

void Videowin::nextpage()
{
    if(this->currentpage==this->maxpage)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("已经是最后一页了");
        empty.exec();
    }
    else {
        this->content->clear();
        for(int i=this->currentpage*4;i<this->currentpage*4+4;i++)
        {
            if(i==this->videolist.size())
                break;
            QString videocoverpath=videolist.at(i)->getVideopath()+"/"+videolist.at(i)->getVideoname()+"封面.png";
            QListWidgetItem *item=new QListWidgetItem(QIcon(videocoverpath),videolist.at(i)->getVideoname());
            item->setData(Qt::UserRole,i);
            this->content->addItem(item);
        }
        this->currentpage++;
        this->thepage->setText(QString::number(this->currentpage)+"/"+QString::number(this->maxpage));
    }
}

void Videowin::lastpage()
{
    if(this->currentpage==1)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("已经是第一页了");
        empty.exec();
    }
    else{
        this->content->clear();
        for(int i=(this->currentpage-2)*4;i<(this->currentpage-2)*4+4;i++)
        {
            if(i==this->videolist.size())
                break;
            QString videocoverpath=videolist.at(i)->getVideopath()+"/"+videolist.at(i)->getVideoname()+"封面.png";
            QListWidgetItem *item=new QListWidgetItem(QIcon(videocoverpath),videolist.at(i)->getVideoname());
            item->setData(Qt::UserRole,i);
            this->content->addItem(item);
        }
        this->currentpage--;
        this->thepage->setText(QString::number(this->currentpage)+"/"+QString::number(this->maxpage));
    }
}

void Videowin::back()
{
    emit backtomain();
    this->content->clear();
    this->videolist.clear();
}

void Videowin::searchByDate(QString date)
{
    Videoservice videoservice;
    Deviceservice deviceservice;
    videoservice.searchvideoBydate(date,this->videolist,deviceservice.getdeviceid().toInt());
    this->content->clear();
    for(int i=0;i<4;i++)
    {
        if(this->videolist.size()==0)
        {
            QMessageBox empty;
            empty.setWindowTitle("提示");
            empty.setText("未查找到当天的录像");
            empty.exec();
            break;
        }
        else if(i==this->videolist.size())
            break;
        QString videocoverpath=videolist.at(i)->getVideopath()+"/"+videolist.at(i)->getVideoname()+"封面.png";
        QListWidgetItem *item=new QListWidgetItem(QIcon(videocoverpath),videolist.at(i)->getVideoname());
        item->setData(Qt::UserRole,i);
        this->content->addItem(item);
    }
    this->currentpage=1;
    this->thepage->setText(QString::number(this->currentpage)+"/"+QString::number(this->maxpage));
}

void Videowin::setvideo(QListWidgetItem *item)
{
    this->video=this->videolist.at(item->data(Qt::UserRole).toInt());
}

void Videowin::toplaywin()
{
    if(this->video->getId()==-1)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先选择要播放的录像");
        empty.exec();
        return;
    }
    else {
        this->playwin->video=this->video;
        this->playwin->videolist=this->videolist;
        this->playwin->clearcontent();
        this->playwin->content->setPixmap(QPixmap(this->video->getVideopath()+"/"+this->video->getVideoname()+"封面.png").scaled(550,308));
        this->playwin->doplay(this->video->getVideopath()+"/"+this->video->getVideoname()+".h264");
        this->playwin->decordervideo2->openVideoFile(this->video->getVideopath()+"/"+this->video->getVideoname()+".h264");
        this->playwin->totalcount=this->playwin->decordervideo2->getcount();
        this->playwin->show();
        this->hide();
    }
}

void Videowin::playwinback()
{
    this->video->setId(-1);               //将当前要播放的视频设置回未选中状态
    this->playwin->hide();
    this->show();
}
