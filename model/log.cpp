#include "log.h"

Log::Log(QString time,int deviceid,QString usernum,int type)
{
    this->time=time;
    this->deviceid=deviceid;
    this->usernum=usernum;
    this->type=type;
}

QString Log::getTime() const
{
    return time;
}

int Log::getDeviceid() const
{
    return deviceid;
}

QString Log::getUsernum() const
{
    return usernum;
}

int Log::getType() const
{
    return type;
}
