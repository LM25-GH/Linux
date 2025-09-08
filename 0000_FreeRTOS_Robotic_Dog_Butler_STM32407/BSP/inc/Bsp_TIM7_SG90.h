/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     TIM7 控制 四个SG90舵机 刷新时间
 @FileName :    Bsp_TIM7_SG90.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_TIM7_SG90_H__
#define __BSP_TIM7_SG90_H__


/********* 导入头文件 *********/
#include "stm32f4xx.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "Bsp_TIM_SG90.h"
#include "Delay.h"

// 定义舵机数量
#define SERVO_NUM 4

/********* 声明函数 *********/

void TIM7_SG90_Config(uint32_t Psc , uint32_t Arr );

void TIM7_SG90_NVIC_Config(void);

void Servo_Set_Target_Angle(uint8_t servo_number, uint8_t angle);

// 初始化舵机状态
void SH90_90(void);

//前进
void SG90_Advance(void);//A

//后退
void SG90_Back(void);//H

//左移
void SG90_Left_Shift(void);//L

//右移
void SG90_Right_Shift(void);//R

//趴下
void SG90_Get_Down(void);//G

//起立
void SG90_Stand_Up(void);//S

//跳舞
void SG90_Dance(void);//W

//握手
void SG90_Shake_Hand(void);//K

#endif
