/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     TIM6 检测 KEY 状态
 @FileName :    Bsp_TIM_Start_Key.c
 @Version :     1.0
****************************************************/


#include "Bsp_TIM_Start_Key.h"

void Tim_Start_Key_Config(uint32_t Psc, uint32_t Arr)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_Period = Arr;
    TIM_TimeBaseInitStruct.TIM_Prescaler = Psc;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;

    TIM_TimeBaseInit(TIM6, &TIM_TimeBaseInitStruct);

    TIM_Cmd(TIM6, ENABLE);
}

void Tim_Start_Key_NVIC_Config(void)
{
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannel = TIM6_DAC_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&NVIC_InitStruct);

    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);
}

#define KEY_IDLE 1    // 松开状态，按键未被按下
#define KEY_PRESS 2   // 检测到按下，等待确认是否稳定（消抖）
#define KEY_HOLD 3    // 按住状态，按键稳定按下，开始计时
#define KEY_RELEASE 4 // 检测到松开，判断短按或长按

#define KEY_Def_State (*key_state)
#define KEY_Def_Time (*key_time)

static uint8_t key_val_1 = 1; // 当前按键状态
static uint8_t key_val_2 = 1; // 当前按键状态
static uint8_t key_val_3 = 1; // 当前按键状态
static uint8_t key_val_4 = 1; // 当前按键状态

static uint8_t key_state_1 = KEY_IDLE; // 当前按键状态
static uint8_t key_state_2 = KEY_IDLE; // 当前按键状态
static uint8_t key_state_3 = KEY_IDLE; // 当前按键状态
static uint8_t key_state_4 = KEY_IDLE; // 当前按键状态

static uint32_t key_time_1 = 0; // 按键按下持续时间
static uint32_t key_time_2 = 0; // 按键按下持续时间
static uint32_t key_time_3 = 0; // 按键按下持续时间
static uint32_t key_time_4 = 0; // 按键按下持续时间

static uint32_t Beep_time = 0; // 蜂鸣器按下持续时间（单位：10ms）

void TIM_Key_Start(uint8_t key_val, uint8_t key_id, uint8_t *key_state, uint32_t *key_time)
{
    // 状态检测
    switch (KEY_Def_State)
    {
    case KEY_IDLE: // 未按下状态
        if (0 == key_val)
        {
            // 切换状态
            KEY_Def_State = KEY_PRESS;
            // 计时清空
            KEY_Def_Time = 0;
        }
        break;
    case KEY_PRESS: // 按下状态
        if (0 == key_val)
        {
            KEY_Def_Time++;
            if (2 == KEY_Def_Time)
            {
                // 切换状态
                KEY_Def_State = KEY_HOLD;
                // 计时清空
                KEY_Def_Time = 0;
                // 启动蜂鸣器  10ms
                Beep_time = 5;
            }
        }
        else
        {
            // 切换状态   回到未按下状态
            KEY_Def_State = KEY_IDLE;
        }
        break;
    case KEY_HOLD: // 按住状态
        if (0 == key_val)
        {
            KEY_Def_Time++;
            if (KEY_Def_Time == 100)
            {
                // 启动蜂鸣器  10ms
                Beep_time = 20;
            }
        }
        else
        {
            // 切换状态
            KEY_Def_State = KEY_RELEASE;
        }
        break;
    case KEY_RELEASE:
        if (KEY_Def_Time >= 100) // 长按
        {
            printf("%d长按按下\r\n", key_id);
        }
        else // 短按
        {
            printf("%d短按按下\r\n", key_id);
        }
        KEY_Def_State = KEY_IDLE;

        break;
    }
}

volatile OLED OLED_Live = None; // 初始化为默认值

void TIM6_DAC_IRQHandler(void)
{
    static uint8_t state1 = 0;         // 使用静态变量保持状态值
    static uint8_t last_key_val_1 = 1; // 上次按键状态，初始为高电平(假设高电平为释放状态)

    if (TIM_GetITStatus(TIM6, TIM_IT_Update) != RESET)
    {
        // 检测按钮的值
        key_val_1 = GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_9);
        key_val_2 = GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_8);
        key_val_3 = GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_5);
        key_val_4 = GPIO_ReadInputDataBit(GPIOF, GPIO_Pin_9);

        TIM_Key_Start(key_val_1, 1, &key_state_1, &key_time_1);
        TIM_Key_Start(key_val_2, 2, &key_state_2, &key_time_2);
        TIM_Key_Start(key_val_3, 3, &key_state_3, &key_time_3);
        TIM_Key_Start(key_val_4, 4, &key_state_4, &key_time_4);

        // 按键1的下降沿检测（从高变低）
        if (last_key_val_1 == 1 && key_val_1 == 0)
        {
            state1++;
            if (state1 > 3) // 循环状态
            {
                state1 = 1;
            }
            printf("state1 changed to: %d\n", state1);
        }
        last_key_val_1 = key_val_1; // 保存当前按键状态

        OLED_Live = None;
        // 根据状态执行不同功能
        switch (state1)
        {
        case 1:
            OLED_Live = Expression;     //机器狗表情
            break;
        case 2:
            OLED_Live = Display;        //显示时间、温度、湿度
            break;
        case 3:
            OLED_Live = Status;         //设备状态
            break;
        }

        // 蜂鸣器管理
        if (Beep_time > 0)
        {
            Beep_time--;
            // Beep_On();
        }
        else
        {
            // Beep_Off();
        }
        // 清除中断
        TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
    }
}
