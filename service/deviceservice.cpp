#include "deviceservice.h"

Deviceservice::Deviceservice()
{

}

int Deviceservice::getdeviceinfo(QList<Device*> &devicelist)
{
    Devicemodel devicemodel;
    int res=devicemodel.getdeviceinfo(this->presult,this->nrow,this->ncolumn);
    if(res==0)
    {
        qDebug()<<"未查询到设备信息";
        return 0;
    }
    else {
        for(int i=1;i<=nrow;i++)
        {
            devicelist.push_back(new Device(QString(presult[i*ncolumn]).toInt(),QString(presult[i*ncolumn+1]).toInt(),QString(presult[i*ncolumn+2]).toFloat(),presult[i*ncolumn+3],presult[i*ncolumn+4]));
            qDebug()<<"--------------------"<<(presult[i*ncolumn+2]);
        }
    }
}

int Deviceservice::setall(int memory, QString videopath, QString photopath,int deviceid,float remain)
{
    Devicemodel devicemodel;
    if(QString(memory).isEmpty()||videopath.isEmpty()||photopath.isEmpty())
    {
        return -1;
    }
    else {
        int res=devicemodel.setall(memory,videopath,photopath,deviceid,remain);
        if(res==-1)
        {
            qDebug()<<"设备设置信息写入失败";
            return 0;
        }
        else {
            return 1;
        }
    }
}

void Deviceservice::changestatusbyid(int deviceid, int status)
{
    Devicemodel devicemodel;
    devicemodel.changestatusbyid(deviceid,status);
}

QString Deviceservice::getdeviceid()
{
    Devicemodel devicemodel;
    devicemodel.getdeviceid(this->presult,this->nrow,this->ncolumn);
    return this->presult[ncolumn];
}

QString Deviceservice::getvideopath()
{
    Devicemodel devicemodel;
    devicemodel.getvideopath(this->presult,this->nrow,this->ncolumn);
    return this->presult[ncolumn];
}

QString Deviceservice::getphotopath()
{
    Devicemodel devicemodel;
    devicemodel.getphotopath(this->presult,this->nrow,this->ncolumn);
    return this->presult[ncolumn];
}
