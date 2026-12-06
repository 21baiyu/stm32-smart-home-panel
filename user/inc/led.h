#ifndef LED_H
#define LED_H

#include "stm32f4xx.h"
#include "systick.h"
#include "tim.h"


//设置开关LED相关宏
#define  LED1_ON   GPIO_ResetBits (GPIOD, GPIO_Pin_12)
#define  LED1_OFF  GPIO_SetBits (GPIOD, GPIO_Pin_12)
#define  LED1_FZ   GPIO_ToggleBits (GPIOD, GPIO_Pin_12)
#define  LED2_ON   GPIO_ResetBits (GPIOD, GPIO_Pin_13)
#define  LED2_OFF  GPIO_SetBits (GPIOD, GPIO_Pin_13)
#define  LED2_FZ   GPIO_ToggleBits (GPIOD, GPIO_Pin_13)
#define  LED3_ON   GPIO_ResetBits (GPIOD, GPIO_Pin_14)
#define  LED3_OFF  GPIO_SetBits (GPIOD, GPIO_Pin_14)
#define  LED3_FZ   GPIO_ToggleBits (GPIOD, GPIO_Pin_14)

#define  BEEP_OFF	GPIOD->ODR &=  ~(1<<15)
#define  BEEP_ON 	GPIOD->ODR |=  (1<<15)
#define  BEEP_FZ 	GPIOD->ODR ^=  (1<<15)
#define  RELAY_ON   GPIO_SetBits (GPIOE, GPIO_Pin_0)
#define  RELAY_OFF  GPIO_ResetBits (GPIOE, GPIO_Pin_0)
#define  RELAY_FZ   GPIO_ToggleBits (GPIOE, GPIO_Pin_0)

//识别按键按下的宏[按键按下了宏为真]
#define KEY1_KEY  (GPIOA->IDR & (1<<0))
#define KEY2_KEY  !(GPIOB->IDR & (1<<0))
#define KEY3_KEY  !(GPIOB->IDR & (1<<1))

void led_init(void);
void relay_init(void);
void key_init(void);
u8 key_scan(void);



#endif
