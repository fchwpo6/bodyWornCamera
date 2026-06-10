#ifndef DEVICE_H
#define DEVICE_H
#include <QString>

class Device
{
public:
    Device(int deviceid,int memory,float remain,QString videopath,QString photopath);
    int getDeviceid() const;
    void setDeviceid(int value);

    int getMemory() const;
    void setMemory(int value);

    QString getVideopath() const;

    QString getPhotopath() const;

    float getRemain() const;

private:
    int deviceid;
    int memory;
    float remain;
    QString videopath;
    QString photopath;
};

#endif // DEVICE_H
