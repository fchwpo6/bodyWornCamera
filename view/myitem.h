#ifndef MYITEM_H
#define MYITEM_H
#include <QGraphicsItem>
#include <QObject>
#include <QString>
#include <QPainter>
#include <QDebug>
#include "tool/sqlite3.h"


class Myitem:public QObject,public QGraphicsItem
{
    Q_OBJECT
private:
    int status;        //图元的动静态状态  1-动态   0-静态
    QPixmap img;       //图元的图片路径
    int speed;
public:
    Myitem(QString imgpath,int status,int speed);
    //返回当前坐标的函数
    QRectF boundingRect() const;
    void paint(QPainter *painter,const QStyleOptionGraphicsItem *option,QWidget *widget);
public slots:  //自定义槽函数区
    void advance (int phase);
signals:
    void over();

};

#endif // MYITEM_H
