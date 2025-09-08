/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     RTC 系统时间与日期
 @FileName :    Bsp_RTC.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_RTC_H__
#define __BSP_RTC_H__

#include "main.h"

/********* 声明函数 *********/
// 设备初始化函数
void RTC_Time_Config(void);

//设置时间接口函数
static void RTC_Init_Time(uint8_t Hours,uint8_t Minutes,uint8_t Seconds);

//设置日期接口函数
static void RTC_Init_Data(uint8_t Year,uint8_t Month,uint8_t Date,uint8_t WeekDay);

//用于串口调试打印
void RTC_Printf(void);

//编写接口函数
void RTC_Set_Time(uint8_t Hours,uint8_t Minutes,uint8_t Seconds);

void RTC_Read_Time(uint8_t* Hours,uint8_t* Minutes,uint8_t* Seconds);

#endif

