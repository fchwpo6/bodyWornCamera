#ifndef DECODERTOYUV420P_H
#define DECODERTOYUV420P_H
#include <QDebug>
#include <QString>
#include <QCameraInfo>
#include <QDateTime>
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
#include "encodertomp4.h"
#include <QTimer>
#include <QQueue>


//将视频解码成YUV420P类型
class DecodertoYUV420P:public QThread
{
     Q_OBJECT
public:
    DecodertoYUV420P();
    ~DecodertoYUV420P();
    void openVideoFile(QString filepath);            //打开视频文件
    void decorderToYUV420P();                          //视频文件对应的解码操作
    int end;
    int record;                           //是否开启录像    0-只播不存   1-边播边存
    //设置队列实现录像和播放的分类
    static QQueue<AVFrame*> yuvpicture;
    static QImage img;
    static int w,h;
private:
    AVFormatContext *pAvFormatCtx;
    int videoIndex;
    AVCodecContext *pAvCodecCtx;
    AVPacket *packet;
    AVFrame *picture;
    AVFrame *YUVpicture,*RGBpicture;
    SwsContext *swsContext,*swsContext2;
    uint8_t *buffer,*buffer2;
protected:
    void run();                       //重写run方法
signals:
    void sendImg(QImage);
};

#endif // DECODERTOYUV420P_H
