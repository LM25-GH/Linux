/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     按键1、2、3 设备状态获取
 @FileName :    keydevice.h
 @Version :     1.0
****************************************************/


#ifndef KEYDEVICE_H
#define KEYDEVICE_H

#include <QObject>
#include <QWidget>
#include <QDebug>

extern "C"
{
    #include "hal_device.h"
}

class KeyDevice : public QObject
{
    Q_OBJECT
public:
    explicit KeyDevice(QObject *parent = nullptr);
    
    int getKey1() ;
    int getKey2() ;
    int getKey3() ;
    
signals:
    
};

#endif // KEYDEVICE_H
