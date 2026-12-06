#ifndef MLX90615_H
#define MLX90615_H

#include <stdio.h>
#include "stm32f4xx.h"
#include "tim.h"

#define MLX90615_delayms(x)   tim6_delayms(x)
#define MLX90615_delay01us(x) tim6_delay01us(x)

#define  MLX90615_SCL_L	GPIOB->ODR &=  ~(1<<6)
#define  MLX90615_SCL_H 	GPIOB->ODR |=  (1<<6)
#define  MLX90615_SDA_L	GPIOB->ODR &=  ~(1<<7)
#define  MLX90615_SDA_H 	GPIOB->ODR |=  (1<<7)
#define  MLX90615_SDA    (GPIOB->IDR & (1<<7))

//Æ÷¼þµØÖ·
#define  MLX90615_ADDR_W  0xB4
#define  MLX90615_ADDR_R  0xB5
#define  MLX90615_CMD     0x07

#define MLX90615_Std_Speed

//¿ò¼ÜÑÓÊ±
#ifdef MLX90615_High_Speed 
#define MLX90615Thd_sta  6
#define MLX90615Tlow     13
#define MLX90615Thigh    6
#define MLX90615Tsu_sta  6
#define MLX90615Tsu_sto  6
#define MLX90615Tbuf     13
#endif

#ifdef MLX90615_Std_Speed 
#define MLX90615Thd_sta  40
#define MLX90615Tlow     47
#define MLX90615Thigh    40
#define MLX90615Tsu_sta  47
#define MLX90615Tsu_sto  40
#define MLX90615Tbuf     47
#endif

void MLX90615_init(void);
u8 MLX90615_get_data(double *t);

#endif




