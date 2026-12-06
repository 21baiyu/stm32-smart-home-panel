#ifndef __SG90_H
#define __SG90_H

#include "stm32f4xx.h"

/* PA1 - TIM2_CH2 */
void sg90_init(void);
/* pos: 1~5 -> 门窗传感器开合角度 */
void sg90_ctrl(u8 pos);

#endif
