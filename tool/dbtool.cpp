#include "dbtool.h"
Dbtool* Dbtool::dbtool=nullptr;
Dbtool::Dbtool()
{
    //编写只需被执行一次的代码
    int res=0;
    res=sqlite3_open("law_record.db",&db);
    if(res!=SQLITE_OK)
    {
        qDebug()<<sqlite3_errmsg(db);
    }
    qDebug()<<"数据库连接成功";
}

Dbtool::~Dbtool()      //析构函数来关闭数据库
{
    sqlite3_close(this->db);
}

Dbtool *Dbtool::getdbtool()
{
    if(dbtool==nullptr)
        dbtool=new Dbtool;
    return dbtool;
}

int Dbtool::updateDb(QString sql)
{
    int res=0;
    char *errmsg=nullptr;
    res=sqlite3_exec(this->db,sql.toUtf8(),nullptr,nullptr,&errmsg);
    if(res!=SQLITE_OK)
    {
        qDebug()<<errmsg;
        return -1;
    }
    return res;
}

int Dbtool::searchDb(QString sql, char **&presult, int &nrow, int &ncolumn)
{
    char *errmsg=nullptr;
    int res=0;
    res=sqlite3_get_table(this->db,sql.toUtf8(),&presult,&nrow,&ncolumn,&errmsg);
    if(res!=SQLITE_OK)
        qDebug()<<errmsg;
    return nrow;
}
