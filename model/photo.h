#ifndef PHOTO_H
#define PHOTO_H
#include <QString>

class Photo
{
public:
    Photo(QString photoname,QString photopath);
    QString getPhotoname() const;

    QString getPhotopath() const;

private:
    QString photoname;
    QString photopath;
};

#endif // PHOTO_H
