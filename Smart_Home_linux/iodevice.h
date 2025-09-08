/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     火焰 人体红外 光电 设备状态获取
 @FileName :    iodevice.h
 @Version :     1.0
****************************************************/


#ifndef IODEVICE_H
#define IODEVICE_H

#include <QObject>
#include <QWidget>
#include <QDebug>

extern "C"
{
    #include "hal_device.h"
}

class ioDevice : public QObject
{
    Q_OBJECT
public:
    explicit ioDevice(QObject *parent = nullptr);
    
    int getFrame();
    int getInfread();
    int getPhotowitch();
        
signals:
    
};

#endif // IODEVICE_H
