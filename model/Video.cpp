#include "Video.h"

Video::Video(int id,QString videoname,QString videopath)
{
    this->id=id;
    this->videoname=videoname;
    this->videopath=videopath;
}

QString Video::getVideoname() const
{
    return videoname;
}

QString Video::getVideopath() const
{
    return videopath;
}

int Video::getId() const
{
    return id;
}

void Video::setId(int value)
{
    id = value;
}
