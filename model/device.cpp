#include "device.h"

Device::Device(int deviceid,int memory,float remain,QString videopath,QString photopath)
{
    this->deviceid=deviceid;
    this->memory=memory;
    this->remain=remain;
    this->videopath=videopath;
    this->photopath=photopath;
}

int Device::getDeviceid() const
{
    return deviceid;
}

void Device::setDeviceid(int value)
{
    deviceid = value;
}

int Device::getMemory() const
{
    return memory;
}

void Device::setMemory(int value)
{
    memory = value;
}

QString Device::getVideopath() const
{
    return videopath;
}

QString Device::getPhotopath() const
{
    return photopath;
}

float Device::getRemain() const
{
    return remain;
}
