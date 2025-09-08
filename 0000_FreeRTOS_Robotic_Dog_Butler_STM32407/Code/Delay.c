/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     精确 微秒级、毫秒级 延时
 @FileName :    Delay.c
 @Version :     1.0
****************************************************/


#include "Delay.h"

// 微秒   21
uint32_t DelayTime_us = 0;

// 延时函数初始化  SYSCLK = 168
void Delay_Config(uint32_t SYSCLK)
{
  // 配置时钟
  SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);

  // 1us 振动的次数
  // 168M / 8 = 21M
  DelayTime_us = SYSCLK / 8;
}

// 微秒级延时（使用FreeRTOS的空闲时间）
void Delay_us(uint32_t us)
{
    if (Delay_SysTick==0) 
	{
        // 如果调度器已启动，使用FreeRTOS的延时
		vTaskDelay(pdMS_TO_TICKS(us / 1000)); // 转换为毫秒
		// 计算微秒对应的周期数
		/*volatile uint32_t count = us * (SystemCoreClock / 1000000) / 10;// SystemCoreClock:设置为168MHz
    
		for(volatile uint32_t i = 0; i < count; i++) 
		{
			__NOP();  // 空操作指令，增加循环时间
		}*/
    } 
	else 
	{
        // 如果调度器未启动，使用 滴答定时器 延时
		uint32_t temp = DelayTime_us * us;

		// 设定自动重装值  ==  21
		// 设定初始值
		SysTick->VAL = 0;
		// 设定重装载计数器的值
		SysTick->LOAD = temp;
		// 使能定时器
		SysTick->CTRL |= 0x01;

		// 等待时间到达
		while (((SysTick->CTRL >> 16) & 0x01) == 0)
		{
		}

		// 初始化
		SysTick->VAL = 0;
		// 失能定时器
		SysTick->CTRL &= ~(0x01);
    }
}

// 毫秒级的延时
void delay_ms(uint32_t ms) 
{
	if (Delay_SysTick==0) 
	{
        // 如果调度器已启动，使用FreeRTOS的延时
        vTaskDelay(pdMS_TO_TICKS(ms));
    } 
	else 
	{
        // 如果调度器未启动，使用 滴答定时器 延时
        for (uint32_t i = 0; i < ms; i++) 
		{
            Delay_us(1000);
        }
    }
}

