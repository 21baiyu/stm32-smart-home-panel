#include "led.h"

/*
函数功能：LED初始化函数
函数参数：无
返回值：  无
备注：
*/
void led_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOD, &GPIO_InitStruct);
	LED1_OFF;LED2_OFF;LED3_OFF;BEEP_OFF;
}

void relay_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_0;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOE, &GPIO_InitStruct);
	RELAY_OFF;
}

/*
函数功能：KEY初始化函数
函数参数：无
返回值：  无
备注：
KEY1 - PA0  - 按下高电平
KEY2 - PB1  - 按下低电平
KEY3 - PB2  - 按下低电平
*/
void key_init(void)
{
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOB, ENABLE);
}

//PA0 - TIM2_CH1



//void TIM2_IRQHandler(void)
//{
//	static u32 key1_time = 0;
//	//表示IC1捕获中断发生
//	if(TIM_GetITStatus (TIM2,TIM_IT_CC1) == SET)
//	{	
//		if(KEY1_KEY)
//		{
//			key1_time = 0;
//			//printf("KEY1按下\r\n");
//		}
//		else
//		{
//			//printf("KEY1松开\r\n");
//			printf("KEY1本次按下时长是%dms\r\n",key1_time*10);
//		}
//		TIM_ClearITPendingBit (TIM2,TIM_IT_CC1);
//	}
//	//表示溢出中断发生(10ms)
//	if(TIM_GetITStatus (TIM2,TIM_IT_Update) == SET)
//	{	
//		key1_time++;
//		TIM_ClearITPendingBit (TIM2,TIM_IT_Update);
//	}
//}




/*
函数功能：检测哪个按键按下
*/
u8 key_scan(void)
{
	if(KEY1_KEY)//检测到按下动作(可能是杂波)
	{
		tim6_delayms(30);//延时->滤波 
		if(KEY1_KEY)//确认按键按下
		{
			while(KEY1_KEY){}//等待按键松开
				return 1;
		}
	}
	if(KEY2_KEY)
	{
		tim6_delayms(30);
		if(KEY2_KEY)
		{
			while(KEY2_KEY){}
				return 2;
		}
	}
	if(KEY3_KEY)
	{
		tim6_delayms(30);
		if(KEY3_KEY)
		{
			while(KEY3_KEY){}
				return 3;
		}
	}
	return 0;
}

























