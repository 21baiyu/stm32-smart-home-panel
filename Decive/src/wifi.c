#include "wifi.h"
#include "MQTT.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tim.h"

/* 联网等待期间继续刷新 LVGL，避免主循环被长时间阻塞导致黑屏 */
extern unsigned int lv_timer_handler(void);
#define wifi_yield()  ((void)lv_timer_handler())

char buf[64] = {0};

WIFI_info wifi_info;
u8 wifi_mqtt_ok = 0;

void wifi_pin_init(u32 band)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART_InitStruct;

	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOA, &GPIO_InitStruct);

	GPIO_PinAFConfig (GPIOA, GPIO_PinSource2, GPIO_AF_USART2);
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource3, GPIO_AF_USART2);

	USART_InitStruct.USART_BaudRate   = band;
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None ;
	USART_InitStruct.USART_Mode       = USART_Mode_Tx | USART_Mode_Rx;
	USART_InitStruct.USART_Parity     = USART_Parity_No;
	USART_InitStruct.USART_StopBits   = USART_StopBits_1;
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	USART_Init (USART2, &USART_InitStruct);

	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel    = USART2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStruct);

	USART_Cmd(USART2,ENABLE);
}

void USART2_send_byte(u8 data)
{
	while(USART_GetFlagStatus (USART2, USART_FLAG_TXE) == RESET);
	USART_SendData (USART2, data);
}

u8 USART2_recv_byte(void)
{
	while(USART_GetFlagStatus (USART2, USART_FLAG_RXNE) == RESET);
	return USART_ReceiveData (USART2);
}

void usart2_send_str(char *str)
{
	while(*str)
	{
		USART2_send_byte(*str);
		str++;
	}
}

/* wait for one complete reply, return 0 on ACK found, 1 on timeout */
u8 wifi_AT_check(char *AT,char *ack,u32 timeout)
{
	u32 time = 0;

	usart2_send_str(AT);

	/* AT 指令无回复时不能死等，超时后返回失败 */
	while(wifi_info.flag == 0)
	{
		tim6_delayms(10);
		wifi_yield();
		time += 10;
		if(time > timeout)
		{
			wifi_info.flag = 0;
			return 1;
		}
	}

	time = 0;
	while(wifi_info.flag == 1)
	{
		if(strstr(wifi_info.buf,ack) != NULL)
		{
			wifi_info.flag = 0;
			return 0;
		}
		tim6_delayms(50);
		wifi_yield();
		time += 50;
		if(time > timeout)
		{
			wifi_info.flag = 0;
			return 1;
		}
	}
	wifi_info.flag = 0;
	return 0;
}

char baidu_map[] =
"GET /weather/v1/?district_id=222405&data_type=now&ak=NCiGdlkkyvdHuZ0QSuWvuGNBUo5ESvW6 HTTP/1.1\r\n"
"Host:api.map.baidu.com\r\n"
"Connection:close\r\n"
"\r\n"
;

void baidu_connect(void)
{
	wifi_AT_check("AT\r\n","OK",300);
	wifi_AT_check("AT\r\n","OK",300);
	wifi_AT_check("AT\r\n","OK",300);
	wifi_AT_check("AT+CWMODE=1\r\n","OK",300);
	wifi_AT_check("AT+CWJAP=\"******\",\"******\"\r\n","OK",10000);
	wifi_AT_check("AT+CIPSTART=\"TCP\",\"api.map.baidu.com\",80\r\n","OK",6000);
	sprintf(buf,"AT+CIPSEND=%d\r\n",strlen(baidu_map));
	wifi_AT_check(buf,">",1000);
	tim6_delayms(150);
	usart2_send_str(baidu_map);
}

void bafayun_connect(void)
{
	u8 no_module;

	/* 每次连接前清空接收缓存并打开串口接收中断 */
	wifi_info.flag = 0;
	wifi_info.size = 0;
	wifi_info.buf[0] = '\0';
	USART_ITConfig (USART2, USART_IT_RXNE, ENABLE);
	USART_ITConfig (USART2, USART_IT_IDLE, ENABLE);

	/* 先探测模块，无应答就关掉接收中断，防止悬空引脚中断风暴拖死主循环 */
	no_module = wifi_AT_check("AT\r\n","OK",500);
	if(no_module) no_module = wifi_AT_check("AT\r\n","OK",500);
	if(no_module)
	{
		USART_ITConfig (USART2, USART_IT_RXNE, DISABLE);
		USART_ITConfig (USART2, USART_IT_IDLE, DISABLE);
		wifi_mqtt_ok = 0;
		printf("ESP8266 no response\r\n");
		return;
	}

	wifi_AT_check("AT+CWMODE=1\r\n","OK",500);
	wifi_AT_check("AT+CWJAP=\"******\",\"******\"\r\n","OK",15000);

	sprintf(buf,"AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",BAFA_IP,BAFA_Port);
	wifi_AT_check(buf,"CONNECT",4000);

	wifi_AT_check("AT+CIPMODE=1\r\n","OK",500);
	sprintf(buf,"AT+CIPSEND\r\n");
	wifi_AT_check(buf,">",500);

	_mqtt.Init(rxbuf, 0, txbuf, 0);

	if(_mqtt.Connect(BAFA_Key, "", "") == 1)
	{
		printf("BaFa MQTT connected\r\n");
		wifi_mqtt_ok = 1;

		/* App -> terminal : light / fan / time */
		_mqtt.SubscribeTopic(BAFA_Led, 0, 1);
		_mqtt.SubscribeTopic(BAFA_Fan, 0, 1);
		_mqtt.SubscribeTopic(BAFA_Sesor, 0, 1);
		_mqtt.SubscribeTopic(BAFA_Time, 0, 1);
	}
	else
	{
		wifi_mqtt_ok = 0;
		printf("BaFa MQTT connect failed\r\n");
	}
}

/* publish terminal state to the cloud, qos 0 */
u8 wifi_publish(char *topic, char *message)
{
	if(!wifi_mqtt_ok) return 0;
	return _mqtt.PublishData(topic, message, 0);
}

/* fetch one received MQTT frame (NULL if none) */
char *wifi_get_msg(void)
{
	if(wifi_info.flag)
	{
		wifi_info.flag = 0;
		return wifi_info.buf;
	}
	return NULL;
}

void USART2_IRQHandler(void)
{
	static u8 ch = 0;
	if(USART_GetITStatus (USART2,USART_IT_RXNE) == SET)
	{
		ch = USART2->DR;
		if(ch != '\0')
			wifi_info.buf[wifi_info.size] = ch;
		else
			wifi_info.buf[wifi_info.size] = ' ';
		wifi_info.size ++;
		if(wifi_info.size >= (int)sizeof(wifi_info.buf) - 1)
			wifi_info.size = 0;
		USART_ClearITPendingBit (USART2,USART_IT_RXNE);
	}
	if(USART_GetITStatus (USART2,USART_IT_IDLE) == SET)
	{
		wifi_info.buf[wifi_info.size] = '\0';
		wifi_info.size = 0;
		wifi_info.flag = 1;
		USART2->SR;
		USART2->DR;
	}
}
