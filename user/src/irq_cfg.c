#include "irq_cfg.h"



void usart1_irq_cfg(void)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	USART_ITConfig (USART1,USART_IT_RXNE, ENABLE);//开启接收中断功能
	USART_ITConfig (USART1,USART_IT_IDLE, ENABLE);//开启空闲中断功能
	NVIC_InitStruct.NVIC_IRQChannel    = USART1_IRQn;//中断通道号
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//NVIC选择处理中断
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;//响应
	NVIC_Init(&NVIC_InitStruct);
}


extern u32 led_time;
USART_info u1_info = {0};

void USART1_IRQHandler(void)
{
	//表示接收中断发生【内部一般不写使用U1发送的语句】
	//每次收到一帧数据，目前就是一个字节，会触发一次接收中断
	if(USART_GetITStatus (USART1,USART_IT_RXNE) == SET)
	{ 
		//按字节接收数据并存储[每次加上偏移量]
		u1_info.buf[u1_info.size] = USART1->DR;
		u1_info.size++;
		//清除
		USART_ClearITPendingBit (USART1,USART_IT_RXNE);
	}
	if(USART_GetITStatus (USART1,USART_IT_IDLE) == SET)
	{ 
		//即为整体数据接收完成，建议保存为字符串形式，则末尾补充'\0'即可
		u1_info.r_flag = 1;
		u1_info.buf[u1_info.size] = '\0';
		u1_info.size = 0;
		//清除
		USART1->SR;
		USART1->DR; 
	}
}


