#ifndef SYSTICK_H
#define SYSTICK_H

#include "stm32f4xx.h"
#include <stdlib.h>
#include <string.h>

void systick_init(u32 xms);
void systick_delay(u32 xms);
void systick_delayms(u32 xms);
void systick_delayus(u32 xus);


#endif
