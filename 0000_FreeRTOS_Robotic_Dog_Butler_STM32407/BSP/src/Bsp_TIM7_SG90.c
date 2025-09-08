/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     TIM7 控制 四个SG90舵机 刷新时间
 @FileName :    Bsp_TIM7_SG90.c
 @Version :     1.0
****************************************************/


#include "Bsp_TIM7_SG90.h"

void TIM7_SG90_Config(uint32_t Psc , uint32_t Arr )
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7,ENABLE);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_Period=Arr;
    TIM_TimeBaseInitStruct.TIM_Prescaler=Psc;
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;

    TIM_TimeBaseInit(TIM7,&TIM_TimeBaseInitStruct);

    TIM_Cmd(TIM7,ENABLE);

}

void TIM7_SG90_NVIC_Config(void)
{
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority=1;
    NVIC_InitStruct.NVIC_IRQChannel=TIM7_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;

    NVIC_Init(&NVIC_InitStruct);

    TIM_ITConfig(TIM7,TIM_IT_Update,ENABLE);
}


// 定义舵机的数量
#define NUM_SERVOS 4

// 定义舵机的PWM脉冲宽度范围
#define MIN_PULSE 500
#define MAX_PULSE 2500

// 舵机结构体定义
typedef struct 
{
    uint8_t current_angle;
    uint8_t target_angle;
    int16_t step; // 步长，正数增加角度，负数减少角度
} Servo;

Servo servos[NUM_SERVOS];

void TIM7_IRQHandler(void)
{
    // 检查是否发生TIM7更新中断
    if(TIM_GetITStatus(TIM7, TIM_IT_Update) != RESET)
    {
        // 清除中断标志位
        TIM_ClearITPendingBit(TIM7, TIM_IT_Update);

        // 更新每个舵机的角度
        for (int i = 0; i < NUM_SERVOS; i++) {
            if (servos[i].current_angle < servos[i].target_angle) 
            {
                servos[i].current_angle += 1;
            } else if (servos[i].current_angle > servos[i].target_angle) 
            {
                servos[i].current_angle -= 1;
            }

            // 计算新的PWM脉冲宽度
            uint16_t pulse = MIN_PULSE + (uint32_t)(MAX_PULSE - MIN_PULSE) * servos[i].current_angle / 180;

            // 设置对应通道的PWM脉冲宽度
            switch(i)
            {
                case 0:
                    TIM_SetCompare1(TIM3, pulse);//PA6左前
                    break;
                case 1:
                    TIM_SetCompare2(TIM3, pulse);//PA7右后
                    break;
                case 2:
                    TIM_SetCompare3(TIM2, pulse);//PA2右前
                    break;
                case 3:
                    TIM_SetCompare4(TIM2, pulse);//PA3左后
                    break;
            }
        }
    }
}

void Servo_Set_Target_Angle(uint8_t servo_number, uint8_t angle)
{
    if (angle > 180) angle = 180; // 限制最大角度
    servos[servo_number].target_angle = angle;
}

// 初始化舵机状态
void SH90_90(void)
{
    for (int i = 0; i < NUM_SERVOS; i++) 
    {
        servos[i].current_angle = 90; // 初始角度
        servos[i].target_angle = 90; // 目标角度
    }
}

//前进
void SG90_Advance(void)
{
    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 80);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 60);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 100);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 100);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 80);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 80);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 120);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 80);//PA3左后
    delay_ms(50);
}

//后退
void SG90_Back(void)
{
    Servo_Set_Target_Angle(0, 120);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 60);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(100);

    Servo_Set_Target_Angle(0, 150);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 30);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(100);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(100);


    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 60);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 120);//PA3左后
    delay_ms(100);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 30);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 150);//PA3左后
    delay_ms(100);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(100);

}

//左移
void SG90_Left_Shift(void)
{
    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 120);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 80);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 80);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 100);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 80);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

}

//右移
void SG90_Right_Shift(void)
{
    Servo_Set_Target_Angle(0, 120);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 80);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 80);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 80);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 80);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 100);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 80);//PA3左后
    delay_ms(50);
}

//趴下
void SG90_Get_Down(void)
{
    Servo_Set_Target_Angle(0, 40);//PA6左前
    delay_ms(100);
    Servo_Set_Target_Angle(1, 140);//PA7右后
    delay_ms(100);
    Servo_Set_Target_Angle(2, 140);//PA2右前
    delay_ms(100);
    Servo_Set_Target_Angle(3, 40);//PA3左后
    delay_ms(100);
}

//起立
void SG90_Stand_Up(void)
{
    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);
}

//跳舞
void SG90_Dance(void)
{
    Servo_Set_Target_Angle(0, 60);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 100);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 80);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 120);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 60);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 120);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 80);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 100);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);

    Servo_Set_Target_Angle(0, 90);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);
}

//握手
void SG90_Shake_Hand(void)
{
    Servo_Set_Target_Angle(0, 10);//PA6左前
    delay_ms(50);
    Servo_Set_Target_Angle(1, 90);//PA7右后
    delay_ms(50);
    Servo_Set_Target_Angle(2, 90);//PA2右前
    delay_ms(50);
    Servo_Set_Target_Angle(3, 90);//PA3左后
    delay_ms(50);
}

