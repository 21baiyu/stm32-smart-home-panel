#include "LCD.h"
#include "ziku.h"

/*
函数功能：LCD相关SPI初始�?
*/
void st7789vm_spi_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	SPI_InitTypeDef SPI_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_3 | GPIO_Pin_5;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	GPIO_PinAFConfig (GPIOB, GPIO_PinSource3, GPIO_AF_SPI1);
	GPIO_PinAFConfig (GPIOB, GPIO_PinSource5, GPIO_AF_SPI1);
	//根据模块确定的参数（与副本工�?LCD.c 保持一致：APB2 84MHz / 16 = 5.25MHz�?
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;
	SPI_InitStruct.SPI_CPHA = SPI_CPHA_1Edge;
	SPI_InitStruct.SPI_CPOL = SPI_CPOL_Low ;
	SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b ;
	//相对固定的参�?
	SPI_InitStruct.SPI_CRCPolynomial = 0x7;
	SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex ;
	SPI_InitStruct.SPI_Mode = SPI_Mode_Master ;
	SPI_InitStruct.SPI_NSS = SPI_NSS_Soft ;
	SPI_Init (SPI1, &SPI_InitStruct);
	SPI_Cmd(SPI1,ENABLE);
}

u8 st7789vm_send_recv_byte(u8 data)
{
  //等待上次发送完
	while( SPI_GetFlagStatus(SPI1,SPI_FLAG_TXE)== RESET);
  //发�?
	SPI_SendData(SPI1,data);
  //等待接收到数�?
	while( SPI_GetFlagStatus(SPI1,SPI_FLAG_RXNE)== RESET);
  //接收
	return SPI_ReceiveData(SPI1);
}


/*
函数功能：LCD引脚初始�?
*/
void st7789vm_pin_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_3 | GPIO_Pin_4;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOD, &GPIO_InitStruct);
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_4;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	LCD_CS_H;
	LCD_DC_H;
	LCD_BLK_L;//初始化期间先关背光，避免上电瞬间出现花屏闪烁
}

/*
函数功能：发送命令（独立 CS，用于初始化序列�?
*/
void st7789vm_send_cmd(u8 cmd)
{
	LCD_CS_L;
	LCD_DC_L;
	st7789vm_send_recv_byte(cmd);
	LCD_CS_H;
}
	
/*
函数功能：发送数据（独立 CS，用于初始化序列�?
*/
void st7789vm_send_data(u8 data)
{
	LCD_CS_L;
	LCD_DC_H;
	st7789vm_send_recv_byte(data);
	LCD_CS_H;
}

/*
函数功能：连续传输期间的命令/数据发送（内部不切�?CS�?
说明：与副本工程 LCD.c 一致——整段“设置区�?像素流”期�?CS 始终为低�?
      避免边发边切 CS 造成 ST7789 命令状态机被打断而出现花�?
*/
static void lcd_cmd_nocs(u8 cmd)
{
	LCD_DC_L;
	st7789vm_send_recv_byte(cmd);
}

static void lcd_data_nocs(u8 data)
{
	LCD_DC_H;
	st7789vm_send_recv_byte(data);
}

/*
函数功能：给像素点发送颜色数�?
*/
void st7789vm_send_color(u16 color)
{
	LCD_CS_L;
	LCD_DC_H;
	st7789vm_send_recv_byte((u8)(color >> 8));
	st7789vm_send_recv_byte((u8)(color & 0xFF));
	LCD_CS_H;
}

/*
函数功能：选择显示区域(设置x+y位置、调用写入显存命�?
备注：调用前请先拉低 CS，写完像素后再拉�?CS
*/
void lcd_set_area(u16 x,u16 y,u16 w,u16 h)
{
	u16 xe = (u16)(x + w - 1);
	u16 ye = (u16)(y + h - 1);

	lcd_cmd_nocs(0x2A);
	lcd_data_nocs((u8)(x  >> 8));
	lcd_data_nocs((u8)(x  & 0xFF));
	lcd_data_nocs((u8)(xe >> 8));
	lcd_data_nocs((u8)(xe & 0xFF));

	lcd_cmd_nocs(0x2B);
	lcd_data_nocs((u8)(y  >> 8));
	lcd_data_nocs((u8)(y  & 0xFF));
	lcd_data_nocs((u8)(ye >> 8));
	lcd_data_nocs((u8)(ye & 0xFF));

	lcd_cmd_nocs(0x2C);
}

void LCD_DrawPoint(u16 x,u16 y,u16 color)
{
	LCD_CS_L;
	lcd_set_area(x,y,1,1);
	LCD_DC_H;
	st7789vm_send_recv_byte((u8)(color >> 8));
	st7789vm_send_recv_byte((u8)(color & 0xFF));
	LCD_CS_H;
}

/*
函数功能：清�?
*/
void st7789vm_clear(u16 x,u16 y,u16 w,u16 h,u16 color)
{
	st7789vm_fill(x,y,w,h,color);
}

/*
函数功能：区域填充（设置一次显示区域，连续写颜色，速度远快于逐点写）
*/
void st7789vm_fill(u16 x,u16 y,u16 w,u16 h,u16 color)
{
	u32 i = 0, n = (u32)w * h;
	u8 hi = (u8)(color >> 8);
	u8 lo = (u8)(color & 0xFF);

	LCD_CS_L;					/* 整段传输期间 CS 保持低电�?*/
	lcd_set_area(x,y,w,h);
	LCD_delayms(1);				/* 等窗口寄存器写完，避免像素流被面板吞�?*/
	LCD_DC_H;
	for(i = 0 ; i < n ; i++)
	{
		st7789vm_send_recv_byte(hi);
		st7789vm_send_recv_byte(lo);
	}
	LCD_CS_H;
}

/*
函数功能：把一块RGB565像素缓存连续写入指定区域（供LVGL刷屏使用�?
*/
void st7789vm_flush(u16 x,u16 y,u16 w,u16 h,const u16 *buf)
{
	u32 i = 0, n = (u32)w * h;

	if(buf == NULL || w == 0 || h == 0) return;

	LCD_CS_L;					/* 整段传输期间 CS 保持低电�?*/
	lcd_set_area(x,y,w,h);
	LCD_delayms(1);				/* 等窗口寄存器写完，避免像素流被面板吞�?*/
	LCD_DC_H;
	for(i = 0 ; i < n ; i++)
	{
		u16 c = buf[i];
		st7789vm_send_recv_byte((u8)(c >> 8));
		st7789vm_send_recv_byte((u8)(c & 0xFF));
	}
	LCD_CS_H;
}


/*
函数功能：LCD初始化【核心命�?>从厂商提供的移植�?
*/
void st7789vm_init(void)
{
	/* 先配引脚(CS/DC 先处于确定电�?，再开 SPI，避免上电瞬间时序错�?*/
	st7789vm_pin_init();
	st7789vm_spi_init();

	LCD_CS_H;
	LCD_DC_H;
	LCD_BLK_H;//打开背光

  LCD_delayms(100);
	
	st7789vm_send_cmd(0x11); //Sleep out 
	LCD_delayms(120);             

	st7789vm_send_cmd(0x36);
	st7789vm_send_data(0x00);

	st7789vm_send_cmd(0x3A); 
	st7789vm_send_data(0x05);

	st7789vm_send_cmd(0xB2);
	st7789vm_send_data(0x0C);
	st7789vm_send_data(0x0C);
	st7789vm_send_data(0x00);
	st7789vm_send_data(0x33);
	st7789vm_send_data(0x33); 

	st7789vm_send_cmd(0xB7); 
	st7789vm_send_data(0x35);  

	st7789vm_send_cmd(0xBB);
	st7789vm_send_data(0x19);

	st7789vm_send_cmd(0xC0);
	st7789vm_send_data(0x2C);

	st7789vm_send_cmd(0xC2);
	st7789vm_send_data(0x01);

	st7789vm_send_cmd(0xC3);
	st7789vm_send_data(0x12);   

	st7789vm_send_cmd(0xC4);
	st7789vm_send_data(0x20);  

	st7789vm_send_cmd(0xC6); 
	st7789vm_send_data(0x0F);    

	st7789vm_send_cmd(0xD0); 
	st7789vm_send_data(0xA4);
	st7789vm_send_data(0xA1);

	st7789vm_send_cmd(0xE0);
	st7789vm_send_data(0xD0);
	st7789vm_send_data(0x04);
	st7789vm_send_data(0x0D);
	st7789vm_send_data(0x11);
	st7789vm_send_data(0x13);
	st7789vm_send_data(0x2B);
	st7789vm_send_data(0x3F);
	st7789vm_send_data(0x54);
	st7789vm_send_data(0x4C);
	st7789vm_send_data(0x18);
	st7789vm_send_data(0x0D);
	st7789vm_send_data(0x0B);
	st7789vm_send_data(0x1F);
	st7789vm_send_data(0x23);

	st7789vm_send_cmd(0xE1);
	st7789vm_send_data(0xD0);
	st7789vm_send_data(0x04);
	st7789vm_send_data(0x0C);
	st7789vm_send_data(0x11);
	st7789vm_send_data(0x13);
	st7789vm_send_data(0x2C);
	st7789vm_send_data(0x3F);
	st7789vm_send_data(0x44);
	st7789vm_send_data(0x51);
	st7789vm_send_data(0x2F);
	st7789vm_send_data(0x1F);
	st7789vm_send_data(0x1F);
	st7789vm_send_data(0x20);
	st7789vm_send_data(0x23);
	st7789vm_send_cmd(0x21); 
	st7789vm_send_cmd(0x29); 
	st7789vm_clear(0,0,240,320,BLACK);   /* 开机页是深色，这里刷黑避免白屏闪一�?*/
}

/*
函数功能：显示一张图�?
参数�?
u8 x  起始x坐标
u8 y  起始y坐标
u8 *p 取模数据[包含图片的像素宽高]
*/
void st7789vm_show_pic(u16 x,u16 y,u8 *p)
{
	u32 i = 0;
	u8 w,h;
	w = p[3];
	h = p[5];
	LCD_CS_L;
	lcd_set_area(x,y,w,h);
	LCD_CS_H;
	for(i = 0 ; i < w * h ; i++)
	{
		st7789vm_send_color( (p[2*i] << 8 )| p[2*i+1]);
	}
}



/*
函数功能：显示一个汉�?
参数�?
u8 x  起始x坐标
u8 y  起始y坐标
u8 size  字体大小(像素�?�?，使�?的整数�?
u8 *p 取模数据
*/
void st7789vm_show_gb2312(u16 x,u16 y,u8 size,u8 *p)
{
	int i = 0,j = 0;

	LCD_CS_L;
	lcd_set_area(x,y,size,size);
	LCD_CS_H;
	for(i = 0 ; i < size * size / 8; i++)
	{
		for(j = 7 ; j >= 0 ; j--)
		{
			if( p[i] & (1<<j) )
				st7789vm_send_color(FONT_CLR);
			else
				st7789vm_send_color(BACK_CLR);
		}
	}
}

/*
函数功能：显示一个英文字�?
参数�?
u8 x  起始x坐标
u8 y  起始y坐标
u8 size  字体大小(像素�?�?，使�?的整数�?
u8 *p 取模数据
*/
void st7789vm_show_ascii(u16 x,u16 y,u8 size,u8 *p)
{
	int i = 0,j = 0;
	LCD_CS_L;
	lcd_set_area(x,y,size/2,size);
	LCD_CS_H;
	for(i = 0 ; i < size * size / 16; i++)
	{
		for(j = 7 ; j >= 0 ; j--)
		{
			if( p[i] & (1<<j) )
				st7789vm_send_color(FONT_CLR);
			else
				st7789vm_send_color(BACK_CLR);
		}
	}
}





/*
函数功能：显示字符串
参数�?
u8 x     起始x坐标
u8 y     起始y坐标
u8 size  字体大小(像素�?�?，使�?的整数�?
char *p  待显示字符串
备注：若想显�?合肥欢迎�?23abc"，则字符串作为参�?即可
*/
void st7789vm_show_diy_str(u16 x,u16 y,u8 size,char *p)
{
	int i = 0;
	while( *p )
	{
		if( (*(u8 *)p >= 0xA1) && (*(u8 *)(p+1) >= 0xA1))//判断待显示字符是中文字符
		{
			//在自建字库数组中遍历，查看有无待显示内容
			for( i = 0 ; i < sizeof(hz_zk) / 2; i++)
			{
				if( *p==hz_zk[2*i] && *(p+1)==hz_zk[2*i+1] )//若有则获取下�?>偏移�?
				{
					if(x + size > 240)
					{
						x = 0;
						y += size;
					}
					st7789vm_show_gb2312(x,y,size,&hz_zm_16[i*size*size/8]);
				}
			}
			p += 2;
			x += size;
		}
		else if( *p <= 0x7F )
		{
			for( i = 0 ; i < sizeof(zf_zk); i++)
			{
				if( *p==zf_zk[i] )
				{
					if(x + size/2 > 240)
					{
						x = 0;
						y += size;
					}
					st7789vm_show_ascii(x,y,size,&zf_zm_16[i*size*size/16]); 
				}
			}
			p += 1;
			x += size/2;
		}
	}
}


void st7789vm_show_str(u16 x,u16 y,u8 size,char *p)
{
	int i = 0;
	u8 lcd_buf[128] = {0};//存储从W25Q64中读取待显示内容的字模数�?
	while( *p )
	{
		if( (*(u8 *)p >= 0xA1) && (*(u8 *)(p+1) >= 0xA1))//判断待显示字符是中文字符
		{
			if(size == 16)                                                                                                                                                                                                                                                                                                                                 
				w25q64_read(HZK_16_ADDR+((*p-0xA1)*94+*(p+1)-0xA1)*size*size/8,lcd_buf,size*size/8); 
			else if(size == 32)
				w25q64_read(HZK_32_ADDR+((*p-0xA1)*94+*(p+1)-0xA1)*size*size/8,lcd_buf,size*size/8); 
			if(x + size > 240)
			{
				x = 0;
				y += size;
			}
			st7789vm_show_gb2312(x,y,size,lcd_buf);
			p += 2;
			x += size;
		}
		else if( *p <= 0x7F )
		{
			if(size == 16)
				w25q64_read(ASC_16_ADDR+(*p)*size*size/16,lcd_buf,size*size/16); 
			else if(size == 32)
				w25q64_read(ASC_32_ADDR+(*p)*size*size/16,lcd_buf,size*size/16); 
			if(x + size/2 > 240)
			{
				x = 0;
				y += size;
			}
			st7789vm_show_ascii(x,y,size,lcd_buf);
			p += 1;
			x += size/2;
		}
	}
}




