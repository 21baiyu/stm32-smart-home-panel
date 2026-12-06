#ifndef MAIN_H
#define MAIN_H

#include "stm32f4xx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "led.h"
#include "systick.h"
#include "usart.h"
#include "tim.h"
#include "irq_cfg.h"
#include "w2812.h"
#include "sg90.h"
#include "motor.h"
#include "HLK_V20.h"
#include "LCD.h"
#include "W25Q64.h"
#include "STH31.h"
#include "MLX.h"
#include "ir.h"
#include "CST816D.h"
#include "mpu6050.h"
#include "adc.h"
#include "wifi.h"
#include "MQTT.h"
#include "lv_app.h"
#include "my_ui.h"

void clock_enable(void);

#endif 
