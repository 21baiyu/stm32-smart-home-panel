#include "sg90.h"

/* PA1 - TIM2_CH2 */
void sg90_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_OCInitTypeDef TIM_OCInitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_1;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOA, &GPIO_InitStruct);
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource1, GPIO_AF_TIM2);
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = 200  - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 8400 - 1;//预分频
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit (TIM2, &TIM_TimeBaseInitStruct);
	TIM_GenerateEvent (TIM2, TIM_EventSource_Update);
	TIM_ClearFlag (TIM2, TIM_FLAG_Update);
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;//PWM1
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;//有效电平设置为高电平
	TIM_OCInitStruct.TIM_OutputState = ENABLE;//输出通道使能
	TIM_OCInitStruct.TIM_Pulse       = 0;//初值占空比
	TIM_OC2Init (TIM2, &TIM_OCInitStruct);
	TIM_Cmd(TIM2,ENABLE);
}


//pos可填1-5表示五个位置
void sg90_ctrl(u8 pos)
{
	switch(pos)
	{
		case 1:TIM2->CCR2 = 5;break;
		case 2:TIM2->CCR2 = 10;break;
		case 3:TIM2->CCR2 = 15;break;
		case 4:TIM2->CCR2 = 20;break;
		case 5:TIM2->CCR2 = 25;break;
		default:break;
	}
}
