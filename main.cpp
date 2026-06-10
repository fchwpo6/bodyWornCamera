#include "view/mainwin.h"
#include <QApplication>
#include "view/myview.h"
#include "view/setwin.h"
#include "view/singlephotowin.h"
#include "view/logwin.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Setwin s;
    s.view.show();
//    Logwin l;
//    l.show();
    return a.exec();
}
