#include "CST816D.h"

u8 ID;

void CTP_SDA_IN(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;	   
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;	  
	GPIO_Init(GPIOC, &GPIO_InitStructure);			   
}

void CTP_SDA_OUT(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;	   
	GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;	   
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;	   
	GPIO_Init(GPIOC, &GPIO_InitStructure);
}

void CTP_INT_IN(void)
{ 
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	GPIO_ResetBits(GPIOD, GPIO_Pin_1);
} 


void CTP_GPIOInit(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;	   
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;	  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;   
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	GPIO_SetBits(GPIOD, GPIO_Pin_5);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;	   
	GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;	  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;   
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	GPIO_SetBits(GPIOC, GPIO_Pin_9);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;	  
	GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;	  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_SetBits(GPIOA, GPIO_Pin_8);

	CTP_INT_IN();
}

void CTP_IIC_Start(void)
{
	CTP_SDA_OUT();
	CST816S_SCL_H;
	CST816S_SDA_H;
	CST816S_delay01us(CST816S_Tsu_sta);//建立时间
	CST816S_SDA_L;
	CST816S_delay01us(CST816S_Thd_sta);//保持时间
	CST816S_SCL_L;
}
void CTP_IIC_Stop(void)
{
	CTP_SDA_OUT(); 
	CST816S_SCL_H;
	CST816S_SDA_L;
	CST816S_delay01us(CST816S_Tsu_sto);//建立时间，目前无需延时
	CST816S_SDA_H;
	//保持时间，目前无需延时
	CST816S_delay01us(CST816S_Tbuf);//总线空闲时间
	CST816S_SCL_L;
}

u8 CTP_WaitAck(void)
{
	//接收1位应�?
	u8 ack = 0;
	CTP_SDA_IN();
	CST816S_SCL_L;
	CST816S_delay01us(CST816S_Tlow);
	CST816S_SCL_H;
	//发送方已经发�?-> 此时才可以接收数�?-> 读取SDA电平	
	if(CST816S_SDA)
		ack = 1;
	else
		ack = 0;
	CST816S_delay01us(CST816S_Thigh);//等待接收完成
	CST816S_SCL_L;//建议空闲时SCL拉低
	return ack;
}



void CTP_SendByte(u8 dat)
{
	u8 ack = 0;
	int i = 0;
	//发�?位数�?
	CTP_SDA_OUT();
	for( i = 7 ; i >=0 ; i--)
	{
		CST816S_SCL_L;//让SDA可以准备数据，SDA才可�?
		//基于期望发送的数据控制SDA状�?>准备数据
		if(dat & (1<<i))
			CST816S_SDA_H;
		else
			CST816S_SDA_L;
		CST816S_delay01us(CST816S_Tlow);//等待SDA准备好数�?
		//实际发送数�?-> 告知接收方可以接收数�?
		CST816S_SCL_H;
		CST816S_delay01us(CST816S_Thigh);//等待发送完�?
	}
	CST816S_SCL_L;//建议空闲时SCL拉低
}


u8 CTP_ReadByte(u8 ack)
{
	u8 data = 0;
	int i = 0;
	CTP_SDA_IN();
	for( i = 7 ; i >=0 ; i--)
	{
		CST816S_SCL_L;
		CST816S_delay01us(CST816S_Tlow);
		CST816S_SCL_H;
		if(CST816S_SDA)
			data |= (1 << i);
		else
			data &= ~(1 << i);
		CST816S_delay01us(CST816S_Thigh);
	}
	
	CST816S_SCL_L;
	CTP_SDA_OUT();
	CST816S_delay01us(CST816S_Tlow);
	if(ack)
		CST816S_SDA_H;
	else
		CST816S_SDA_L;
	CST816S_SCL_H;
	CST816S_delay01us(CST816S_Thigh);
	CST816S_SCL_L;
	
	return data;
}

u8 ID;

// 写数�?
u8 CST816S_WR_DATA(u16 addr, u8 data)
{
	u8 reg;
	CTP_IIC_Start();		  // IIC起始信号
	CTP_SendByte(CST_WR_CMD); // 发送写指令
	reg = CTP_WaitAck();
	CTP_SendByte(addr);
	reg = CTP_WaitAck();
	CTP_SendByte(data); // 写入数据
	reg = CTP_WaitAck();
	CTP_IIC_Stop(); // IIC结束信号
	return reg;
}

// 读数�?
u8 CST816S_RD_DATA(u16 addr, u8 len, u8 *value)
{
	u8 reg, i;
	CTP_IIC_Start();
	CTP_SendByte(CST_WR_CMD); // 发送写指令
	reg = CTP_WaitAck();
	CTP_SendByte(addr);
	reg = CTP_WaitAck();
	CTP_IIC_Start();
	CTP_SendByte(CST_RD_CMD);
	reg = CTP_WaitAck();
	for (i = 0; i < len; i++)
	{
		if (i == (len - 1))
		{
			value[i] = CTP_ReadByte(1);
		}
		else
		{
			value[i] = CTP_ReadByte(0);
		}
	}
	CTP_IIC_Stop();
	return reg;
}

void CST816S_Init(void)
{
	CTP_GPIOInit();

	CTP_RES_Clr();
	CTP_INT_Clr();
	CST816S_delayms(50);
	CTP_INT_Set();
	CST816S_delayms(50);
	CTP_RES_Set();
	CST816S_delayms(50);
	CTP_INT_IN();
	CST816S_delayms(20);
	CST816S_WR_DATA(0xfd, 0x0);

	CTP_RES_Clr();
	CTP_INT_Clr();
	CST816S_delayms(50);
	CTP_INT_Set();
	CST816S_delayms(50);
	CTP_RES_Set();
	CST816S_delayms(50);
	CTP_INT_IN();
	CST816S_delayms(20);
	CST816S_RD_DATA(CST816S_ID, 1, &ID);
	printf("touch ID:%x\r\n", ID);
}

// 读取数据
u8 CST816S_Read(u16 *x, u16 *y)
{
	u8 buf[4] = {0};
	u8 mode = 0;
	if (CTP_INT == 0) // 触摸屏按�?
	{
		CST816S_delayms(20); 
		if (CST816S_RD_DATA(0x02, 1, &mode))// 读取手指个数
			return 1; 
		printf("手指数量�?d\r\n", mode); 
		if (mode)
		{
			if (CST816S_RD_DATA(0x01, 1, &mode)) // 读取手势
				return 2;
			printf("手势�?d\r\n", mode);
			//if (mode)
			{
				if (CST816S_RD_DATA(0x03, 4, buf))// 读取坐标
					return 3; 
				*x = ((buf[0] & 0x0F) << 8) | buf[1];
				*y = ((buf[2] & 0x0F) << 8) | buf[3];
			}
		}
		return 0;
	}
	return 1;
}

// 快速读取触摸点（无延时、无打印，供LVGL输入设备周期调用�?
u8 CST816S_ReadPoint(u16 *x, u16 *y)
{
	u8 buf[4] = {0};
	u8 num = 0;

	if (CST816S_RD_DATA(0x02, 1, &num))
		return 0;
	if (num == 0 || num > 5)
		return 0;
	if (CST816S_RD_DATA(0x03, 4, buf))
		return 0;

	*x = ((u16)(buf[0] & 0x0F) << 8) | buf[1];
	*y = ((u16)(buf[2] & 0x0F) << 8) | buf[3];
	if (*x > 239 || *y > 319)
		return 0;

	return 1;
}



