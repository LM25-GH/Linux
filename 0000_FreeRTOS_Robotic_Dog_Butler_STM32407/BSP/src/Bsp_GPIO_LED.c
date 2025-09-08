/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     GPIO控制 LED_D2
 @FileName :    Bsp_GPIO_LED.c
 @Version :     1.0
****************************************************/


#include "Bsp_GPIO_LED.h"

//LED初始化
void LED_Config(void)
{
    RCC_AHB1PeriphClockCmd(LED_Clock_D2,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_OUT; //输出模式
    GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽输出
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz; //速度2MHz
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP; //上拉

    GPIO_InitStruct.GPIO_Pin=LED_PIN_D2; //引脚
    GPIO_Init(LED_Port_D2,&GPIO_InitStruct); //初始化

    GPIO_SetBits(LED_Port_D2, LED_PIN_D2); //LED D2关
}

//LED开
void LED_On(uint8_t LED_id)
{
   GPIO_ResetBits(LED_Port_D2, LED_PIN_D2); //LED D2开
}

//LED关
void LED_Off(uint8_t LED_id)
{
   GPIO_SetBits(LED_Port_D2, LED_PIN_D2); //LED D2关
}

//LED翻转
void LED_Toggle(uint8_t LED_id)
{
   GPIO_ToggleBits(LED_Port_D2, LED_PIN_D2); //LED D2关
}

// LED状态
void LED_State(uint16_t y ,uint8_t LED_id,uint8_t State)
{
    if(LED_id!=0)
    {
        if(State==1)
        {
            OLED_Printf(0, y,OLED_8X16,"LED%d:ON",LED_id);// LED状态
        }
        else if(LED_id!=4)
        {
            OLED_Printf(0, y,OLED_8X16,"LED%d:OFF",LED_id);// LED状态
        }

        if(LED_id==4)
        {
            if(State==0)
            {
                OLED_Printf(0, y,OLED_8X16,"LED%d:ON",LED_id);// LED状态
            }
            else
            {
                OLED_Printf(0, y,OLED_8X16,"LED%d:OFF",LED_id);// LED状态
            }
        }
        
    }

}


