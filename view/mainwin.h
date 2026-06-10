#ifndef MAINWIN_H
#define MAINWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QList>
#include "tool/decodertoyuv420p.h"
#include <QImage>
#include <QMessageBox>
#include <QApplication>
#include "loginwin.h"
#include "tool/storvideo.h"
#include "service/videoservice.h"
#include "service/photoservice.h"
#include "photowin.h"
#include "Videowin.h"
#include "view/trancodewin.h"
#include "view/logwin.h"
#include "service/logservice.h"

class Mainwin : public QWidget
{
    Q_OBJECT
public:
    explicit Mainwin(QWidget *parent = nullptr);
     void paintEvent(QPaintEvent *event);
     DecodertoYUV420P *decodervideo;
     void taketage(int type);
private:
    QLabel *titel,*content;
    QPushButton *takephoto,*playvideo,*thephoto,*taketag,*trancevideo,*theset,*out;
    QVBoxLayout *mainlayout;
    QHBoxLayout *firstlayout,*secondlayout,*thirdlayout,*titellayout,*contentlayout;
    QWidget *firstbox,*secondbox,*thirdbox,*titelbox,*contentbox;
    QImage img;
    Loginwin *logwin;
    int tag;
    Storvideo *storevideo;
    Photowin *photowin;
    Videowin *videowin;
    Trancodewin *trancewin;
    Logwin *log;

signals:
    void maintoset();
public slots:
    void updateImage(QImage);           //实时更新画面实现视频播放
    void doplay();                     //播放槽函数
    void toTakephoto();
    void toPlayvideo();
    void toThephoto();
    void toTaketag();
    void toTrancevideo();
    void toTheset();
    void getOut();
    void logtomain();                  //登录界面返回主界面的槽函数
    void logtomain(int tag);                  //重载登录界面返回主界面函数,登录成功
    void keepvideo(QString videoname);        //保存视频的相关信息到数据库中
    void takingphoto();                      //拍照函数
    void photowinback();                     //照片查看界面返回到主界面
    void videowinback();
    void keephead(QString now);              //保存头帧图片
    void trancewinback();
    void logwinback();
};

#endif // VIDEOWIN_H
