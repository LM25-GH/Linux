/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     主函数
 @FileName :    main.h
 @Version :     1.0
****************************************************/


#ifndef __MAIN_H__
#define __MAIN_H__

#include "stdio.h"
#include "string.h"
#include "stdbool.h"
#include "stm32f4xx.h"

#include "Bsp_GPIO_LED.h"
#include "Bsp_GPIO_KEY.h"

#include "Delay.h"
#include "Bsp_RTC.h"

#include "Bsp_USART_printf.h"
#include "Bsp_USART3_ESP8266.h"
#include "Bsp_ESP8266_WIFI_TCP.h"

#include "Bsp_USART1_ASRPRO.h"
#include "Bsp_TIM_SG90.h"
#include "Bsp_TIM7_SG90.h"

#include "OLED_Data.h"
#include "OLED.h"

#include "Demo_03.h"

// 包含必要的FreeRTOS头文件
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"

extern int Delay_SysTick;

void Main_Config(void);



#endif
