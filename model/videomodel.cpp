#include "videomodel.h"

Videomodel::Videomodel()
{

}

void Videomodel::setVideoinfo(QString videoname, int deviceid, QString coverpath, QString videopath, QString usernum)
{
    QString sql=QString("insert into lr_video(video_name,device_id,cover_path,video_status,video_path,user_num) values('%1','%2','%3','%4','%5','%6')").arg(videoname).arg(deviceid).arg(coverpath).arg(0).arg(videopath).arg(usernum);
    Dbtool::getdbtool()->updateDb(sql);
}

void Videomodel::searchvideo(char **&presult, int &nrow, int &ncolumn, int deviceid)
{
    QString sql=QString("select video_name,video_path from lr_video where device_id='%1' order by video_id desc").arg(deviceid);
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}

void Videomodel::searchvideoBydate(char **&presult, int &nrow, int &ncolumn, int deviceid, QString date)
{
    QString sql=QString("select video_name,video_path from lr_video where video_name like '%1' and device_id='%2' order by video_id desc").arg("%"+date+"%").arg(deviceid);
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}
