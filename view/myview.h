#ifndef MYVIEW_H
#define MYVIEW_H
#include <QGraphicsView>
#include <QGraphicsScene>
#include <view/myitem.h>
#include <QTimer>
#include "tool/sqlite3.h"
#include <QGraphicsItemAnimation>
#include <QLabel>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QIcon>
class Myview:public QGraphicsView
{
    Q_OBJECT //宏（启用信号和槽）
public:
    Myview();
    Myitem *item1,*item2;
private:
    QGraphicsScene *Myscene;         //开机动画的场景
    QTimer *timer,*timer2;
    QLabel *tag,*tytle;
public slots:
    void stoptime();                 //碰撞测试完成后停止计时器
};

#endif // MYVIEW_H
