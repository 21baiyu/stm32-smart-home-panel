#include "motor.h"

/* PC8 - TIM3_CH3 */
void motor_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_OCInitTypeDef TIM_OCInitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_8;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOC, &GPIO_InitStruct);
	GPIO_PinAFConfig (GPIOC, GPIO_PinSource8, GPIO_AF_TIM3);
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = 100  - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 8400 - 1;//预分频
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit (TIM3, &TIM_TimeBaseInitStruct);
	TIM_GenerateEvent (TIM3, TIM_EventSource_Update);
	TIM_ClearFlag (TIM3, TIM_FLAG_Update);
	TIM_OCInitStruct.TIM_OCMode      = TIM_OCMode_PWM1;//PWM1
	TIM_OCInitStruct.TIM_OCPolarity  = TIM_OCPolarity_High;//有效电平设置为高电平
	TIM_OCInitStruct.TIM_OutputState = ENABLE;//输出通道使能
	TIM_OCInitStruct.TIM_Pulse       = 0;//初值占空比
	TIM_OC3Init (TIM3, &TIM_OCInitStruct);
	TIM_Cmd(TIM3,ENABLE);
}


//speed可填0-99表示速度
void motor_ctrl(u8 speed)
{
	TIM3->CCR3 = speed;
}
