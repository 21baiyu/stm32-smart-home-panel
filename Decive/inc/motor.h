#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f4xx.h"

/* PC8 - TIM3_CH3 */
void motor_init(void);
/* speed: 0~99 */
void motor_ctrl(u8 speed);

#endif
