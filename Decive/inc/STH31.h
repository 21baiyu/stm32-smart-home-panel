#ifndef SHT30_H
#define SHT30_H

#include <stdio.h>
#include "stm32f4xx.h"
#include "tim.h"
#include "systick.h"

#define SHT30_delayms(x)   tim6_delayms(x)
#define SHT30_delay01us(x) tim6_delay01us(x)

#define  SHT30_SCL_L	GPIOB->ODR &=  ~(1<<6)
#define  SHT30_SCL_H 	GPIOB->ODR |=  (1<<6)
#define  SHT30_SDA_L	GPIOB->ODR &=  ~(1<<7)
#define  SHT30_SDA_H 	GPIOB->ODR |=  (1<<7)
#define  SHT30_SDA    (GPIOB->IDR & (1<<7))

//Æ÷¼þµØÖ·
#define  SHT30_ADDR_W  0x88
#define  SHT30_ADDR_R  0x89
#define  SHT30_CMD     0x2C06
#define  SHT30_Sf_Res  0x30A2

#define SHT30_High_Speed

//¿ò¼ÜÑÓÊ±
#ifdef SHT30_High_Speed 
#define Thd_sta  6
#define Tlow     13
#define Thigh    6
#define Tsu_sta  6
#define Tsu_sto  6
#define Tbuf     13
#endif

#ifdef SHT30_Std_Speed 
#define Thd_sta  40
#define Tlow     47
#define Thigh    40
#define Tsu_sta  47
#define Tsu_sto  40
#define Tbuf     47
#endif

void SHT30_init(void);
u8 SHT30_soft_reset(void);
u8 SHT30_get_data(double *t,double *rh);

#endif




