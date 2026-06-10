#ifndef VIDEOMODEL_H
#define VIDEOMODEL_H
#include <QString>
#include "tool/dbtool.h"
#include <QDebug>

class Videomodel
{
public:
    Videomodel();
    void setVideoinfo(QString videoname,int deviceid,QString coverpath,QString videopath,QString user_num);     //将视频信息写入数据库的操作
    void searchvideo(char **&presult,int &nrow,int &ncolumn,int deviceid);     //获取当前设备中所有的视频
    void searchvideoBydate(char **&presult,int &nrow,int &ncolumn,int deviceid,QString date);
};

#endif // VIDEOMODEL_H
