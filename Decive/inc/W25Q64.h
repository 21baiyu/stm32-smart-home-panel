#ifndef W25Q64_H
#define W25Q64_H

#include "stm32f4xx.h"
#include <stdio.h>
#include <stdlib.h>
#include "tim.h"

#define  W25Q64_CS_L   GPIO_ResetBits (GPIOC, GPIO_Pin_7)
#define  W25Q64_CS_H   GPIO_SetBits (GPIOC, GPIO_Pin_7)

void w25q64_init(void);
void w25q64_write_byte(u32 addr,u8 data);
u8 w25q64_read_byte(u32 addr);
void w25q64_page_write(u32 addr,u8 *data,u32 size);
void w25q64_read(u32 addr,u8 *data,u32 size);
void w25q64_sector_erase(u32 addr);
void w25q64_block_erase(u32 addr);
void w25q64_chip_erase(void);

#endif
