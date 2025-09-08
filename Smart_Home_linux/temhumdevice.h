/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     温湿度传感器 设备状态获取
 @FileName :    temhumdevice.h
 @Version :     1.0
****************************************************/


#ifndef TEMHUMDEVICE_H
#define TEMHUMDEVICE_H

#include <QObject>
#include <string>
#include <QDebug>

extern "C"
{
#include "hal_tem_hum.h"
}
class TemHumDevice : public QObject
{
    Q_OBJECT
public:
    explicit TemHumDevice(QObject *parent = nullptr);
    
    double temCollect();
    float humCollect();
    ~TemHumDevice();
    
signals:
    
};

#endif // TEMHUMDEVICE_H
