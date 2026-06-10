#ifndef VIDEOH_H
#define VIDEOH_H
#include <QString>

class Video
{
public:
    Video(int id,QString videoname,QString videopath);
    QString getVideoname() const;

    QString getVideopath() const;

    int getId() const;

    void setId(int value);

private:
    int id;
    QString videoname;
    QString videopath;
};

#endif // VIDEOH_H
