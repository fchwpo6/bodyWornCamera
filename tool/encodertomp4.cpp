#include "encodertomp4.h"
int EncoderToMp4::packetIndex=0;
EncoderToMp4::EncoderToMp4()
{
}

void EncoderToMp4::initEncoder(QString path)
{
    //1，初始化AVformat容器
    this->pAvFormatCtx = avformat_alloc_context();
    this->packet = av_packet_alloc();   //初始化码流数据包
    //2，注册组件
    av_register_all();
    QString now=QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    QString filePath=path+".h264";
    qDebug()<<filePath;
    //3，创建文件，判断是否支持该类型文件
    AVOutputFormat *pAVOutputFormat = av_guess_format(nullptr,filePath.toUtf8(),nullptr);   //猜测文件类型
    if(pAVOutputFormat==nullptr)
    {
        qDebug()<<"av_guess_format error";
        return;
    }
    qDebug()<<"av_guess_format is ok";
    //4,设置文件输出格式
    this->pAvFormatCtx->oformat=pAVOutputFormat;
    //打开文件
    int result = avio_open(&(this->pAvFormatCtx->pb),filePath.toUtf8(),AVIO_FLAG_WRITE);
    if(result<0)
    {
        qDebug()<<"avio_open error";
        return;
    }
    qDebug()<<"avio_open is ok";
    //5，新建视频流
    this->newStream=avformat_new_stream(this->pAvFormatCtx,nullptr);
    if(newStream==nullptr)
    {
        qDebug()<<"avformat_new_stream is error";
        return;
    }
    qDebug()<<"avformat_new_stream is ok";
    //设置编码参数
    this->pAvCodecCtx=newStream->codec;
    this->pAvCodecCtx->width=this->width;
    this->pAvCodecCtx->height=this->height;
    this->pAvCodecCtx->bit_rate=579000;   //码率的设置影响视频清晰度和大小
    this->pAvCodecCtx->time_base={1,25};  //设置时间基，视频播放时长的计算基准
    this->pAvCodecCtx->framerate={25,1};  //帧率，播放视频画面切换的速度
    this->pAvCodecCtx->gop_size=10;       //设置 I帧，P帧，B帧，10帧画面为一组
    this->pAvCodecCtx->qmax=51;
    this->pAvCodecCtx->qmin=10;
    this->pAvCodecCtx->max_b_frames=0;    //设置B帧压缩率，为0表示不使用B帧
    this->pAvCodecCtx->pix_fmt=AV_PIX_FMT_YUV420P;  //设置图像数据格式
    this->pAvCodecCtx->codec_type=AVMEDIA_TYPE_VIDEO; //设置码流数据类型为视频流
    this->pAvCodecCtx->codec_id=pAVOutputFormat->video_codec;

    //6，查找编码器
    AVCodec *encodec=avcodec_find_encoder(this->pAvCodecCtx->codec_id);
    if(encodec==nullptr)
    {
        qDebug()<<"avcodec_find_encoder fail";
        return;
    }
    qDebug()<<"avcodec_find_encoder is ok";
    //7,打开编码器
    int res=avcodec_open2(this->pAvCodecCtx,encodec,nullptr);
    if(res!=0)
    {
        qDebug()<<"avcodec_open2 error";
        return;
    }
    qDebug()<<"avcodec_open2 is ok";
    //8，写入头帧信息到文件中
    res=avformat_write_header(this->pAvFormatCtx,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_write_header error";
        return;
    }
    qDebug()<<"avformat_write_header is ok";
    qDebug()<<"initencoder is finish";
}

void EncoderToMp4::EncoderToFile(AVFrame *frame)
{
    //1，发送一帧图像数据给编码器运行编码操作
    int res =avcodec_send_frame(this->pAvCodecCtx,frame);
    if(res!=0)
    {
        qDebug()<<"avcodec_send_frame is error";
        return;
    }
    qDebug()<<"avcodec_send_frame is ok";
    while(res>=0)
    {
        //初始化编码帧的帧序列
        frame->pts=this->packetIndex++;
        qDebug()<<"this->packetIndex:"<<this->packetIndex;
        //读取编码后的码流数据
        res=avcodec_receive_packet(this->pAvCodecCtx,this->packet);
        if(res==AVERROR(EAGAIN)||res==AVERROR_EOF)
        {
            qDebug()<<"no more packet";
            av_packet_unref(this->packet);
            break;
        }
        //将编码后的码流写入到文件中
        res=av_interleaved_write_frame(this->pAvFormatCtx,this->packet);
        if(res!=0)
            qDebug()<<"av_interleaved_write_frame fail";
        else {
            qDebug()<<"av_interleaved_write_frame is ok";
        }
        av_packet_unref(this->packet);
    }
}

void EncoderToMp4::writeTailFrame()
{
    //1，写入尾帧
    av_write_trailer(this->pAvFormatCtx);
    //2，释放资源
    avio_close(this->pAvFormatCtx->pb);
    avformat_free_context(this->pAvFormatCtx);
}

void EncoderToMp4::setsize(int w, int h)
{
    this->width=w;
    this->height=h;
}
