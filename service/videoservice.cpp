#include "videoservice.h"

Videoservice::Videoservice()
{

}

void Videoservice::setVideoinfo(QString videoname, int deviceid, QString coverpath, QString videopath, QString usernum)
{
    Videomodel videomodel;
    videomodel.setVideoinfo(videoname,deviceid,coverpath,videopath,usernum);
}

void Videoservice::searchvideo(QList<Video *> &videolist, int deviceid)
{
    videolist.clear();
    Videomodel videomodel;
    videomodel.searchvideo(this->presult,this->nrow,this->ncolumn,deviceid);
    if(this->nrow==0)
        return;
    for(int i=1;i<=this->nrow;i++)
    {
        videolist.push_back(new Video(i-1,this->presult[i*ncolumn],this->presult[i*ncolumn+1]));
    }
}

void Videoservice::searchvideoBydate(QString date,QList<Video*> &videolist, int deviceid)
{
    videolist.clear();                         //先清空链表
    Videomodel videomodel;
    videomodel.searchvideoBydate(this->presult,this->nrow,this->ncolumn,deviceid,date);
    if(this->nrow==0)
        return;
    for(int i=1;i<=this->nrow;i++)
    {
        videolist.push_back(new Video(i-1,this->presult[i*ncolumn],this->presult[i*ncolumn+1]));
    }
}
