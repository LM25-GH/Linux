/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     RTC 系统时间与日期
 @FileName :    Bsp_RTC.c
 @Version :     1.0
****************************************************/


#include "Bsp_RTC.h"

#define RTC_BKP_DR0_FLAG 30

void RTC_Time_Config(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);

    PWR_BackupAccessCmd(ENABLE);            //允许访问备份域

    RCC_LSEConfig(RCC_LSE_ON);              //启动LSE:外部低速晶振

    while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)==RESET){}

    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);

    RCC_RTCCLKCmd(ENABLE);

    RTC_WaitForSynchro();

    if(RTC_ReadBackupRegister(RTC_BKP_DR0)!=RTC_BKP_DR0_FLAG)
    {
        RTC_InitTypeDef RTC_InitStruct;
        RTC_InitStruct.RTC_HourFormat=RTC_HourFormat_24;    //时制
        RTC_InitStruct.RTC_AsynchPrediv=127;                //异步分频 
        RTC_InitStruct.RTC_SynchPrediv=255;                 //同步分频

        RTC_Init(&RTC_InitStruct);

        //设置时间 初始化时间
        RTC_Init_Time(14,06,00);

        //设置日期 初始化时间
        RTC_Init_Data(25,06,13,5);
        RTC_WriteBackupRegister(RTC_BKP_DR0,RTC_BKP_DR0_FLAG);
    }
    
}

//设置时间接口函数
static void RTC_Init_Time(uint8_t Hours,uint8_t Minutes,uint8_t Seconds)
{
    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_TimeStruct.RTC_Hours=Hours;
    RTC_TimeStruct.RTC_Minutes=Minutes;
    RTC_TimeStruct.RTC_Seconds=Seconds;
    RTC_SetTime(RTC_Format_BIN,&RTC_TimeStruct);
}

//设置日期接口函数
static void RTC_Init_Data(uint8_t Year,uint8_t Month,uint8_t Date,uint8_t WeekDay)
{
    RTC_DateTypeDef RTC_DateStruct;
    RTC_DateStruct.RTC_Year=Year;
    RTC_DateStruct.RTC_Month=Month;
    RTC_DateStruct.RTC_Date=Date;
    RTC_DateStruct.RTC_WeekDay=WeekDay;

    RTC_SetDate(RTC_Format_BIN,&RTC_DateStruct);
}

//用于串口调试打印
void RTC_Printf(void)
{
    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_GetTime(RTC_Format_BIN,&RTC_TimeStruct);

    RTC_DateTypeDef RTC_DateStruct;
    RTC_GetDate(RTC_Format_BIN,&RTC_DateStruct);

    //日期
    OLED_Printf(20, 0,OLED_8X16,"%d-%d-%d-%d",
    RTC_DateStruct.RTC_Year+2000,
    RTC_DateStruct.RTC_Month,
    RTC_DateStruct.RTC_Date,
    RTC_DateStruct.RTC_WeekDay);  

    //时间
    OLED_Printf(32, 16,OLED_8X16,"%d:%d:%d",
    RTC_TimeStruct.RTC_Hours,
    RTC_TimeStruct.RTC_Minutes,
    RTC_TimeStruct.RTC_Seconds);

}

//编写接口函数
void RTC_Set_Time(uint8_t Hours,uint8_t Minutes,uint8_t Seconds)
{
    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_TimeStruct.RTC_Hours=Hours;
    RTC_TimeStruct.RTC_Minutes=Minutes;
    RTC_TimeStruct.RTC_Seconds=Seconds;
    RTC_SetTime(RTC_Format_BIN,&RTC_TimeStruct);
}

void RTC_Read_Time(uint8_t* Hours,uint8_t* Minutes,uint8_t* Seconds)
{
    if(Hours==NULL||Minutes==NULL||Seconds==NULL)
    {
        printf("RTC_GetTime 传入指针NULL \r\n");
        return;
    }

    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_GetTime(RTC_Format_BIN,&RTC_TimeStruct);
    *Hours=RTC_TimeStruct.RTC_Hours;
    *Minutes=RTC_TimeStruct.RTC_Minutes;
    *Seconds=RTC_TimeStruct.RTC_Seconds;
}
