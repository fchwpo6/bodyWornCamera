#ifndef LOGMODEL_H
#define LOGMODEL_H
#include <QString>
#include "tool/dbtool.h"
#include <QDebug>

class Logmodel
{
public:
    Logmodel();
    void addlog(QString time,int deviceid,QString usernum,int type);
    void searchall(char **&presult,int &nrow,int &ncolumn);
};

#endif // LOGMODEL_H
