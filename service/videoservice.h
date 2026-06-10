#ifndef VIDEOSERVICE_H
#define VIDEOSERVICE_H
#include <QString>
#include "model/videomodel.h"
#include "model/Video.h"
#include <QList>

class Videoservice
{
public:
    Videoservice();
    void setVideoinfo(QString videoname,int deviceid,QString coverpath,QString videopath,QString usernum);      //将视频信息写入数据库
    void searchvideo(QList<Video*> &videolist,int deviceid);
    void searchvideoBydate(QString date,QList<Video *> &videolist, int deviceid);
private:
    char **presult;
    int nrow;
    int ncolumn;
};

#endif // VIDEOSERVICE_H
