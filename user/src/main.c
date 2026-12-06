#include "main.h"

int main(void)
{
	//1.时钟激活
	clock_enable();
	//2.中断优先级分组(目前是各占两位，则后续优先级数值范围0~3)
	NVIC_PriorityGroupConfig (NVIC_PriorityGroup_2);
	//3.设备/外设初始化
	led_init();
	relay_init();
	key_init();
	delay_init(168); 
	usart1_init(115200);  
	wifi_pin_init(115200);	//ESP8266 模块(PA2/PA3)
	sg90_init();
	motor_init();
	rgb_init();
	adc_init();			//光敏(PC0)与火焰(PC1)
	SHT30_init();
	SHT30_soft_reset();
	MLX90615_init();

	//4.LVGL与界面
	lvgl_init();
	lv_app_main();
	lv_task_handler();		//先把界面刷出来，避免联网等待时黑屏

	while(1)
	{  
		lv_task_handler();
		my_ui_service();	//联网/重连、云端消息、状态上报
		tim6_delayms(5);
	}	
	return 0;
} 



void clock_enable(void)
{
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOB, ENABLE);
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOC, ENABLE);
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOD, ENABLE);
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOE, ENABLE);
	RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOF, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_SPI1, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_SPI2, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_USART1, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_USART2, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_USART3, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_TIM1, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM4, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM5, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM6, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM7, ENABLE);
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM14, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_TIM10, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_TIM11, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_SYSCFG, ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_EXTIT, ENABLE);
}
