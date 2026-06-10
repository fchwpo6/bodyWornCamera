#ifndef ENCODERTOMP4_H
#define ENCODERTOMP4_H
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

class EncoderToMp4
{
public:
    EncoderToMp4();
    void initEncoder(QString path);
    void EncoderToFile(AVFrame *frame);    //编码
    void writeTailFrame();
    void setsize(int w,int h);
    static int packetIndex;
private:
    AVFormatContext *pAvFormatCtx;
    AVPacket *packet;
    AVStream *newStream;
    AVCodecContext *pAvCodecCtx;
    int width,height;
};

#endif // ENCODERTOMP4_H
