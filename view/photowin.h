#ifndef PHOTOWIN_H
#define PHOTOWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QMessageBox>
#include <QListWidget>
#include "model/photo.h"
#include <QList>
#include "service/photoservice.h"
#include <QDebug>
#include "service/deviceservice.h"
#include "singlephotowin.h"
#include "datecontrlbox.h"

class Photowin : public QWidget
{
    Q_OBJECT
public:
    explicit Photowin(QWidget *parent = nullptr);
    void showphoto();                 //将链表中的图片显示在界面上
private:
    QVBoxLayout *mainlayout;
    QHBoxLayout *titellayout,*contentlayout,*morelayout;
    QWidget *titelbox,*contentbox,*morebox;
    QLabel *titel;
    QPushButton *back,*setmore;
    QListWidget *photocontent;
    QList<Photo*> photolist;
    SinglePhotowin *singlephoto;
    Datecontrlbox *datecontrl;

signals:
    void backtomain();

public slots:
    void sendback();
    void showmore();            //显示更多图片槽函数
    void tophoto(QListWidgetItem*);             //照片详情界面
    void singleback();
    void searchByDate(QString date);            //根据用户输入的日期查找图片
};

#endif // PHOTOWIN_H
