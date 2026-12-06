#ifndef ADC_H
#define ADC_H

#include "stm32f4xx.h"

/* PC0 - ADC1_IN10 : 光敏电阻 */
/* PC1 - ADC1_IN11 : 火焰(红外)传感器 */
void adc_init(void);
u16 ldr_read(void);
u16 flame_read(void);

#endif
