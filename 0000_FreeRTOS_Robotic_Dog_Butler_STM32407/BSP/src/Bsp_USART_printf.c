/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     USART6 重定向fputc函数 串口调试
 @FileName :    Bsp_USART_printf.c
 @Version :     1.0
****************************************************/


#include "Bsp_USART_printf.h"

void USART_printf_Config(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART6,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF; //复用功能
    GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽输出
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz; //速度50MHz
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP; //上拉

    GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9 |GPIO_Pin_14; //引脚
    GPIO_Init(GPIOG,&GPIO_InitStruct); //初始化

    GPIO_PinAFConfig(GPIOG,GPIO_PinSource9,GPIO_AF_USART6); //复用功能配置
    GPIO_PinAFConfig(GPIOG,GPIO_PinSource14,GPIO_AF_USART6); //复用功能配置

    
    USART_InitTypeDef USART_InitStruct;
    USART_StructInit(&USART_InitStruct); //结构体成员初始化

    USART_Init(USART6,&USART_InitStruct); //初始化USART6

    USART_Cmd(USART6,ENABLE); //使能USART6     
}

void USART_printf_NVIC_Config(void)
{
    // 配置中断控制器 NVIC
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = USART6_IRQn;                  // 中断通道号
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;          // 抢占优先级（建议从1开始）
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;                 // 子优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;                    // 使能中断通道

    NVIC_Init(&NVIC_InitStruct); // 初始化 NVIC
	
	USART_ITConfig(USART6, USART_IT_RXNE, ENABLE);   // 使能接收非空中断

    USART_ITConfig(USART6, USART_IT_IDLE, ENABLE); // 使能空闲中断
}

void USART6_SendString(char *str)
{
    while (* str)
    {
        while (USART_GetFlagStatus(USART6,USART_FLAG_TXE)== RESET); //等待发送缓冲区空
        //USART_FLAG_TXE: 发送缓冲区空标志位
        
        USART_SendData(USART6, *str); //发送数据
        
        while(USART_GetFlagStatus(USART6,USART_FLAG_TC) == RESET); //等待发送完成
        //USART_FLAG_TC: 发送完成标志位

        str++; //指向下一个字符
        
    }
    
}

#define RECV_MAX 32
char Recv_str[RECV_MAX]; //接收字符串缓冲区
uint16_t Recv_Flag=0;

void USART6_IRQHandler(void)
{
    if(USART_GetITStatus(USART6,USART_IT_IDLE)!=RESET)//判断空闲中断标志位是否被设置
    {
        uint16_t temp;
        temp=USART6->SR; //读取状态寄存器
        temp=USART6->DR; //读取数据寄存器，清除IDLE中断标志位

        Recv_Flag=1;                                                //设置接收完成标志位
        printf("\n收到数据:%s\r\n",Recv_str);                         //打印接收到的数据

        USART_Recv_Cmd();                                           //处理接收到的命令                        

        memset(Recv_str,0,sizeof(Recv_str));                        //清空接收缓冲区
    }
}

void USART_Recv_Cmd(void)
{
    if(RESET!=Recv_Flag)
    {
        Recv_Flag=RESET; //清除接收完成标志位
        // 处理接收到的命令
        if(strstr(Recv_str,"LED_D2"))
        {
            LED_Toggle(LED_ID_D2);
        }
    }
}

// 重定向fputc函数到USART6
int fputc(int ch,FILE *f)
{
    while((USART6->SR & USART_FLAG_TXE)==RESET); //等待发送缓冲区空

    USART6->DR=(uint8_t)ch; //发送数据

    return ch; //返回发送的字符
}



