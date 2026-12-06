#ifndef TIM_H
#define TIM_H

#include "stm32f4xx.h"
#include <stdio.h>

void tim6_delay01us(u32 xus);
void tim5_init(u32 xms);
void tim7_init(u32 xms);
void tim6_delayms(u32 xms);
void tim6_delayus(u32 xus);
void delay_init(uint8_t clk);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);
void timer1_lvgl_init(void);


#endif
