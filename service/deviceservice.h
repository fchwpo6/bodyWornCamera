#ifndef DEVICESERVICE_H
#define DEVICESERVICE_H
#include "model/devicemodel.h"
#include <QDebug>
#include "model/device.h"
#include <QList>
class Deviceservice
{
public:
    Deviceservice();
    int getdeviceinfo(QList<Device*> &devicelist);               //serivce层的设备编号查询函数，返回设备编号
    int setall(int memory,QString videopath,QString photopath,int deviceid,float remain);         //设置设备的相关信息，-1--输入框未填写完整，0--写入数据库错误，1--设置成功
    void changestatusbyid(int deviceid,int status);
    QString getdeviceid();                           //获取当前使用的设备编号
    QString getvideopath();                          //获取当前正在使用设备的视频存储路径
    QString getphotopath();                          //获取当前正在使用设备的图片存储路径
private:
    char **presult;
    int nrow;
    int ncolumn;
};

#endif // DEVICESERVICE_H
