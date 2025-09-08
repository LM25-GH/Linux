/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     TIM2、TIM3 PWM 控制 四个SG90舵机角度
 @FileName :    Bsp_TIM_SG90.c
 @Version :     1.0
****************************************************/


#include "Bsp_TIM_SG90.h"

// TIM3_CH1     PA6
// TIM3_CH2     PA7
// TIM2_CH3     PA2
// TIM2_CH4     PA3

// SG90初始化
void Tim_SG90_Config_TIM2(uint32_t Psc , uint32_t Arr)
{
    //SG90时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);

    //TIM时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF; //复用模式
    GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽输出
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz; //速度2MHz
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP; //上拉

    GPIO_InitStruct.GPIO_Pin=GPIO_Pin_2 | GPIO_Pin_3; //引脚

    GPIO_Init(GPIOA,&GPIO_InitStruct); //初始化

    GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_TIM2);
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource3,GPIO_AF_TIM2);

    //定时器配置
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_Period=Arr;
    TIM_TimeBaseInitStruct.TIM_Prescaler=Psc;
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;

    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);

    //配置 OC 结构体
    TIM_OCInitTypeDef TIM_OCInitStruct;
    TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_Pulse=0;
    TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;
    TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;

    // 写入配置
    TIM_OC3Init(TIM2,&TIM_OCInitStruct);
    TIM_OC4Init(TIM2,&TIM_OCInitStruct);

    // 使能通道预装载功能
    TIM_OC3PreloadConfig(TIM2,TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(TIM2,TIM_OCPreload_Enable);

    // 重装载值使能
    TIM_ARRPreloadConfig(TIM2,ENABLE);

    // 使能输出功能
    TIM_CCxCmd(TIM2 , TIM_Channel_1 , TIM_CCx_Enable);

    // 启动定时器
    TIM_Cmd(TIM2,ENABLE);

}

void Tim_SG90_Config_TIM3(uint32_t Psc , uint32_t Arr)
{
    //SG90时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);

    //TIM时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF; //复用模式
    GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽输出
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz; //速度2MHz
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP; //上拉

    GPIO_InitStruct.GPIO_Pin=GPIO_Pin_6 | GPIO_Pin_7; //引脚

    GPIO_Init(GPIOA,&GPIO_InitStruct); //初始化

    GPIO_PinAFConfig(GPIOA,GPIO_PinSource6,GPIO_AF_TIM3);
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource7,GPIO_AF_TIM3);

    //定时器配置
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_Period=Arr;
    TIM_TimeBaseInitStruct.TIM_Prescaler=Psc;
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;

    TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);

    //配置 OC 结构体
    TIM_OCInitTypeDef TIM_OCInitStruct;
    TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_Pulse=0;
    TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;
    TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;

    // 写入配置
    TIM_OC1Init(TIM3,&TIM_OCInitStruct);
    TIM_OC2Init(TIM3,&TIM_OCInitStruct);

    // 使能通道预装载功能
    TIM_OC1PreloadConfig(TIM3,TIM_OCPreload_Enable);
    TIM_OC2PreloadConfig(TIM3,TIM_OCPreload_Enable);

    // 重装载值使能
    TIM_ARRPreloadConfig(TIM3,ENABLE);

    // 使能输出功能
    TIM_CCxCmd(TIM3 , TIM_Channel_1 , TIM_CCx_Enable);

    // 启动定时器
    TIM_Cmd(TIM3,ENABLE);

}

/**
 * @brief 设置舵机角度
 * @param angle 角度值（0°~180°）
 */
/*void Servo_Set_Angle_PA2(uint8_t angle)
{
    uint16_t pulse;

    if (angle > 180) angle = 180; // 限制最大角度
    pulse = 500 + (uint32_t)(2000 * angle) / 180;

    TIM_SetCompare3(TIM2, pulse); // 设置PWM脉宽
}

void Servo_Set_Angle_PA3(uint8_t angle)
{
    uint16_t pulse;

    if (angle > 180) angle = 180; // 限制最大角度
    pulse = 500 + (uint32_t)(2000 * angle) / 180;

    TIM_SetCompare4(TIM2, pulse); // 设置PWM脉宽
}

void Servo_Set_Angle_PA6(uint8_t angle)
{
    uint16_t pulse;

    if (angle > 180) angle = 180; // 限制最大角度
    pulse = 500 + (uint32_t)(2000 * angle) / 180;

    TIM_SetCompare1(TIM3, pulse); // 设置PWM脉宽
}

void Servo_Set_Angle_PA7(uint8_t angle)
{
    uint16_t pulse;

    if (angle > 180) angle = 180; // 限制最大角度
    pulse = 500 + (uint32_t)(2000 * angle) / 180;

    TIM_SetCompare2(TIM3, pulse); // 设置PWM脉宽
}*/


