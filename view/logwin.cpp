#include "logwin.h"

Logwin::Logwin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("操作日志界面");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->titelbox=new QWidget(this);
    this->titellayout=new QHBoxLayout(this->titelbox);
    this->titelbox->setLayout(this->titellayout);
    this->titel=new QLabel("操作日志界面",this->titelbox);
    this->titel->setStyleSheet("font-size:25px");
    this->titellayout->addStretch(1);
    this->titellayout->addWidget(this->titel);
    this->titellayout->addStretch(1);

    //表格
    this->table=new QTableWidget(this);
    this->table->setWindowTitle("日志信息");
    QStringList headers;
    headers<<"时间"<<"设备编号"<<"警员编号"<<"操作类型";
    this->table->setColumnCount(headers.count());                                                   //设置表头的个数
    this->table->setRowCount(10);
    this->table->setHorizontalHeaderLabels(headers);                                                //设置表头信息
    this->table->setFixedHeight(490);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);                          //让表头自适应表格的宽度

    this->backbox=new QWidget(this);
    this->backlayout=new QHBoxLayout(this->backbox);
    this->backbox->setLayout(this->backlayout);
    this->back=new QPushButton("返回",this->backbox);
    this->backlayout->addStretch(1);
    this->backlayout->addWidget(this->back);
    this->backlayout->addStretch(1);

    this->mainlayout->addWidget(this->titelbox);
    this->mainlayout->addWidget(this->table);
    this->mainlayout->addWidget(this->backbox);
    //引入外部样式文件
    QFile file(":/qss/setwin.qss");
    if(file.exists())                       //判断文件是否存在
    {
        file.open(QFile::ReadOnly);            //以只读的方式打开
        QString styleSheet =QLatin1String(file.readAll());        //读取文件，以字符串形式存储
        this->setStyleSheet(styleSheet);           //为当前窗口设置全局模式
        file.close();              //关闭文件
    }
    connect(this->back,SIGNAL(clicked()),this,SLOT(backwin()));
}

void Logwin::searchlog()
{
    Logservice log;
    this->loglist.clear();
    log.searchall(this->loglist);
    for(int i=0;i<10;i++)
    {
        if(i==this->loglist.size())
        {
            break;
        }
        QTableWidgetItem *item1=new QTableWidgetItem(this->loglist.at(i)->getTime());
        this->table->setItem(i,0,item1);
        QTableWidgetItem *item2=new QTableWidgetItem(QString::number(this->loglist.at(i)->getDeviceid()));
        this->table->setItem(i,1,item2);
        QTableWidgetItem *item3=new QTableWidgetItem(this->loglist.at(i)->getUsernum());
        this->table->setItem(i,2,item3);
        switch(this->loglist.at(i)->getType())
        {
        case 1:
            {
                QTableWidgetItem *item4=new QTableWidgetItem(QString("登录"));
                this->table->setItem(i,3,item4);
                break;
            }
        case 2:
            {
                QTableWidgetItem *item4=new QTableWidgetItem(QString("拍照"));
                this->table->setItem(i,3,item4);
                break;
            }
        case 3:
            {
                QTableWidgetItem *item4=new QTableWidgetItem(QString("查看视频"));
                this->table->setItem(i,3,item4);
                break;
            }
        case 4:
            {
                QTableWidgetItem *item4=new QTableWidgetItem(QString("查看图片"));
                this->table->setItem(i,3,item4);
                break;
            }
        case 5:
            {
                QTableWidgetItem *item4=new QTableWidgetItem(QString("退出登录"));
                this->table->setItem(i,3,item4);
                break;
            }
        case 6:
            {
                QTableWidgetItem *item4=new QTableWidgetItem(QString("视频转码"));
                this->table->setItem(i,3,item4);
                break;
            }
        }
    }

}

void Logwin::backwin()
{
    this->table->clearContents();
    this->table->setRowCount(0);
    this->table->setRowCount(10);
    emit backtomain();
}
