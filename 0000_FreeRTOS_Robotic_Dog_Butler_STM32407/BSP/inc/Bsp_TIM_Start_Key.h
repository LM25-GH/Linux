/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     TIM6 检测 KEY 状态
 @FileName :    Bsp_TIM_Start_Key.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_TIM_START_KEY_H__
#define __BSP_TIM_START_KEY_H__

/********* 导入头文件 *********/
#include "main.h"

typedef enum 
{
    None = 0,       // 无动作
    Expression,     // 机器狗表情
    Display,        // 显示时间、温度、湿度
    Status          // 设备状态
} OLED;

extern volatile OLED OLED_Live;  // 初始化为默认值

/********* 声明函数 *********/
void Tim_Start_Key_Config(uint32_t Psc , uint32_t Arr );
void Tim_Start_Key_NVIC_Config(void);

void TIM_Key_Start(uint8_t key_val, uint8_t key_id , uint8_t * key_state , uint32_t * key_time );

#endif
