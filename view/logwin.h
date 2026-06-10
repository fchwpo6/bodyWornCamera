#ifndef LOGWIN_H
#define LOGWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QListWidget>
#include <QList>
#include <QDebug>
#include <QComboBox>
#include <QProgressBar>
#include "model/Video.h"
#include "tool/decordervideotorgb32.h"
#include <QList>
#include <QMessageBox>
#include "service/deviceservice.h"
#include <QDateTime>
#include "service/photoservice.h"
#include "service/userservice.h"
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include "model/log.h"
#include "service/logservice.h"

class Logwin : public QWidget
{
    Q_OBJECT
public:
    explicit Logwin(QWidget *parent = nullptr);
    void searchlog();
private:
    QLabel *titel;
    QTableWidget *table;
    QPushButton *back;
    QWidget *titelbox,*backbox;
    QVBoxLayout *mainlayout;
    QHBoxLayout *titellayout,*backlayout;
    QList<Log *> loglist;

signals:
    void backtomain();
public slots:
    void backwin();
};

#endif // LOGWIN_H
