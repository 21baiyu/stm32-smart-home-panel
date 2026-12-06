#include "HLK_V20.h"

void HLK_V20_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_8 | GPIO_Pin_9;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOD, &GPIO_InitStruct);
	GPIO_PinAFConfig (GPIOD, GPIO_PinSource8, GPIO_AF_USART3);
	GPIO_PinAFConfig (GPIOD, GPIO_PinSource9, GPIO_AF_USART3);
	USART_InitStruct.USART_BaudRate   = 115200;//波特率
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None ;//硬件流控->不开
	USART_InitStruct.USART_Mode       = USART_Mode_Tx | USART_Mode_Rx;//发送&&接收->都使能，全双工
	USART_InitStruct.USART_Parity     = USART_Parity_No;//极性->无校验
	USART_InitStruct.USART_StopBits   = USART_StopBits_1;//停止位->1位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//字长->数据位8位
	USART_Init (USART3, &USART_InitStruct);
	USART_ITConfig (USART3,USART_IT_RXNE, ENABLE);//开启接收中断功能
	USART_ITConfig (USART3,USART_IT_IDLE, ENABLE);//开启空闲中断功能
	NVIC_InitStruct.NVIC_IRQChannel    = USART3_IRQn;//中断通道号
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//NVIC选择处理中断
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;//抢占
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;//响应
	NVIC_Init(&NVIC_InitStruct);
	USART_Cmd(USART3,ENABLE);
}

USART_info hlk_info = {0};

void USART3_IRQHandler(void)
{
	u8 temp = 0,i = 0;
	if(USART_GetITStatus (USART3,USART_IT_RXNE) == SET)
	{ 
		temp = USART3->DR; 
		if(temp != '\0')
			hlk_info.buf[hlk_info.size] = temp;
		else
			hlk_info.buf[hlk_info.size] = ' ';
		hlk_info.size++;
		USART_ClearITPendingBit (USART3,USART_IT_RXNE);
	}
	if(USART_GetITStatus (USART3,USART_IT_IDLE) == SET)
	{ 
		hlk_info.r_flag = 1;
		for(i = 0 ; i < hlk_info.size ; i++)
			printf("%#x\r\n",hlk_info.buf[i]);//wifi的应答
		hlk_info.size = 0;
		//清除
		USART3->SR;
		USART3->DR; 
	}
}






















