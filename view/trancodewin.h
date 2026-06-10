#ifndef TRANCODEWIN_H
#define TRANCODEWIN_H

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
#include <QList>
#include <QMessageBox>
#include "service/deviceservice.h"
#include "datecontrlbox.h"
#include "service/videoservice.h"
#include <QFileDialog>
#include "tool/trancecode.h"
#include <QAbstractItemView>

class Trancodewin : public QWidget
{
    Q_OBJECT
public:
    explicit Trancodewin(QWidget *parent = nullptr);
    void showvideo();
private:
    QLabel *titel,*trancetype,*trancepath;
    QPushButton *trancepathbutton,*enter,*cancel;
    QLineEdit *trancepathedit;
    QListWidget *content;
    QComboBox *type;
    QProgressBar *schedule;
    QWidget *titelbox,*trancetypebox,*trancepathbox,*schedulebox,*buttonbox;
    QVBoxLayout *mainlayout;
    QHBoxLayout *titellayout,*trancepathlayout,*trancetypelayout,*schedulelayout,*buttonlayout;
    Datecontrlbox *date;
    QList<Video *> videolist;
    Video *video;
    QString videopath,filetype;
    tranceCode *trance1,*trance2;
    QListWidgetItem *item;
    double totalcount;
signals:
    void backtomain();
public slots:
    void back();
    void setvideo(QListWidgetItem *item);
    void setvideopath();                   //选择文件存储路径
    void trancecode();
    void settype(int num);                //设置视频文件转换格式
    void updateschedule(int count);
    void searchvideobydate(QString date);
};

#endif // TRANCODEWIN_H
