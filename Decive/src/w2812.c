#include "w2812.h"

//PB15 - SPI2_MOSI
void rgb_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	SPI_InitTypeDef SPI_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_15;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	GPIO_PinAFConfig (GPIOB, GPIO_PinSource15, GPIO_AF_SPI2);
	//根据模块确定的参数
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;
	SPI_InitStruct.SPI_CPHA = SPI_CPHA_2Edge;
	SPI_InitStruct.SPI_CPOL = SPI_CPOL_Low ;
	SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b ;
	//相对固定的参数
	SPI_InitStruct.SPI_CRCPolynomial = 0x7;
	SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex ;
	SPI_InitStruct.SPI_Mode = SPI_Mode_Master ;
	SPI_InitStruct.SPI_NSS = SPI_NSS_Soft ;
	SPI_Init (SPI2, &SPI_InitStruct);
	SPI_Cmd(SPI2,ENABLE);
}

u8 spi2_send_byte(u8 data)
{
  //等待上次发送完
	while( SPI_GetFlagStatus(SPI2,SPI_FLAG_TXE)== RESET);
  //发送
	SPI_SendData(SPI2,data);
}


/*
函数参数：
u32 *color 按照RGB888格式填充，最多四个颜色数据
u8 n       期望点亮的RGB数量（1-4）
备注：模块要求GRB格式
*/
void rgb_show(u32 *color,u8 n)
{
	int i = 0 , j = 0;
	u8 r,g,b;
	u32 temp = 0;
	for( i = 0 ; i < n ; i ++)
	{
		r = (color[i]>>16)&0xFF;
		g = (color[i]>>8)&0xFF;
		b = color[i]&0xFF;
		temp = (g << 16) | (r << 8) | b;
		for (j = 23; j >= 0; j--) 
		{
        if (temp & (1<<j)) 
				{
					spi2_send_byte(0xFC);
        } 
				else 
				{
					spi2_send_byte(0xC0);
        }
    }
	}
}










