/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     USART3 复用 ESP8266
 @FileName :    Bsp_USART3_ESP8266.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_USART3_ESP8266_H__
#define __BSP_USART3_ESP8266_H__

#include "main.h"


// 连接完成标志位
extern uint16_t USART3_ESP8266_TCP_Connect_Flag;

/********* 定义设备宏 *********/
#define USART3_ESP8266_BaudRate 115200
#define USART3_ESP8266_RECV_MAX 1024

//时钟
#define USART3_ESP8266_USART3_Clook         RCC_APB1Periph_USART3
#define USART3_ESP8266_GPIO_Clook           RCC_AHB1Periph_GPIOB

//端口      
#define USART3_ESP8266_Port                 GPIOB

//引脚  
#define USART3_ESP8266_PIN_RX               GPIO_Pin_10
#define USART3_ESP8266_PIN_TX               GPIO_Pin_11

//复用引脚
#define USART3_ESP8266_GPIO_PinSource_RX    GPIO_PinSource10
#define USART3_ESP8266_GPIO_PinSource_TX    GPIO_PinSource11

//复用功能
#define USART3_ESP8266_GPIO_AF_USART3       GPIO_AF_USART3

//串口号    
#define USART3_ESP8266_USART3_ID            USART3

//NVIC中断线            
#define USART3_ESP8266_NVIC_IRQn            USART3_IRQn

/********* 声明函数 *********/
// 设备初始化函数
void USART3_ESP8266_Config(void);

//中断初始化
void USART3_ESP8266_NVIC_Config(void);

//
void USART3_IRQHandler(void);

//
void USART3_ESP8266_Recv_Cmd(void);

#endif
