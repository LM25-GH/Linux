/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     TIM2、TIM3 PWM 控制 四个SG90舵机角度
 @FileName :    Bsp_TIM_SG90.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_TIM_SG90_H__
#define __BSP_TIM_SG90_H__


/********* 导入头文件 *********/
#include "main.h"


/********* 声明函数 *********/

//SG90初始化
void Tim_SG90_Config_TIM2(uint32_t Psc , uint32_t Arr);

void Tim_SG90_Config_TIM3(uint32_t Psc , uint32_t Arr);

/*void Servo_Set_Angle_PA2(uint8_t angle);

void Servo_Set_Angle_PA3(uint8_t angle);

void Servo_Set_Angle_PA6(uint8_t angle);

void Servo_Set_Angle_PA7(uint8_t angle);*/

#endif

