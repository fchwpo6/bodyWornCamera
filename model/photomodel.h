#ifndef PHOTOMODEL_H
#define PHOTOMODEL_H
#include <QString>
#include "tool/dbtool.h"
#include <QDebug>

class Photomodel
{
public:
    Photomodel();
    void setPhotoinfo(QString videoname,int deviceid,QString photopath,QString usernum);
    void searchphoto(char **&presult,int &nrow,int &ncolumn,int deviceid);        //获取数据库中所有的图片信息
    void searchphotoBydate(char **&presult,int &nrow,int &ncolumn,int deviceid,QString date);                                         //根据用户输入的日期查询图片
};

#endif // PHOTOMODEL_H
