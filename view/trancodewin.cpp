#include "trancodewin.h"

Trancodewin::Trancodewin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("转码界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    this->video=new Video(-1,"","");
    this->trance1=new tranceCode();
    this->trance2=new tranceCode();
    this->item=new QListWidgetItem();

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->titel=new QLabel("转码界面",this->titelbox);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(1);

    this->date=new Datecontrlbox(this);

    this->content=new QListWidget(this);
    this->content->setViewMode(QListView::IconMode);              //将链表的显示模式设置为横向
    this->content->setIconSize(QSize(170,98));                   //设置视频图片的大小
    this->content->setGridSize(QSize(260,145));                   //设置视频元素的网格大小
    this->content->setStyleSheet("border:none");                  //去除边框
    this->content->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);         //去除水平滑动条
    this->content->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);           //去除竖直滑动条
    this->content->setMovement(QListWidget::Static);                             //视频图片设置为静态
    this->content->setResizeMode(QListWidget::Adjust);              //该部分可根据窗口大小的改变自动调整
    this->content->setSelectionMode(QAbstractItemView::MultiSelection);

    this->trancetypebox=new QWidget(this);
    this->trancetypelayout=new QHBoxLayout(this->trancetypebox);
    this->trancetypebox->setLayout(this->trancetypelayout);
    this->trancetype=new QLabel("转码格式：",this->trancetypebox);
    this->type=new QComboBox(this->trancetypebox);
    this->type->setCurrentText("MP4");
    this->filetype=".mp4";
    this->type->addItem("MP4");
    this->type->addItem("AVI");
    this->type->addItem("MKV");
    this->type->addItem("WMV");
    this->type->addItem("MOV");
    this->type->setFixedWidth(250);
    this->trancetypelayout->addStretch(1);
    this->trancetypelayout->addWidget(this->trancetype);
    this->trancetypelayout->addWidget(this->type);
    this->trancetypelayout->addStretch(1);

    this->trancepathbox=new QWidget(this);
    this->trancepathlayout=new QHBoxLayout(this->trancepathbox);
    this->trancepathbox->setLayout(this->trancepathlayout);
    this->trancepath=new QLabel("路径存储：",this->trancepathbox);
    this->trancepathedit=new QLineEdit(this->trancepathbox);
    this->trancepathedit->setReadOnly(true);
    this->trancepathbutton=new QPushButton("■",this->trancepathbox);
    this->trancepathbutton->setFixedSize(50,30);
    this->trancepathlayout->addStretch(1);
    this->trancepathlayout->addWidget(this->trancepath);
    this->trancepathlayout->addWidget(this->trancepathedit);
    this->trancepathlayout->addWidget(this->trancepathbutton);
    this->trancepathlayout->addStretch(1);

    this->schedulebox=new QWidget(this);
    this->schedulelayout=new QHBoxLayout(this->schedulebox);
    this->schedulebox->setLayout(this->schedulelayout);
    this->schedule=new QProgressBar(this);
    schedule->setStyleSheet("QProgressBar::chunk { background-color: blue; }");
    this->schedule->setRange(0,100);
    this->schedulelayout->addWidget(this->schedule);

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
    this->mainlayout->addWidget(this->date);
    this->mainlayout->addWidget(this->content);
    this->mainlayout->addWidget(this->trancetypebox);
    this->mainlayout->addWidget(this->trancepathbox);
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
    connect(this->cancel,SIGNAL(clicked()),this,SLOT(back()));
    connect(this->content,SIGNAL(itemClicked(QListWidgetItem *)),this,SLOT(setvideo(QListWidgetItem *)));
    connect(this->trancepathbutton,SIGNAL(clicked()),this,SLOT(setvideopath()));
    connect(this->enter,SIGNAL(clicked()),this,SLOT(trancecode()));
    connect(this->type,SIGNAL(currentIndexChanged(int)),this,SLOT(settype(int)));
    connect(this->trance1,SIGNAL(currentcount(int)),this,SLOT(updateschedule(int)));
    connect(this->date,SIGNAL(senddate(QString)),this,SLOT(searchvideobydate(QString)));
}

void Trancodewin::showvideo()
{
    Deviceservice deviceservice;
    Videoservice videoservice;
    videoservice.searchvideo(this->videolist,deviceservice.getdeviceid().toInt());
    this->content->clear();
    for(int i=0;i<this->videolist.size();i++)
    {
        QString videocoverpath=videolist.at(i)->getVideopath()+"/"+videolist.at(i)->getVideoname()+"封面.png";
        QListWidgetItem *item=new QListWidgetItem(QIcon(videocoverpath),videolist.at(i)->getVideoname());
        item->setData(Qt::UserRole,i);
        this->content->addItem(item);
    }
}

void Trancodewin::back()
{
    emit backtomain();
    this->type->setCurrentText("MP4");
    this->trancepathedit->clear();
    this->videopath.clear();
    this->video->setId(-1);
}

void Trancodewin::setvideo(QListWidgetItem *item)
{
    this->video=this->videolist.at(item->data(Qt::UserRole).toInt());
    this->item=item;
}

void Trancodewin::setvideopath()
{
    QString filePath = QFileDialog::getExistingDirectory(nullptr,"选择文件存储路径");
      if (!filePath.isEmpty()) {
            this->videopath=filePath;
            this->trancepathedit->setText(filePath);
      }
}

void Trancodewin::trancecode()
{
    if(this->video->getId()==-1)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("请先选择要转码的视频");
        empty.exec();
        return;
    }
    else if(this->videopath.isEmpty())
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("视频存储路径不能为空");
        empty.exec();
        return;
    }
    else
    {
        this->trance2->openVideo(this->video->getVideopath()+"/"+this->video->getVideoname()+".h264");
        this->totalcount=this->trance2->getcount();
        this->trance1->openVideo(this->video->getVideopath()+"/"+this->video->getVideoname()+".h264");
        this->trance1->tranceCodeToFile(this->videopath+"/"+this->video->getVideoname()+filetype);
    }
}
void Trancodewin::settype(int num)
{
    switch(num)
    {
    case 0:
        this->filetype=".mp4";
        break;
    case 1:
        this->filetype=".avi";
        break;
    case 2:
        this->filetype=".mkv";
        break;
    case 3:
        this->filetype=".wmv";
        break;
    case 4:
        this->filetype=".mov";
        break;
    }
}

void Trancodewin::updateschedule(int count)
{
    double data=count/this->totalcount*100;
    this->schedule->setValue(data);
    if(this->schedule->value()==100)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("视频转码完成");
        empty.exec();
        this->type->setCurrentText("MP4");
        this->trancepathedit->clear();
        this->videopath.clear();
        this->item->setSelected(false);
        this->video->setId(-1);
        this->schedule->setValue(0);
    }
}

void Trancodewin::searchvideobydate(QString( date))
{
    Videoservice videoservice;
    Deviceservice deviceservice;
    videoservice.searchvideoBydate(date,this->videolist,deviceservice.getdeviceid().toInt());
    this->content->clear();
    if(this->videolist.size()==0)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("未查找到当天的录像");
        empty.exec();
        return;
    }
    for(int i=0;i<this->videolist.size();i++)
    {
        QString videocoverpath=videolist.at(i)->getVideopath()+"/"+videolist.at(i)->getVideoname()+"封面.png";
        QListWidgetItem *item=new QListWidgetItem(QIcon(videocoverpath),videolist.at(i)->getVideoname());
        item->setData(Qt::UserRole,i);
        this->content->addItem(item);
    }
}
