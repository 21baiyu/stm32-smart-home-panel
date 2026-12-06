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



void setup_scr_BODY(lv_ui *ui)
{
    //Write codes BODY
    ui->BODY = lv_obj_create(NULL);
    lv_obj_set_size(ui->BODY, 240, 280);
    lv_obj_set_scrollbar_mode(ui->BODY, LV_SCROLLBAR_MODE_OFF);

    //Write style for BODY, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->BODY, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes BODY_img_1
    ui->BODY_img_1 = lv_image_create(ui->BODY);
    lv_obj_set_pos(ui->BODY_img_1, 0, 0);
    lv_obj_set_size(ui->BODY_img_1, 240, 280);
    lv_obj_add_flag(ui->BODY_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->BODY_img_1, &_241a47d84b5634c4291b45a77a5cdbf2_RGB565A8_240x280);
    lv_image_set_pivot(ui->BODY_img_1, 0,0);
    lv_image_set_rotation(ui->BODY_img_1, 0);

    //Write style for BODY_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->BODY_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->BODY_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes BODY_label_1
    ui->BODY_label_1 = lv_label_create(ui->BODY);
    lv_obj_set_pos(ui->BODY_label_1, 69, 11);
    lv_obj_set_size(ui->BODY_label_1, 104, 44);
    lv_label_set_text(ui->BODY_label_1, "BODY");
    lv_label_set_long_mode(ui->BODY_label_1, LV_LABEL_LONG_WRAP);

    //Write style for BODY_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->BODY_label_1, lv_color_hex(0x3f7f96), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->BODY_label_1, &lv_font_Acme_Regular_32, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->BODY_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->BODY_label_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->BODY_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->BODY_label_1, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->BODY_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes BODY_label_2
    ui->BODY_label_2 = lv_label_create(ui->BODY);
    lv_obj_set_pos(ui->BODY_label_2, 47, 85);
    lv_obj_set_size(ui->BODY_label_2, 135, 47);
    lv_label_set_text(ui->BODY_label_2, "00.0");
    lv_label_set_long_mode(ui->BODY_label_2, LV_LABEL_LONG_WRAP);

    //Write style for BODY_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->BODY_label_2, lv_color_hex(0x2975c1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->BODY_label_2, &lv_font_montserratMedium_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->BODY_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->BODY_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->BODY_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of BODY.


    //Update current screen layout.
    lv_obj_update_layout(ui->BODY);

}
