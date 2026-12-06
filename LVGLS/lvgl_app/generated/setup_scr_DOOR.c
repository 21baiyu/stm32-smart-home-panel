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



void setup_scr_DOOR(lv_ui *ui)
{
    //Write codes DOOR
    ui->DOOR = lv_obj_create(NULL);
    lv_obj_set_size(ui->DOOR, 240, 280);
    lv_obj_set_scrollbar_mode(ui->DOOR, LV_SCROLLBAR_MODE_OFF);

    //Write style for DOOR, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->DOOR, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_img_1
    ui->DOOR_img_1 = lv_image_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_img_1, 0, 0);
    lv_obj_set_size(ui->DOOR_img_1, 240, 280);
    lv_obj_add_flag(ui->DOOR_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->DOOR_img_1, &_ee1b1808e346723474e083b71768adcd_RGB565A8_240x280);
    lv_image_set_pivot(ui->DOOR_img_1, 0,0);
    lv_image_set_rotation(ui->DOOR_img_1, 0);

    //Write style for DOOR_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->DOOR_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->DOOR_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_btn_1
    ui->DOOR_btn_1 = lv_button_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_btn_1, 18, 101);
    lv_obj_set_size(ui->DOOR_btn_1, 86, 41);
    ui->DOOR_btn_1_label = lv_label_create(ui->DOOR_btn_1);
    lv_label_set_text(ui->DOOR_btn_1_label, "ON");
    lv_label_set_long_mode(ui->DOOR_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->DOOR_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->DOOR_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->DOOR_btn_1_label, LV_PCT(100));

    //Write style for DOOR_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->DOOR_btn_1, 128, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->DOOR_btn_1, lv_color_hex(0x88c1f5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->DOOR_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->DOOR_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_btn_1, 25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_btn_1, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->DOOR_btn_1, lv_color_hex(0x0d4b3b), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->DOOR_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->DOOR_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->DOOR_btn_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->DOOR_btn_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_btn_1, lv_color_hex(0x9ced46), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_btn_1, &lv_font_montserratMedium_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_btn_2
    ui->DOOR_btn_2 = lv_button_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_btn_2, 136, 101);
    lv_obj_set_size(ui->DOOR_btn_2, 86, 41);
    ui->DOOR_btn_2_label = lv_label_create(ui->DOOR_btn_2);
    lv_label_set_text(ui->DOOR_btn_2_label, "OFF");
    lv_label_set_long_mode(ui->DOOR_btn_2_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->DOOR_btn_2_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->DOOR_btn_2, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->DOOR_btn_2_label, LV_PCT(100));

    //Write style for DOOR_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->DOOR_btn_2, 128, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->DOOR_btn_2, lv_color_hex(0x88c1f5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->DOOR_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->DOOR_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_btn_2, 25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_btn_2, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->DOOR_btn_2, lv_color_hex(0x0d4b3b), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->DOOR_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->DOOR_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->DOOR_btn_2, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->DOOR_btn_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_btn_2, lv_color_hex(0x9ced46), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_btn_2, &lv_font_montserratMedium_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_label_1
    ui->DOOR_label_1 = lv_label_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_label_1, 62, 16);
    lv_obj_set_size(ui->DOOR_label_1, 100, 32);
    lv_label_set_text(ui->DOOR_label_1, "DOOR");
    lv_label_set_long_mode(ui->DOOR_label_1, LV_LABEL_LONG_WRAP);

    //Write style for DOOR_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_label_1, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_label_2
    ui->DOOR_label_2 = lv_label_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_label_2, 67, 48);
    lv_obj_set_size(ui->DOOR_label_2, 101, 33);
    lv_label_set_text(ui->DOOR_label_2, "OPEN");
    lv_label_set_long_mode(ui->DOOR_label_2, LV_LABEL_LONG_WRAP);

    //Write style for DOOR_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_label_2, lv_color_hex(0x376f99), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_label_2, &lv_font_montserratMedium_32, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_label_3
    ui->DOOR_label_3 = lv_label_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_label_3, 67, 151);
    lv_obj_set_size(ui->DOOR_label_3, 100, 32);
    lv_label_set_text(ui->DOOR_label_3, "LED");
    lv_label_set_long_mode(ui->DOOR_label_3, LV_LABEL_LONG_WRAP);

    //Write style for DOOR_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_label_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_label_3, &lv_font_montserratMedium_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_sw_1
    ui->DOOR_sw_1 = lv_switch_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_sw_1, 62, 188);
    lv_obj_set_size(ui->DOOR_sw_1, 103, 20);

    //Write style for DOOR_sw_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->DOOR_sw_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->DOOR_sw_1, lv_color_hex(0x376399), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->DOOR_sw_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->DOOR_sw_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->DOOR_sw_1, 153, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->DOOR_sw_1, lv_color_hex(0x00bdff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->DOOR_sw_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_sw_1, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_sw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for DOOR_sw_1, Part: LV_PART_INDICATOR, State: LV_STATE_CHECKED.
    lv_obj_set_style_bg_opa(ui->DOOR_sw_1, 223, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui->DOOR_sw_1, lv_color_hex(0x13359a), LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_dir(ui->DOOR_sw_1, LV_GRAD_DIR_HOR, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_color(ui->DOOR_sw_1, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_main_stop(ui->DOOR_sw_1, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_bg_grad_stop(ui->DOOR_sw_1, 255, LV_PART_INDICATOR|LV_STATE_CHECKED);
    lv_obj_set_style_border_width(ui->DOOR_sw_1, 0, LV_PART_INDICATOR|LV_STATE_CHECKED);

    //Write style for DOOR_sw_1, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->DOOR_sw_1, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->DOOR_sw_1, lv_color_hex(0xffffff), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->DOOR_sw_1, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->DOOR_sw_1, 0, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_sw_1, 10, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes DOOR_label_4
    ui->DOOR_label_4 = lv_label_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_label_4, 113, 219);
    lv_obj_set_size(ui->DOOR_label_4, 100, 32);
    lv_label_set_text(ui->DOOR_label_4, "on");
    lv_label_set_long_mode(ui->DOOR_label_4, LV_LABEL_LONG_WRAP);

    //Write style for DOOR_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_label_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_label_4, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_label_5
    ui->DOOR_label_5 = lv_label_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_label_5, 18, 219);
    lv_obj_set_size(ui->DOOR_label_5, 100, 32);
    lv_label_set_text(ui->DOOR_label_5, "off");
    lv_label_set_long_mode(ui->DOOR_label_5, LV_LABEL_LONG_WRAP);

    //Write style for DOOR_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->DOOR_label_5, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->DOOR_label_5, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->DOOR_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->DOOR_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->DOOR_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes DOOR_led_1
    ui->DOOR_led_1 = lv_led_create(ui->DOOR);
    lv_obj_set_pos(ui->DOOR_led_1, 98, 234);
    lv_obj_set_size(ui->DOOR_led_1, 32, 32);
    lv_led_set_brightness(ui->DOOR_led_1, 255);
    lv_led_set_color(ui->DOOR_led_1, lv_color_hex(0x53a9d6));

    //The custom code of DOOR.


    //Update current screen layout.
    lv_obj_update_layout(ui->DOOR);

}
