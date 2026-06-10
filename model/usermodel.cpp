#include "usermodel.h"

Usermodel::Usermodel()
{

}

void Usermodel::searchuserBynum(char **&presult, int &nrow, int &ncolumn, QString usernum)
{
    QString sql=QString("select user_num,user_passwd from lr_user where user_num='%1'").arg(usernum);
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}

void Usermodel::changestatusBynum(QString usernum,int status)
{
    QString sql=QString("update lr_user set user_status='%1' where user_num='%2'").arg(status).arg(usernum);
    Dbtool::getdbtool()->updateDb(sql);
}

void Usermodel::changestatus()
{
    QString sql=QString("update lr_user set user_status=0 where user_status=1");
    Dbtool::getdbtool()->updateDb(sql);
}

void Usermodel::getusernum(char **&presult,int &nrow,int &ncolumn)
{
    QString sql=QString("select user_num from lr_user where user_status=1");
    Dbtool::getdbtool()->searchDb(sql,presult,nrow,ncolumn);
}
