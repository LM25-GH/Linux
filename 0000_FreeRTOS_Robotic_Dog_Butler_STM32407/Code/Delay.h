/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     精确 微秒级、毫秒级 延时
 @FileName :    Delay.h
 @Version :     1.0
****************************************************/


#ifndef __DELAY_H__
#define __DELAY_H__

// 导入头文件
#include "main.h"                 


// 延时函数初始化
void Delay_Config(uint32_t SYSCLK);


// 延时函数 us
void Delay_us(uint32_t us);

// 延时函数 ms
void delay_ms(uint32_t ms);


#endif
