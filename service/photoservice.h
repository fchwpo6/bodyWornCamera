#ifndef PHOTOSERVICE_H
#define PHOTOSERVICE_H
#include <QString>
#include "model/photomodel.h"
#include <QList>
#include "model/photo.h"

class Photoservice
{
public:
    Photoservice();
    void setPhotoinfo(QString videoname,int deviceid,QString photopath,QString usernum);
    void searchphoto(QList<Photo*> &photolist,int deviceid);
    void searchphotoBydate(QString,QList<Photo*> &photolist,int deviceid);
private:
    char **presult;
    int nrow;
    int ncolumn;
};

#endif // PHOTOSERVICE_H
