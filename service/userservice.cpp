#include "userservice.h"

Userservice::Userservice()
{

}

int Userservice::searchuserBynum(QString usernum,QString userpwd)
{
    Usermodel usermodel;
    usermodel.searchuserBynum(this->presult,this->nrow,this->ncolumn,usernum);
    if(this->nrow==0)
        return 0;
    else if(userpwd==QString(this->presult[ncolumn+1]))
    {
        usermodel.changestatusBynum(usernum,1);
        return 1;
    }
    else
        return -1;
}

void Userservice::changestatus()
{
    Usermodel usermodel;
    usermodel.changestatus();
}

QString Userservice::getusernum()
{
    Usermodel usermodel;
    usermodel.getusernum(this->presult,this->nrow,this->ncolumn);
    return this->presult[ncolumn];
}
