/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     主函数
 @FileName :    main.c
 @Version :     1.0
****************************************************/


#include "main.h"

int Delay_SysTick=1;

void LED_USER( )
{
    printf("LED_USER启动\n");
    while(1)
    {
        LED_Toggle(LED_ID_D2);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    
}

void OLED( )
{
    printf("OLED启动\n");
    	
    while(1)
    {
		OLED_Clear();
		OLED_ShowImage(0,0,128,64,OLED_SG90_bq1);
		OLED_Update();
        
        vTaskDelay(pdMS_TO_TICKS(500));
        
		OLED_Clear();
		OLED_ShowImage(0,0,128,64,OLED_SG90_bq2);
		OLED_Update();

		vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void SG90_Task( )
{
    printf("SG90启动\n");
    	
    while(1)
    {
        if (keepAdvancing == FORWARD) 
        {
            SG90_Advance(); // 持续前进
        } else if (keepAdvancing == BACKWARD) 
        {
            SG90_Back(); // 持续后退
        } else if (keepAdvancing == LEFT) 
        {
            SG90_Left_Shift(); // 持续左移
        } else if (keepAdvancing == RIGHT) 
        {
            SG90_Right_Shift(); // 持续右移
        } else if (keepAdvancing == STAND) 
        {
            SG90_Stand_Up(); // 起立
        } else if (keepAdvancing == LIE_DOWN) 
        {
            SG90_Get_Down(); // 趴下
        } else if (keepAdvancing == Dance) 
        {
            SG90_Dance(); // 跳舞
        } else if (keepAdvancing == Hand) 
        {
            SG90_Shake_Hand(); // 握手
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void TCP_Connect()
{
	while(1)
	{
		if(USART3_ESP8266_TCP_Connect_Flag==0)
		{
			char Send_CMD[128];
			printf("fTCP_Connect=0\n");
			sprintf(Send_CMD,"AT+CIPSTART=\"TCP\",\"%s\",%d\r\n","192.168.10.81" , 8080);
			USART3_ESP8266_Send_AT_CMD(Send_CMD);
			if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
			{
				printf("TCP 连接成功\r\n");
				printf("fTCP_Connect=1\n");
				USART3_ESP8266_TCP_Connect_Flag=1;				
			}	

		}
		vTaskDelay(pdMS_TO_TICKS(500));
	}
	
}

void Key_user()
{
	while(1)
	{
		if(Key_Read()!=0)
		{	
			USART3_ESP8266_TCP_Send_Data("Key_user_k");
			vTaskDelay(pdMS_TO_TICKS(500));
		}
		vTaskDelay(pdMS_TO_TICKS(500));
	}
}


int main(void)
{
    Main_Config(); // 初始化外设
    
    USART3_ESP8266_WIFI_Connect("LMCP","001204LM"); // 连接WIFI
	USART3_ESP8266_TCP_Connect("192.168.10.81" , 8080); // 连接TCP服务器	

	
	Delay_SysTick=0;	

    // 创建任务 
    // xTaskCreate(LED_USER, "LED_USER", 128, NULL, 1, NULL );
	
	xTaskCreate(Key_user, "Key_user", 128, NULL, 1, NULL );
	xTaskCreate(TCP_Connect, "TCP_Connect", 128, NULL, 1, NULL );
	xTaskCreate(OLED, "OLED", 128, NULL, 2, NULL);
    xTaskCreate(SG90_Task, "机械狗运动", 128, NULL, 3, NULL);

	
	printf("任务创建成功，启动调度器...\n");
	
	// 启动任务调度器
    vTaskStartScheduler();
	
    while (1)
    {
        // 处理错误情况
        printf("调度器启动失败!\n");
    }
}

void Main_Config(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);         // 设置中断优先级分组（抢占+响应优先级分配方式）

    Delay_Config(168);                                      // 延时初始化
	
    LED_Config();                                           // LED初始化
		
	Key_Config();											// Key初始化
	Key_EXTI_Config();										// Key中断线初始化
	
    USART_printf_Config();                                  // USART6初始化
    USART_printf_NVIC_Config();                             // USART6中断初始化
    //USART_Printf_P_M_Config();                              // DMA_P_M初始化

    USART3_ESP8266_Config();                                //ESP8266 WIFI TCP初始化
    USART3_ESP8266_NVIC_Config();                           //ESP8266 WIFI TCP中断初始化
    // USART3_ESP8266_P_M_Config();                            //ESP8266 WIFI TCP DMA_P_M初始化

    RTC_Time_Config();                                      // RTC 时钟 初始化
    // RTC_Alarm_Config();                                     // 闹钟初始化
    
    Tim_SG90_Config_TIM2(83, 20000 - 1);                    // 舵机 20ms 一个 周期   频率 50hz
    Tim_SG90_Config_TIM3(83, 20000 - 1);

    TIM7_SG90_Config(8399, 24);                             // 舵机定时器初始化
    TIM7_SG90_NVIC_Config();

    USART1_ASRPRO_Config();                                 // 语音模块初始化
    USART1_ASRPRO_NVIC_Config();
	
    OLED_Init();                                            // OLED初始化
    OLED_SG90();                                            // OLED 机械狗表情初始化
    SH90_90();                                              // 机械狗初始化
}
