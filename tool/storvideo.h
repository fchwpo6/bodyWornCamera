#ifndef STORVIDEO_H
#define STORVIDEO_H
#include "encodertomp4.h"
#include "decodertoyuv420p.h"
#include <QString>

//通过堆栈布局存储视频的类,存储时重新开一个线程
class Storvideo:public QThread
{
    Q_OBJECT
public:
    Storvideo();
    void setVideopath(const QString &value);
    int end;                                   //退出登录结束录制的标志位
private:
    QString videopath;
    void startstore();
protected:
    void run();
signals:
    void keepvideo(QString videoname);
    void head(QString now);
};

#endif // STORVIDEO_H
