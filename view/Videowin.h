#ifndef VIDEOWIN_H
#define VIDEOWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QMessageBox>
#include <QListWidget>
#include <QList>
#include <QDebug>
#include "service/deviceservice.h"
#include "datecontrlbox.h"
#include "model/Video.h"
#include "service/videoservice.h"
#include "playwin.h"
#include "tool/decordervideotorgb32.h"

class Videowin : public QWidget
{
    Q_OBJECT
public:
    explicit Videowin(QWidget *parent = nullptr);
    void showvideo();                               //当界面切换到当前界面时显示查询的前四个视频
private:
    QLabel *titel,*thepage;
    QPushButton *last,*next,*enter,*cancel;
    QWidget *titelbox,*pagebox,*buttonbox;
    QVBoxLayout *mainlayout;
    QHBoxLayout *titellayout,*pagelayout,*buttonlayout;
    QListWidget *content;
    QList<Video*> videolist;
    Datecontrlbox *datebox;
    int currentpage,maxpage;
    Video *video;
    Playwin *playwin;

signals:
    void backtomain();               //返回主界面的信号
public slots:
    void nextpage();                 //向下翻页函数
    void lastpage();                 //向上翻页函数
    void back();
    void searchByDate(QString date);       //根据输入的日期查找图片
    void setvideo(QListWidgetItem *item);      //保存用户选择的视频
    void toplaywin();                          //切换到播放界面的槽函数
    void playwinback();
};

#endif // VIDEOWIN_H
