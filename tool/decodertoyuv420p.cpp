#include "decodertoyuv420p.h"
QQueue<AVFrame*> DecodertoYUV420P::yuvpicture;
QImage DecodertoYUV420P::img;
int DecodertoYUV420P::w;
int DecodertoYUV420P::h;
DecodertoYUV420P::DecodertoYUV420P()
{
    this->videoIndex=0;
    this->end=1;
    this->record=0;
}
DecodertoYUV420P::~DecodertoYUV420P()
{
    //释放FFMPEG相关资源
    avcodec_close(this->pAvCodecCtx);        //释放解码器上下文容器
    avformat_close_input(&this->pAvFormatCtx);   //关闭整个视频的容器
}

void DecodertoYUV420P::openVideoFile(QString filePath)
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
    int res=avformat_open_input(&pAvFormatCtx,cameraname.toUtf8(),fmt,nullptr);
    //int res=avformat_open_input(&pAvFormatCtx,filePath.toUtf8(),nullptr,nullptr);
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
    YUVpicture=av_frame_alloc();//剔除无效信息之后的图像数据帧（最终展示的内容）
    RGBpicture=av_frame_alloc();
    picture->width=pAvCodecCtx->width;
    picture->height=pAvCodecCtx->height;
    picture->format=pAvCodecCtx->pix_fmt;
    YUVpicture->width=pAvCodecCtx->width;
    YUVpicture->height=pAvCodecCtx->height;
    YUVpicture->format=pAvCodecCtx->pix_fmt;
    RGBpicture->width=pAvCodecCtx->width;
    RGBpicture->height=pAvCodecCtx->height;
    RGBpicture->format=pAvCodecCtx->pix_fmt;
    this->w=picture->width;
    this->h=picture->height;
    //设置转置规则（剔除）
    int numbyte=avpicture_get_size(AV_PIX_FMT_YUV420P,picture->width,picture->height);
    int numbyte2=avpicture_get_size(AV_PIX_FMT_RGB32,picture->width,picture->height);
    buffer=(uint8_t*)av_malloc(numbyte * sizeof (uint8_t));
    buffer2=(uint8_t*)av_malloc(numbyte2 * sizeof (uint8_t));
    avpicture_fill((AVPicture*)YUVpicture,buffer,AV_PIX_FMT_YUV420P,pAvCodecCtx->width,pAvCodecCtx->height);
    avpicture_fill((AVPicture*)RGBpicture,buffer2,AV_PIX_FMT_RGB32,pAvCodecCtx->width,pAvCodecCtx->height);
    //转置规则
    swsContext=sws_getContext(pAvCodecCtx->width,pAvCodecCtx->height,pAvCodecCtx->pix_fmt,
                pAvCodecCtx->width,pAvCodecCtx->height,AV_PIX_FMT_YUV420P,
                              SWS_BICUBIC,nullptr,nullptr,nullptr);
    swsContext2=sws_getContext(pAvCodecCtx->width,pAvCodecCtx->height,pAvCodecCtx->pix_fmt,
                pAvCodecCtx->width,pAvCodecCtx->height,AV_PIX_FMT_RGB32,
                SWS_BICUBIC,nullptr,nullptr,nullptr);
}

void DecodertoYUV420P::decorderToYUV420P()
{
    //7，解码
    int count=0;
    while(av_read_frame(pAvFormatCtx,packet)==0)
    {
        if(packet->stream_index==videoIndex)  //该帧是否是视频数据帧
        {
            int got_picture_ptr=-1;
            avcodec_decode_video2(pAvCodecCtx,picture,&got_picture_ptr,packet);
            if(got_picture_ptr!=0)//解码成功
            {
                //剔除无效数据，获取原始图像数据
                sws_scale(swsContext,picture->data,picture->linesize,0,picture->height,
                          YUVpicture->data,YUVpicture->linesize);
                if(this->record)
                {
                    this->yuvpicture.enqueue(YUVpicture);
                    qDebug()<<"进队列";
                }
                sws_scale(swsContext2,picture->data,picture->linesize,0,picture->height,
                          RGBpicture->data,RGBpicture->linesize);
                this->img=QImage((uchar*)buffer2,pAvCodecCtx->width,pAvCodecCtx->height,QImage::Format_RGB32);
                if(this->end)
                {
                    av_packet_unref(packet);            //释放原始码流数据
                    continue;
                }
                //将数据转换成QT中的图片
                QImage img=QImage((uchar*)buffer2,pAvCodecCtx->width,pAvCodecCtx->height,QImage::Format_RGB32);
                //发送信号给播放界面
                emit sendImg(img);
                count++;
            }
        }
        qDebug()<<"count:"<<count;
        av_packet_unref(packet);            //释放原始码流数据
    }
}

void DecodertoYUV420P::run()
{
     decorderToYUV420P();
}
