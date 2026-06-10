#ifndef DBTOOL_H
#define DBTOOL_H
/*
    单例模式
    1，私有化构造方法
    2，声明一个私有的，静态当前类对象的指针（用于保存对象）
    3，声明一个公用的静态的，获取当前类对象的方法（判断当前对象是否已创建）
       若未创建则创建当前对象，并保存在静态变量中，返回当前对象
       已创建则直接返回当前对象
*/
#include"sqlite3.h"
#include <QDebug>
#include <QString>

class Dbtool
{
private:
    sqlite3 *db;
    Dbtool();
    ~Dbtool();
    static Dbtool* dbtool;
public:
    static Dbtool* getdbtool();
    int updateDb(QString sql);        //增删改操作的函数，只需要sql语句即可执行
    //传引用的目的是在函数运行完成后，可不通过返回值访问到查询的结果
    int searchDb(QString sql,char **&presult,int &nrow,int &ncolumn);         //执行查询操作，需要结果集等对应的参数
};

#endif // DBTOOL_H
