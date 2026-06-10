#include "storvideo.h"

Storvideo::Storvideo()
{
    this->videopath="";
    this->end=1;
}

void Storvideo::setVideopath(const QString &value)
{
    videopath = value;
}

void Storvideo::startstore()
{
    QString now;
    EncoderToMp4 encoder;
    while(1)
    {
        now=QDateTime::currentDateTime().toString("yyyyMMddhhmmss");         //获取当前时间作为视频名称
        if(this->end)
        {
            continue;
        }
        qDebug()<<"-----------------------编码线程运行中";
        qDebug()<<"-----------------------"<<DecodertoYUV420P::w<<"-------------------"<<DecodertoYUV420P::h;
        encoder.setsize(DecodertoYUV420P::w,DecodertoYUV420P::h);
        encoder.initEncoder(this->videopath+"/"+now);
        int count=0;
        while(count<=250)
        {
            QThread::msleep(1);
            if(DecodertoYUV420P::yuvpicture.isEmpty())
            {
                continue;
            }
            encoder.EncoderToFile(DecodertoYUV420P::yuvpicture.dequeue());
            count++;
            if(count==1)              //发送信号给主界面头帧
            {
               emit head(now);
            }
        }
        qDebug()<<"写尾帧";
        encoder.writeTailFrame();
        emit keepvideo(now);
        //qDebug()<<"视频录制完成";
    }
    qDebug()<<"storevideo->end:"<<this->end;
}

void Storvideo::run()
{
    this->startstore();
}
