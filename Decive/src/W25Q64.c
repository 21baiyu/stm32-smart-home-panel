#include "W25Q64.h"


void w25q64_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	SPI_InitTypeDef SPI_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOA, &GPIO_InitStruct);
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOC, &GPIO_InitStruct);
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource5, GPIO_AF_SPI1);
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource6, GPIO_AF_SPI1);
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource7, GPIO_AF_SPI1);
	//根据模块确定的参数
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;
	SPI_InitStruct.SPI_CPHA = SPI_CPHA_1Edge;
	SPI_InitStruct.SPI_CPOL = SPI_CPOL_Low ;
	SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b ;
	//相对固定的参数
	SPI_InitStruct.SPI_CRCPolynomial = 0x7;
	SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex ;
	SPI_InitStruct.SPI_Mode = SPI_Mode_Master ;
	SPI_InitStruct.SPI_NSS = SPI_NSS_Soft ;
	SPI_Init (SPI1, &SPI_InitStruct);
	SPI_Cmd(SPI1,ENABLE);
	W25Q64_CS_H;
}


/*
返回值：表示接收的数据
参数：表示期望发送的数据
备注：若期望发送数据，不关心返回值；若期望接收数据，参数可填0，关注返回值即可。
*/
u8 w25q64_send_recv_byte(u8 data)
{
  //等待上次发送完
	while( SPI_GetFlagStatus(SPI1,SPI_FLAG_TXE)== RESET);
  //发送
	SPI_SendData(SPI1,data);
  //等待接收到数据
	while( SPI_GetFlagStatus(SPI1,SPI_FLAG_RXNE)== RESET);
  //接收
	return SPI_ReceiveData(SPI1);
}


/*
函数功能：判断是否忙BUSY
返回值：空闲返回0，忙返回1
*/
u8 w25q64_is_busy(void)
{
	u8 status = 0;
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x05);
	status = w25q64_send_recv_byte(0);//读取状态寄存器数值
	W25Q64_CS_H;
	if(status & (1<<0))
		return 1;
	return 0;
}

/*
函数功能：写使能
*/
void w25q64_write_enable(void)
{
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x06);
	W25Q64_CS_H;
}

/*
函数功能：向FLASH写入1字节数据
参数：u32 addr期望写入数据的地址、u8 data期望写入的数据
*/
void w25q64_write_byte(u32 addr,u8 data)
{
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x02);
	w25q64_send_recv_byte((addr>>16) & 0xFF);
	w25q64_send_recv_byte((addr>>8) & 0xFF);
	w25q64_send_recv_byte(addr & 0xFF);
	w25q64_send_recv_byte(data);
	W25Q64_CS_H;
	tim6_delayms(2);
	while(w25q64_is_busy() == 1);
}


/*
函数功能：从FLASH读取1字节数据
参数：  期望读取数据的地址
返回值：读取的数据
*/
u8 w25q64_read_byte(u32 addr)
{
	u8 data = 0;
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x03);
	w25q64_send_recv_byte((addr>>16) & 0xFF);
	w25q64_send_recv_byte((addr>>8) & 0xFF);
	w25q64_send_recv_byte(addr & 0xFF);
	data = w25q64_send_recv_byte(0);
	W25Q64_CS_H;
	while(w25q64_is_busy() == 1);
	return data;
}

/*
函数功能：向FLASH写入多字节数据【单次最多256字节】
参数：
u32 addr：期望写入数据的起始地址
u8 *data：期望写入的数据源
u32 size：期望写入的字节数量
*/
void w25q64_page_write(u32 addr,u8 *data,u32 size)
{
	u32 i = 0;
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x02);
	w25q64_send_recv_byte((addr>>16) & 0xFF);
	w25q64_send_recv_byte((addr>>8) & 0xFF);
	w25q64_send_recv_byte(addr & 0xFF);
	for( i = 0 ; i < size ; i++)
		w25q64_send_recv_byte(data[i]);
	W25Q64_CS_H;
	tim6_delayms(2);
	while(w25q64_is_busy() == 1);
}


/*
函数功能：向FLASH读取多字节数据
参数：
u32 addr：期望读取的flash起始地址
u8 *data：存储读取的数据
u32 size：期望读取的字节数量
*/
void w25q64_read(u32 addr,u8 *data,u32 size)
{
	u32 i;
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x03);
	w25q64_send_recv_byte((addr>>16) & 0xFF);
	w25q64_send_recv_byte((addr>>8) & 0xFF);
	w25q64_send_recv_byte(addr & 0xFF);
	for( i = 0 ; i < size ; i++)
		data[i] = w25q64_send_recv_byte(0);
	W25Q64_CS_H;
	while(w25q64_is_busy() == 1);
}

/*
函数功能：扇区擦除
参数：起始地址
*/
void w25q64_sector_erase(u32 addr)
{
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0x20);
	w25q64_send_recv_byte((addr>>16) & 0xFF);
	w25q64_send_recv_byte((addr>>8) & 0xFF);
	w25q64_send_recv_byte(addr & 0xFF);
	W25Q64_CS_H;
	while(w25q64_is_busy() == 1);
}


/*
函数功能：块区擦除
参数：起始地址
*/
void w25q64_block_erase(u32 addr)
{
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0xD8);
	w25q64_send_recv_byte((addr>>16) & 0xFF);
	w25q64_send_recv_byte((addr>>8) & 0xFF);
	w25q64_send_recv_byte(addr & 0xFF);
	W25Q64_CS_H;
	while(w25q64_is_busy() == 1);
}


/*
函数功能：芯片擦除
*/
void w25q64_chip_erase(void)
{
	while(w25q64_is_busy() == 1);
	w25q64_write_enable();
	W25Q64_CS_L;
	w25q64_send_recv_byte(0xC7);
	W25Q64_CS_H;
	while(w25q64_is_busy() == 1);
}






