#ifndef USERSERVICE_H
#define USERSERVICE_H
#include "model/usermodel.h"
#include <QString>

class Userservice
{
public:
    Userservice();
    int searchuserBynum(QString usernum,QString userpwd);    //根据警员编号在数据库中查询  0--警员编号错误 -1--密码错误 1--成功
    void changestatus();                                     //更改登录的用户的登录状态（退出登录）
    QString getusernum();                                    //获取登录的警员的警员编号
private:
    char **presult;
    int nrow;
    int ncolumn;
};

#endif // USERSERVICE_H
