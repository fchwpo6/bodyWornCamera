#include "logmodel.h"

Logmodel::Logmodel()
{

}

void Logmodel::addlog(QString time, int deviceid, QString usernum, int type)
{
    QString sql=QString("insert into lr_log(log_time,device_id,user_num,event_type) values('%1','%2','%3','%4')").arg(time).arg(deviceid).arg(usernum).arg(type);
    Dbtool::getdbtool()->updateDb(sql);
}

void Logmodel::searchall(char **&presult, int &nrow, int &ncolumn)
{
    QString sql=QString("select log_time,device_id,user_num,event_type from lr_log order by log_id desc");
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}
