/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     OLED 显示信息
 @FileName :    Demo_03.c
 @Version :     1.0
****************************************************/


#include "Demo_03.h"

//显示时间
void RTC_Date(void)
{
    OLED_Clear();
    RTC_Printf();
    OLED_Update();
}

//设备状态
void Equipment_Status(void)
{
    uint8_t LED_D2; // LED1,LED2,LED3
    LED_D2=GPIO_ReadInputDataBit(GPIOF, GPIO_Pin_8);

    OLED_Clear();
	
    LED_State(48,LED_ID_D2,LED_D2);

    OLED_Update();
}

//机器狗表情
void OLED_SG90(void)
{
    OLED_Clear();
    OLED_ShowString(43,0,"@@@@@@@",OLED_6X8);
    OLED_ShowString(37,8,"@       @",OLED_6X8);
    OLED_ShowString(31,16,"@  O   O  @",OLED_6X8);
    OLED_ShowString(31,24,"@    |    @",OLED_6X8);
    OLED_ShowString(31,32,"@   \\_/   @",OLED_6X8);
    OLED_ShowString(37,40,"@       @",OLED_6X8);
    OLED_ShowString(43, 48,"@@@@@@@",OLED_6X8);
    OLED_ShowString(40, 56,"LiaoMing",OLED_6X8);
    OLED_Update();
}



