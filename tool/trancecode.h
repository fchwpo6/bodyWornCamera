#ifndef TRANCECODE_H
#define TRANCECODE_H
#include <QString>
#include <QDebug>
#include <QCameraInfo>
extern "C"
{
    #include"libavcodec/avcodec.h"
    #include"libavdevice/avdevice.h"
    #include"libavfilter/avfilter.h"
    #include"libavformat/avformat.h"
    #include"libavutil/avutil.h"
    #include"libswresample/swresample.h"
    #include"libswscale/swscale.h"
}
#include <QImage>
#include <QThread>

class tranceCode:public QObject
{
    Q_OBJECT
public:
    tranceCode();
    //打开视频文件
    void openVideo(QString srcFilePath);
    //转码函数
    void tranceCodeToFile(QString destFilePath);
    //计算总帧数函数
    double getcount();
private:
    AVFormatContext *srcFormatCtx,*destFormatCtx;
    AVOutputFormat *outputFormat; //输出文件的容器
    AVPacket *packet;    //原始码流数据
    int videoIndex;      //视频流下标
signals:
    void currentcount(int);             //当前解码到的帧数

};

#endif // TRANCECODE_H
