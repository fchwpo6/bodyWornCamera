#ifndef LOG_H
#define LOG_H
#include <QString>
// 日志类
class Log
{
public:
    Log(QString time,int deviceid,QString usernum,int type);
    QString getTime() const;

    int getDeviceid() const;

    QString getUsernum() const;

    int getType() const;

private:
    QString time;
    int deviceid;
    QString usernum;
    int type;

};

#endif // LOG_H
