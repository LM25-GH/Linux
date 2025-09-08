/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     温湿度 显示窗口
 @FileName :    temhum.h
 @Version :     1.0
****************************************************/


#ifndef TEMHUM_H
#define TEMHUM_H

#include <QWidget>
#include <QTimer>

#include "th_chart.h"
#include "temhumdevice.h"

namespace Ui {
class TemHum;
}

class TemHum : public QWidget
{
    Q_OBJECT
    
public:
    explicit TemHum(QWidget *parent = nullptr);
    ~TemHum();
    
private:
    Ui::TemHum *ui;
    
    QTimer *timer;

    TemHumDevice *temhum;
};

#endif // TEMHUM_H
