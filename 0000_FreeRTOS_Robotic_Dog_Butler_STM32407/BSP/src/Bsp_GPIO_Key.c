/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     GPIO接收 Key_USER
 @FileName :    Bsp_GPIO_KEY.c
 @Version :     1.0
****************************************************/


#include "Bsp_GPIO_KEY.h"

uint8_t key_val     = 0;
uint8_t key_falg    = 0;

//Key初始化
void Key_Config(void)
{
    RCC_AHB1PeriphClockCmd(Key_Clock_USER,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN; 	// 输入模式
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz; // 速度2MHz
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP; 	// 上拉

    GPIO_InitStruct.GPIO_Pin=Key_PIN_USER; 		// 引脚
    GPIO_Init(Key_Port_USER,&GPIO_InitStruct); 	// 初始化
}

void Key_EXTI_Config(void)
{
    RCC_APB2PeriphClockCmd(Key_Clock_EXTI, ENABLE);

    SYSCFG_EXTILineConfig(Key_EXTI_Port_1, Key_EXTI_Pin_1); //配置中断引脚

    EXTI_InitTypeDef EXTI_InitSttruct;

    EXTI_InitSttruct.EXTI_LineCmd=ENABLE; //使能中断线
    EXTI_InitSttruct.EXTI_Mode=EXTI_Mode_Interrupt; //中断模式 
    EXTI_InitSttruct.EXTI_Trigger=EXTI_Trigger_Falling; //下降沿触发

    EXTI_InitSttruct.EXTI_Line=Key_EXTI_Line_1; //中断线
    EXTI_Init(&EXTI_InitSttruct); //初始化中断线

    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=2; //抢占优先级
    NVIC_InitStruct.NVIC_IRQChannelSubPriority=2; //响应优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE; //使能中断

    NVIC_InitStruct.NVIC_IRQChannel=Key_EXTI_IRQn_1; //中断线
    NVIC_Init(&NVIC_InitStruct); //初始化中断
}

void EXTI9_5_IRQHandler(void)
{
    if(EXTI_GetITStatus(Key_EXTI_Line_1)!=RESET)//判断中断线1是否被触发
    {
        EXTI_ClearITPendingBit(Key_EXTI_Line_1); //清除中断线1的中断标志位
        // 处理按键1的逻辑
        key_val= Key_ID_USER; // 设置按键值为1
    }
}


//Key开
uint8_t Key_Read(void)
{
	if(0!=key_val) // 如果按键值不为0
	{
		uint8_t temp = key_val; // 保存当前按键值
		key_val = 0; // 清除按键值
		return temp; // 返回按键值
	}

	return 0; // 如果没有按键被按下，返回0
}

//Key开
/*uint8_t Key_Read(void)
{
    if(!GPIO_ReadInputDataBit(Key_Port_USER , Key_PIN_USER))
    {
        // 延时
        delay_ms(5);
        // 松手判断
        while (!GPIO_ReadInputDataBit(Key_Port_USER , Key_PIN_USER)) {}
        // 延时
        delay_ms(5);
        // 返回值
        return Key_ID_USER;
    }
    return 0;
}*/

