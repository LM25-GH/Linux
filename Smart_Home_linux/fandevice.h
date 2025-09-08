/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     风扇驱动
 @FileName :    fandevice.h
 @Version :     1.0
****************************************************/


#ifndef FANDEVICE_H
#define FANDEVICE_H

#include <QObject>
#include <QDebug>

extern "C"
{
#include "hal_device.h"

}

class FanDevice : public QObject
{
    Q_OBJECT
public:
    explicit FanDevice(QObject *parent = nullptr);
    
    void FanControl(char *buf) ;
    void FanTurnOff() ;
    ~FanDevice();
    
signals:
    
};

#endif // FANDEVICE_H
