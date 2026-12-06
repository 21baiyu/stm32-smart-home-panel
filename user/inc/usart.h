#ifndef USART_H
#define USART_H

#include "stm32f4xx.h"
#include <stdio.h>

//接收XCOM勾选发送新行的字符串时定义该宏
#define XCOM

void usart1_init(u32 band);
void usart1_send_byte(u8 data);
void USART1_SendPack(u8 *Data,u8 len);
u8 usart1_recv_byte(void);
void usart1_send_str(u8 *str);
void usart1_recv_str(u8 *str);

#endif
