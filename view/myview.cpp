#include "myview.h"
#include <QGraphicsView>
Myview::Myview()
{
    this->setWindowTitle("开机动画");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));
    //设置背景信息
    this->tag=new QLabel(this);
    this->tytle=new QLabel("执法记录仪",this);
    this->tytle->move(this->width()/2-93,this->height()/2-330);
    this->tytle->setStyleSheet("font-size: 35px; color: white;");
    this->tag->move(this->width()/2-110,this->height()/2-280);
    this->tag->setPixmap(QPixmap(":/image/国徽.png").scaled(200,150));
    this->setStyleSheet("background-color:rgb(0,0,139)");
    this->Myscene=new QGraphicsScene(this);
    this->setScene(Myscene);
    //适配坐标系
    this->setSceneRect(0,0,this->width()-2,this->height()-2);
    //添加图元
    this->item1=new Myitem(":/image/警察.png",1,-2);
    this->item1->setPos(this->width()/2+200,this->height()/2+160);
    this->item2=new Myitem(":/image/小偷 (1).png",1,-1);
    this->item2->setPos(this->width()/2-80,this->height()/2+160);
    //将图元添加到场景中
    this->Myscene->addItem(item1);
    this->Myscene->addItem(item2);
    //添加定时器
    this->timer=new QTimer(this);
    connect(timer,SIGNAL(timeout()),this->Myscene,SLOT(advance()));
    timer->start(18);
    connect(this->item1,SIGNAL(over()),this,SLOT(stoptime()));
}

void Myview::stoptime()
{
    this->timer->stop();
}
