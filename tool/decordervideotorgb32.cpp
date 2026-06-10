#include "decordervideotorgb32.h"

DecorderVideoToRGB32::DecorderVideoToRGB32()
{
    this->isstop=1;
    this->speed=1;
    this->end=0;
}

DecorderVideoToRGB32::~DecorderVideoToRGB32()
{
    //释放FFMPEG相关资源
    avcodec_close(this->pAvCodecCtx);        //释放解码器上下文容器
    avformat_close_input(&this->pAvFormatCtx);   //关闭整个视频的容器
}
//解码前的准备工作
void DecorderVideoToRGB32::openVideoFile(QString filePath)
{
    //1，注册所有组件
    av_register_all();
    //注册设备(若需使用摄像头)
    avdevice_register_all();
    //2，打开视频文件（解封装，音频流和视频流）
    pAvFormatCtx=avformat_alloc_context(); //初始化该容器
    AVInputFormat *fmt = av_find_input_format("dshow");        //查找摄像头输入流(通过Directtx show)
    QCameraInfo camera=QCameraInfo::defaultCamera();        //获取当前设备的摄像头名称
    QString cameraname="video="+camera.description();
    //int res=avformat_open_input(&pAvFormatCtx,cameraname.toUtf8(),fmt,nullptr);
    int res=avformat_open_input(&pAvFormatCtx,filePath.toUtf8(),nullptr,nullptr);
    if(res!=0)
    {
        qDebug()<<"open error";
        return;
    }
    qDebug()<<"open success";
    //查找视频流
    res=avformat_find_stream_info(pAvFormatCtx,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_find_stream_info error";
        return;
    }
    qDebug()<<"avformat_find_stream_info success";
    videoIndex=-1; //记录视频流的下标
    for(int i=0;i<pAvFormatCtx->nb_streams;i++)
    {
        if(pAvFormatCtx->streams[i]->codec->codec_type==AVMEDIA_TYPE_VIDEO)
        {
            videoIndex=i;
            break;
        }
    }
    if(videoIndex==-1)        //未解析到视频流
    {
        qDebug()<<"查找失败";
        return;
    }
    qDebug()<<"videoIndex is"<<videoIndex;
    //4，适配解码器
    pAvCodecCtx=pAvFormatCtx->streams[videoIndex]->codec;
    AVCodec *decoder=avcodec_find_decoder(pAvCodecCtx->codec_id);
    if(decoder==nullptr)
    {
        qDebug()<<"avcodec_find_decoder error";
        return;
    }
    qDebug()<<"avcodec_find_decoder success";
    //5，开启解码器
    res=avcodec_open2(pAvCodecCtx,decoder,nullptr);
    if(res!=0)
    {
        qDebug()<<"avcodec_open2 error";
        return;
    }
    qDebug()<<"avcodec_open2 success";
    //6，解码前的准备工作（视频参数初始化）
    packet=(AVPacket*)malloc(sizeof(AVPacket));//保存原始的码流数据
    picture = av_frame_alloc();//保存解码后的图像数据帧
    rgbpicture=av_frame_alloc();//剔除无效信息之后的图像数据帧（最终展示的内容）
    picture->width=pAvCodecCtx->width;
    picture->height=pAvCodecCtx->height;
    picture->format=pAvCodecCtx->pix_fmt;
    rgbpicture->width=pAvCodecCtx->width;
    rgbpicture->height=pAvCodecCtx->height;
    rgbpicture->format=pAvCodecCtx->pix_fmt;
    //设置转置规则（剔除）
    int numbyte=avpicture_get_size(AV_PIX_FMT_RGB32,picture->width,picture->height);
    buffer=(uint8_t*)av_malloc(numbyte * sizeof (uint8_t));
    avpicture_fill((AVPicture*)rgbpicture,buffer,AV_PIX_FMT_RGB32,pAvCodecCtx->width,pAvCodecCtx->height);
    //转置规则
    swsContext=sws_getContext(pAvCodecCtx->width,pAvCodecCtx->height,pAvCodecCtx->pix_fmt,
                pAvCodecCtx->width,pAvCodecCtx->height,AV_PIX_FMT_RGB32,
                SWS_BICUBIC,nullptr,nullptr,nullptr);
}
//解码
void DecorderVideoToRGB32::decorderToRGB32()
{
    //7，解码
    //av_read_frame(pAvFormatCtx,packet);//从容器中读取一帧码流数据，保存到AVPacket中
    int count=0;
    while(1)
    {
        if(this->end)
        {
            break;
        }
        if(this->isstop==0)
        {
            if(av_read_frame(pAvFormatCtx,packet)==0)
            {
                qDebug()<<"显示图像";
                if(packet->stream_index==videoIndex)  //该帧是否是视频数据帧
                {
                    int got_picture_ptr=-1;
                    avcodec_decode_video2(pAvCodecCtx,picture,&got_picture_ptr,packet);
                    if(got_picture_ptr!=0)//解码成功
                    {
                        //剔除无效数据，获取原始图像数据
                        sws_scale(swsContext,picture->data,picture->linesize,0,picture->height,
                                  rgbpicture->data,rgbpicture->linesize);
                        //将数据转换成QT中的图片
                        QImage img=QImage((uchar*)buffer,pAvCodecCtx->width,pAvCodecCtx->height,QImage::Format_RGB32);

                        //发送信号给播放界面
                        emit sendImg(img);
                        emit currentcount(count);
                        switch(this->speed)
                        {
                        case 1:QThread::msleep(40);                  //发送完一次信号后延时四十五秒再发送信号
                            break;
                        case 2:QThread::msleep(28);
                            break;
                        case 3:QThread::msleep(20);
                            break;
                        }
                        count++;
                    }
                }
                av_packet_unref(packet);         //释放原始码流数据
            }
        }
        qDebug()<<"count:"<<count;               //将打印放在if判断外面，让cpu反应
    }
    //释放FFMPEG相关资源
    avcodec_close(this->pAvCodecCtx);        //释放解码器上下文容器
    avformat_close_input(&this->pAvFormatCtx);   //关闭整个视频的容器
}

void DecorderVideoToRGB32::changestatus(int i)
{
   this->isstop=i;
}

void DecorderVideoToRGB32::setSpeed(int value)
{
    speed = value;
}


void DecorderVideoToRGB32::run()
{
    qDebug()<<"------------------------------播放线程开启";
    this->decorderToRGB32();
    qDebug()<<"------------------------------播放线程结束";
}
double DecorderVideoToRGB32::getcount()
{
    double count=0;
     while(av_read_frame(pAvFormatCtx,packet)==0)
     {
         if(this->packet->stream_index==this->videoIndex)
         {
             count++;
         }
     }
     return count;
}
