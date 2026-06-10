#include "photomodel.h"

Photomodel::Photomodel()
{

}

void Photomodel::setPhotoinfo(QString videoname, int deviceid, QString photopath, QString usernum)
{
    QString sql=QString("insert into lr_photo(photo_name,device_id,photo_status,photo_path,user_num) values('%1','%2','%3','%4','%5')").arg(videoname).arg(deviceid).arg(0).arg(photopath).arg(usernum);
    Dbtool::getdbtool()->updateDb(sql);
}

void Photomodel::searchphoto(char **&presult, int &nrow, int &ncolumn,int deviceid)
{
    QString sql=QString("select photo_name,photo_path from lr_photo where device_id='%1' order by photo_id desc").arg(deviceid);
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}

void Photomodel::searchphotoBydate(char **&presult,int &nrow,int &ncolumn,int deviceid,QString date)
{
    QString sql=QString("select photo_name,photo_path from lr_photo where photo_name like '%1' and device_id='%2' order by photo_id desc").arg("%"+date+"%").arg(deviceid);
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}
