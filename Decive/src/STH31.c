#include "STH31.h"

//SHT30引脚初始化【SCL、SDA通用开漏浮空输出�?
void SHT30_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	SHT30_SCL_H;
	SHT30_SDA_H;
}

//SDA配置通用浮空输出
void SHT30_sda_out(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	SHT30_SDA_H;
}

//SDA配置通用浮空输入
void SHT30_sda_in(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IN;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
}

//开始条�?
void SHT30_start(void)
{
	SHT30_sda_out();
	SHT30_SCL_H;
	SHT30_SDA_H;
	//建立时间，目前无需延时
	SHT30_SDA_L;
	SHT30_delay01us(Thd_sta);//保持时间
}

//重复开始条�?
void SHT30_restart(void)
{
	SHT30_sda_out();
	SHT30_SCL_H;
	SHT30_SDA_H;
	SHT30_delay01us(Tsu_sta);//建立时间
	SHT30_SDA_L;
	SHT30_delay01us(Thd_sta);//保持时间
}

//结束条件
void SHT30_stop(void)
{
	SHT30_sda_out();
	SHT30_SCL_H;
	SHT30_SDA_L;
	SHT30_delay01us(Tsu_sto);//建立时间，目前无需延时
	SHT30_SDA_H;
	//保持时间，目前无需延时
	SHT30_delay01us(Tbuf);//总线空闲时间
}



/*
函数功能：发送字节函�?接收1位应�?
参数：u8 data 待发送数�?
返回值：表示接收应答�?有效 1无效
*/
u8 SHT30_send_byte(u8 data)
{
	u8 ack = 0;
	int i = 0;
	//发�?位数�?
	SHT30_sda_out();
	for( i = 7 ; i >=0 ; i--)
	{
		SHT30_SCL_L;//让SDA可以准备数据，SDA才可�?
		//基于期望发送的数据控制SDA状�?>准备数据
		if(data & (1<<i))
			SHT30_SDA_H;
		else
			SHT30_SDA_L;
		SHT30_delay01us(Tlow);//等待SDA准备好数�?
		//实际发送数�?-> 告知接收方可以接收数�?
		SHT30_SCL_H;
		SHT30_delay01us(Thigh);//等待发送完�?
	}
	SHT30_SCL_L;//建议空闲时SCL拉低
	
	//接收1位应�?
	SHT30_sda_in();
	SHT30_SCL_L;
	SHT30_delay01us(Tlow);
	SHT30_SCL_H;
	//发送方已经发�?-> 此时才可以接收数�?-> 读取SDA电平	
	if(SHT30_SDA)
		ack = 1;
	else
		ack = 0;
	SHT30_delay01us(Thigh);//等待接收完成
	SHT30_SCL_L;//建议空闲时SCL拉低
	
	return ack;
}


/*
函数功能：接收字节函�?发�?位应�?
参数：u8 ack 待发送的应答【若主机�?表示通信继续；发1表示通信结束�?
返回值：表示接收的数�?
*/
u8 SHT30_recv_byte(u8 ack)
{
	u8 data = 0;
	int i = 0;

	SHT30_sda_in();
	for( i = 7 ; i >=0 ; i--)
	{
		SHT30_SCL_L;
		SHT30_delay01us(Tlow);
		SHT30_SCL_H;
		if(SHT30_SDA)
			data |= (1 << i);
		else
			data &= ~(1 << i);
		SHT30_delay01us(Thigh);
	}
	SHT30_SCL_L;
	
	SHT30_sda_out();
	SHT30_SCL_L;
	if(ack)
		SHT30_SDA_H;
	else
		SHT30_SDA_L;
	SHT30_delay01us(Tlow);
	SHT30_SCL_H;
	SHT30_delay01us(Thigh);
	SHT30_SCL_L;
	
	return data;
}



u8 SHT30_soft_reset(void)
{
SSS:
	SHT30_start();
	if(SHT30_send_byte(SHT30_ADDR_W))
	{
		printf("SHT30 W_ADDR failed!\r\n");
		SHT30_stop();
		goto SSS;
	} 
	if(SHT30_send_byte(SHT30_Sf_Res>>8))
	{
		printf("SHT30 Soft_res_H failed!\r\n");
		SHT30_stop();
		return 2; 
	}
	if(SHT30_send_byte(SHT30_Sf_Res&0xFF))
	{
		printf("SHT30 Soft_res_L failed!\r\n");
		SHT30_stop();
		return 3;
	}
	SHT30_stop();
	SHT30_delayms(1);
	printf("sht30软复位成功！\r\n");
	return 0;
}

u8 SHT30_get_data(double *t,double *rh)
{
	u8  i = 0 , data[6] = {0}, retry = 0;
SSS:
	if(++retry > 3)
	{
		SHT30_stop();
		return 1;	/* 传感器无响应时直接返回，避免界面卡死 */
	}
	SHT30_start();
	if(SHT30_send_byte(SHT30_ADDR_W))
	{
		printf("SHT30 W_ADDR failed!\r\n");
		SHT30_stop();
		goto SSS;
	}
	if(SHT30_send_byte(SHT30_CMD>>8))
	{
		printf("SHT30 CMD_H failed!\r\n");
		SHT30_stop();
		return 2; 
	}
	if(SHT30_send_byte(SHT30_CMD&0xFF))
	{
		printf("SHT30 CMD_L failed!\r\n");
		SHT30_stop();
		return 3;
	}
	SHT30_delayms(20);//保证模块测量完成
	SHT30_restart();
	if(SHT30_send_byte(SHT30_ADDR_R))
	{
		printf("SHT30 R_ADDR failed!\r\n");
		SHT30_stop();
		return 4;
	}
	for(i = 0 ; i < 5 ; i++)
		data[i] = SHT30_recv_byte(0);
	data[i] = SHT30_recv_byte(1);
	SHT30_stop();
	*t  = 175 * ((data[0] << 8) | data[1]) / 65535.0 - 45;
	*rh = 100 * ((data[3] << 8) | data[4]) / 65535.0 ;
	return 0;
}















