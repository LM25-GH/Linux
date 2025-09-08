/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     USART1 与 ASRPRO 通讯
 @FileName :    Bsp_USART1_ASRPRO.c
 @Version :     1.0
****************************************************/


#include "Bsp_USART1_ASRPRO.h"

// 设备初始化函数
void USART1_ASRPRO_Config(void)
{
    RCC_AHB1PeriphClockCmd(USART1_ASRPRO_GPIO_Clook, ENABLE);
    RCC_APB2PeriphClockCmd(USART1_ASRPRO_USART1_Clook, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;                               // 复用功能
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;                             // 推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;                          // 速度50MHz
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;                               // 上拉
    GPIO_InitStruct.GPIO_Pin = USART1_ASRPRO_PIN_RX | USART1_ASRPRO_PIN_TX; // 引脚

    GPIO_Init(USART1_ASRPRO_Port, &GPIO_InitStruct); // 初始化

    GPIO_PinAFConfig(USART1_ASRPRO_Port, USART1_ASRPRO_GPIO_PinSource_RX, USART1_ASRPRO_GPIO_AF_USART1); // 复用功能配置
    GPIO_PinAFConfig(USART1_ASRPRO_Port, USART1_ASRPRO_GPIO_PinSource_TX, USART1_ASRPRO_GPIO_AF_USART1); // 复用功能配置

    USART_InitTypeDef USART_InitStruct;
    USART_InitStruct.USART_BaudRate = USART1_ASRPRO_BaudRate;                    // 波特率9600
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;                     // 数据位8位
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;                 // 发送和接收模式
    USART_InitStruct.USART_StopBits = USART_StopBits_1;                          // 停止位1位
    USART_InitStruct.USART_Parity = USART_Parity_No;                             // 无奇偶校验
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件流控制

    USART_Init(USART1_ASRPRO_USART1_ID, &USART_InitStruct); // 初始化USART1

    USART_Cmd(USART1_ASRPRO_USART1_ID, ENABLE); // 使能USART1
}

// 中断初始化
void USART1_ASRPRO_NVIC_Config(void)
{
    // 配置中断控制器 NVIC
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = USART1_ASRPRO_NVIC_IRQn; // 中断通道号
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;     // 抢占优先级（建议从1开始）
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;            // 子优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;               // 使能中断通道

    NVIC_Init(&NVIC_InitStruct); // 初始化 NVIC

    USART_ITConfig(USART1_ASRPRO_USART1_ID, USART_IT_RXNE, ENABLE); // 使能接收非空中断

    USART_ITConfig(USART1_ASRPRO_USART1_ID, USART_IT_IDLE, ENABLE); // 使能空闲中断
}

void USART1_SendString(char *string)
{
    for (size_t i = 0; i < strlen(string); i++)
    {
        // 检测发送是否完成
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
            ;

        // 清除标志位
        USART_ClearFlag(USART1, USART_FLAG_TXE);

        // 发送数据
        USART_SendData(USART1, string[i]);
        //printf("a!");
    }
}

char USART1_ASRPRO_Recv_str; // 接收字符串缓冲区

volatile MovementCommand keepAdvancing=NONE;  // 初始化为默认值

void USART1_IRQHandler(void)
{
    if (USART_GetFlagStatus(USART1, USART_IT_RXNE) != RESET) // 判断接收中断标志位是否被设置
    {
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); // 清除接收中断标志位

        USART1_ASRPRO_Recv_str = USART_ReceiveData(USART1); // 接收数据
        
        printf("USART1_ASRPRO_Recv_str:%c\n", USART1_ASRPRO_Recv_str);
        keepAdvancing = NONE;

        // 处理不同的串口命令
        switch (USART1_ASRPRO_Recv_str)
        {
        case 'B': // 蜂鸣器切换
            //Beep_Toggle();
            break;

        case 'E': // 关闭所有设备
            /*LED_Off(LED_ID_1);
            LED_Off(LED_ID_2);
            LED_Off(LED_ID_3);*/
            LED_Off(LED_ID_D2);

            /*Beep_Off();
            Moto_Off();
            FAN_Off();*/
            break;

        case 'D': // 同时切换多个 LED
            /*LED_Toggle(LED_ID_1);
            LED_Toggle(LED_ID_2);
            LED_Toggle(LED_ID_3);*/
            LED_Toggle(LED_ID_D2);
            break;

        case 'M': // 电机切换
            //Moto_Toggle();
            break;

        case 'F': // 风扇切换
            //FAN_Toggle();
            break;

        // 机器狗控制指令
        case 'G': // 趴下
            keepAdvancing = LIE_DOWN;   // 趴下 ('G')
            break;

        case 'S': // 起立
            keepAdvancing = STAND;      // 起立/停止 ('S')
            break;

        case 'A': // 前进（持续）
            keepAdvancing = FORWARD;    // 前进 ('A')
            break;

        case 'H': // 后退（持续）
            keepAdvancing = BACKWARD;   // 后退 ('H')
            break;

        case 'L': // 左移（持续）
            keepAdvancing = LEFT;       // 左移 ('L')
            break;

        case 'R': // 右移（持续）
            keepAdvancing = RIGHT;      // 右移 ('R')
            break;
        case 'W': // 跳舞（持续）
            keepAdvancing = Dance;      // 跳舞 ('W')
            break;
        case 'K': // 握手（持续）
            keepAdvancing = Hand;       // 握手 ('K')
            break;
        }
    }

    if (USART_GetITStatus(USART1, USART_IT_IDLE) != RESET) // 判断空闲中断标志位是否被设置
    {
        uint16_t temp;
        temp = USART1->SR; // 读取状态寄存器
        temp = USART1->DR; // 读取数据寄存器，清除IDLE中断标志位

    }
}

