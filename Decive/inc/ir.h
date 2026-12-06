#ifndef __IR_H__
#define __IR_H__

#include "stm32f4xx.h"
#include <stdio.h>
 		   


void Remote_Init(void);    //红外传感器接收头引脚初始化
u8 Remote_Scan(void);	

void DWT_Init(void);
void PE10_Envelope_Init(void);
void NEC_Send(uint8_t address, uint8_t command);


#endif

