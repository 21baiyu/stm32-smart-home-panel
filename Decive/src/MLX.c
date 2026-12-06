#include "MLX.h"

//MLX90615引脚初始化【SCL、SDA通用开漏浮空输出�?
void MLX90615_init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	MLX90615_SCL_H;
	MLX90615_SDA_H;
}

//SDA配置通用浮空输出
void MLX90615_sda_out(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
	MLX90615_SDA_H;
}

//SDA配置通用浮空输入
void MLX90615_sda_in(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IN;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_Init (GPIOB, &GPIO_InitStruct);
}

//开始条�?
void MLX90615_start(void)
{
	MLX90615_sda_out();
	MLX90615_SCL_H;
	MLX90615_SDA_H;
	//建立时间，目前无需延时
	MLX90615_SDA_L;
	MLX90615_delay01us(MLX90615Thd_sta);//保持时间
}

//重复开始条�?
void MLX90615_restart(void)
{
	MLX90615_sda_out();
	MLX90615_SCL_H;
	MLX90615_SDA_H;
	MLX90615_delay01us(MLX90615Tsu_sta);//建立时间
	MLX90615_SDA_L;
	MLX90615_delay01us(MLX90615Thd_sta);//保持时间
}

//结束条件
void MLX90615_stop(void)
{
	MLX90615_sda_out();
	MLX90615_SCL_H;
	MLX90615_SDA_L;
	MLX90615_delay01us(MLX90615Tsu_sto);//建立时间，目前无需延时
	MLX90615_SDA_H;
	//保持时间，目前无需延时
	MLX90615_delay01us(MLX90615Tbuf);//总线空闲时间
}



/*
函数功能：发送字节函�?接收1位应�?
参数：u8 data 待发送数�?
返回值：表示接收应答�?有效 1无效
*/
u8 MLX90615_send_byte(u8 data)
{
	u8 ack = 0;
	int i = 0;
	//发�?位数�?
	MLX90615_sda_out();
	for( i = 7 ; i >=0 ; i--)
	{
		MLX90615_SCL_L;//让SDA可以准备数据，SDA才可�?
		//基于期望发送的数据控制SDA状�?>准备数据
		if(data & (1<<i))
			MLX90615_SDA_H;
		else
			MLX90615_SDA_L;
		MLX90615_delay01us(MLX90615Tlow);//等待SDA准备好数�?
		//实际发送数�?-> 告知接收方可以接收数�?
		MLX90615_SCL_H;
		MLX90615_delay01us(MLX90615Thigh);//等待发送完�?
	}
	MLX90615_SCL_L;//建议空闲时SCL拉低
	
	//接收1位应�?
	MLX90615_sda_in();
	MLX90615_SCL_L;
	MLX90615_delay01us(MLX90615Tlow);
	MLX90615_SCL_H;
	//发送方已经发�?-> 此时才可以接收数�?-> 读取SDA电平	
	if(MLX90615_SDA)
		ack = 1;
	else
		ack = 0;
	MLX90615_delay01us(MLX90615Thigh);//等待接收完成
	MLX90615_SCL_L;//建议空闲时SCL拉低
	
	return ack;
}


/*
函数功能：接收字节函�?发�?位应�?
参数：u8 ack 待发送的应答【若主机�?表示通信继续；发1表示通信结束�?
返回值：表示接收的数�?
*/
u8 MLX90615_recv_byte(u8 ack)
{
	u8 data = 0;
	int i = 0;

	MLX90615_sda_in();
	for( i = 7 ; i >=0 ; i--)
	{
		MLX90615_SCL_L;
		MLX90615_delay01us(MLX90615Tlow);
		MLX90615_SCL_H;
		if(MLX90615_SDA)
			data |= (1 << i);
		else
			data &= ~(1 << i);
		MLX90615_delay01us(MLX90615Thigh);
	}
	MLX90615_SCL_L;
	
	MLX90615_sda_out();
	MLX90615_SCL_L;
	if(ack)
		MLX90615_SDA_H;
	else
		MLX90615_SDA_L;
	MLX90615_delay01us(MLX90615Tlow);
	MLX90615_SCL_H;
	MLX90615_delay01us(MLX90615Thigh);
	MLX90615_SCL_L;
	
	return data; 
}

 
u8 PEC_Calculation(u8 pec[])
{
    u8 	crc[6]; 
    u8	BitPosition=47;
    u8	shift;
    u8	i;
    u8	j;
    u8	temp;
    do
    { 
        crc[5]=0;
        crc[4]=0;
        crc[3]=0;
        crc[2]=0;
        crc[1]=0x01;
        crc[0]=0x07;
        BitPosition=47;
        shift=0;
        i=5;
        j=0;
        while((pec[i]&(0x80>>j))==0 && i>0)
        {
            BitPosition--;
            if(j<7)
            {
                j++;
            }
            else
            {
							  j=0x00;
                i--;
            }
        }
        shift=BitPosition-8;
        while(shift)
        {
            for(i=5; i<0xFF; i--)
            {
                if((crc[i-1]&0x80) && (i>0))
                {
                    temp=1;
                }
                else
                {
                    temp=0;
                }
                crc[i]<<=1;
                crc[i]+=temp;
            }
            shift--;
        }
        for(i=0; i<=5; i++)
        {
            pec[i] ^=crc[i];
        }
    }
    while(BitPosition>8);
    return pec[0];
}


uint8_t smbus_pec_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0;
    const uint8_t poly = 0x07;  // PEC多项�?x^8+x^2+x+1

    for (uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
            {
                crc = (crc << 1) ^ poly;
            }
            else
            {
                crc <<= 1;
            }
        }
    }
    return crc;
}




u8 MLX90615_get_data(double *t)
{
	u8 lsb = 0 , msb = 0 , pec = 0 , crc[6] = {0};
	u8 retry = 0, guard = 0;
	for(retry = 0 ; retry < 5 ; retry++)
	{	
SSS:
		if(++guard > 15)
		{
			MLX90615_stop();
			return 1;	/* 传感器无响应时直接返回，避免界面卡死 */
		}
		MLX90615_stop(); 
		MLX90615_start();
		if(MLX90615_send_byte(MLX90615_ADDR_W)) goto SSS;
		if(MLX90615_send_byte(MLX90615_CMD)) goto SSS;
		MLX90615_restart();
		if(MLX90615_send_byte(MLX90615_ADDR_R)) goto SSS;
		//循环接收数据
		lsb = MLX90615_recv_byte(0);
		msb = MLX90615_recv_byte(0);
		pec = MLX90615_recv_byte(1); 
		MLX90615_stop(); 
//		crc[1] = msb;
//		crc[2] = lsb;
//		crc[3] = MLX90615_ADDR_R;
//		crc[4] = MLX90615_CMD;
//		crc[5] = MLX90615_ADDR_W;
//	}while(PEC_Calculation(crc) != pec);
		
		crc[4] = msb;
		crc[3] = lsb;
		crc[2] = MLX90615_ADDR_R;
		crc[1] = MLX90615_CMD;
		crc[0] = MLX90615_ADDR_W;
		if(smbus_pec_crc8(crc,5) == pec) break;
	}
	if(retry >= 5) return 1;
	*t = ((msb << 8) | lsb) * 0.02 - 273.15;
	return 0;
}















