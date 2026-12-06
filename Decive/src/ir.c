#include "ir.h"

#define RDATA (GPIOB->IDR & (1<<8)) //红外数据输入脚

//PB8 - TIM4_CH3
void Remote_Init(void)    			  
{		
	GPIO_InitTypeDef  GPIO_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_ICInitTypeDef  TIM4_ICInitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

	//PA8复用功能,上拉
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//上拉
	GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化

	GPIO_PinAFConfig(GPIOB,GPIO_PinSource8,GPIO_AF_TIM4); 

	TIM_TimeBaseStructure.TIM_Prescaler=83;  ////预分频器,1M的计数频率,1us加1.	
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period=9999;   //设定计数器自动重装值 最大10ms溢出  
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseStructure); 

	TIM4_ICInitStructure.TIM_Channel = TIM_Channel_3; // 选择输入端IC3
	TIM4_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_BothEdge;	//边沿捕获
	TIM4_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; //映射到TI1上
	TIM4_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 //配置输入分频,不分频 
	TIM4_ICInitStructure.TIM_ICFilter = 0x03;
	TIM_ICInit(TIM4, &TIM4_ICInitStructure);
	TIM_Cmd(TIM4,ENABLE ); 	 	
	
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;//抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;  		 //子优先级1
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			   //IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//初始化NVIC寄存器
	//允许更新中断 ,允许捕获中断	
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);
	TIM_ITConfig(TIM4,TIM_IT_CC3,ENABLE);
}

//遥控器接收状态
//[7]:收到了引导码标志
//[6]:得到了一个按键的所有信息
//[4]:标记上升沿是否已经被捕获			

//核心码值高电平持续长度：
//引导码：4500us
//0码：560us
//1码：1690us
//重复码：2250us
u8 	RmtSta=0;	  	  
u16 Dval;		//下降沿时计数器的值
u32 RmtRec=0;	//红外接收到的数据	   		     

#include <stdio.h>

void TIM4_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM4,TIM_IT_Update)==SET)
	{
		if( RmtSta & (1<<7) )//接收数据完成->有引导码
		{
			RmtSta &=~(1<<7);
			RmtSta |= (1<<6);//接收数据完成的标志
		}
		TIM_ClearITPendingBit(TIM4,TIM_IT_Update);	 
	} 

	if(TIM_GetITStatus(TIM4,TIM_IT_CC3)==SET)
	{	  
		if(RDATA)//上升沿
		{
			TIM4->CNT = 0;//清零计数器，所以接收NEC期间定时器不会溢出，只要溢出，表示接收完成
			RmtSta |=(1<<4);//记录高电平开始
		}
		else//下降沿
		{
			Dval = TIM4->CCR3;
			if( RmtSta & (1<<4))
			{
				//2.已经收到了引导码，才能解析后面的逻辑'0' '1'数据
				if( RmtSta & (1<<7))
				{
					if(Dval > 450 && Dval < 600)//0
					{
						RmtRec <<= 1;
						RmtRec &=~(1<<0);
					}
					else if(Dval > 1500 && Dval < 1800)//1
					{
						RmtRec <<= 1;
						RmtRec |=(1<<0);
					}
				}
				//判断有没有收到引导码
				else if(Dval > 4000 && Dval < 5000)
				{
					printf("引导码\r\n");
					RmtSta |=(1<<7);
				}
			}
		}
	TIM_ClearITPendingBit(TIM4,TIM_IT_CC3);	 
	}
} 


//数据帧格式：地址码+地址反码+数据码+数据反码
//处理红外键盘
//返回值:
//0,没有任何按键按下
//其他,按下的按键键值.
u8 Remote_Scan(void)
{        
	u8 sta=0;       
  u8 t1,t2;  
	if(RmtSta&(1<<6))
	{ 
		t1 = RmtRec>>24;
		t2 = (RmtRec>>16) & 0xff;
		if(t1 == (u8)~(t2))
		{
			t1 = RmtRec>>8;
			t2 = RmtRec & 0xff;
			if(t1 == (u8)~(t2))
			{
				printf("收到数据了！\r\n");
				sta = t1;
				RmtSta&=~(1<<6);
			}
		}
	}
  return sta;
}



#define NEC_OUT_PORT GPIOE
#define NEC_OUT_PIN  GPIO_Pin_10

void DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

static void Delay_us(uint32_t us)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM6, ENABLE);
	//设置时基单元->得到周期时间
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = us - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 84 - 1;//预分频
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit (TIM6, &TIM_TimeBaseInitStruct);
	//手动更新事件让配置立即生效
	TIM_GenerateEvent (TIM6, TIM_EventSource_Update);
	TIM_ClearFlag (TIM6, TIM_FLAG_Update);
	//打开定时器，等待延时完成
	TIM_Cmd(TIM6,ENABLE);
	while( TIM_GetFlagStatus (TIM6, TIM_FLAG_Update)== RESET);
	TIM_Cmd(TIM6,DISABLE);
}

void PE10_Envelope_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = NEC_OUT_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    /* 空闲电平为高，和常见 NEC 解调接收头的输出空闲电平一致 */
    GPIO_SetBits(NEC_OUT_PORT, NEC_OUT_PIN);
    GPIO_Init(NEC_OUT_PORT, &GPIO_InitStructure);
}

/* Mark：低电平 */
static void NEC_Mark(uint32_t us)
{
    GPIO_ResetBits(NEC_OUT_PORT, NEC_OUT_PIN);
    Delay_us(us);
}

/* Space：高电平 */
static void NEC_Space(uint32_t us)
{
    GPIO_SetBits(NEC_OUT_PORT, NEC_OUT_PIN);
    Delay_us(us);
}


void NEC_SendByte(uint8_t data)
{
    int i = 0;
    for (i = 7; i >= 0; i--) 
		{
        NEC_Mark(560);
        if (data & (1<<i)) 
				{
            NEC_Space(1690);   /* 逻辑 1 */
        } 
				else 
				{
            NEC_Space(560);    /* 逻辑 0 */
        }
    }
		
//		uint8_t i;
//    for (i = 0; i < 8; i++) {
//        NEC_Mark(560);

//        if (data & 0x80U) {
//            NEC_Space(1690);  /* 逻辑 1 */
//        } else {
//            NEC_Space(560);   /* 逻辑 0 */
//        }

//        data <<= 1;
//    }
}

void NEC_Send(uint8_t address, uint8_t command)
{
    NEC_Mark(9000);
    NEC_Space(4500);

    NEC_SendByte(address);
    NEC_SendByte((uint8_t)~address);
    NEC_SendByte(command);
    NEC_SendByte((uint8_t)~command);

    NEC_Mark(560);
    NEC_Space(40000); 
}


