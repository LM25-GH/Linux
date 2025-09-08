/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     USART1 与 ASRPRO 通讯
 @FileName :    Bsp_USART1_ASRPRO.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_USART1_ASRPRO_H__
#define __BSP_USART1_ASRPRO_H__

#include "main.h"

typedef enum 
{
    NONE = 0,   // 无动作
    FORWARD,    // 前进 ('A')
    BACKWARD,   // 后退 ('H')
    LEFT,       // 左移 ('L')
    RIGHT,      // 右移 ('R')
    STAND,      // 起立/停止 ('S')
    LIE_DOWN,   // 趴下 ('G')
    Dance,      // 跳舞 ('W')
    Hand        // 握手 ('K')
} MovementCommand;

extern volatile MovementCommand keepAdvancing;  // 初始化为默认值


/********* 定义设备宏 *********/
#define USART1_ASRPRO_BaudRate 9600

//时钟
#define USART1_ASRPRO_USART1_Clook         RCC_APB2Periph_USART1
#define USART1_ASRPRO_GPIO_Clook           RCC_AHB1Periph_GPIOA

//端口      
#define USART1_ASRPRO_Port                 GPIOA

//引脚  
#define USART1_ASRPRO_PIN_RX               GPIO_Pin_10
#define USART1_ASRPRO_PIN_TX               GPIO_Pin_9

//复用引脚
#define USART1_ASRPRO_GPIO_PinSource_RX    GPIO_PinSource9
#define USART1_ASRPRO_GPIO_PinSource_TX    GPIO_PinSource10

//复用功能
#define USART1_ASRPRO_GPIO_AF_USART1       GPIO_AF_USART1

//串口号    
#define USART1_ASRPRO_USART1_ID            USART1

//NVIC中断线            
#define USART1_ASRPRO_NVIC_IRQn            USART1_IRQn

/********* 声明函数 *********/
// 设备初始化函数
void USART1_ASRPRO_Config(void);

//中断初始化
void USART1_ASRPRO_NVIC_Config(void);

void USART1_SendString(char *string);

void USART1_IRQHandler(void);

#endif

