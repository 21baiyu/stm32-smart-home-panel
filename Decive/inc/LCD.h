#ifndef LCD_H
#define LCD_H

#include "stm32f4xx.h"
#include <stdio.h>
#include <stdlib.h>
#include "tim.h"
#include "W25Q64.h"

//定义生成字库的在W25Q64中的起始地址
#define  BASE_ADDR    0x600000
#define  ASC_16_ADDR  BASE_ADDR
#define  ASC_32_ADDR  (BASE_ADDR+0x806)
#define  HZK_16_ADDR  (BASE_ADDR+0x280C)
#define  HZK_32_ADDR  (BASE_ADDR+0x42652)

#define BLACK  0x0000
#define WHITE  0xFFFF
#define RED    0xF800
#define GREEN  0x07E0
#define BLUE   0x001F
#define PURPLE 0x8158

#define BACK_CLR WHITE
#define FONT_CLR BLACK

#define  LCD_CS_L    GPIO_ResetBits (GPIOB, GPIO_Pin_4)
#define  LCD_CS_H    GPIO_SetBits (GPIOB, GPIO_Pin_4)
#define  LCD_DC_L    GPIO_ResetBits (GPIOD, GPIO_Pin_3)
#define  LCD_DC_H    GPIO_SetBits (GPIOD, GPIO_Pin_3)
#define  LCD_BLK_L   GPIO_ResetBits (GPIOD, GPIO_Pin_4)
#define  LCD_BLK_H   GPIO_SetBits (GPIOD, GPIO_Pin_4)

#define LCD_delayms(x)  tim6_delayms(x)
#define LCD_delayus(x)  tim6_delayus(x)

void st7789vm_init(void);
void st7789vm_clear(u16 x,u16 y,u16 w,u16 h,u16 color);
void st7789vm_fill(u16 x,u16 y,u16 w,u16 h,u16 color);
void st7789vm_flush(u16 x,u16 y,u16 w,u16 h,const u16 *buf);
void st7789vm_show_pic(u16 x,u16 y,u8 *p);
void st7789vm_show_gb2312(u16 x,u16 y,u8 size,u8 *p);
void st7789vm_show_ascii(u16 x,u16 y,u8 size,u8 *p);
void st7789vm_show_diy_str(u16 x,u16 y,u8 size,char *p);
void st7789vm_show_str(u16 x,u16 y,u8 size,char *p);
void LCD_DrawPoint(u16 x,u16 y,u16 color);

#endif
