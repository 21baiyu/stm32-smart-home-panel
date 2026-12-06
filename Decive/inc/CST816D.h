#ifndef _CST816S_H_
#define _CST816S_H_

#include <stdio.h>
#include "stm32f4xx.h"
#include "tim.h"
#include "io_bit.h"

 
#define CST816S_delayms(x)   tim6_delayms(x)
#define CST816S_delayus(x)   tim6_delayus(x)
#define CST816S_delay01us(x) tim6_delay01us(x)

#define CST_WR_CMD 0x2A  //写命令地址
#define CST_RD_CMD 0x2B  //读数据地址


#define  FT_DEVIDE_MODE 0x00	   // CST816模式控制寄存器
#define  GT_ADDR_REG    0x02     //触摸状态寄存器
#define  CST816S_ID     0xA7     //CST816SID寄存器

#define  CST816S_SCL_L	GPIOA->ODR &=  ~(1<<8)
#define  CST816S_SCL_H 	GPIOA->ODR |=  (1<<8)
#define  CST816S_SDA_L	GPIOC->ODR &=  ~(1<<9)
#define  CST816S_SDA_H 	GPIOC->ODR |=  (1<<9)
#define  CST816S_SDA    (GPIOC->IDR & (1<<9))

#define CTP_INT (GPIOD->IDR & (1<<1))		// 触摸检测

#define CTP_INT_Clr() GPIO_ResetBits(GPIOD,GPIO_Pin_1)//INT
#define CTP_INT_Set() GPIO_SetBits(GPIOD,GPIO_Pin_1)
#define CTP_RES_Clr() GPIO_ResetBits(GPIOD,GPIO_Pin_5)//RES
#define CTP_RES_Set() GPIO_SetBits(GPIOD,GPIO_Pin_5)

#define CST816S_High_Speed
//框架延时
#ifdef CST816S_High_Speed 
#define CST816S_Thd_sta  6
#define CST816S_Tlow     13
#define CST816S_Thigh    6 
#define CST816S_Tsu_sta  6
#define CST816S_Tsu_sto  6
#define CST816S_Tbuf     13
#endif
  
#ifdef CST816S_Std_Speed 
#define CST816S_Thd_sta  40
#define CST816S_Tlow     47
#define CST816S_Thigh    40
#define CST816S_Tsu_sta  47
#define CST816S_Tsu_sto  40
#define CST816S_Tbuf     47
#endif



void CST816S_Init(void);
u8 CST816S_Read(u16 *x, u16 *y);
u8 CST816S_ReadPoint(u16 *x, u16 *y);

#endif

