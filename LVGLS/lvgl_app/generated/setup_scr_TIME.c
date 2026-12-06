/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



int TIME_analog_clock_1_hour_value = 3;
int TIME_analog_clock_1_min_value = 20;
int TIME_analog_clock_1_sec_value = 50;
int TIME_digital_clock_1_min_value = 25;
int TIME_digital_clock_1_hour_value = 11;
int TIME_digital_clock_1_sec_value = 50;
char TIME_digital_clock_1_meridiem[] = "AM";
void setup_scr_TIME(lv_ui *ui)
{
    //Write codes TIME
    ui->TIME = lv_obj_create(NULL);
    lv_obj_set_size(ui->TIME, 240, 280);
    lv_obj_set_scrollbar_mode(ui->TIME, LV_SCROLLBAR_MODE_OFF);

    //Write style for TIME, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->TIME, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TIME_img_1
    ui->TIME_img_1 = lv_image_create(ui->TIME);
    lv_obj_set_pos(ui->TIME_img_1, 0, 0);
    lv_obj_set_size(ui->TIME_img_1, 240, 280);
    lv_obj_add_flag(ui->TIME_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->TIME_img_1, &_855a132dff7e7591afaa8f7ce2059d0d_RGB565A8_240x280);
    lv_image_set_pivot(ui->TIME_img_1, 0,0);
    lv_image_set_rotation(ui->TIME_img_1, 0);

    //Write style for TIME_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->TIME_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->TIME_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TIME_label_1
    ui->TIME_label_1 = lv_label_create(ui->TIME);
    lv_obj_set_pos(ui->TIME_label_1, 45, 9);
    lv_obj_set_size(ui->TIME_label_1, 140, 56);
    lv_label_set_text(ui->TIME_label_1, "TIME");
    lv_label_set_long_mode(ui->TIME_label_1, LV_LABEL_LONG_WRAP);

    //Write style for TIME_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TIME_label_1, lv_color_hex(0x3f7f96), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TIME_label_1, &lv_font_Acme_Regular_32, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TIME_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TIME_label_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TIME_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TIME_label_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TIME_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TIME_analog_clock_1
    static bool TIME_analog_clock_1_timer_enabled = false;
    static const char * TIME_analog_clock_1_hour_ticks[] = {"12", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", NULL};
    ui->TIME_analog_clock_1 = lv_scale_create(ui->TIME);
    lv_obj_set_pos(ui->TIME_analog_clock_1, 64, 55);
    lv_obj_set_size(ui->TIME_analog_clock_1, 100, 100);
    lv_scale_set_mode(ui->TIME_analog_clock_1, LV_SCALE_MODE_ROUND_INNER);
    lv_scale_set_angle_range(ui->TIME_analog_clock_1, 360U);
    lv_scale_set_range(ui->TIME_analog_clock_1, 0U, 60U);
    lv_scale_set_rotation(ui->TIME_analog_clock_1, 270U);
    lv_obj_set_style_radius(ui->TIME_analog_clock_1, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_clip_corner(ui->TIME_analog_clock_1, true, LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui->TIME_analog_clock_1, 0, LV_PART_MAIN);

    lv_scale_set_total_tick_count(ui->TIME_analog_clock_1, 61);

    lv_scale_set_major_tick_every(ui->TIME_analog_clock_1, 5);
    lv_scale_set_text_src(ui->TIME_analog_clock_1, TIME_analog_clock_1_hour_ticks);
    lv_obj_update_layout(ui->TIME_analog_clock_1);
    ui->TIME_analog_clock_1_hour_needle = lv_line_create(ui->TIME_analog_clock_1);
    lv_obj_set_style_line_width(ui->TIME_analog_clock_1_hour_needle, 4, LV_PART_MAIN);
    lv_obj_set_style_line_color(ui->TIME_analog_clock_1_hour_needle, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_line_rounded(ui->TIME_analog_clock_1_hour_needle, true, LV_PART_MAIN);
    lv_scale_set_line_needle_value(ui->TIME_analog_clock_1, ui->TIME_analog_clock_1_hour_needle, 30, TIME_analog_clock_1_hour_value * 5);
    ui->TIME_analog_clock_1_min_needle = lv_line_create(ui->TIME_analog_clock_1);
    lv_obj_set_style_line_width(ui->TIME_analog_clock_1_min_needle, 3, LV_PART_MAIN);
    lv_obj_set_style_line_color(ui->TIME_analog_clock_1_min_needle, lv_color_hex(0xE1FF00), LV_PART_MAIN);
    lv_obj_set_style_line_rounded(ui->TIME_analog_clock_1_min_needle, true, LV_PART_MAIN);
    lv_scale_set_line_needle_value(ui->TIME_analog_clock_1, ui->TIME_analog_clock_1_min_needle, 40, TIME_analog_clock_1_min_value);
    ui->TIME_analog_clock_1_sec_needle = lv_line_create(ui->TIME_analog_clock_1);
    lv_obj_set_style_line_width(ui->TIME_analog_clock_1_sec_needle, 2, LV_PART_MAIN);
    lv_obj_set_style_line_color(ui->TIME_analog_clock_1_sec_needle, lv_color_hex(0xE1FF00), LV_PART_MAIN);
    lv_obj_set_style_line_rounded(ui->TIME_analog_clock_1_sec_needle, true, LV_PART_MAIN);
    lv_scale_set_line_needle_value(ui->TIME_analog_clock_1, ui->TIME_analog_clock_1_sec_needle, 60, TIME_analog_clock_1_sec_value);
    // create timer
    if (!TIME_analog_clock_1_timer_enabled) {
        lv_timer_create(TIME_analog_clock_1_timer, 1000, NULL);
        TIME_analog_clock_1_timer_enabled = true;
    }

    //Write style for TIME_analog_clock_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->TIME_analog_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TIME_analog_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for TIME_analog_clock_1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->TIME_analog_clock_1, lv_color_hex(0x000000), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TIME_analog_clock_1, &lv_font_montserratMedium_14, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TIME_analog_clock_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->TIME_analog_clock_1, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->TIME_analog_clock_1, lv_color_hex(0x000000), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->TIME_analog_clock_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->TIME_analog_clock_1, true, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_length(ui->TIME_analog_clock_1, 10, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for TIME_analog_clock_1, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_line_width(ui->TIME_analog_clock_1, 2, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->TIME_analog_clock_1, lv_color_hex(0x000000), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->TIME_analog_clock_1, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_rounded(ui->TIME_analog_clock_1, true, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_length(ui->TIME_analog_clock_1, 6, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write codes TIME_digital_clock_1
    static bool TIME_digital_clock_1_timer_enabled = false;
    ui->TIME_digital_clock_1 = lv_label_create(ui->TIME);
    lv_obj_set_pos(ui->TIME_digital_clock_1, 55, 168);
    lv_obj_set_size(ui->TIME_digital_clock_1, 130, 36);
    lv_label_set_text(ui->TIME_digital_clock_1, "11:25:50 AM");
    if (!TIME_digital_clock_1_timer_enabled) {
        lv_timer_create(TIME_digital_clock_1_timer, 1000, NULL);
        TIME_digital_clock_1_timer_enabled = true;
    }

    //Write style for TIME_digital_clock_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TIME_digital_clock_1, lv_color_hex(0x12548b), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TIME_digital_clock_1, &lv_font_Alatsi_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TIME_digital_clock_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TIME_digital_clock_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TIME_digital_clock_1, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TIME_digital_clock_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TIME_datetext_1
    ui->TIME_datetext_1 = lv_label_create(ui->TIME);
    lv_obj_set_pos(ui->TIME_datetext_1, 45, 211);
    lv_obj_set_size(ui->TIME_datetext_1, 160, 36);
    lv_label_set_text(ui->TIME_datetext_1, "2024/04/22");
    lv_obj_set_style_text_align(ui->TIME_datetext_1, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_flag(ui->TIME_datetext_1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui->TIME_datetext_1, TIME_datetext_1_event_handler, LV_EVENT_ALL, NULL);

    //Write style for TIME_datetext_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->TIME_datetext_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TIME_datetext_1, lv_color_hex(0x12548b), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TIME_datetext_1, &lv_font_Alatsi_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TIME_datetext_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TIME_datetext_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TIME_datetext_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TIME_datetext_1, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TIME_datetext_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TIME_datetext_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TIME_datetext_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of TIME.


    //Update current screen layout.
    lv_obj_update_layout(ui->TIME);

}
