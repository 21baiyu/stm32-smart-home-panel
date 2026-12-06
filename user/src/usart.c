#include "usart.h"



/*
函数功能：USART1初始化函数
函数参数：u32 band 波特率
返回值：  无
备注：
PA9  - USART1_TX 【AF7】 
PA10 - USART1_RX 【AF7】
*/
void usart1_init(u32 band)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	//PA9 PA10配置为复用
	GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOA, &GPIO_InitStruct);
	//选择复用为USART1
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource9, GPIO_AF_USART1);
	GPIO_PinAFConfig (GPIOA, GPIO_PinSource10, GPIO_AF_USART1);
//	GPIOA->AFR[1] |= (0xFF << 4);//AFR[1]即为AFRH
//	GPIOA->AFR[1] &= ~(1 << 7);
//	GPIOA->AFR[1] &= ~(1 << 11);
	//初始化USART1【8位数据位 1位停止位 无校验】
	USART_InitStruct.USART_BaudRate   = band;//波特率
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None ;//硬件流控->不开
	USART_InitStruct.USART_Mode       = USART_Mode_Tx | USART_Mode_Rx;//发送&&接收->都使能，全双工
	USART_InitStruct.USART_Parity     = USART_Parity_No;//极性->无校验
	USART_InitStruct.USART_StopBits   = USART_StopBits_1;//停止位->1位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//字长->数据位8位
	USART_Init (USART1, &USART_InitStruct);
	//使能USART1
	USART_Cmd(USART1,ENABLE);
}



/*
函数功能：USART1发送单字节
函数参数：u8 data 待发送数据
返回值：  无
*/
void usart1_send_byte(u8 data)
{
	//等待TX线上次发送数据完成
	while(USART_GetFlagStatus (USART1, USART_FLAG_TXE) == RESET);
	//使用DR发送数据
	USART_SendData (USART1, data);
}

void USART1_SendPack(u8 *Data,u8 len)
{
	int i;
	for(i = 0 ;i < len;i++)
	{
		usart1_send_byte(Data[i]);
	}
}


/*
函数功能：USART1接收单字节
函数参数：无
返回值：  u8 接收的数据
*/
u8 usart1_recv_byte(void)
{
	//等待RX线收到数据
	while(USART_GetFlagStatus (USART1, USART_FLAG_RXNE) == RESET);
	//从DR读取数据
	return USART_ReceiveData (USART1);
}

/*
函数功能：USART1发送字符串
函数参数：u8 *str 待发送的字符串 [一般填数组]
返回值：  无
*/
void usart1_send_str(u8 *str)
{
	while(*str)
	{
		usart1_send_byte(*str);//持续发送非0字符
		str++;
	}
	usart1_send_byte('\0');//保证发送的字符串完整
}

/*
函数功能：USART1接收字符串
函数参数：u8 *str 保存接收的字符串 [一般填数组]
返回值：  无
备注：
1、C语言环境下才有字符串概念，才是以""括起来，以'\0'作为终止条件。
比如XCOM是一个单独的软件，没有字符串概念，当然也不会以'\0'作为终止条件
2、后续接收XCOM【需要勾选发送新行】就判断'\n'，后续接收其他可以发送字
符串数据的设备就判断'\0'
*/
void usart1_recv_str(u8 *str)
{
	int i = 0;
	u8 temp = 0;
	do
	{
		temp = usart1_recv_byte();
		str[i] = temp;
		i++;
	}
#ifdef XCOM 
	while(temp != '\n');
#else
	while(temp != '\0');
#endif
	
	str[i] = '\0';//最后建议补充'\0'
}


//printf()输出重定向
int fputc( int ch, FILE *stream )
{
	usart1_send_byte(ch);
}









