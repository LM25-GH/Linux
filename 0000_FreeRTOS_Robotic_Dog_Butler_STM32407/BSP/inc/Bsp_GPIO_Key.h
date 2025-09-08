/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     GPIO接收 Key_USER
 @FileName :    Bsp_GPIO_KEY.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_GPIO_KEY_H__
#define __BSP_GPIO_KEY_H__

#include "stm32f4xx.h"
#include "Delay.h"

// Key编号
#define Key_ID_USER  4

// 时钟
#define Key_Clock_EXTI      RCC_APB2Periph_SYSCFG
#define Key_Clock_USER      RCC_AHB1Periph_GPIOF

// 端口
#define Key_Port_USER   GPIOF

// 引脚
#define Key_PIN_USER    GPIO_Pin_9

// 中断引脚
#define Key_EXTI_Pin_1   EXTI_PinSource9

// 外部中断端口选择
#define Key_EXTI_Port_1  EXTI_PortSourceGPIOF

// 中断线
#define Key_EXTI_Line_1 EXTI_Line9

// NVIC中断线
#define Key_EXTI_IRQn_1 EXTI9_5_IRQn


// Key初始化
void Key_Config(void);

// 中断初始化函数
void Key_EXTI_Config(void);

// Key开
uint8_t Key_Read(void);

#endif
