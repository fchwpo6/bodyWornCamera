#include "photowin.h"

Photowin::Photowin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("照片查看界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    this->singlephoto=new SinglePhotowin();

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->back=new QPushButton("←",this->titelbox);
    this->titel=new QLabel("现场照片查看界面",this->titelbox);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addWidget(this->back);
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(2);

    this->datecontrl=new Datecontrlbox(this);

    this->contentbox=new QWidget(this);
    this->contentlayout=new QHBoxLayout(this->contentbox);
    this->contentbox->setLayout(this->contentlayout);
    this->photocontent=new QListWidget(this->contentbox);
    this->photocontent->setViewMode(QListView::IconMode);              //将链表的显示模式设置为横向
    this->photocontent->setIconSize(QSize(170,98));                   //设置视频图片的大小
    this->photocontent->setGridSize(QSize(260,145));                   //设置视频元素的网格大小
    this->photocontent->setStyleSheet("border:none");                  //去除边框
    this->photocontent->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);         //去除水平滑动条
    this->photocontent->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);           //去除竖直滑动条
    this->photocontent->setMovement(QListWidget::Static);                             //视频图片设置为静态
    this->photocontent->setResizeMode(QListWidget::Adjust);              //该部分可根据窗口大小的改变自动调整
    this->contentlayout->addWidget(this->photocontent);

    this->morebox=new QWidget(this);
    this->morelayout=new QHBoxLayout(this->morebox);
    this->morebox->setLayout(this->morelayout);
    this->setmore=new QPushButton("加载更多",this->morebox);
    this->morelayout->addStretch(1);
    this->morelayout->addWidget(this->setmore);
    this->morelayout->addStretch(1);

    this->mainlayout->addWidget(this->titelbox);
    this->mainlayout->addWidget(this->datecontrl);
    //this->mainlayout->addWidget(this->searchbox);
    this->mainlayout->addWidget(this->contentbox);
    this->mainlayout->addWidget(this->morebox);

    //引入外部样式文件
    QFile file(":/qss/setwin.qss");
    if(file.exists())                       //判断文件是否存在
    {
        file.open(QFile::ReadOnly);            //以只读的方式打开
        QString styleSheet =QLatin1String(file.readAll());        //读取文件，以字符串形式存储
        this->setStyleSheet(styleSheet);           //为当前窗口设置全局模式
        file.close();              //关闭文件
    }
    connect(this->back,SIGNAL(clicked()),this,SLOT(sendback()));
    connect(this->setmore,SIGNAL(clicked()),this,SLOT(showmore()));
    connect(this->photocontent,SIGNAL(itemDoubleClicked(QListWidgetItem *)),this,SLOT(tophoto(QListWidgetItem *)));
    connect(this->singlephoto,SIGNAL(backtophoto()),this,SLOT(singleback()));
    connect(this->datecontrl,SIGNAL(senddate(QString)),this,SLOT(searchByDate(QString)));
}

void Photowin::showphoto()
{
    Photoservice photoservice;
    Deviceservice deviceservice;
    photoservice.searchphoto(this->photolist,deviceservice.getdeviceid().toInt());
    this->photocontent->clear();
    for(int i=0;i<6;i++)
    {
        if(i==this->photolist.size())
            break;
        QString photopath=photolist.at(i)->getPhotopath()+"/"+photolist.at(i)->getPhotoname()+".png";
        qDebug()<<photopath;
        QListWidgetItem *item=new QListWidgetItem(QIcon(photopath),photolist.at(i)->getPhotoname());
        //携带其在照片链表中的下标，以便放大时可以进行快速查找
        item->setData(Qt::UserRole,i);
        this->photocontent->addItem(item);
    }
}

void Photowin::sendback()
{
    emit backtomain();
}

void Photowin::showmore()
{
    if(this->photolist.size()<=6)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("没有更多可展示的照片");
        empty.exec();
    }
    else if(this->photolist.size()==this->photocontent->count())
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("已展示全部照片");
        empty.exec();
    }
    else {
        this->photocontent->clear();
        for(int i=0;i<this->photolist.size();i++)
        {
            QString photopath=photolist.at(i)->getPhotopath()+"/"+photolist.at(i)->getPhotoname()+".png";
            qDebug()<<photopath;
            QListWidgetItem *item=new QListWidgetItem(QIcon(photopath),photolist.at(i)->getPhotoname());
            //携带其在照片链表中的下标，以便放大时可以进行快速查找
            item->setData(Qt::UserRole,i);
            this->photocontent->addItem(item);
        }
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("可下拉查看更多图片");
        empty.exec();
    }
}

void Photowin::tophoto(QListWidgetItem *item)
{
    int id=item->data(Qt::UserRole).toInt();
    this->singlephoto->setcontent(photolist.at(id)->getPhotopath()+"/"+photolist.at(id)->getPhotoname()+".png");
    this->singlephoto->show();
    this->hide();
}

void Photowin::singleback()
{
    this->show();
    this->singlephoto->hide();
}

void Photowin::searchByDate(QString date)
{
    Photoservice photoservice;
    Deviceservice deviceservice;
    photoservice.searchphotoBydate(date,this->photolist,deviceservice.getdeviceid().toInt());
    this->photocontent->clear();
    for(int i=0;i<6;i++)
    {
        if(this->photolist.size()==0)
        {
            QMessageBox empty;
            empty.setWindowTitle("提示");
            empty.setText("未查找到当天的照片");
            empty.exec();
            break;
        }
        else if(i==this->photolist.size())
            break;
        QString photopath=photolist.at(i)->getPhotopath()+"/"+photolist.at(i)->getPhotoname()+".png";
        qDebug()<<photopath;
        QListWidgetItem *item=new QListWidgetItem(QIcon(photopath),photolist.at(i)->getPhotoname());
        //携带其在照片链表中的下标，以便放大时可以进行快速查找
        item->setData(Qt::UserRole,i);
        this->photocontent->addItem(item);
    }
}
