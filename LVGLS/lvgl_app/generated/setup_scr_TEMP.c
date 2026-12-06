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



void setup_scr_TEMP(lv_ui *ui)
{
    //Write codes TEMP
    ui->TEMP = lv_obj_create(NULL);
    lv_obj_set_size(ui->TEMP, 240, 280);
    lv_obj_set_scrollbar_mode(ui->TEMP, LV_SCROLLBAR_MODE_OFF);

    //Write style for TEMP, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->TEMP, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TEMP_img_1
    ui->TEMP_img_1 = lv_image_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_img_1, 0, 0);
    lv_obj_set_size(ui->TEMP_img_1, 240, 280);
    lv_obj_add_flag(ui->TEMP_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->TEMP_img_1, &_ee1b1808e346723474e083b71768adcd_RGB565A8_240x280);
    lv_image_set_pivot(ui->TEMP_img_1, 0,0);
    lv_image_set_rotation(ui->TEMP_img_1, 0);

    //Write style for TEMP_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->TEMP_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->TEMP_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TEMP_label_1
    ui->TEMP_label_1 = lv_label_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_label_1, 46, 26);
    lv_obj_set_size(ui->TEMP_label_1, 147, 68);
    lv_label_set_text(ui->TEMP_label_1, "TEMP");
    lv_label_set_long_mode(ui->TEMP_label_1, LV_LABEL_LONG_WRAP);

    //Write style for TEMP_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_label_1, lv_color_hex(0x121112), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_label_1, &lv_font_Acme_Regular_34, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TEMP_label_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TEMP_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TEMP_label_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TEMP_temp
    ui->TEMP_temp = lv_scale_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_temp, 16, 94);
    lv_obj_set_size(ui->TEMP_temp, 79, 79);
    lv_obj_update_layout(ui->TEMP_temp);
    lv_scale_set_mode(ui->TEMP_temp, LV_SCALE_MODE_ROUND_INNER);
    lv_scale_set_total_tick_count(ui->TEMP_temp, 41);
    lv_scale_set_major_tick_every(ui->TEMP_temp, 8);
    lv_scale_set_label_show(ui->TEMP_temp, false);
    lv_scale_set_range(ui->TEMP_temp, -25, 40);
    lv_scale_set_angle_range(ui->TEMP_temp, 300);
    lv_scale_set_rotation(ui->TEMP_temp, 90);
    lv_scale_set_post_draw(ui->TEMP_temp, true);
    lv_scale_section_t * TEMP_temp_section_0 = lv_scale_add_section(ui->TEMP_temp);
    static lv_style_t TEMP_temp_section_0_minor_tick_style;
    static lv_style_t TEMP_temp_section_0_label_style;
    static lv_style_t TEMP_temp_section_0_main_line_style;
    lv_style_init(&TEMP_temp_section_0_label_style);
    lv_style_init(&TEMP_temp_section_0_minor_tick_style);
    lv_style_init(&TEMP_temp_section_0_main_line_style);

    lv_style_set_text_color(&TEMP_temp_section_0_label_style, lv_color_hex(0xffff00));
    lv_style_set_line_color(&TEMP_temp_section_0_label_style, lv_color_hex(0xbbff00));
    lv_style_set_line_color(&TEMP_temp_section_0_minor_tick_style, lv_color_hex(0xbbff00));
    lv_style_set_arc_color(&TEMP_temp_section_0_main_line_style, lv_color_hex(0xbbff00));
    lv_style_set_arc_width(&TEMP_temp_section_0_main_line_style, 2);

    lv_scale_section_set_range(TEMP_temp_section_0, 0, 4);
    lv_scale_section_set_style(TEMP_temp_section_0, LV_PART_INDICATOR, &TEMP_temp_section_0_label_style);
    lv_scale_section_set_style(TEMP_temp_section_0, LV_PART_MAIN, &TEMP_temp_section_0_main_line_style);
    lv_scale_section_set_style(TEMP_temp_section_0, LV_PART_ITEMS, &TEMP_temp_section_0_minor_tick_style);


    //Write style for TEMP_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->TEMP_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_temp, 100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->TEMP_temp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->TEMP_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->TEMP_temp, lv_color_hex(0x00a8ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->TEMP_temp, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_temp, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_temp, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for TEMP_temp, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->TEMP_temp, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->TEMP_temp, 2, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->TEMP_temp, lv_color_hex(0x757575), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->TEMP_temp, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style for TEMP_temp, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->TEMP_temp, 10, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->TEMP_temp, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->TEMP_temp, lv_color_hex(0x757575), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->TEMP_temp, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes TEMP_label_2
    ui->TEMP_label_2 = lv_label_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_label_2, 6, 128);
    lv_obj_set_size(ui->TEMP_label_2, 100, 32);
    lv_label_set_text(ui->TEMP_label_2, "00.0");
    lv_label_set_long_mode(ui->TEMP_label_2, LV_LABEL_LONG_WRAP);

    //Write style for TEMP_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_label_2, lv_color_hex(0xddff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_label_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TEMP_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TEMP_humi
    ui->TEMP_humi = lv_scale_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_humi, 147, 94);
    lv_obj_set_size(ui->TEMP_humi, 79, 79);
    lv_obj_update_layout(ui->TEMP_humi);
    lv_scale_set_mode(ui->TEMP_humi, LV_SCALE_MODE_ROUND_INNER);
    lv_scale_set_total_tick_count(ui->TEMP_humi, 41);
    lv_scale_set_major_tick_every(ui->TEMP_humi, 6);
    lv_scale_set_label_show(ui->TEMP_humi, false);
    lv_scale_set_range(ui->TEMP_humi, 0, 100);
    lv_scale_set_angle_range(ui->TEMP_humi, 350);
    lv_scale_set_rotation(ui->TEMP_humi, 90);
    lv_scale_set_post_draw(ui->TEMP_humi, true);
    lv_scale_section_t * TEMP_humi_section_0 = lv_scale_add_section(ui->TEMP_humi);
    static lv_style_t TEMP_humi_section_0_minor_tick_style;
    static lv_style_t TEMP_humi_section_0_label_style;
    static lv_style_t TEMP_humi_section_0_main_line_style;
    lv_style_init(&TEMP_humi_section_0_label_style);
    lv_style_init(&TEMP_humi_section_0_minor_tick_style);
    lv_style_init(&TEMP_humi_section_0_main_line_style);

    lv_style_set_text_color(&TEMP_humi_section_0_label_style, lv_color_hex(0xffff00));
    lv_style_set_line_color(&TEMP_humi_section_0_label_style, lv_color_hex(0xbbff00));
    lv_style_set_line_color(&TEMP_humi_section_0_minor_tick_style, lv_color_hex(0xbbff00));
    lv_style_set_arc_color(&TEMP_humi_section_0_main_line_style, lv_color_hex(0xbbff00));
    lv_style_set_arc_width(&TEMP_humi_section_0_main_line_style, 2);

    lv_scale_section_set_range(TEMP_humi_section_0, 0, 4);
    lv_scale_section_set_style(TEMP_humi_section_0, LV_PART_INDICATOR, &TEMP_humi_section_0_label_style);
    lv_scale_section_set_style(TEMP_humi_section_0, LV_PART_MAIN, &TEMP_humi_section_0_main_line_style);
    lv_scale_section_set_style(TEMP_humi_section_0, LV_PART_ITEMS, &TEMP_humi_section_0_minor_tick_style);


    //Write style for TEMP_humi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->TEMP_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_humi, 100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_humi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->TEMP_humi, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->TEMP_humi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->TEMP_humi, lv_color_hex(0x00a8ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->TEMP_humi, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_humi, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_humi, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_humi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for TEMP_humi, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->TEMP_humi, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->TEMP_humi, 2, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->TEMP_humi, lv_color_hex(0x757575), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->TEMP_humi, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style for TEMP_humi, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->TEMP_humi, 10, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->TEMP_humi, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->TEMP_humi, lv_color_hex(0x757575), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->TEMP_humi, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes TEMP_label_3
    ui->TEMP_label_3 = lv_label_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_label_3, 138, 128);
    lv_obj_set_size(ui->TEMP_label_3, 100, 32);
    lv_label_set_text(ui->TEMP_label_3, "00.0%");
    lv_label_set_long_mode(ui->TEMP_label_3, LV_LABEL_LONG_WRAP);

    //Write style for TEMP_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_label_3, lv_color_hex(0xddff00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_label_3, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TEMP_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TEMP_label_4
    ui->TEMP_label_4 = lv_label_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_label_4, 6, 187);
    lv_obj_set_size(ui->TEMP_label_4, 100, 32);
    lv_label_set_text(ui->TEMP_label_4, "temp");
    lv_label_set_long_mode(ui->TEMP_label_4, LV_LABEL_LONG_WRAP);

    //Write style for TEMP_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_label_4, lv_color_hex(0x116683), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_label_4, &lv_font_montserratMedium_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->TEMP_label_4, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TEMP_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes TEMP_label_5
    ui->TEMP_label_5 = lv_label_create(ui->TEMP);
    lv_obj_set_pos(ui->TEMP_label_5, 138, 187);
    lv_obj_set_size(ui->TEMP_label_5, 100, 32);
    lv_label_set_text(ui->TEMP_label_5, "humidity");
    lv_label_set_long_mode(ui->TEMP_label_5, LV_LABEL_LONG_WRAP);

    //Write style for TEMP_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->TEMP_label_5, lv_color_hex(0x116683), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->TEMP_label_5, &lv_font_montserratMedium_19, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->TEMP_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->TEMP_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->TEMP_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of TEMP.


    //Update current screen layout.
    lv_obj_update_layout(ui->TEMP);

}
