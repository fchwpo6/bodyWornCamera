#include "photoservice.h"

Photoservice::Photoservice()
{

}

void Photoservice::setPhotoinfo(QString videoname, int deviceid, QString photopath, QString usernum)
{
    Photomodel photomodel;
    photomodel.setPhotoinfo(videoname,deviceid,photopath,usernum);
}

void Photoservice::searchphoto(QList<Photo*> &photolist,int deviceid)
{
    photolist.clear();                         //先清空链表
    Photomodel photomodel;
    photomodel.searchphoto(this->presult,this->nrow,this->ncolumn,deviceid);
    if(this->nrow==0)
        return;
    for(int i=1;i<=this->nrow;i++)
    {
        photolist.push_back(new Photo(this->presult[i*ncolumn],this->presult[i*ncolumn+1]));
    }
}

void Photoservice::searchphotoBydate(QString date,QList<Photo *> &photolist, int deviceid)
{
    photolist.clear();                         //先清空链表
    Photomodel photomodel;
    photomodel.searchphotoBydate(this->presult,this->nrow,this->ncolumn,deviceid,date);
    if(this->nrow==0)
        return;
    for(int i=1;i<=this->nrow;i++)
    {
        photolist.push_back(new Photo(this->presult[i*ncolumn],this->presult[i*ncolumn+1]));
    }
}
