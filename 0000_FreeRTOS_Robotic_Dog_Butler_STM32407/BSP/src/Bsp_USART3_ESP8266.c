/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     USART3 复用 ESP8266
 @FileName :    Bsp_USART3_ESP8266.c
 @Version :     1.0
****************************************************/


#include "Bsp_USART3_ESP8266.h"

// 接收数据字符
char USART3_ESP8266_Recv_ch;

// 接收数据字符串
char USART3_ESP8266_Recv_str[USART3_ESP8266_RECV_MAX];

// 接收数据字符串下标
uint16_t USART3_ESP8266_Recv_Index = 0;

// 接收完成标志位
uint16_t USART3_ESP8266_Recv_Flag = 0;

// 连接完成标志位
uint16_t USART3_ESP8266_TCP_Connect_Flag;


// 设备初始化函数
void USART3_ESP8266_Config(void)
{
    RCC_AHB1PeriphClockCmd(USART3_ESP8266_GPIO_Clook,ENABLE);
    RCC_APB1PeriphClockCmd(USART3_ESP8266_USART3_Clook,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF; //复用功能
    GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽输出
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz; //速度50MHz
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP; //上拉
    GPIO_InitStruct.GPIO_Pin=USART3_ESP8266_PIN_RX | USART3_ESP8266_PIN_TX; //引脚

    GPIO_Init(USART3_ESP8266_Port,&GPIO_InitStruct); //初始化

    GPIO_PinAFConfig(USART3_ESP8266_Port,USART3_ESP8266_GPIO_PinSource_RX,USART3_ESP8266_GPIO_AF_USART3); //复用功能配置
    GPIO_PinAFConfig(USART3_ESP8266_Port,USART3_ESP8266_GPIO_PinSource_TX,USART3_ESP8266_GPIO_AF_USART3); //复用功能配置

    
    USART_InitTypeDef USART_InitStruct;
    USART_InitStruct.USART_BaudRate=USART3_ESP8266_BaudRate; //波特率115200
    USART_InitStruct.USART_WordLength=USART_WordLength_8b; //数据位8位
    USART_InitStruct.USART_Mode=USART_Mode_Tx | USART_Mode_Rx; //发送和接收模式
    USART_InitStruct.USART_StopBits=USART_StopBits_1; //停止位1位
    USART_InitStruct.USART_Parity=USART_Parity_No; //无奇偶校验
    USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None; //无硬件流控制

    USART_Init(USART3_ESP8266_USART3_ID,&USART_InitStruct); //初始化USART3

    USART_Cmd(USART3_ESP8266_USART3_ID,ENABLE); //使能USART3     
}

//中断初始化
void USART3_ESP8266_NVIC_Config(void)
{
    // 配置中断控制器 NVIC
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = USART3_ESP8266_NVIC_IRQn;    // 中断通道号
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;         // 抢占优先级（建议从1开始）
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;                // 子优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;                   // 使能中断通道

    NVIC_Init(&NVIC_InitStruct); // 初始化 NVIC
	
	USART_ITConfig(USART3_ESP8266_USART3_ID, USART_IT_RXNE, ENABLE);   // 使能接收非空中断

    USART_ITConfig(USART3_ESP8266_USART3_ID, USART_IT_IDLE, ENABLE); // 使能空闲中断
}

void USART3_IRQHandler(void)
{
    // 判读接收寄存器非空
    if (USART_GetITStatus(USART3_ESP8266_USART3_ID, USART_IT_RXNE) != RESET)
    {
        // 清空中断标志位
        USART_ClearITPendingBit(USART3_ESP8266_USART3_ID, USART_IT_RXNE);
        // 读取数据  1 字节
        USART3_ESP8266_Recv_ch = USART_ReceiveData(USART3_ESP8266_USART3_ID);

        if (USART3_ESP8266_Recv_Index < USART3_ESP8266_RECV_MAX) // 判断是否越界
        {
            USART3_ESP8266_Recv_str[USART3_ESP8266_Recv_Index++] = USART3_ESP8266_Recv_ch;
        }
        else
        {
            USART3_ESP8266_Recv_Index = 0; // 数据越界 清空
        }
        
    }

    if (USART_GetITStatus(USART3_ESP8266_USART3_ID, USART_IT_IDLE) != RESET)
    {
        uint16_t temp;
        // 先读取SR 寄存器
        temp = USART3->SR;
        // 再读取DR 寄存器
        temp = USART3->DR;

        // 处理标志位
        USART3_ESP8266_Recv_Flag = 1;
        // 追加尾部 0
        USART3_ESP8266_Recv_str[USART3_ESP8266_Recv_Index] = '\0';
        // 打印数据
        //printf("%s\r\n", USART3_ESP8266_Recv_str);

        // 调用命令处理函数  设备控制名
        if (USART3_ESP8266_TCP_Connect_Flag)
        {
            //printf("设备控制启动成功\r\n");
            USART3_ESP8266_Recv_Cmd();
        }
    }
}

//
void USART3_ESP8266_Recv_Cmd(void)
{
    if(RESET!=USART3_ESP8266_Recv_Flag)
    {
        printf("USART3_ESP8266_Recv_str:%s\n", USART3_ESP8266_Recv_str);
        keepAdvancing = NONE;
        // 处理接收到的命令
		if(strstr(USART3_ESP8266_Recv_str,"CLOSED"))
        {
            USART3_ESP8266_TCP_Connect_Flag=0;
			printf("TCP_Connect=0\n");
        }
		else if(strstr(USART3_ESP8266_Recv_str,"LED_D2"))
        {
            LED_Toggle(LED_ID_D2);
			//USART3_ESP8266_TCP_Send_Data("已收到\r\n");
			//USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
        }
        else if(strstr(USART3_ESP8266_Recv_str,"LED_D2k"))
        {			
			LED_On(LED_ID_D2);						  // LED_D2 开	
        }
		else if(strstr(USART3_ESP8266_Recv_str,"LED_D2g"))
        {
			LED_Off(LED_ID_D2);						  // LED_D2 关
        }
        else if(strstr(USART3_ESP8266_Recv_str,"GG")) // 趴下 ('G')
        {
            keepAdvancing = LIE_DOWN;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"SS")) // 起立/停止 ('S')
        {
            keepAdvancing = STAND;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"AA")) // 前进 ('A')
        {
            keepAdvancing = FORWARD;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"HH")) // 后退 ('H')
        {
            keepAdvancing = BACKWARD;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"LL")) // 左移 ('L')
        {
            keepAdvancing = LEFT;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"RR")) // 右移 ('R')
        {
            keepAdvancing = RIGHT;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"WW")) // 跳舞 ('W')
        {
            keepAdvancing = Dance;
        }
        else if(strstr(USART3_ESP8266_Recv_str,"KK")) // 握手 ('K')
        {
            keepAdvancing = Hand;
        }

        USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
    }
}


