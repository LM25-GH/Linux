/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     OLED 显示信息
 @FileName :    Demo_03.h
 @Version :     1.0
****************************************************/


#ifndef __DEMO_03_H__
#define __DEMO_03_H__

#include "main.h"
#include "stdbool.h"

//显示时间
void RTC_Date(void);

//显示时间、温度、湿度
//void RTC_SHT20(void);

//设备状态
void Equipment_Status(void);

//机器狗表情
void OLED_SG90(void);

#endif

