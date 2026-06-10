#ifndef LOGSERVICE_H
#define LOGSERVICE_H
#include <QString>
#include "model/log.h"
#include <QList>
#include "model/logmodel.h"


class Logservice
{
public:
    Logservice();
    void addlog(QString time,int deviceid,QString usernum,int type);
    void searchall(QList<Log*> &loglist);
private:
    char **presult;
    int nrow;
    int ncolumn;
};

#endif // LOGSERVICE_H
