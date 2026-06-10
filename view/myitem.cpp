#include "myitem.h"

Myitem::Myitem(QString imgpath,int status,int speed)
{
    this->img=imgpath;
    this->status=status;
    this->speed=speed;
}

QRectF Myitem::boundingRect() const
{
    return QRectF(-this->img.width()/2,-this->img.height()/2,this->img.width(),this->img.height());
}

void Myitem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->drawPixmap(-this->img.width()/2,-this->img.height()/2,this->img.width(),this->img.height(),this->img);
}

void Myitem::advance(int phase)
{
    if(this->status==1)
    this->setPos(this->mapToScene(this->speed,0));
    if(collidingItems().count()>0)      //碰撞检测
    {
        this->status=0;
        //qDebug()<<"图元发生碰撞";
        emit over();
    }
}


