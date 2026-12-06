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



void setup_scr_WIFI(lv_ui *ui)
{
    //Write codes WIFI
    ui->WIFI = lv_obj_create(NULL);
    lv_obj_set_size(ui->WIFI, 240, 280);
    lv_obj_set_scrollbar_mode(ui->WIFI, LV_SCROLLBAR_MODE_OFF);

    //Write style for WIFI, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->WIFI, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes WIFI_img_1
    ui->WIFI_img_1 = lv_image_create(ui->WIFI);
    lv_obj_set_pos(ui->WIFI_img_1, 0, 0);
    lv_obj_set_size(ui->WIFI_img_1, 240, 280);
    lv_obj_add_flag(ui->WIFI_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->WIFI_img_1, &_855a132dff7e7591afaa8f7ce2059d0d_RGB565A8_240x280);
    lv_image_set_pivot(ui->WIFI_img_1, 0,0);
    lv_image_set_rotation(ui->WIFI_img_1, 0);

    //Write style for WIFI_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->WIFI_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->WIFI_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes WIFI_label_1
    ui->WIFI_label_1 = lv_label_create(ui->WIFI);
    lv_obj_set_pos(ui->WIFI_label_1, 68, 18);
    lv_obj_set_size(ui->WIFI_label_1, 100, 32);
    lv_label_set_text(ui->WIFI_label_1, "WIFI");
    lv_label_set_long_mode(ui->WIFI_label_1, LV_LABEL_LONG_WRAP);

    //Write style for WIFI_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->WIFI_label_1, lv_color_hex(0x376599), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->WIFI_label_1, &lv_font_Acme_Regular_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->WIFI_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->WIFI_label_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->WIFI_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->WIFI_label_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->WIFI_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes WIFI_label_2
    ui->WIFI_label_2 = lv_label_create(ui->WIFI);
    lv_obj_set_pos(ui->WIFI_label_2, 13, 90);
    lv_obj_set_size(ui->WIFI_label_2, 218, 51);
    lv_label_set_text(ui->WIFI_label_2, "unconnected");
    lv_label_set_long_mode(ui->WIFI_label_2, LV_LABEL_LONG_WRAP);

    //Write style for WIFI_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->WIFI_label_2, lv_color_hex(0x357190), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->WIFI_label_2, &lv_font_montserratMedium_29, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->WIFI_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->WIFI_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->WIFI_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes WIFI_btn_1
    ui->WIFI_btn_1 = lv_button_create(ui->WIFI);
    lv_obj_set_pos(ui->WIFI_btn_1, 72, 189);
    lv_obj_set_size(ui->WIFI_btn_1, 86, 41);
    ui->WIFI_btn_1_label = lv_label_create(ui->WIFI_btn_1);
    lv_label_set_text(ui->WIFI_btn_1_label, "connect");
    lv_label_set_long_mode(ui->WIFI_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->WIFI_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->WIFI_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->WIFI_btn_1_label, LV_PCT(100));

    //Write style for WIFI_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->WIFI_btn_1, 130, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->WIFI_btn_1, lv_color_hex(0x88c1f5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->WIFI_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->WIFI_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->WIFI_btn_1, 25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->WIFI_btn_1, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->WIFI_btn_1, lv_color_hex(0x0d4b3b), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->WIFI_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->WIFI_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->WIFI_btn_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->WIFI_btn_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->WIFI_btn_1, lv_color_hex(0x9ced46), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->WIFI_btn_1, &lv_font_montserratMedium_18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->WIFI_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->WIFI_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of WIFI.


    //Update current screen layout.
    lv_obj_update_layout(ui->WIFI);

}
