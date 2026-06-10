#ifndef PLAYWIN_H
#define PLAYWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QListWidget>
#include <QList>
#include <QDebug>
#include <QComboBox>
#include <QProgressBar>
#include "model/Video.h"
#include "tool/decordervideotorgb32.h"
#include <QList>
#include <QMessageBox>
#include "service/deviceservice.h"
#include <QDateTime>
#include "service/photoservice.h"
#include "service/userservice.h"

class Playwin : public QWidget
{
    Q_OBJECT
public:
    explicit Playwin(QWidget *parent = nullptr);
    Video *video;
    QLabel *content;
    DecorderVideoToRGB32 *decordervideo,*decordervideo2;
    void paintEvent(QPaintEvent *event);
    void doplay(QString videopath);
    double totalcount;
    void clearcontent();
    QList<Video *> videolist;
private:
    QLabel *titel;
    QPushButton *back,*play,*last,*next,*getphoto;
    QComboBox *speed;
    QWidget *titelbox,*backbox,*buttonbox,*contentbox,*schedulebox;
    QVBoxLayout *mainlayout;
    QHBoxLayout *titellayout,*backlayout,*buttonlayout,*contentlayout,*schedulelayout;
    QProgressBar *schedule;
    QImage img,emptyimg;
    int count;

signals:
    void backtovideowin();

public slots:
    void backtovideo();
    void playandstop();                        //播放和暂停槽函数
    void updateImage(QImage img);
    void updateschedule(int count);            //更新进度条的槽函数
    void lastvideo();                          //切换到上一个视频
    void nextvideo();                          //切换到下一个视频
    void changespeed(int speed);               //倍速槽函数
    void takingphoto();
};

#endif // PLAYWIN_H
