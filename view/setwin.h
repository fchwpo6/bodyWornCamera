#ifndef SETWIN_H
#define SETWIN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include "view/myview.h"
#include "service/deviceservice.h"
#include "service/userservice.h"
#include <QIntValidator>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QList>
#include "model/device.h"
#include <QComboBox>
#include "mainwin.h"

class Setwin : public QWidget
{
    Q_OBJECT
public:
    explicit Setwin(QWidget *parent = nullptr);
    Myview view;
    qint64 calculateTotalSize(QString& folderPath);
private:
    QLabel *tytel,*deviceid,*memory,*remain,*videopath,*photopath,*result;
    QLineEdit *memoryedit,*remainedit,*videoedit,*photoedit;
    QPushButton *enter,*cancle,*videobutton,*photobutton;
    QWidget *tytlebox,*idbox,*memorybox,*remainbox,*videobox,*photobox,*resultbox,*buttonbox;
    QHBoxLayout *tytlelayout,*idlayout,*memorylayout,*remainlayout,*videolaylout,*photolayout,*resultlayout,*buttonlaylout;
    QVBoxLayout *mainlayout;
    float videosize,photosize,theremain;
    QList<Device*> devicelist;
    QComboBox *deviceselect;
    Mainwin *mainwin;


signals:
    void viewtoset();
public slots:
    void viewtosetwin();                  //开机界面切回设置界面槽函数
    void setvideopath();                  //设置视频存储路径
    void setphotopath();                  //设置图片存储路径
    void set();                           //点击确认按钮后设置所有信息
    void selectdevice(int num);           //通过下拉框选择设备，并更新内存空间
    void giveup();                        //点击取消按钮重新初始化页面
    void backtoset();                     //主界面回到设置界面
};

#endif // SETWIN_H
