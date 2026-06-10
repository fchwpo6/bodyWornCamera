#ifndef DEVICEMODEL_H
#define DEVICEMODEL_H
#include "tool/dbtool.h"
#include <QString>
#include "device.h"
#include <QList>

class Devicemodel
{
public:
    Devicemodel();
    int getdeviceinfo(char **&presult,int &nrow,int &ncolumn);       //查询设备号函数，未查询到结果返回0，查询到结果返回1
    int setall(int memory,QString videopath,QString photopath,int deviceid,float remain);
    void changestatusbyid(int deviceid,int status);                             //通过id改变设备状态
    void getdeviceid(char **&presult,int &nrow,int &ncolumn);                    //查找当前正在使用的设备编号
    void getvideopath(char **&presult,int &nrow,int &ncolumn);                   //查询当前正在使用的设备的视频存储路径
    void getphotopath(char **&presult,int &nrow,int &ncolumn);                   //查询当前正在使用的设备的图片存储路径
};

#endif // DEVICEMODEL_H
