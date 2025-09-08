/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     GPIO控制 LED_D2
 @FileName :    Bsp_GPIO_LED.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_GPIO_LED_H__
#define __BSP_GPIO_LED_H__


#include "stm32f4xx.h"
#include "main.h"

//LED编号
#define LED_ID_D2  4

//时钟
#define LED_Clock_D2   RCC_AHB1Periph_GPIOF

//端口
#define LED_Port_D2  GPIOF

//引脚
#define LED_PIN_D2    GPIO_Pin_8

//LED初始化
void LED_Config(void);

//LED开
void LED_On(uint8_t LED_id);

//LED关
void LED_Off(uint8_t LED_id);

//LED翻转
void LED_Toggle(uint8_t LED_id);

// LED状态
void LED_State(uint16_t y ,uint8_t LED_id,uint8_t State);

#endif
