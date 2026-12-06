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



void setup_scr_FAN(lv_ui *ui)
{
    //Write codes FAN
    ui->FAN = lv_obj_create(NULL);
    lv_obj_set_size(ui->FAN, 240, 280);
    lv_obj_set_scrollbar_mode(ui->FAN, LV_SCROLLBAR_MODE_OFF);

    //Write style for FAN, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->FAN, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes FAN_img_1
    ui->FAN_img_1 = lv_image_create(ui->FAN);
    lv_obj_set_pos(ui->FAN_img_1, 0, 0);
    lv_obj_set_size(ui->FAN_img_1, 240, 280);
    lv_obj_add_flag(ui->FAN_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->FAN_img_1, &_fb57e74787fd28f13cb99f1d8abf9806_RGB565A8_240x280);
    lv_image_set_pivot(ui->FAN_img_1, 0,0);
    lv_image_set_rotation(ui->FAN_img_1, 0);

    //Write style for FAN_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->FAN_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->FAN_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes FAN_roller_1
    ui->FAN_roller_1 = lv_roller_create(ui->FAN);
    lv_obj_set_pos(ui->FAN_roller_1, 70, 155);
    lv_obj_set_width(ui->FAN_roller_1, 100);
    lv_roller_set_options(ui->FAN_roller_1, "0\n1\n2\n3", LV_ROLLER_MODE_INFINITE);

    //Write style for FAN_roller_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->FAN_roller_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->FAN_roller_1, 125, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->FAN_roller_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->FAN_roller_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->FAN_roller_1, lv_color_hex(0x333333), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->FAN_roller_1, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->FAN_roller_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->FAN_roller_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->FAN_roller_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->FAN_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->FAN_roller_1, lv_color_hex(0x2a5667), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->FAN_roller_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->FAN_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->FAN_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->FAN_roller_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for FAN_roller_1, Part: LV_PART_SELECTED, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->FAN_roller_1, 255, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->FAN_roller_1, lv_color_hex(0x2195f6), LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->FAN_roller_1, LV_GRAD_DIR_NONE, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->FAN_roller_1, lv_color_hex(0xFFFFFF), LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->FAN_roller_1, &lv_font_montserratMedium_12, LV_PART_SELECTED|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->FAN_roller_1, 255, LV_PART_SELECTED|LV_STATE_DEFAULT);

    lv_roller_set_visible_row_count(ui->FAN_roller_1, 4);
    //Write codes FAN_label_1
    ui->FAN_label_1 = lv_label_create(ui->FAN);
    lv_obj_set_pos(ui->FAN_label_1, 70, 10);
    lv_obj_set_size(ui->FAN_label_1, 100, 32);
    lv_label_set_text(ui->FAN_label_1, "FAN");
    lv_label_set_long_mode(ui->FAN_label_1, LV_LABEL_LONG_WRAP);

    //Write style for FAN_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->FAN_label_1, lv_color_hex(0x3f7896), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->FAN_label_1, &lv_font_Acme_Regular_31, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->FAN_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->FAN_label_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->FAN_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->FAN_label_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->FAN_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes FAN_meter_1
    ui->FAN_meter_1 = lv_scale_create(ui->FAN);
    lv_obj_set_pos(ui->FAN_meter_1, 70, 47);
    lv_obj_set_size(ui->FAN_meter_1, 92, 92);
    lv_obj_update_layout(ui->FAN_meter_1);
    lv_scale_set_mode(ui->FAN_meter_1, LV_SCALE_MODE_ROUND_INNER);
    lv_scale_set_total_tick_count(ui->FAN_meter_1, 41);
    lv_scale_set_major_tick_every(ui->FAN_meter_1, 8);
    lv_scale_set_label_show(ui->FAN_meter_1, true);
    lv_scale_set_range(ui->FAN_meter_1, 0, 100);
    lv_scale_set_angle_range(ui->FAN_meter_1, 300);
    lv_scale_set_rotation(ui->FAN_meter_1, 120);
    lv_scale_set_post_draw(ui->FAN_meter_1, true);


    //Write style for FAN_meter_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->FAN_meter_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->FAN_meter_1, 100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->FAN_meter_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_width(ui->FAN_meter_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_opa(ui->FAN_meter_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_color(ui->FAN_meter_1, lv_color_hex(0x757575), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_arc_rounded(ui->FAN_meter_1, true, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->FAN_meter_1, lv_color_hex(0x0D3055), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->FAN_meter_1, &lv_font_montserratMedium_13, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->FAN_meter_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for FAN_meter_1, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->FAN_meter_1, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->FAN_meter_1, 2, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->FAN_meter_1, lv_color_hex(0x757575), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->FAN_meter_1, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write style for FAN_meter_1, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_length(ui->FAN_meter_1, 10, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_width(ui->FAN_meter_1, 2, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_color(ui->FAN_meter_1, lv_color_hex(0x757575), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_line_opa(ui->FAN_meter_1, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //The custom code of FAN.


    //Update current screen layout.
    lv_obj_update_layout(ui->FAN);

}
