/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"


typedef struct
{
  
	lv_obj_t *screen_1;
	bool screen_1_del;
	lv_obj_t *screen_1_img_1;
	lv_obj_t *screen_1_btn_3;
	lv_obj_t *screen_1_btn_3_label;
	lv_obj_t *screen_1_btn_6;
	lv_obj_t *screen_1_btn_6_label;
	lv_obj_t *screen_1_btn_7;
	lv_obj_t *screen_1_btn_7_label;
	lv_obj_t *screen_1_btn_8;
	lv_obj_t *screen_1_btn_8_label;
	lv_obj_t *screen_1_btn_9;
	lv_obj_t *screen_1_btn_9_label;
	lv_obj_t *screen_1_btn_10;
	lv_obj_t *screen_1_btn_10_label;
	lv_obj_t *TEMP;
	bool TEMP_del;
	lv_obj_t *TEMP_img_1;
	lv_obj_t *TEMP_label_1;
	lv_obj_t *TEMP_temp;
	lv_obj_t *TEMP_label_2;
	lv_obj_t *TEMP_humi;
	lv_obj_t *TEMP_label_3;
	lv_obj_t *TEMP_label_4;
	lv_obj_t *TEMP_label_5;
	lv_obj_t *DOOR;
	bool DOOR_del;
	lv_obj_t *DOOR_img_1;
	lv_obj_t *DOOR_btn_1;
	lv_obj_t *DOOR_btn_1_label;
	lv_obj_t *DOOR_btn_2;
	lv_obj_t *DOOR_btn_2_label;
	lv_obj_t *DOOR_label_1;
	lv_obj_t *DOOR_label_2;
	lv_obj_t *DOOR_label_3;
	lv_obj_t *DOOR_sw_1;
	lv_obj_t *DOOR_label_4;
	lv_obj_t *DOOR_label_5;
	lv_obj_t *DOOR_led_1;
	lv_obj_t *WIFI;
	bool WIFI_del;
	lv_obj_t *WIFI_img_1;
	lv_obj_t *WIFI_label_1;
	lv_obj_t *WIFI_label_2;
	lv_obj_t *WIFI_btn_1;
	lv_obj_t *WIFI_btn_1_label;
	lv_obj_t *FAN;
	bool FAN_del;
	lv_obj_t *FAN_img_1;
	lv_obj_t *FAN_roller_1;
	lv_obj_t *FAN_label_1;
	lv_obj_t *FAN_meter_1;
	lv_obj_t *TIME;
	bool TIME_del;
	lv_obj_t *TIME_img_1;
	lv_obj_t *TIME_label_1;
	lv_obj_t *TIME_analog_clock_1;
	lv_obj_t *TIME_analog_clock_1_hour_needle;
	lv_obj_t *TIME_analog_clock_1_min_needle;
	lv_obj_t *TIME_analog_clock_1_sec_needle;
	lv_obj_t *TIME_digital_clock_1;
	lv_obj_t *TIME_datetext_1;
	lv_obj_t *BODY;
	bool BODY_del;
	lv_obj_t *BODY_img_1;
	lv_obj_t *BODY_label_1;
	lv_obj_t *BODY_label_2;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_screen_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, uint32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                  uint32_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                  lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_completed_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_bottom_layer(void);

void setup_ui(lv_ui *ui);

void video_play(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;


void setup_scr_screen_1(lv_ui *ui);
void setup_scr_TEMP(lv_ui *ui);
void setup_scr_DOOR(lv_ui *ui);
void setup_scr_WIFI(lv_ui *ui);
void setup_scr_FAN(lv_ui *ui);
void setup_scr_TIME(lv_ui *ui);
void setup_scr_BODY(lv_ui *ui);
LV_IMAGE_DECLARE(_ca8c27a4553a69337359ecf82c2616a8_RGB565A8_240x280);
LV_IMAGE_DECLARE(_ee1b1808e346723474e083b71768adcd_RGB565A8_240x280);
LV_IMAGE_DECLARE(_855a132dff7e7591afaa8f7ce2059d0d_RGB565A8_240x280);
LV_IMAGE_DECLARE(_fb57e74787fd28f13cb99f1d8abf9806_RGB565A8_240x280);
LV_IMAGE_DECLARE(_241a47d84b5634c4291b45a77a5cdbf2_RGB565A8_240x280);

LV_FONT_DECLARE(lv_font_montserratMedium_18)
LV_FONT_DECLARE(lv_font_montserratMedium_16)
LV_FONT_DECLARE(lv_font_montserratMedium_12)
LV_FONT_DECLARE(lv_font_Acme_Regular_34)
LV_FONT_DECLARE(lv_font_montserratMedium_19)
LV_FONT_DECLARE(lv_font_montserratMedium_20)
LV_FONT_DECLARE(lv_font_montserratMedium_32)
LV_FONT_DECLARE(lv_font_Acme_Regular_30)
LV_FONT_DECLARE(lv_font_montserratMedium_29)
LV_FONT_DECLARE(lv_font_Acme_Regular_31)
LV_FONT_DECLARE(lv_font_montserratMedium_13)
LV_FONT_DECLARE(lv_font_Acme_Regular_32)
LV_FONT_DECLARE(lv_font_montserratMedium_14)
LV_FONT_DECLARE(lv_font_Alatsi_Regular_25)
LV_FONT_DECLARE(lv_font_montserratMedium_30)


#ifdef __cplusplus
}
#endif
#endif
