/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     ESP8266_WIFI 连接 TCP服务器
 @FileName :    Bsp_ESP8266_WIFI_TCP.c
 @Version :     1.0
****************************************************/


#include "Bsp_ESP8266_WIFI_TCP.h"

// 接收数据字符串
extern char USART3_ESP8266_Recv_str[USART3_ESP8266_RECV_MAX];

// 接收数据字符串下标
extern uint16_t USART3_ESP8266_Recv_Index;

// 接收完成标志位
extern uint16_t USART3_ESP8266_Recv_Flag;

// 连接完成标志位
extern uint16_t USART3_ESP8266_TCP_Connect_Flag;

//清空接收到的结束
void USART3_ESP8266_Close_Recv_Str(void)
{
    memset(USART3_ESP8266_Recv_str,0,sizeof(USART3_ESP8266_Recv_str)); //清空接收字符串缓冲区
    USART3_ESP8266_Recv_Flag=0; //清除接收完成标志位
    USART3_ESP8266_Recv_Index=0; //清除接收字符串下标
}

//发送AT指令
void USART3_ESP8266_Send_AT_CMD(char *CMD)
{
    // printf("发送AT指令\r\n");
    for(size_t i=0;i<strlen(CMD);i++)
    {
        while(USART_GetFlagStatus(USART3_ESP8266_USART3_ID,USART_FLAG_TXE)==RESET);//等待发送缓冲区空

        USART_ClearFlag(USART3_ESP8266_USART3_ID,USART_FLAG_TXE); //清除发送缓冲区空标志位

        USART_SendData(USART3_ESP8266_USART3_ID,CMD[i]); //发送数据

    }
}

//接收等待指令
bool USART3_ESP8266_Recv_Wait_Cmd(char *CMD_OK,char *CMD_ERROR)
{
    uint32_t Time_out=100000000;//超时时间

    while(1)
    {
        Time_out=100000000;//重置超时时间

        while((USART3_ESP8266_Recv_Flag!=1)&& Time_out--);//等待接收完成标志位

        if(USART3_ESP8266_Recv_Flag)//如果接收完成标志位为1
        {
           if(strstr(USART3_ESP8266_Recv_str,CMD_OK))//如果接收字符串中包含正确指令
           {
                USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
                return true; //返回成功
           }
           else if(strstr(USART3_ESP8266_Recv_str,CMD_ERROR))//如果接收字符串中包含错误指令
           {
                USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
                return false; //返回失败
           }
           USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
           
        }
        else 
        {
            printf("命令等待超时\r\n");
			USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
            return false; //如果超时则返回失败
        }
        USART3_ESP8266_Close_Recv_Str(); //清空接收字符串缓冲区
    }
}

//连接WIFI
void USART3_ESP8266_WIFI_Connect(char *SSID ,char *PassWord)
{
    if(USART3_ESP8266_Recv_Wait_Cmd("WIFI GOT IP","DISCONNECT"))
    {
        printf("WiFi 已获取IP地址\r\n");
        return;
    }
    printf("WIFI 连接失败\r\n");
    USART3_ESP8266_Send_AT_CMD("AT\r\n");
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
        printf("AT 校验成功\r\n");
    }

    //配置WIFI模式
    USART3_ESP8266_Send_AT_CMD("AT+CWMODE=1\r\n");
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
        printf("配置WIFI模式成功\r\n");
    }
    char Send_CMD[128];

    //连接WIFI
    sprintf(Send_CMD,"AT+CWJAP=\"%s\",\"%s\"\r\n",SSID,PassWord);
    USART3_ESP8266_Send_AT_CMD(Send_CMD);
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
        printf("WIFI 连接成功\r\n");
    }
}

//连接TCP服务器
void USART3_ESP8266_TCP_Connect(char *IP,uint16_t Port)
{
    USART3_ESP8266_Send_AT_CMD("AT\r\n");
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
        printf("AT 校验成功\r\n");
    }
    delay_ms(50);
	
    char Send_CMD[128];
	
	sprintf(Send_CMD,"AT+PING=\"%s\"\r\n",IP);
	USART3_ESP8266_Send_AT_CMD(Send_CMD);
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
        printf("AT PING成功\r\n");
    }
	
	delay_ms(50);
    sprintf(Send_CMD,"AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",IP,Port);
    USART3_ESP8266_Send_AT_CMD(Send_CMD);
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
       printf("TCP 连接成功\r\n");
    }
	
	delay_ms(50);
    USART3_ESP8266_TCP_Connect_Flag=1; //设置连接完成标志位
	
	
}

//串口发送数据 到云端
void USART3_ESP8266_TCP_Send_Data(char *Data)
{
    char Send_CMD[128];
	
    sprintf(Send_CMD,"AT+CIPSEND=%d\r\n",strlen(Data));
    USART3_ESP8266_Send_AT_CMD(Send_CMD);
    if(USART3_ESP8266_Recv_Wait_Cmd("OK","ERROR"))
    {
    }
    USART3_ESP8266_Send_AT_CMD(Data);
}

