/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     USART6 重定向fputc函数 串口调试
 @FileName :    Bsp_USART_printf.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_USART_PRINTF_H__
#define __BSP_USART_PRINTF_H__

#include "main.h"

/********* 定义设备宏 *********/
#define USART_Printf_BaudRate 9600

void USART_printf_Config(void);

void USART_printf_NVIC_Config(void);

void USART6_SendString(char *str);

void USART_Printf_P_M_Config(void);

void USART6_IRQHandler(void);

void USART_Recv_Cmd(void);

#endif


