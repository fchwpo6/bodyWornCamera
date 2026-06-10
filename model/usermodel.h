#ifndef USERMODEL_H
#define USERMODEL_H
#include <QString>
#include "tool/dbtool.h"
#include <QDebug>

class Usermodel
{
public:
    Usermodel();
    void searchuserBynum(char **&presult,int &nrow,int &ncolumn,QString usernum);      //根据输入的警员编号在数据库中查询
    void changestatusBynum(QString usernum,int status);
    void changestatus();                                                 //改变当前登录的用户的登录状态（退出登录）
    void getusernum(char **&presult,int &nrow,int &ncolumn);              //获取当前登录的用户的警员编号
};

#endif // USERMODEL_H
