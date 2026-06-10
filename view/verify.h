#ifndef VERIFY_H
#define VERIFY_H

#include <QFrame>
#include <QString>
#include <QPaintEvent>
#include <QMouseEvent>

class verify : public QFrame
{
    Q_OBJECT
public:
    verify();
    void generateRandNum();
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *event);
    void updataCode();
    QString code;
    QString getCode() const;
};

#endif // VERIFY_H
