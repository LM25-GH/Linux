QT       += core gui charts network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS PLAT_MP1A

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    beepdevice.cpp \
    device_control.cpp \
    equipment_status.cpp \
    fandevice.cpp \
    hal_mp1a.c \
    hal_tem_hum.c \
    iodevice.cpp \
    keydevice.cpp \
    led.cpp \
    leddevice.cpp \
    main.cpp \
    tcp.cpp \
    temhum.cpp \
    temhumdevice.cpp \
    th_chart.cpp \
    vibratordevice.cpp \
    widget.cpp

HEADERS += \
    beepdevice.h \
    device_control.h \
    equipment_status.h \
    fandevice.h \
    hal_device.h \
    hal_mp1a.h \
    hal_tem_hum.h \
    iodevice.h \
    keydevice.h \
    led.h \
    leddevice.h \
    tcp.h \
    temhum.h \
    temhumdevice.h \
    th_chart.h \
    vibratordevice.h \
    widget.h

FORMS += \
    device_control.ui \
    equipment_status.ui \
    led.ui \
    temhum.ui \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    icon.qrc
