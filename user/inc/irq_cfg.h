#ifndef IRQ_CFG_H
#define IRQ_CFG_H

#include "main.h"

typedef struct xxx
{
	char buf[1024];//实际存储数据->缓存区->数组
	u32 size;//记录有效数据长度
	u8 r_flag;//接收完成标志位
}USART_info;

extern USART_info u1_info;

void usart1_irq_cfg(void);



#endif
