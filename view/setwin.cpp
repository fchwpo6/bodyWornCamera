#include "setwin.h"
Setwin::Setwin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("设置界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    this->mainwin=new Mainwin();

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->tytlebox=new QWidget(this);
    this->tytlelayout=new QHBoxLayout(this->tytlebox);
    this->tytlebox->setLayout(this->tytlelayout);
    this->tytel=new QLabel("设置界面",this->tytlebox);
    this->tytel->setStyleSheet("font-size:25px");
    this->tytlelayout->addStretch(1);
    this->tytlelayout->addWidget(this->tytel);
    this->tytlelayout->addStretch(1);

    this->idbox=new QWidget(this);
    this->idlayout=new QHBoxLayout(this->idbox);
    this->idbox->setLayout(this->idlayout);
    this->deviceid=new QLabel("设备编号",this->idbox);
    this->deviceselect=new QComboBox(this->idbox);
    this->deviceselect->setFixedWidth(192);
    //初始化用户表和设备表
    Deviceservice deviceservie;
    deviceservie.getdeviceinfo(this->devicelist);
    int id=QString(deviceservie.getdeviceid()).toInt();
    deviceservie.changestatusbyid(id,0);                          //更改设备的使用状态
    Userservice userservice;
    userservice.changestatus();
    this->deviceselect->setCurrentText(QString::number(this->devicelist.at(0)->getDeviceid()));
    for(int i=0;i<this->devicelist.size();i++)
    {
        this->deviceselect->addItem(QString::number(this->devicelist.at(i)->getDeviceid()));
    }
    this->idlayout->addStretch(1);
    this->idlayout->addWidget(this->deviceid);
    this->idlayout->addWidget(this->deviceselect);
    this->idlayout->addStretch(1);

    this->memorybox=new QWidget(this);
    this->memorylayout=new QHBoxLayout(this->memorybox);
    this->memorybox->setLayout(this->memorylayout);
    this->memory=new QLabel("内存空间",this->memorybox);
    this->memoryedit=new QLineEdit(this->memorybox);
    this->memoryedit->setReadOnly(true);
    this->memoryedit->setFixedWidth(192);
    this->memoryedit->setText(QString::number(this->devicelist.at(0)->getMemory()));
    this->memorylayout->addStretch(1);
    this->memorylayout->addWidget(this->memory);
    this->memorylayout->addWidget(this->memoryedit);
    this->memorylayout->addStretch(1);

    this->remainbox=new QWidget(this);
    this->remainlayout=new QHBoxLayout(this->remainbox);
    this->remainbox->setLayout(this->remainlayout);
    this->remain=new QLabel("剩余内存",this->remainbox);
    this->remainedit=new QLineEdit(this->remainbox);
    this->remainedit->setReadOnly(true);
    this->remainedit->setFixedWidth(192);
    this->remainedit->setText(QString::number(this->devicelist.at(0)->getRemain()));
    this->remainlayout->addStretch(1);
    this->remainlayout->addWidget(this->remain);
    this->remainlayout->addWidget(this->remainedit);
    this->remainlayout->addStretch(1);

    this->videobox=new QWidget(this);
    this->videolaylout=new QHBoxLayout(this->videobox);
    this->videobox->setLayout(this->videolaylout);
    this->videopath=new QLabel("录像存储",this->videobox);
    this->videoedit=new QLineEdit(this->videobox);
    this->videoedit->setStyleSheet("QLineEdit{width:100px;}");
    this->videoedit->setReadOnly(true);
    this->videoedit->setText(this->devicelist.at(0)->getVideopath());
    this->videobutton=new QPushButton("■",this->videobox);
    this->videobutton->setFixedSize(50,30);
    this->videolaylout->addStretch(1);
    this->videolaylout->addWidget(this->videopath);
    this->videolaylout->addWidget(this->videoedit);
    this->videolaylout->addWidget(this->videobutton);
    this->videolaylout->addStretch(1);

    this->photobox=new QWidget(this);
    this->photolayout=new QHBoxLayout(this->photobox);
    this->photobox->setLayout(this->photolayout);
    this->photopath=new QLabel("图片存储",this->photobox);
    this->photoedit=new QLineEdit(this->photobox);
    this->photoedit->setStyleSheet("QLineEdit{width:100px;}");
    this->photoedit->setReadOnly(true);
    this->photoedit->setText(this->devicelist.at(0)->getPhotopath());
    this->photobutton=new QPushButton("■",this->photobox);
    this->photobutton->setFixedSize(50,30);
    this->photolayout->addStretch(1);
    this->photolayout->addWidget(this->photopath);
    this->photolayout->addWidget(this->photoedit);
    this->photolayout->addWidget(this->photobutton);
    this->photolayout->addStretch(1);

    this->resultbox=new QWidget(this);
    this->resultlayout=new QHBoxLayout(this->resultbox);
    this->resultbox->setLayout(this->resultlayout);
    this->result=new QLabel("设置中",this->resultbox);
    this->resultlayout->addStretch(1);
    this->resultlayout->addWidget(this->result);
    this->resultlayout->addStretch(1);

    this->buttonbox=new QWidget(this);
    this->buttonlaylout=new QHBoxLayout(this->buttonbox);
    this->buttonbox->setLayout(this->buttonlaylout);
    this->enter=new QPushButton("确定",this->buttonbox);
    this->cancle=new QPushButton("取消",this->buttonbox);
    this->buttonlaylout->addStretch(1);
    this->buttonlaylout->addWidget(this->enter);
    this->buttonlaylout->addStretch(1);
    this->buttonlaylout->addWidget(this->cancle);
    this->buttonlaylout->addStretch(1);

    this->mainlayout->addWidget(this->tytlebox);
    this->mainlayout->addWidget(this->idbox);
    this->mainlayout->addWidget(this->memorybox);
    this->mainlayout->addWidget(this->remainbox);
    this->mainlayout->addWidget(this->videobox);
    this->mainlayout->addWidget(this->photobox);
    this->mainlayout->addWidget(this->resultbox);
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
    connect(this->view.item1,SIGNAL(over()),this,SLOT(viewtosetwin()));
    connect(this->videobutton,SIGNAL(clicked()),this,SLOT(setvideopath()));
    connect(this->photobutton,SIGNAL(clicked()),this,SLOT(setphotopath()));
    connect(this->enter,SIGNAL(clicked()),this,SLOT(set()));
    connect(this->deviceselect,SIGNAL(currentIndexChanged(int)),this,SLOT(selectdevice(int)));
    connect(this->cancle,SIGNAL(clicked()),this,SLOT(giveup()));
    connect(this->mainwin,SIGNAL(maintoset()),this,SLOT(backtoset()));
}

void Setwin::viewtosetwin()
{
    this->view.hide();
    this->show();
}

void Setwin::setvideopath()
{
    QString filePath = QFileDialog::getExistingDirectory(nullptr,"选择录像存储路径");
      if (!filePath.isEmpty()) {
         this->videoedit->setText(filePath);
          this->result->setText("检测中");
          this->videosize=static_cast<float>(this->calculateTotalSize(filePath))/(1024.0*1024.0*1024.0);
          this->theremain=static_cast<float>(this->memoryedit->text().toInt())-this->videosize;
          QString str=QString::number(this->theremain,'f',2);
          this->remainedit->setText(str+"G");
          this->result->setText("视频路径设置已完成");
      }
}

void Setwin::setphotopath()
{
    QString filePath = QFileDialog::getExistingDirectory(nullptr,"选择照片存储路径");
      if (!filePath.isEmpty()) {
          this->photoedit->setText(filePath);
          this->result->setText("检测中");
          this->photosize=static_cast<float>(this->calculateTotalSize(filePath))/(1024.0*1024.0*1024.0);
          this->theremain=static_cast<float>(this->memoryedit->text().toInt())-this->videosize-this->photosize;
          QString str=QString::number(this->theremain,'f',2);
          this->remainedit->setText(str+"G");
          this->result->setText("已完成");
      }
}

void Setwin::set()
{
    Deviceservice deviceservie;
    QString str=QString::number(this->theremain,'f',2);
    int res=deviceservie.setall(this->memoryedit->text().toInt(),this->videoedit->text(),this->photoedit->text(),this->deviceselect->currentText().toInt(),str.toFloat());
    if(res==-1)
    {
        QMessageBox empty;
        empty.setWindowTitle("提示");
        empty.setText("内存/视频路径/图片路径不能为空");
        empty.exec();
        return;
    }
    QMessageBox success;
    success.setWindowTitle("提示");
    success.setText("设置成功");
    success.exec();
    deviceservie.changestatusbyid(this->deviceselect->currentText().toInt(),1);                //修改设备的使用状态
    this->mainwin->show();
    this->hide();
    this->mainwin->decodervideo->end=0;
}

void Setwin::selectdevice(int num)
{
    this->memoryedit->setText(QString::number(this->devicelist.at(num)->getMemory()));
    this->remainedit->setText(QString::number(this->devicelist.at(num)->getRemain()));
    this->videoedit->setText(this->devicelist.at(num)->getVideopath());
    this->photoedit->setText(this->devicelist.at(num)->getPhotopath());
}

void Setwin::giveup()
{
    this->deviceselect->setCurrentText(QString::number(this->devicelist.at(0)->getDeviceid()));
    this->memoryedit->setText(QString::number(this->devicelist.at(0)->getMemory()));
    this->remainedit->clear();
    this->videoedit->clear();
    this->photoedit->clear();
}

void Setwin::backtoset()
{
    this->mainwin->hide();
    this->show();
}
qint64 Setwin::calculateTotalSize(QString& folderPath)
{
    qint64 totalSize = 0;
    QDir dir(folderPath);
    QStringList fileNames = dir.entryList(QDir::Files | QDir::Hidden | QDir::NoSymLinks);
    for (const QString& fileName : fileNames) {
        QString filePath = dir.absoluteFilePath(fileName);
        QFileInfo fileInfo(filePath);
        totalSize += fileInfo.size();
    }
    QStringList subDirNames = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString& subDirName : subDirNames) {
        QString subDirPath = dir.absoluteFilePath(subDirName);
        totalSize += calculateTotalSize(subDirPath);
    }
    return totalSize;
}
