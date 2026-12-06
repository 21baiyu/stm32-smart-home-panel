#ifndef MY_UI_H
#define MY_UI_H

#include "stm32f4xx.h"

/* 智能家居界面（LVGL 实现），由 lvgl_init() 之后调用 */
void my_ui_init(void);

/* 巴法云下发的一帧 MQTT 消息（时间 / 开关灯 / 风扇） */
void my_ui_net_msg(const char *msg);

/* 主循环调用：收取云端消息并周期上报传感器状态 */
void my_ui_service(void);

/* 云端校时：h/m/s + 月/日（月日为 0 表示不更新） */
void my_ui_set_time(u8 h, u8 m, u8 s, u8 mon, u8 day);

#endif
