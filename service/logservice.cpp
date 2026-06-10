#include "logservice.h"

Logservice::Logservice()
{

}

void Logservice::addlog(QString time, int deviceid, QString usernum, int type)
{
    Logmodel log;
    log.addlog(time,deviceid,usernum,type);
}

void Logservice::searchall(QList<Log *> &loglist)
{
    Logmodel log;
    log.searchall(this->presult,this->nrow,this->ncolumn);
    for(int i=1;i<=this->nrow;i++)
    {
        loglist.push_back(new Log(this->presult[i*ncolumn],QString(this->presult[i*ncolumn+1]).toInt(),this->presult[i*ncolumn+2],QString(this->presult[i*ncolumn+3]).toInt()));
    }
}
