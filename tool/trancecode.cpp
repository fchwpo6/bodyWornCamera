#include "trancecode.h"

tranceCode::tranceCode()
{
    //注册组件，初始化成员
    av_register_all();
    this->srcFormatCtx=avformat_alloc_context();
    this->destFormatCtx=avformat_alloc_context();
    this->packet=av_packet_alloc();
    this->videoIndex=-1;
}

void tranceCode::openVideo(QString srcFilePath)
{
    //1，打开一个h.264文件
    int res=avformat_open_input(&this->srcFormatCtx,srcFilePath.toUtf8(),nullptr,nullptr);
    if(res!=0)
    {
        qDebug()<<"avformat_open_input error";
        return;
    }
    qDebug()<<"avformat_open_input success";
    //2，获取码流数据
    res=avformat_find_stream_info(this->srcFormatCtx,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_find_stream_info error";
        return;
    }
    qDebug()<<"avformat_find_stream_info success";
    //3，从码流数据中查找视频流
    for(int i=0;i<this->srcFormatCtx->nb_streams;i++)
    {
        if(this->srcFormatCtx->streams[i]->codec->codec_type==AVMEDIA_TYPE_VIDEO)
        {
            this->videoIndex=i;
            break;
        }
    }
    if(this->videoIndex==-1)
    {
        qDebug()<<"video streams is not found";
        return;
    }
    qDebug()<<"videoIndex is:"<<this->videoIndex;
}

void tranceCode::tranceCodeToFile(QString destFilePath)
{
    //1,创建并打开转码后的文件
    this->outputFormat=av_guess_format(nullptr,destFilePath.toUtf8(),nullptr);
    if(this->outputFormat==nullptr)
    {
        qDebug()<<"av_guess_format error";
        return;          //不支持该格式
    }
    qDebug()<<"av_guess_format success";
    //2，设置格式
    this->destFormatCtx->oformat=this->outputFormat;
    //3，打开新的图像文件
    int res=avio_open(&this->destFormatCtx->pb,destFilePath.toUtf8(),AVIO_FLAG_WRITE);
    if(res<0)
    {
        qDebug()<<"avio_open error";
        return;
    }
    qDebug()<<"avio_open success";
    //4，创建视频流
    AVStream *newStream = avformat_new_stream(this->destFormatCtx,nullptr);
    if(newStream==nullptr)
    {
        qDebug()<<"avformat_new_stream error";
        return;
    }
    qDebug()<<"avformat_new_stream success";
    //5，设置视频流参数
    avcodec_parameters_copy(newStream->codecpar,this->srcFormatCtx->streams[this->videoIndex]->codecpar);
    newStream->codecpar->codec_tag=0;
    //6，写入头帧
    res=avformat_write_header(this->destFormatCtx,nullptr);
    if(res<0)
    {
        qDebug()<<"avformat_write_header error";
        return;
    }
    qDebug()<<"avformat_write_header success";
    //7，生成一个新的码流数据
    int size=newStream->codecpar->width * newStream->codecpar->height;
    res=av_new_packet(this->packet,size);
    if(res!=0)
    {
        qDebug()<<"av_new_packet error";
        return;
    }
    qDebug()<<"av_new_packet success";
    //8，计算总帧数
    int frameCount=0;
    while(av_read_frame(this->srcFormatCtx,this->packet)==0)
    {
        qDebug()<<"this->packet->stream->index"<<this->packet->stream_index;
        if(this->packet->stream_index==this->videoIndex)
        {
            frameCount++;
            emit currentcount(frameCount);
            qDebug()<<frameCount;
            if(this->packet->pts==AV_NOPTS_VALUE)
            {
                //原视频的时间基
                AVRational timebasel = this->srcFormatCtx->streams[this->videoIndex]->time_base;
                //计算两帧之间的时长
                int64_t duration = (double)AV_TIME_BASE/(double)av_q2d(this->srcFormatCtx->streams[this->videoIndex]->r_frame_rate);
                //计算显示时间基，帧数*两帧之间的时长/输入的时间基——AV_TIME_BASE
                this->packet->pts=(double)(frameCount*duration)/(double)(av_q2d(timebasel)*AV_TIME_BASE);
                //解码时间基
                this->packet->dts=this->packet->pts;
                //时长
                this->packet->duration=(double)duration/(double)(av_q2d(timebasel)*AV_TIME_BASE);
            }
            else if(this->packet->pts<this->packet->dts)
            {
                continue;
            }
            //解码时间基转换
            this->packet->dts=av_rescale_q_rnd(this->packet->dts,
                                               this->srcFormatCtx->streams[this->videoIndex]->time_base,
                    newStream->time_base,(AVRounding)(AV_ROUND_INF|AV_ROUND_PASS_MINMAX));
            //显示时间基转换
            this->packet->pts=av_rescale_q_rnd(this->packet->pts,
                                             this->srcFormatCtx->streams[this->videoIndex]->time_base,
                    newStream->time_base,
                    (AVRounding)(AV_ROUND_INF|AV_ROUND_PASS_MINMAX));
            //两帧之间的时长
            this->packet->duration=av_rescale_q(this->packet->duration,this->srcFormatCtx->streams[this->videoIndex]->time_base,newStream->time_base);
            //其他数据设置
            this->packet->pos=-1;       //数据流位置
            this->packet->flags|=AV_PKT_FLAG_KEY;        //标识用来识别的关键帧
            this->packet->stream_index=0;         //AVpacket在码流数据数组中的下标
            av_interleaved_write_frame(this->destFormatCtx,this->packet);
        }
        //重置码流数据
        av_packet_unref(this->packet);
    }
    //写尾帧
    av_write_trailer(this->destFormatCtx);
    //关闭流
    avio_close(this->destFormatCtx->pb);
    //释放文件上下文对象
    av_free(this->destFormatCtx);
    //输入文件关闭
    avformat_close_input(&this->srcFormatCtx);
    //释放输入文件上下文对象
    av_free(this->srcFormatCtx);
    qDebug()<<"write MP4 file success";

}

double tranceCode::getcount()
{
    double count=0.0;
     while(av_read_frame(this->srcFormatCtx,this->packet)==0)
     {
         if(this->packet->stream_index==this->videoIndex)
         {
             count++;
         }
     }
     return count;
}
