#include "tim.h"

void timer1_lvgl_init(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    // 使能定时器1的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period = 100 - 1;
    TIM_TimeBaseInitStruct.TIM_Prescaler = 840 - 1; //1ms 溢出
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStruct);

    /* Enable the TIM1 gloabal Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_TIM10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 先清除标志再启动中断，不然会触发一次定时器的中断服务函数
    TIM_ClearITPendingBit(TIM1, TIM_IT_Update);

    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);

    TIM_Cmd(TIM1, ENABLE);
}

#include "lvgl.h"
void TIM1_UP_TIM10_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)
    {
        lv_tick_inc(1);
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

//设置溢出时间 + 打开溢出中断功能
void tim5_init(u32 xms)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM5, ENABLE);
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = xms * 10 - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 8400 - 1;//预分频
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit (TIM5, &TIM_TimeBaseInitStruct);
	TIM_GenerateEvent (TIM5, TIM_EventSource_Update);
	TIM_ClearFlag (TIM5, TIM_FLAG_Update);
	TIM_ITConfig (TIM5,TIM_IT_Update, ENABLE);//开启溢出中断功能
	//初始化NVIC
	NVIC_InitStruct.NVIC_IRQChannel    = TIM5_IRQn;//中断通道号
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//NVIC选择处理中断
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;//抢占
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;//响应
	NVIC_Init(&NVIC_InitStruct);
	TIM_Cmd(TIM5,ENABLE);
}


void tim7_init(u32 xms)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM7, ENABLE);
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = xms  - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 84 - 1;//预分频
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit (TIM7, &TIM_TimeBaseInitStruct);
	TIM_GenerateEvent (TIM7, TIM_EventSource_Update);
	TIM_ClearFlag (TIM7, TIM_FLAG_Update);
	TIM_ITConfig (TIM7,TIM_IT_Update, ENABLE);//开启溢出中断功能
	//初始化NVIC
	NVIC_InitStruct.NVIC_IRQChannel    = TIM7_IRQn;//中断通道号
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//NVIC选择处理中断
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;//抢占
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;//响应
	NVIC_Init(&NVIC_InitStruct);
	TIM_Cmd(TIM7,ENABLE);
}


//void tim7_init(u32 xms)
//{
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
//	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM7, ENABLE);
//	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
//	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
//	TIM_TimeBaseInitStruct.TIM_Period        = xms * 10 - 1;//重载值
//	TIM_TimeBaseInitStruct.TIM_Prescaler     = 8400 - 1;//预分频
//	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
//	TIM_TimeBaseInit (TIM7, &TIM_TimeBaseInitStruct);
//	TIM_GenerateEvent (TIM7, TIM_EventSource_Update);
//	TIM_ClearFlag (TIM7, TIM_FLAG_Update);
//}


/*
函数功能：TIM6毫秒级延时函数
参数：u32 xms 期望延时的毫秒 (<=6553)
返回值：无
备注：
TIM6初始频率是84MHZ，可以进行8400分频，
得到实际工作频率是10000HZ。
10个数表示1ms
*/
void tim6_delayms(u32 xms)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM6, ENABLE);
	//设置时基单元->得到周期时间
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = xms * 10 - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 8400 - 1;//预分频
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


/*
函数功能：TIM6微秒级延时函数
参数：u32 xus 期望延时的微秒
返回值：无
备注：
TIM6初始频率是84MHZ，可以进行84分频，
得到实际工作频率是1MHZ。
1个数表示1us
*/
void tim6_delayus(u32 xus)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM6, ENABLE);
	//设置时基单元->得到周期时间
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = xus - 1;//重载值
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


void tim6_delay01us(u32 xus)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM6, ENABLE);
	//设置时基单元->得到周期时间
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;//时钟不分割
	TIM_TimeBaseInitStruct.TIM_CounterMode   = TIM_CounterMode_Up;//计数模式固定向上计数
	TIM_TimeBaseInitStruct.TIM_Period        = xus - 1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler     = 8 - 1;//预分频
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

static uint32_t sg_fac_us = 0;

void delay_init(uint8_t clk)
{
#if SYS_SUPPORT_OS /* 如果需要支持OS */
    uint32_t reload;
#endif

    SysTick->CTRL &= ~(1 << 2); // 选择外部时钟作为滴答的时钟源
    sg_fac_us = clk / 8;        // 得到计1us需要计的数

#if SYS_SUPPORT_OS                             /* 如果需要支持OS. */
    reload = sysclk;                           /* 每秒钟的计数次数 单位为M */
    reload *= 1000000 / configTICK_RATE_HZ;    /* 根据delay_ostickspersec设定溢出时间,reload为24位
                                                * 寄存器,最大值:16777216,在168M下,约合0.099s左右
                                                */
    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk; /* 开启SYSTICK中断 */
    SysTick->LOAD = reload;                    /* 每1/delay_ostickspersec秒中断一次 */
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;  /* 开启SYSTICK */
#endif
}


void delay_us(uint32_t us)
{
    uint32_t temp = 0;

    SysTick->LOAD = us * sg_fac_us; // 计算装载值
    SysTick->VAL = 0;               // 清除当前计数值
    SysTick->CTRL |= (1 << 0);      // 使能计数器
    do
    {                               // 必须要先读出寄存器的值再判断，否则会产生误差
        temp = SysTick->CTRL;       // 等待第16位为1
    } while (!(temp & (1 << 16)) && (temp & (1 << 0))); // 并且确定定时器还在运行
    SysTick->CTRL &= ~(1 << 0);     // 关闭计数器
}

void delay_ms(uint32_t ms)
{
    uint32_t repeat = ms / 30;      /*  这里用30,是考虑到可能有超频应用 */
    uint32_t remain = ms % 30;

    while (repeat)
    {
        delay_us(30 * 1000);        /* 利用delay_us 实现 1000ms 延时 */
        repeat--;
    }

    if (remain)
    {
        delay_us(remain * 1000);    /* 利用delay_us, 把尾数延时(remain ms)给做了 */
    }
}





