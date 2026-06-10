#ifndef DECORDERVIDEOTORGB32_H
#define DECORDERVIDEOTORGB32_H
#include <QDebug>
#include <QString>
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
//将是视频操作的类作为QThead的子类，方便开启进程
//将视频解码成RGB32类型
class DecorderVideoToRGB32:public QThread
{
    Q_OBJECT
public:
    DecorderVideoToRGB32();
    ~DecorderVideoToRGB32();
    void openVideoFile(QString filepath);            //打开视频文件
    void decorderToRGB32();                          //视频文件对应的解码操作
    void changestatus(int i);                             //改变线程的停止和执行
    void setSpeed(int value);
    double  getcount();
    int end;

private:
    AVFormatContext *pAvFormatCtx;
    int videoIndex;
    AVCodecContext *pAvCodecCtx;
    AVPacket *packet;
    AVFrame *picture;
    AVFrame *rgbpicture;
    SwsContext *swsContext;
    uint8_t* buffer;
    int isstop;                   //0为暂停，1为播放
    int speed;                    //倍速调节
protected:
    void run();                       //重写run方法
signals:
    void sendImg(QImage);
    void currentcount(int);           //当前解码到的帧数
};

#endif // DECORDERVIDEOTORGB32_H
