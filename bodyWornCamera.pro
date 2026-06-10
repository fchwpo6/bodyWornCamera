#-------------------------------------------------
#
# Project created by QtCreator 2024-11-05T20:26:26
#
#-------------------------------------------------

QT       += core gui
QT +=multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = bodyWornCamera
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        main.cpp \
    view/mainwin.cpp \
    view/myview.cpp \
    view/myitem.cpp \
    tool/dbtool.cpp \
    tool/decodertoyuv420p.cpp \
    tool/decordervideotorgb32.cpp \
    tool/encodertomp4.cpp \
    tool/trancecode.cpp \
    view/setwin.cpp \
    model/devicemodel.cpp \
    service/deviceservice.cpp \
    model/device.cpp \
    view/loginwin.cpp \
    view/verify.cpp \
    model/usermodel.cpp \
    service/userservice.cpp \
    tool/storvideo.cpp \
    model/videomodel.cpp \
    service/videoservice.cpp \
    model/photomodel.cpp \
    service/photoservice.cpp \
    view/photowin.cpp \
    model/photo.cpp \
    view/singlephotowin.cpp \
    view/datecontrlbox.cpp \
    view/videowin.cpp \
    model/Video.cpp \
    view/playwin.cpp \
    view/trancodewin.cpp \
    view/logwin.cpp \
    model/log.cpp \
    model/logmodel.cpp \
    service/logservice.cpp

HEADERS += \
        mainwin.h \
    view/mainwin.h \
    view/myview.h \
    view/myitem.h \
    tool/sqlite3.h \
    tool/dbtool.h \
    tool/decodertoyuv420p.h \
    tool/decordervideotorgb32.h \
    tool/encodertomp4.h \
    tool/trancecode.h \
    view/setwin.h \
    model/devicemodel.h \
    service/deviceservice.h \
    model/device.h \
    view/loginwin.h \
    view/verify.h \
    model/usermodel.h \
    service/userservice.h \
    tool/storvideo.h \
    model/videomodel.h \
    service/videoservice.h \
    model/photomodel.h \
    service/photoservice.h \
    view/photowin.h \
    model/photo.h \
    view/singlephotowin.h \
    view/datecontrlbox.h \
    view/Videowin.h \
    model/Video.h \
    view/playwin.h \
    view/trancodewin.h \
    view/logwin.h \
    model/log.h \
    model/logmodel.h \
    service/logservice.h


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
DESTDIR += bin
LIBS += $$PWD/lib/sqlite3.lib\
        $$PWD/ffmpeglib/lib/avcodec.lib \
        $$PWD/ffmpeglib/lib/avdevice.lib \
        $$PWD/ffmpeglib/lib/avfilter.lib \
        $$PWD/ffmpeglib/lib/avformat.lib \
        $$PWD/ffmpeglib/lib/avutil.lib \
        $$PWD/ffmpeglib/lib/swresample.lib \
        $$PWD/ffmpeglib/lib/swscale.lib


INCLUDEPATH += $$PWD/ffmpeglib/include



















