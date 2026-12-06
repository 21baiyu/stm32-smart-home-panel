#include "systick.h"

//设定溢出时间
void systick_init(u32 xms)
{
	SysTick->CTRL &=~(1<<2);//外部参考时钟
	SysTick->VAL = 0;
	SysTick->LOAD = xms * 21000;//每轮的计数个数
	SysTick->CTRL |= (1<<1);//开启中断
	SysTick->CTRL |= (1<<0);//开启定时器
}



/*
函数功能：systick毫秒级延时函数
参数：u32 xms 期望延时的毫秒 (<=798)
返回值：无
备注：期望使用外部参考时钟，频率是21MHZ
1ms == 21000个数
*/
void systick_delay(u32 xms)
{
	SysTick->CTRL &=~(1<<2);//外部参考时钟
	SysTick->VAL = 0;
	SysTick->LOAD = xms * 21000;//每轮的计数个数
	SysTick->CTRL |=(1<<0);//打开定时
	while( !(SysTick->CTRL & (1<<16)) );//等待延时函数完成
	SysTick->CTRL &=~(1<<0);//关闭定时
}

//毫秒级延时函数【可以延时任意时长->循环延时】
//若期望规定使用400ms作为一圈
//比如实际延时1000ms = 2 * 400ms + 200ms
void systick_delayms(u32 xms)
{
	u32 i;
	for(i = 0 ; i < xms ; i++)
	{
		SysTick->CTRL &=~(1<<2);
		SysTick->VAL = 0;
		SysTick->LOAD = 21000;
		SysTick->CTRL |=(1<<0);
		while( !(SysTick->CTRL & (1<<16)) );
		SysTick->CTRL &=~(1<<0);
	}
}



//1us == 21个数
void systick_delayus(u32 xus)
{
	SysTick->CTRL &=~(1<<2);//外部参考时钟
	SysTick->VAL = 0;
	SysTick->LOAD = xus * 21;//每轮的计数个数
	SysTick->CTRL |=(1<<0);//打开定时
	while( !(SysTick->CTRL & (1<<16)) );//等待延时函数完成
	SysTick->CTRL &=~(1<<0);//关闭定时
}



