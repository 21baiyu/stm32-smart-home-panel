#include "adc.h"

/*
函数功能：光敏(PC0/ADC1_IN10)与火焰(PC1/ADC1_IN11)模拟通道初始化
*/
void adc_init(void)
{
	GPIO_InitTypeDef       GPIO_InitStruct;
	ADC_CommonInitTypeDef  ADC_CommonInitStruct;
	ADC_InitTypeDef        ADC_InitStruct;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AN;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStruct);

	ADC_CommonStructInit(&ADC_CommonInitStruct);
	ADC_CommonInitStruct.ADC_Mode             = ADC_Mode_Independent;
	ADC_CommonInitStruct.ADC_Prescaler        = ADC_Prescaler_Div4;
	ADC_CommonInitStruct.ADC_DMAAccessMode    = ADC_DMAAccessMode_Disabled;
	ADC_CommonInitStruct.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_20Cycles;
	ADC_CommonInit(&ADC_CommonInitStruct);

	ADC_StructInit(&ADC_InitStruct);
	ADC_InitStruct.ADC_Resolution         = ADC_Resolution_12b;
	ADC_InitStruct.ADC_ScanConvMode       = DISABLE;
	ADC_InitStruct.ADC_ContinuousConvMode = DISABLE;
	ADC_InitStruct.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
	ADC_InitStruct.ADC_DataAlign          = ADC_DataAlign_Right;
	ADC_InitStruct.ADC_NbrOfConversion    = 1;
	ADC_Init(ADC1, &ADC_InitStruct);

	ADC_Cmd(ADC1, ENABLE);
}

/* 单次软件触发采样一个通道 */
static u16 adc_read_channel(u8 channel)
{
	ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_84Cycles);
	ADC_SoftwareStartConv(ADC1);
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	return ADC_GetConversionValue(ADC1);
}

u16 ldr_read(void)
{
	return adc_read_channel(ADC_Channel_10);
}

u16 flame_read(void)
{
	return adc_read_channel(ADC_Channel_11);
}
