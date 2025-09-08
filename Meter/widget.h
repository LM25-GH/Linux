/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     水表 电表
 @FileName :    widget.h
 @Version :     1.0
****************************************************/


#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QSpinBox>
#include <QTimer>
#include <QGroupBox>
#include <QFont>

#include "waterelectricmeter.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT
    
public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    
private slots:
    void on_exit_clicked();
    
private:
    Ui::Widget *ui;
    WaterElectricMeter *waterMeter;    // 水表指针
    WaterElectricMeter *electricMeter; // 电表指针
    
    // 控制控件
    QSlider *waterSlider;
    QSlider *electricSlider;
    QSpinBox *waterSpinBox;
    QSpinBox *electricSpinBox;
};
#endif // WIDGET_H
