#include "devicemodel.h"

Devicemodel::Devicemodel()
{

}

int Devicemodel::getdeviceinfo(char **&presult,int &nrow,int &ncolumn)
{
    QString sql=QString("select device_id,device_memory,device_remain,video_path,photo_path from lr_device");
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
    if(nrow==0)
        return 0;           //查询内容为空
    else {
        return 1;           //查询成功
    }
}

int Devicemodel::setall(int memory, QString videopath, QString photopath,int deviceid,float remain)
{
    QString sql=QString("update lr_device set device_memory='%1',video_path='%2',photo_path='%3',device_remain='%4' where device_id='%5'").arg(memory).arg(videopath).arg(photopath).arg(remain).arg(deviceid);
    int res=Dbtool::getdbtool()->updateDb(sql);
    return res;
}

void Devicemodel::changestatusbyid(int deviceid, int status)
{
    QString sql=QString("update lr_device set device_status='%1' where device_id='%2'").arg(status).arg(deviceid);
    Dbtool::getdbtool()->updateDb(sql);
}

void Devicemodel::getdeviceid(char **&presult, int &nrow, int &ncolumn)
{
    QString sql=QString("select device_id from lr_device where device_status=1");
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}

void Devicemodel::getvideopath(char **&presult, int &nrow, int &ncolumn)
{
    QString sql=QString("select video_path from lr_device where device_status=1");
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}

void Devicemodel::getphotopath(char **&presult, int &nrow, int &ncolumn)
{
    QString sql=QString("select photo_path from lr_device where device_status=1");
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}
