#ifndef SINGLEPHOTOWIN_H
#define SINGLEPHOTOWIN_H

#include <QWidget>
#include <QString>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QWheelEvent>
#include <QMatrix>
#include <QDebug>

class SinglePhotowin : public QWidget
{
    Q_OBJECT
public:
    explicit SinglePhotowin(QWidget *parent = nullptr);
    void setcontent(QString photopath);
    //重写滚轮事件，实现图片的放大缩小
    void wheelEvent(QWheelEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
private:
    QPushButton *back,*roll;
    QWidget *backbox,*contentbox;
    QVBoxLayout *mainlayout;
    QHBoxLayout *backlayout,*contentlayout;
    QLabel *content;
    double currentScale = 1.0; // 初始缩放倍数为1
    QPoint dragStartPosition;
    bool isDragging = false;
signals:
    void backtophoto();          //回到照片查看界面
public slots:
    void toback();
    //图片旋转函数
    void rotateimage();
};

#endif // SINGLEPHOTOWIN_H
