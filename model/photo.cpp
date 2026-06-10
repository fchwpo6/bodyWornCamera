#include "photo.h"

Photo::Photo(QString photoname,QString photopath)
{
    this->photoname=photoname;
    this->photopath=photopath;
}

QString Photo::getPhotoname() const
{
    return photoname;
}

QString Photo::getPhotopath() const
{
    return photopath;
}
