/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     ESP8266_WIFI 连接 TCP服务器
 @FileName :    Bsp_ESP8266_WIFI_TCP.h
 @Version :     1.0
****************************************************/


#ifndef __BSP_ESP8266_WIFI_TCP_H__
#define __BSP_ESP8266_WIFI_TCP_H__

#include "main.h"

/********* 声明函数 *********/

// 清空接收到的结束
void USART3_ESP8266_Close_Recv_Str(void);
// 发送AT指令
void USART3_ESP8266_Send_AT_CMD(char *CMD);

// 接收等待指令
bool USART3_ESP8266_Recv_Wait_Cmd(char *CMD_OK,char *CMD_ERROR);

// 连接WIFI
void USART3_ESP8266_WIFI_Connect(char *SSID ,char *PassWord);

// 连接TCP服务器
void USART3_ESP8266_TCP_Connect(char *IP,uint16_t Port);

// 串口发送数据 到云端
void USART3_ESP8266_TCP_Send_Data(char *Data);

#endif

