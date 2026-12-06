#include "my_ui.h"
#include "main.h"
#include "lvgl.h"

LV_FONT_DECLARE(lv_font_ui16);
LV_FONT_DECLARE(lv_font_ui32);

/* ================================================================== */
/* 配色 / 尺寸                                                         */
/* ================================================================== */
#define SCR_W 240
#define SCR_H 320

#define C_BG_TOP   0x0E2B34
#define C_PANEL    0x151D2A
#define C_PANEL_HL 0x223049
#define C_EDGE     0x2A3A4E
#define C_TXT      0xFFFFFF
#define C_DIM      0x8D99AC
#define C_CYAN     0x2FD8F5
#define C_BLUE     0x3B9DF8
#define C_GREEN    0x3BE08C
#define C_RED      0xFF5A5A
#define C_ORANGE   0xFF9F43
#define C_YELLOW   0xFFD93D
#define C_PURPLE   0xC08BFF
#define C_DARK_RED 0x2A0F14
#define C_DARK_GRN 0x0D2A1E

typedef enum
{
    PAGE_BOOT = 0,
    PAGE_HOME,
    PAGE_TEMP,
    PAGE_LDR,
    PAGE_BODY,
    PAGE_FIRE,
    PAGE_DOOR,
    PAGE_FAN,
    PAGE_TIME,
    PAGE_NUM
} page_t;

static lv_obj_t *s_scr[PAGE_NUM];
static page_t    s_page = PAGE_BOOT;

/* 温度 / 湿度 */
static lv_obj_t *lbl_temp_val;
static lv_obj_t *lbl_humi_val;
static lv_obj_t *bar_humi;

/* 光照 */
static lv_obj_t *lbl_ldr_val;
static lv_obj_t *lbl_ldr_state;
static lv_obj_t *ldr_seg[12];

/* 体温 */
static lv_obj_t *lbl_body_val;

/* 火焰 */
static lv_obj_t *fire_panel;
static lv_obj_t *lbl_fire_state;
static lv_obj_t *lbl_fire_desc;
static lv_obj_t *lbl_fire_adc;
static lv_obj_t *lbl_fire_toast;

/* 门控 */
static lv_obj_t *btn_door_open;
static lv_obj_t *btn_door_close;
static lv_obj_t *lbl_door_state;
static lv_obj_t *sw_light;
static lv_obj_t *lbl_light_state;

/* 风扇 */
static lv_obj_t *lbl_fan_val;
static lv_obj_t *fan_seg[8];
static lv_obj_t *sw_relay;
static lv_obj_t *lbl_relay_state;

/* 时钟：由巴法云下发校时 */
static lv_obj_t *lbl_clock;
static lv_obj_t *lbl_date;
static lv_obj_t *lbl_time_src;
static lv_obj_t *lbl_net_state;     /* 首页联网状态 */

/* 状态量 */
static u8  s_door_open = 0;
static u8  s_light_on  = 0;
static u8  s_relay_on  = 0;
static u8  s_fan_speed = 0;
static u8  s_fire_on   = 0;
static u8  s_fire_cnt  = 0;
static u16 s_fire_ref  = 0;
static u16 s_fire_raw  = 0;

static u8  s_t_h = 0, s_t_m = 0, s_t_s = 0;
static u8  s_t_mon = 11, s_t_day = 20;
static u8  s_t_synced = 0;          /* 是否已收到云端时间 */
static u32 s_t_last;
static u32 s_pub_last = 0;          /* 状态上报计时 */
static u32 s_reconn_last = 0;       /* 断网重连计时 */
static u32 s_net_gap = 3000;        /* 首次 3s 连网，之后 30s 重试 */
static u8  s_net_ui = 2;            /* 首页联网状态显示缓存 */

/* 滑动切页后短时间内屏蔽点击，避免一次滑动同时触发点击 */
static u8  s_swipe_flag = 0;
static u32 s_swipe_tick = 0;

static bool swipe_guard(void)
{
    return (s_swipe_flag != 0) && (lv_tick_elaps(s_swipe_tick) < 400);
}

/* ================================================================== */
/* 小工具                                                              */
/* ================================================================== */
static void ui_goto(page_t p);

static lv_obj_t * ui_screen(void)
{
    lv_obj_t *scr = lv_obj_create(NULL);

    lv_obj_remove_style_all(scr);
    lv_obj_set_size(scr, SCR_W, SCR_H);
    /* 纯色背景：垂直渐变在局部刷新下会在顶部残留一条异常色带，改用纯色更稳 */
    lv_obj_set_style_bg_color(scr, lv_color_hex(C_BG_TOP), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_text_font(scr, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(scr, lv_color_hex(C_TXT), 0);
    return scr;
}

/* 通用色块：位置/尺寸/圆角/不透明底色，一次性设好 */
static lv_obj_t * ui_box(lv_obj_t *parent, int32_t x, int32_t y, int32_t w, int32_t h,
                         lv_color_t color, int32_t radius)
{
    lv_obj_t *o = lv_obj_create(parent);

    lv_obj_remove_style_all(o);
    lv_obj_clear_flag(o, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    lv_obj_set_style_radius(o, radius, 0);
    lv_obj_set_style_bg_color(o, color, 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    return o;
}

/* 点击水波纹 */
static void ripple_exec_cb(void *var, int32_t v)
{
    lv_obj_t *r = (lv_obj_t *)var;

    lv_obj_set_size(r, v, v);
    lv_obj_set_style_bg_opa(r, (lv_opa_t)(110 - (v - 8) * 100 / 56), 0);
}

static void ripple_del_cb(lv_timer_t *t)
{
    lv_obj_t *r = (lv_obj_t *)lv_timer_get_user_data(t);

    if(r) lv_obj_delete(r);
}

static void ui_ripple(lv_obj_t *obj)
{
    lv_indev_t *indev = lv_indev_active();
    lv_point_t  p;
    lv_obj_t   *parent;
    lv_obj_t   *r;
    lv_anim_t   a;

    if(indev == NULL) return;
    lv_indev_get_point(indev, &p);

    parent = lv_obj_get_parent(obj);
    if(parent == NULL) return;

    r = lv_obj_create(parent);
    lv_obj_remove_style_all(r);
    lv_obj_clear_flag(r, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(r, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_pos(r, p.x - lv_obj_get_x(parent) - 4, p.y - lv_obj_get_y(parent) - 4);
    lv_obj_set_size(r, 8, 8);
    lv_obj_set_style_radius(r, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(r, lv_obj_get_style_border_color(obj, 0), 0);
    lv_obj_set_style_bg_opa(r, 110, 0);

    lv_anim_init(&a);
    lv_anim_set_var(&a, r);
    lv_anim_set_exec_cb(&a, ripple_exec_cb);
    lv_anim_set_values(&a, 8, 64);
    lv_anim_set_time(&a, 260);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);

    lv_timer_t *t = lv_timer_create(ripple_del_cb, 320, r);
    lv_timer_set_repeat_count(t, 1);
}

/* 触摸按压反馈：按下变亮 + 外发光 + 下沉 */
static void btn_press_fx(lv_obj_t *obj, lv_color_t accent)
{
    lv_obj_set_style_bg_color(obj, lv_color_hex(C_PANEL_HL), LV_STATE_PRESSED);
    lv_obj_set_style_border_color(obj, accent, LV_STATE_PRESSED);
    lv_obj_set_style_border_opa(obj, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(obj, 14, LV_STATE_PRESSED);
    lv_obj_set_style_shadow_color(obj, accent, LV_STATE_PRESSED);
    lv_obj_set_style_shadow_opa(obj, 120, LV_STATE_PRESSED);
    lv_obj_set_style_shadow_offset_y(obj, 0, LV_STATE_PRESSED);
    lv_obj_set_style_translate_y(obj, 2, LV_STATE_PRESSED);
}

static void ripple_on_press(lv_event_t *e)
{
    ui_ripple(lv_event_get_current_target(e));
}

static lv_obj_t * ui_label(lv_obj_t *parent, const char *txt, const lv_font_t *font,
                           lv_color_t color, int32_t x, int32_t y)
{
    lv_obj_t *l = lv_label_create(parent);

    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, color, 0);
    lv_label_set_text(l, txt);
    lv_obj_set_pos(l, x, y);
    return l;
}

/* 面板：深色底 + 细边 + 顶部彩色高亮条 */
static lv_obj_t * ui_panel(lv_obj_t *parent, int32_t x, int32_t y, int32_t w, int32_t h,
                           lv_color_t accent)
{
    lv_obj_t *p = lv_obj_create(parent);

    lv_obj_remove_style_all(p);
    lv_obj_set_pos(p, x, y);
    lv_obj_set_size(p, w, h);
    lv_obj_set_style_bg_color(p, lv_color_hex(C_PANEL), 0);
    lv_obj_set_style_bg_opa(p, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(p, 10, 0);
    lv_obj_set_style_border_width(p, 1, 0);
    lv_obj_set_style_border_color(p, lv_color_hex(C_EDGE), 0);
    lv_obj_set_style_border_opa(p, LV_OPA_COVER, 0);
    lv_obj_clear_flag(p, LV_OBJ_FLAG_SCROLLABLE);

    ui_box(p, 0, 0, w - 2, 3, accent, 2);

    return p;
}

/* 数值 + 单位 水平居中排布 */
static lv_obj_t * ui_value_row(lv_obj_t *parent, const char *unit, int32_t y_ofs,
                               lv_color_t color, const char *value)
{
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_t *val;
    lv_obj_t *uni;

    lv_obj_remove_style_all(row);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(row, lv_pct(100), 42);
    lv_obj_align(row, LV_ALIGN_TOP_MID, 0, y_ofs);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(row, 6, 0);

    val = lv_label_create(row);
    lv_obj_set_style_text_font(val, &lv_font_ui32, 0);
    lv_obj_set_style_text_color(val, color, 0);
    lv_label_set_text(val, value);

    uni = lv_label_create(row);
    lv_obj_set_style_text_font(uni, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(uni, lv_color_hex(C_DIM), 0);
    lv_label_set_text(uni, unit);

    return val;
}

/* ================================================================== */
/* 页头                                                                */
/* ================================================================== */
static void ui_home_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) return;
    ui_goto(PAGE_HOME);
}

static void ui_header(lv_obj_t *scr, const char *title, lv_color_t accent)
{
    lv_obj_t *btn;
    lv_obj_t *lbl;

    /* 顶部彩色条 */
    ui_box(scr, 0, 0, SCR_W, 3, accent, 0);
    /* 页头底板：整块不透明填充，把局部刷新可能残留的像素完全盖住 */
    ui_box(scr, 0, 3, SCR_W, 53, lv_color_hex(C_BG_TOP), 0);

    ui_label(scr, title, &lv_font_ui16, lv_color_hex(C_TXT), 14, 18);

    /* 返回按钮 */
    btn = ui_box(scr, 168, 12, 58, 32, lv_color_hex(C_PANEL), 8);
    lv_obj_set_style_border_width(btn, 1, 0);
    lv_obj_set_style_border_color(btn, accent, 0);
    lv_obj_set_style_border_opa(btn, 110, 0);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    btn_press_fx(btn, accent);
    lv_obj_add_event_cb(btn, ui_home_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(btn, ripple_on_press, LV_EVENT_PRESSED, NULL);

    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_DIM), 0);
    lv_label_set_text(lbl, "返回");
    lv_obj_center(lbl);
}

/* 屏幕左右滑动切页 / 返回 */
static void screen_gesture_cb(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target(e);
    lv_dir_t  dir = lv_indev_get_gesture_dir(lv_indev_active());

    /* 手势已被识别：让这次触摸在松手时只发 PRESS_LOST，
     * 不再给手指下面的卡片发 CLICKED（否则滑动会顺带进入卡片页） */
    lv_indev_wait_release(lv_indev_active());

    s_swipe_flag = 1;
    s_swipe_tick = lv_tick_get();

    if(scr == s_scr[PAGE_HOME]) {
        if(dir == LV_DIR_RIGHT)      ui_goto(PAGE_FAN);   /* 右滑 → 风扇 */
        else if(dir == LV_DIR_LEFT)  ui_goto(PAGE_DOOR);  /* 左滑 → 门控 */
        else if(dir != LV_DIR_NONE)  ui_goto(PAGE_TIME);  /* 上下滑 → 时钟 */
    }
    else if(scr != s_scr[PAGE_BOOT]) {
        ui_goto(PAGE_HOME);
    }
}

static void ui_attach_gesture(lv_obj_t *scr)
{
    lv_obj_add_flag(scr, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(scr, screen_gesture_cb, LV_EVENT_GESTURE, NULL);
}

/* 切页后强制整屏重绘一次：
 * 部分刷新模式下首帧存在一小块区域没被覆盖，会残留启动时刷的白块。
 * 放到定时器里执行，避免在 indev 回调内部重入刷新。 */
static void full_refr_cb(lv_timer_t *t)
{
    (void)t;
    lv_obj_invalidate(lv_screen_active());
    lv_refr_now(NULL);
}

static void ui_force_full_refresh(void)
{
    lv_timer_t *t = lv_timer_create(full_refr_cb, 5, NULL);

    if(t) lv_timer_set_repeat_count(t, 1);
}

/* ================================================================== */
/* 切页                                                                */
/* ================================================================== */
static void ui_goto(page_t p)
{
    if(p >= PAGE_NUM || p == s_page) return;

    if(p == PAGE_FAN && s_fan_speed == 0) {
        s_fan_speed = 80;
        motor_ctrl((u8)s_fan_speed);
        if(lbl_fan_val) {
            char buf[8];
            sprintf(buf, "%d", s_fan_speed);
            lv_label_set_text(lbl_fan_val, buf);
        }
    }

    /* 全屏滑动/淡入动画在 SPI 带宽有限时只能画出 1 帧中间态，
     * 看起来就像画面错位、花屏，这里改为瞬时切页，
     * 灵动感交给按钮水波纹和按压反馈（只重绘小块区域） */
    lv_screen_load(s_scr[p]);
    ui_force_full_refresh();

    s_page = p;
}

/* ================================================================== */
/* 开机动画                                                            */
/* ================================================================== */
static lv_obj_t *s_boot_scr;

/* 淡入动画回调 */
static void opa_anim_cb(void *var, int32_t v)
{
    lv_obj_set_style_opa((lv_obj_t *)var, (lv_opa_t)v, 0);
}

static void boot_done_cb(lv_timer_t *t)
{
    (void)t;

    /* 注意：lv_screen_load() 要等到下一帧才真正切换屏幕。
     * 如果在切换前就 lv_obj_delete(开机页)，LVGL 会继续访问已释放的对象，
     * 表现为屏幕左上角残留一块白色、且切页后一直在。
     * 这里改用 auto_del，让 LVGL 在切屏完成后再自己删除开机页。 */
    s_page = PAGE_HOME;
    lv_screen_load_anim(s_scr[PAGE_HOME], LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
    ui_force_full_refresh();
    s_boot_scr = NULL;
    s_scr[PAGE_BOOT] = NULL;
}

static lv_obj_t *boot_page(void)
{
    lv_obj_t  *scr = ui_screen();
    lv_obj_t  *sp;
    lv_obj_t  *title;
    lv_obj_t  *eng;
    lv_obj_t  *bar;
    lv_obj_t  *tip;
    lv_anim_t  a;

    lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), 0);

    sp = lv_spinner_create(scr);
    lv_obj_set_size(sp, 58, 58);
    lv_obj_align(sp, LV_ALIGN_TOP_MID, 0, 54);
    lv_spinner_set_anim_params(sp, 900, 120);
    lv_obj_set_style_arc_width(sp, 4, LV_PART_MAIN);
    lv_obj_set_style_arc_width(sp, 4, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(sp, lv_color_hex(C_CYAN), LV_PART_INDICATOR);
    lv_obj_set_style_arc_opa(sp, 40, LV_PART_MAIN);
    lv_obj_set_style_arc_color(sp, lv_color_hex(C_CYAN), LV_PART_MAIN);

    title = ui_label(scr, "智能家居", &lv_font_ui32, lv_color_hex(C_TXT), 0, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 142);
    lv_obj_set_style_opa(title, 0, 0);

    eng = ui_label(scr, "SMART HOME SYSTEM", &lv_font_montserrat_14, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(eng, LV_ALIGN_TOP_MID, 0, 192);
    lv_obj_set_style_opa(eng, 0, 0);

    lv_anim_init(&a);
    lv_anim_set_var(&a, title);
    lv_anim_set_exec_cb(&a, opa_anim_cb);
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_time(&a, 500);
    lv_anim_set_delay(&a, 150);
    lv_anim_start(&a);

    lv_anim_init(&a);
    lv_anim_set_var(&a, eng);
    lv_anim_set_exec_cb(&a, opa_anim_cb);
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_time(&a, 500);
    lv_anim_set_delay(&a, 450);
    lv_anim_start(&a);

    bar = lv_bar_create(scr);
    lv_obj_remove_style_all(bar);
    lv_obj_set_pos(bar, 40, 246);
    lv_obj_set_size(bar, 160, 8);
    lv_obj_set_style_bg_color(bar, lv_color_hex(C_EDGE), 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(bar, 4, 0);
    lv_obj_set_style_bg_color(bar, lv_color_hex(C_CYAN), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, 4, LV_PART_INDICATOR);
    lv_obj_set_style_anim_duration(bar, 1600, 0);
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, 0, LV_ANIM_OFF);
    lv_bar_set_value(bar, 100, LV_ANIM_ON);

    tip = ui_label(scr, "系统启动中...", &lv_font_ui16, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(tip, LV_ALIGN_TOP_MID, 0, 270);

    lv_timer_t *bt = lv_timer_create(boot_done_cb, 2400, NULL);
    lv_timer_set_repeat_count(bt, 1);

    return scr;
}

/* ================================================================== */
/* 首页                                                                */
/* ================================================================== */
static void card_click_cb(lv_event_t *e)
{
    page_t p = (page_t)(lv_uintptr_t)lv_event_get_user_data(e);

    if(swipe_guard()) return;
    ui_ripple(lv_event_get_current_target(e));
    ui_goto(p);
}

static void ui_card(lv_obj_t *scr, int32_t x, int32_t y, const char *cn, const char *en,
                    uint32_t accent_hex, page_t target)
{
    lv_color_t accent = lv_color_hex(accent_hex);
    lv_obj_t *c = ui_box(scr, x, y, 100, 64, lv_color_hex(C_PANEL), 10);

    lv_obj_set_style_border_width(c, 1, 0);
    lv_obj_set_style_border_color(c, accent, 0);
    lv_obj_set_style_border_opa(c, 80, 0);
    lv_obj_add_flag(c, LV_OBJ_FLAG_CLICKABLE);
    btn_press_fx(c, accent);
    lv_obj_add_event_cb(c, card_click_cb, LV_EVENT_CLICKED, (void *)(lv_uintptr_t)target);

    ui_box(c, 11, 10, 24, 3, accent, 2);

    ui_label(c, cn, &lv_font_ui16, lv_color_hex(C_TXT), 11, 19);
    ui_label(c, en, &lv_font_montserrat_14, lv_color_hex(C_DIM), 11, 41);
    ui_label(c, ">", &lv_font_montserrat_14, accent, 84, 19);
}

static lv_obj_t *home_page(void)
{
    lv_obj_t *scr = ui_screen();

    ui_label(scr, "智能家居", &lv_font_ui16, lv_color_hex(C_TXT), 14, 16);
    lbl_net_state = ui_label(scr, "联网中", &lv_font_ui16, lv_color_hex(C_DIM), 166, 18);

    ui_card(scr, 14,  62, "温湿度", "TEMP", C_CYAN,   PAGE_TEMP);
    ui_card(scr, 126, 62, "光敏",   "LIGHT", C_ORANGE, PAGE_LDR);
    ui_card(scr, 14, 134, "人体传感器", "BODY", C_GREEN,  PAGE_BODY);
    ui_card(scr, 126, 134, "火焰",  "FIRE", C_RED,    PAGE_FIRE);
    ui_card(scr, 14, 206, "门窗传感器", "DOOR", C_PURPLE, PAGE_DOOR);
    ui_card(scr, 126, 206, "风扇",  "FAN", C_YELLOW,  PAGE_FAN);

    ui_label(scr, "轻触卡片进入 · 左右滑动切页", &lv_font_ui16, lv_color_hex(C_DIM), 14, 280);

    return scr;
}

/* ================================================================== */
/* 温湿度                                                              */
/* ================================================================== */
static void temp_refresh(void)
{
    double t = 0.0, rh = 0.0;
    char buf[16];

    if(SHT30_get_data(&t, &rh) == 0) {
        sprintf(buf, "%.1f", t);
        lv_label_set_text(lbl_temp_val, buf);
        sprintf(buf, "%d", (int)(rh + 0.5));
        lv_label_set_text(lbl_humi_val, buf);
        lv_bar_set_value(bar_humi, (int)(rh + 0.5), LV_ANIM_ON);
    }
}

static lv_obj_t *temp_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *p;
    lv_obj_t *lab;

    ui_header(scr, "温湿度", lv_color_hex(C_CYAN));

    p = ui_panel(scr, 14, 64, 212, 88, lv_color_hex(C_CYAN));
    lab = ui_label(p, "温度 TEMPERATURE", &lv_font_ui16, lv_color_hex(C_DIM), 14, 12);
    (void)lab;
    lbl_temp_val = ui_value_row(p, "℃", 30, lv_color_hex(C_TXT), "--.-");

    p = ui_panel(scr, 14, 162, 212, 100, lv_color_hex(C_BLUE));
    lab = ui_label(p, "湿度 HUMIDITY", &lv_font_ui16, lv_color_hex(C_DIM), 14, 12);
    (void)lab;
    lbl_humi_val = ui_value_row(p, "%", 30, lv_color_hex(C_TXT), "--");

    bar_humi = lv_bar_create(p);
    lv_obj_remove_style_all(bar_humi);
    lv_obj_set_pos(bar_humi, 14, 78);
    lv_obj_set_size(bar_humi, 182, 6);
    lv_obj_set_style_bg_color(bar_humi, lv_color_hex(C_EDGE), 0);
    lv_obj_set_style_bg_opa(bar_humi, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(bar_humi, 3, 0);
    lv_obj_set_style_bg_color(bar_humi, lv_color_hex(C_CYAN), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar_humi, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar_humi, 3, LV_PART_INDICATOR);
    lv_bar_set_range(bar_humi, 0, 100);
    lv_obj_set_style_anim_duration(bar_humi, 500, 0);
    lv_bar_set_value(bar_humi, 0, LV_ANIM_OFF);

    ui_label(scr, "轻触返回 · 每秒刷新", &lv_font_ui16, lv_color_hex(C_DIM), 14, 278);

    return scr;
}

/* ================================================================== */
/* 光照                                                                */
/* ================================================================== */
static void ldr_refresh(void)
{
    char buf[16];
    u16 raw;
    u8  seg, i;

    raw = ldr_read();
    if(raw > 4095) raw = 4095;

    sprintf(buf, "%d", raw);
    lv_label_set_text(lbl_ldr_val, buf);

    seg = (u8)((u32)raw * 12 / 4095);
    if(seg > 12) seg = 12;
    for(i = 0; i < 12; i++) {
        lv_obj_set_style_bg_color(ldr_seg[i],
            (i < seg) ? lv_color_hex(C_ORANGE) : lv_color_hex(C_EDGE), 0);
    }

    lv_label_set_text(lbl_ldr_state,
        (seg > 8) ? "光线充足" : ((seg > 4) ? "光线适中" : "环境偏暗"));
    lv_obj_set_style_text_color(lbl_ldr_state,
        (seg > 8) ? lv_color_hex(C_YELLOW) : ((seg > 4) ? lv_color_hex(C_ORANGE) : lv_color_hex(C_DIM)), 0);
}

static lv_obj_t *ldr_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *p;
    u8 i;

    ui_header(scr, "光照检测", lv_color_hex(C_ORANGE));

    p = ui_panel(scr, 14, 64, 212, 150, lv_color_hex(C_ORANGE));
    ui_label(p, "光敏电阻 LDR", &lv_font_ui16, lv_color_hex(C_DIM), 14, 12);
    lbl_ldr_val = ui_value_row(p, "ADC", 22, lv_color_hex(C_TXT), "0");

    for(i = 0; i < 12; i++)
        ldr_seg[i] = ui_box(p, 12 + i * 16, 104, 12, 30, lv_color_hex(C_EDGE), 2);

    lbl_ldr_state = ui_label(scr, "环境偏暗", &lv_font_ui16, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(lbl_ldr_state, LV_ALIGN_TOP_MID, 0, 222);

    ui_label(scr, "轻触返回 · 实时采集", &lv_font_ui16, lv_color_hex(C_DIM), 14, 278);

    return scr;
}

/* ================================================================== */
/* 体温                                                                */
/* ================================================================== */
static void body_refresh(void)
{
    double t = 0.0;
    char buf[16];

    if(MLX90615_get_data(&t) == 0)
        sprintf(buf, "%.1f", t);
    else
        sprintf(buf, "--.-");

    lv_label_set_text(lbl_body_val, buf);
}

static lv_obj_t *body_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *p;

    ui_header(scr, "人体传感器", lv_color_hex(C_GREEN));

    p = ui_panel(scr, 14, 64, 212, 154, lv_color_hex(C_GREEN));
    lv_obj_t *lab = ui_label(p, "红外测温 MLX90614", &lv_font_ui16, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(lab, LV_ALIGN_TOP_MID, 0, 14);

    lbl_body_val = ui_value_row(p, "℃", 44, lv_color_hex(C_TXT), "--.-");

    lab = ui_label(p, "请保持 3~5cm 距离", &lv_font_ui16, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(lab, LV_ALIGN_BOTTOM_MID, 0, -18);

    ui_label(scr, "测量结果仅供参考", &lv_font_ui16, lv_color_hex(C_DIM), 14, 232);
    ui_label(scr, "轻触返回 · 每秒刷新", &lv_font_ui16, lv_color_hex(C_DIM), 14, 278);

    return scr;
}

/* ================================================================== */
/* 火焰                                                                */
/* ================================================================== */
static u16 fire_sample(void)
{
    u16 v[5];
    u16 t;
    u8  i, j;

    for(i = 0; i < 5; i++) v[i] = flame_read();
    for(i = 0; i < 4; i++)
        for(j = (u8)(i + 1); j < 5; j++)
            if(v[j] < v[i]) { t = v[i]; v[i] = v[j]; v[j] = t; }
    return v[2];
}

static void fire_track(u16 raw)
{
    s_fire_ref = (u16)(((u32)s_fire_ref * 7 + raw) / 8);
}

static void fire_pulse_cb(void *var, int32_t v)
{
    lv_obj_set_style_opa((lv_obj_t *)var, (lv_opa_t)v, 0);
}

static void fire_pulse_start(void)
{
    lv_anim_t a;

    /* 只让“有火焰”文字呼吸闪烁：区域小，刷屏快，不会拖垮整页 */
    lv_anim_init(&a);
    lv_anim_set_var(&a, lbl_fire_state);
    lv_anim_set_exec_cb(&a, fire_pulse_cb);
    lv_anim_set_values(&a, 60, 255);
    lv_anim_set_time(&a, 520);
    lv_anim_set_playback_time(&a, 520);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);
}

static void fire_pulse_stop(void)
{
    lv_anim_delete(lbl_fire_state, fire_pulse_cb);
    lv_obj_set_style_opa(lbl_fire_state, LV_OPA_COVER, 0);
}

static void fire_apply(void)
{
    lv_obj_set_style_bg_color(fire_panel,
        lv_color_hex(s_fire_on ? C_DARK_RED : C_DARK_GRN), 0);
    lv_obj_set_style_border_color(fire_panel,
        lv_color_hex(s_fire_on ? C_RED : C_GREEN), 0);

    lv_label_set_text(lbl_fire_state, s_fire_on ? "有火焰" : "无火焰");
    lv_obj_set_style_text_color(lbl_fire_state,
        lv_color_hex(s_fire_on ? C_RED : C_GREEN), 0);

    lv_label_set_text(lbl_fire_desc,
        s_fire_on ? "检测到明火 请远离火源" : "环境安全 未检测到明火");
}

static void fire_adc_line(void)
{
    char buf[40];

    sprintf(buf, "ADC %d   基准 %d", s_fire_raw, s_fire_ref);
    lv_label_set_text(lbl_fire_adc, buf);
}

static void fire_recalib(void)
{
    u32 sum = 0;
    u8  i;

    for(i = 0; i < 16; i++) {
        sum += fire_sample();
        tim6_delayms(3);
    }
    s_fire_ref = (u16)(sum / 16);
    s_fire_raw = s_fire_ref;
    s_fire_on  = 0;
    s_fire_cnt = 0;
    fire_apply();
    fire_adc_line();
    fire_pulse_stop();
}

static void fire_refresh(void)
{
    u16 raw = fire_sample();
    int d, old = s_fire_on;

    s_fire_raw = raw;

    if(raw >= 3800) {
        s_fire_on  = 0;
        s_fire_cnt = 0;
        fire_track(raw);
    }
    else {
        d = (int)raw - (int)s_fire_ref;
        if(d < 0) d = -d;

        if(!s_fire_on) {
            if(d > 900) {
                if(++s_fire_cnt >= 2) { s_fire_on = 1; s_fire_cnt = 0; }
            }
            else {
                s_fire_cnt = 0;
                fire_track(raw);
            }
        }
        else {
            if(d < 500) { s_fire_on = 0; s_fire_cnt = 0; }
        }
    }

    if(old != s_fire_on) {
        fire_apply();
        if(s_fire_on) fire_pulse_start();
        else          fire_pulse_stop();
    }
    fire_adc_line();
}

static void fire_toast_del_cb(lv_timer_t *t)
{
    (void)t;
    lv_obj_add_flag(lbl_fire_toast, LV_OBJ_FLAG_HIDDEN);
}

static void fire_panel_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) return;
    fire_recalib();
    lv_obj_clear_flag(lbl_fire_toast, LV_OBJ_FLAG_HIDDEN);
    lv_timer_t *t = lv_timer_create(fire_toast_del_cb, 1200, NULL);
    lv_timer_set_repeat_count(t, 1);
}

static lv_obj_t *fire_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *lab;

    ui_header(scr, "火焰", lv_color_hex(C_RED));

    fire_panel = ui_panel(scr, 14, 64, 212, 160, lv_color_hex(C_RED));
    lv_obj_set_style_bg_color(fire_panel, lv_color_hex(C_DARK_GRN), 0);
    lv_obj_add_flag(fire_panel, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(fire_panel, fire_panel_cb, LV_EVENT_CLICKED, NULL);

    lbl_fire_state = ui_label(fire_panel, "无火焰", &lv_font_ui32, lv_color_hex(C_GREEN), 0, 0);
    lv_obj_align(lbl_fire_state, LV_ALIGN_TOP_MID, 0, 30);

    lbl_fire_desc = ui_label(fire_panel, "环境安全 未检测到明火", &lv_font_ui16, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(lbl_fire_desc, LV_ALIGN_TOP_MID, 0, 74);

    lbl_fire_adc = ui_label(fire_panel, "ADC 0   基准 0", &lv_font_ui16, lv_color_hex(C_DIM), 0, 0);
    lv_obj_align(lbl_fire_adc, LV_ALIGN_TOP_MID, 0, 104);

    lab = ui_label(fire_panel, "轻触面板重新校准基准", &lv_font_ui16, lv_color_hex(C_EDGE), 0, 0);
    lv_obj_align(lab, LV_ALIGN_BOTTOM_MID, 0, -12);

    lbl_fire_toast = ui_label(scr, "基准已重新校准", &lv_font_ui16, lv_color_hex(C_GREEN), 14, 232);
    lv_obj_add_flag(lbl_fire_toast, LV_OBJ_FLAG_HIDDEN);

    ui_label(scr, "轻触右上角返回首页", &lv_font_ui16, lv_color_hex(C_DIM), 14, 278);

    return scr;
}

/* ================================================================== */
/* 门控                                                                */
/* ================================================================== */
static void door_apply(void)
{
    if(s_door_open) {
        lv_obj_add_state(btn_door_open, LV_STATE_CHECKED);
        lv_obj_clear_state(btn_door_close, LV_STATE_CHECKED);
        lv_label_set_text(lbl_door_state, "门已打开");
    }
    else {
        lv_obj_clear_state(btn_door_open, LV_STATE_CHECKED);
        lv_obj_add_state(btn_door_close, LV_STATE_CHECKED);
        lv_label_set_text(lbl_door_state, "门已关闭");
    }
}

static void door_open_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) return;
    ui_ripple(lv_event_get_current_target(e));
    s_door_open = 1;
    sg90_ctrl(5);
    door_apply();
    wifi_publish(BAFA_Door, "on");
}

static void door_close_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) return;
    ui_ripple(lv_event_get_current_target(e));
    s_door_open = 0;
    sg90_ctrl(1);
    door_apply();
    wifi_publish(BAFA_Door, "off");
}

static void light_apply(void)
{
    u32 on[4]  = {0xFF0000, 0x0000FF, 0xFF00FF, 0xFFFF00};
    u32 off[4] = {0x000000, 0x000000, 0x000000, 0x000000};

    rgb_show(s_light_on ? on : off, 4);
    lv_label_set_text(lbl_light_state, s_light_on ? "已开启" : "已关闭");
    lv_obj_set_style_text_color(lbl_light_state,
        lv_color_hex(s_light_on ? C_PURPLE : C_DIM), 0);
}

static void light_switch_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) {
        lv_obj_invalidate(sw_light);
        return;
    }
    s_light_on = lv_obj_has_state(sw_light, LV_STATE_CHECKED) ? 1 : 0;
    light_apply();
    wifi_publish(BAFA_Led, s_light_on ? "on" : "off");
}

static lv_obj_t *door_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *btn;
    lv_obj_t *lbl;
    lv_obj_t *p;

    ui_header(scr, "门窗传感器", lv_color_hex(C_PURPLE));

    /* 开门 / 关门 按钮 */
    btn = ui_box(scr, 14, 64, 100, 80, lv_color_hex(C_PANEL), 10);
    lv_obj_set_style_border_width(btn, 1, 0);
    lv_obj_set_style_border_color(btn, lv_color_hex(C_GREEN), 0);
    lv_obj_set_style_border_opa(btn, 90, 0);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x123A28), LV_STATE_CHECKED);
    lv_obj_set_style_border_opa(btn, LV_OPA_COVER, LV_STATE_CHECKED);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    btn_press_fx(btn, lv_color_hex(C_GREEN));
    lv_obj_add_event_cb(btn, door_open_cb, LV_EVENT_CLICKED, NULL);
    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_GREEN), 0);
    lv_label_set_text(lbl, "开门");
    lv_obj_align(lbl, LV_ALIGN_TOP_MID, 0, 14);
    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_DIM), 0);
    lv_label_set_text(lbl, "OPEN");
    lv_obj_align(lbl, LV_ALIGN_BOTTOM_MID, 0, -16);
    btn_door_open = btn;

    btn = ui_box(scr, 126, 64, 100, 80, lv_color_hex(C_PANEL), 10);
    lv_obj_set_style_border_width(btn, 1, 0);
    lv_obj_set_style_border_color(btn, lv_color_hex(C_RED), 0);
    lv_obj_set_style_border_opa(btn, 90, 0);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x3A1418), LV_STATE_CHECKED);
    lv_obj_set_style_border_opa(btn, LV_OPA_COVER, LV_STATE_CHECKED);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    btn_press_fx(btn, lv_color_hex(C_RED));
    lv_obj_add_event_cb(btn, door_close_cb, LV_EVENT_CLICKED, NULL);
    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_RED), 0);
    lv_label_set_text(lbl, "关门");
    lv_obj_align(lbl, LV_ALIGN_TOP_MID, 0, 14);
    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_DIM), 0);
    lv_label_set_text(lbl, "CLOSE");
    lv_obj_align(lbl, LV_ALIGN_BOTTOM_MID, 0, -16);
    btn_door_close = btn;

    /* 彩灯 */
    p = ui_panel(scr, 14, 154, 212, 96, lv_color_hex(C_PURPLE));
    ui_label(p, "彩灯", &lv_font_ui16, lv_color_hex(C_TXT), 16, 16);
    lbl_light_state = ui_label(p, "已关闭", &lv_font_ui16, lv_color_hex(C_DIM), 16, 52);

    sw_light = lv_switch_create(p);
    lv_obj_set_pos(sw_light, 138, 30);
    lv_obj_set_size(sw_light, 52, 26);
    lv_obj_set_style_bg_color(sw_light, lv_color_hex(C_EDGE), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sw_light, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(sw_light, lv_color_hex(C_PURPLE), LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(sw_light, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(sw_light, lv_color_hex(C_TXT), LV_PART_INDICATOR);
    lv_obj_add_event_cb(sw_light, light_switch_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lbl_door_state = ui_label(scr, "门已关闭", &lv_font_ui16, lv_color_hex(C_DIM), 14, 264);

    door_apply();
    return scr;
}

/* ================================================================== */
/* 风扇                                                                */
/* ================================================================== */
static void fan_apply(void)
{
    char buf[8];
    u8 i, seg;

    sprintf(buf, "%d", s_fan_speed);
    lv_label_set_text(lbl_fan_val, buf);

    seg = (u8)((u16)s_fan_speed * 8 / 100);
    for(i = 0; i < 8; i++) {
        lv_obj_set_style_bg_color(fan_seg[i],
            (i < seg) ? lv_color_hex(C_YELLOW) : lv_color_hex(C_EDGE), 0);
    }
}

static void fan_set(int v)
{
    if(v < 0)   v = 0;
    if(v > 100) v = 100;
    if(v > 0 && v < 40) v = 40;

    s_fan_speed = (u8)v;
    motor_ctrl((u8)(s_fan_speed > 99 ? 99 : s_fan_speed));
    fan_apply();
}

static void fan_push(void)
{
    char buf[8];
    sprintf(buf, "%d", s_fan_speed);
    wifi_publish(BAFA_Fan, buf);
}

static void fan_dec_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) return;
    ui_ripple(lv_event_get_current_target(e));
    if(s_fan_speed <= 40) fan_set(0);
    else                  fan_set(s_fan_speed - 20);
    fan_push();
}

static void fan_inc_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) return;
    ui_ripple(lv_event_get_current_target(e));
    if(s_fan_speed >= 100)    fan_set(100);
    else if(s_fan_speed == 0) fan_set(80);
    else                      fan_set(s_fan_speed + 20);
    fan_push();
}

static void relay_switch_cb(lv_event_t *e)
{
    (void)e;
    if(swipe_guard()) {
        lv_obj_invalidate(sw_relay);
        return;
    }
    s_relay_on = lv_obj_has_state(sw_relay, LV_STATE_CHECKED) ? 1 : 0;
    if(s_relay_on) RELAY_ON;
    else           RELAY_OFF;

    lv_label_set_text(lbl_relay_state, s_relay_on ? "ON" : "OFF");
    lv_obj_set_style_text_color(lbl_relay_state,
        lv_color_hex(s_relay_on ? C_GREEN : C_DIM), 0);
}

static lv_obj_t *fan_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *p;
    lv_obj_t *btn;
    lv_obj_t *lbl;
    u8 i;

    ui_header(scr, "风扇控制", lv_color_hex(C_YELLOW));

    p = ui_panel(scr, 14, 64, 212, 96, lv_color_hex(C_YELLOW));
    ui_label(p, "风速 SPEED", &lv_font_ui16, lv_color_hex(C_DIM), 14, 12);

    lbl_fan_val = lv_label_create(p);
    lv_obj_set_style_text_font(lbl_fan_val, &lv_font_ui32, 0);
    lv_obj_set_style_text_color(lbl_fan_val, lv_color_hex(C_TXT), 0);
    lv_label_set_text(lbl_fan_val, "0");
    lv_obj_set_pos(lbl_fan_val, 14, 32);
    lv_obj_set_width(lbl_fan_val, 54);

    lbl = ui_label(p, "%", &lv_font_ui16, lv_color_hex(C_DIM), 72, 52);
    (void)lbl;

    for(i = 0; i < 8; i++)
        fan_seg[i] = ui_box(p, 14 + i * 24, 80, 20, 8, lv_color_hex(C_EDGE), 3);

    btn = ui_box(scr, 14, 168, 100, 56, lv_color_hex(C_PANEL), 10);
    lv_obj_set_style_border_width(btn, 1, 0);
    lv_obj_set_style_border_color(btn, lv_color_hex(C_CYAN), 0);
    lv_obj_set_style_border_opa(btn, 90, 0);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    btn_press_fx(btn, lv_color_hex(C_CYAN));
    lv_obj_add_event_cb(btn, fan_dec_cb, LV_EVENT_CLICKED, NULL);
    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_CYAN), 0);
    lv_label_set_text(lbl, "减速");
    lv_obj_center(lbl);

    btn = ui_box(scr, 126, 168, 100, 56, lv_color_hex(C_PANEL), 10);
    lv_obj_set_style_border_width(btn, 1, 0);
    lv_obj_set_style_border_color(btn, lv_color_hex(C_CYAN), 0);
    lv_obj_set_style_border_opa(btn, 90, 0);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    btn_press_fx(btn, lv_color_hex(C_CYAN));
    lv_obj_add_event_cb(btn, fan_inc_cb, LV_EVENT_CLICKED, NULL);
    lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(lbl, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(C_CYAN), 0);
    lv_label_set_text(lbl, "加速");
    lv_obj_center(lbl);

    p = ui_panel(scr, 14, 232, 212, 48, lv_color_hex(C_GREEN));
    ui_label(p, "继电器", &lv_font_ui16, lv_color_hex(C_TXT), 16, 16);
    lbl_relay_state = ui_label(p, "OFF", &lv_font_ui16, lv_color_hex(C_DIM), 74, 16);

    sw_relay = lv_switch_create(p);
    lv_obj_set_pos(sw_relay, 138, 10);
    lv_obj_set_size(sw_relay, 52, 26);
    lv_obj_set_style_bg_color(sw_relay, lv_color_hex(C_EDGE), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sw_relay, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(sw_relay, lv_color_hex(C_GREEN), LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(sw_relay, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(sw_relay, lv_color_hex(C_TXT), LV_PART_INDICATOR);
    lv_obj_add_event_cb(sw_relay, relay_switch_cb, LV_EVENT_VALUE_CHANGED, NULL);

    fan_apply();
    return scr;
}

/* ================================================================== */
/* 时钟                                                                */
/* ================================================================== */
static void clock_apply(void)
{
    char buf[32];

    if(s_t_synced) {
        sprintf(buf, "%02d:%02d:%02d", s_t_h, s_t_m, s_t_s);
        lv_label_set_text(lbl_clock, buf);
        sprintf(buf, "2026年%d月%d日", s_t_mon, s_t_day);
        lv_label_set_text(lbl_date, buf);
        if(lbl_time_src) lv_label_set_text(lbl_time_src, "时间来源：巴法云下发");
    }
    else {
        lv_label_set_text(lbl_clock, "--:--:--");
        lv_label_set_text(lbl_date, "等待云端校时");
        if(lbl_time_src) lv_label_set_text(lbl_time_src, "时间来源：等待巴法云");
    }
}

static void clock_tick(void)
{
    s_t_s++;
    if(s_t_s >= 60) {
        s_t_s = 0;
        s_t_m++;
        if(s_t_m >= 60) {
            s_t_m = 0;
            s_t_h++;
            if(s_t_h >= 24) {
                s_t_h = 0;
                s_t_day++;
                if(s_t_day > 30) s_t_day = 1;
            }
        }
    }

    clock_apply();
}

static lv_obj_t *time_page(void)
{
    lv_obj_t *scr = ui_screen();
    lv_obj_t *p;
    lv_obj_t *lab;
    lv_obj_t *mq;

    ui_header(scr, "网络时间", lv_color_hex(C_CYAN));

    p = ui_panel(scr, 14, 64, 212, 128, lv_color_hex(C_CYAN));
    lab = ui_label(p, "实时时间", &lv_font_ui16, lv_color_hex(C_DIM), 14, 12);
    (void)lab;

    lbl_clock = lv_label_create(p);
    lv_obj_set_style_text_font(lbl_clock, &lv_font_ui32, 0);
    lv_obj_set_style_text_color(lbl_clock, lv_color_hex(C_CYAN), 0);
    lv_label_set_text(lbl_clock, "--:--:--");
    lv_obj_align(lbl_clock, LV_ALIGN_TOP_MID, 0, 42);

    lbl_date = lv_label_create(p);
    lv_obj_set_style_text_font(lbl_date, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(lbl_date, lv_color_hex(C_DIM), 0);
    lv_label_set_text(lbl_date, "等待云端校时");
    lv_obj_align(lbl_date, LV_ALIGN_TOP_MID, 0, 90);

    lbl_time_src = ui_label(scr, "时间来源：等待巴法云", &lv_font_ui16,
                            lv_color_hex(C_DIM), 14, 196);

    mq = lv_label_create(scr);
    lv_obj_set_style_text_font(mq, &lv_font_ui16, 0);
    lv_obj_set_style_text_color(mq, lv_color_hex(C_DIM), 0);
    lv_obj_set_width(mq, 212);
    lv_label_set_long_mode(mq, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_label_set_text(mq, "SMART HOME  智能家居系统  LVGL 9 图形界面  轻触返回首页   ");
    lv_obj_set_pos(mq, 14, 218);
    lv_obj_set_style_anim_duration(mq, 6000, 0);

    ui_label(scr, "轻触返回 · 左右滑动切页", &lv_font_ui16, lv_color_hex(C_DIM), 14, 278);

    return scr;
}

/* ================================================================== */
/* 定时刷新                                                            */
/* ================================================================== */
static void temp_timer_cb(lv_timer_t *t)
{
    (void)t;
    if(s_page == PAGE_TEMP) temp_refresh();
}

static void ldr_timer_cb(lv_timer_t *t)
{
    (void)t;
    if(s_page == PAGE_LDR) ldr_refresh();
}

static void body_timer_cb(lv_timer_t *t)
{
    (void)t;
    if(s_page == PAGE_BODY) body_refresh();
}

static void fire_timer_cb(lv_timer_t *t)
{
    (void)t;
    if(s_page == PAGE_FIRE) fire_refresh();
}

static void fan_timer_cb(lv_timer_t *t)
{
    (void)t;
    if(s_page == PAGE_FAN)
        motor_ctrl((u8)(s_fan_speed > 99 ? 99 : s_fan_speed));
}

static void clock_timer_cb(lv_timer_t *t)
{
    (void)t;

    /* 时间始终走时，切页回来也不会停 */
    if(lv_tick_elaps(s_t_last) >= 1000) {
        s_t_last += 1000;
        clock_tick();
    }
}

/* ================================================================== */
/* 对外接口                                                            */
/* ================================================================== */
void my_ui_init(void)
{
    u8 i;

    for(i = 0; i < PAGE_NUM; i++) s_scr[i] = NULL;

    s_door_open = 0;
    s_light_on  = 0;
    s_relay_on  = 0;
    s_fan_speed = 0;
    s_fire_on   = 0;
    s_fire_cnt  = 0;
    s_fire_ref  = 2048;
    s_fire_raw  = 0;
    s_t_last    = lv_tick_get();
    s_pub_last  = lv_tick_get();
    s_reconn_last = lv_tick_get();
    s_net_gap   = 3000;
    s_net_ui    = 2;
    s_t_synced  = 0;

    s_boot_scr = boot_page();
    s_scr[PAGE_BOOT] = s_boot_scr;
    s_scr[PAGE_HOME] = home_page();
    s_scr[PAGE_TEMP] = temp_page();
    s_scr[PAGE_LDR]  = ldr_page();
    s_scr[PAGE_BODY] = body_page();
    s_scr[PAGE_FIRE] = fire_page();
    s_scr[PAGE_DOOR] = door_page();
    s_scr[PAGE_FAN]  = fan_page();
    s_scr[PAGE_TIME] = time_page();

    for(i = PAGE_HOME; i < PAGE_NUM; i++) {
        if(s_scr[i]) ui_attach_gesture(s_scr[i]);
    }

    lv_screen_load(s_boot_scr);
    s_page = PAGE_BOOT;

    lv_timer_create(temp_timer_cb, 1000, NULL);
    lv_timer_create(ldr_timer_cb, 300, NULL);
    lv_timer_create(body_timer_cb, 1000, NULL);
    lv_timer_create(fire_timer_cb, 150, NULL);
    lv_timer_create(fan_timer_cb, 200, NULL);
    lv_timer_create(clock_timer_cb, 200, NULL);
}

/* ================================================================== */
/* 巴法云：网络时间下发 + 远程控制 + 状态上报                          */
/* ================================================================== */
static u8 net_digit2(const char *p)
{
    return (u8)((p[0] - '0') * 10 + (p[1] - '0'));
}

/* 支持 "HH:MM:SS" 与 "YYYY-MM-DD HH:MM:SS" 两种格式 */
static u8 net_parse_clock(const char *s, u8 *h, u8 *m, u8 *sec, u8 *mon, u8 *day)
{
    int i;
    int n = (int)strlen(s);

    for(i = 0; i + 7 < n; i++) {
        if(s[i] >= '0' && s[i] <= '9' && s[i + 1] >= '0' && s[i + 1] <= '9' && s[i + 2] == ':' &&
           s[i + 3] >= '0' && s[i + 3] <= '9' && s[i + 4] >= '0' && s[i + 4] <= '9' && s[i + 5] == ':' &&
           s[i + 6] >= '0' && s[i + 6] <= '9' && s[i + 7] >= '0' && s[i + 7] <= '9') {
            *h   = net_digit2(s + i);
            *m   = net_digit2(s + i + 3);
            *sec = net_digit2(s + i + 6);
            /* 时间前面还带日期时一并解析 */
            if(i >= 7 && s[i - 7] == '-' && s[i - 4] == '-') {
                *mon = net_digit2(s + i - 6);
                *day = net_digit2(s + i - 3);
            }
            return 1;
        }
    }
    return 0;
}

void my_ui_set_time(u8 h, u8 m, u8 s, u8 mon, u8 day)
{
    s_t_h = h;
    s_t_m = m;
    s_t_s = s;
    if(mon >= 1 && mon <= 12) s_t_mon = mon;
    if(day >= 1 && day <= 31) s_t_day = day;
    s_t_synced = 1;
    s_t_last = lv_tick_get();
    clock_apply();
}

/* 处理巴法云下发的一帧 MQTT 消息 */
void my_ui_net_msg(const char *msg)
{
    const char *p;
    u8 h = 0, m = 0, s = 0, mon = 0, day = 0;

    if(msg == NULL) return;

    /* 网络时间 */
    p = strstr(msg, BAFA_Time);
    if(p != NULL) {
        p += strlen(BAFA_Time);
        if(net_parse_clock(p, &h, &m, &s, &mon, &day))
            my_ui_set_time(h, m, s, mon, day);
    }

    /* 灯 */
    p = strstr(msg, BAFA_Led);
    if(p != NULL) {
        p += strlen(BAFA_Led);
        if(strstr(p, "on") != NULL)       { s_light_on = 1; light_apply(); }
        else if(strstr(p, "off") != NULL) { s_light_on = 0; light_apply(); }
    }

    /* 风扇 */
    p = strstr(msg, BAFA_Fan);
    if(p != NULL) {
        int v = 0;
        p += strlen(BAFA_Fan);
        while(*p) {
            if(*p >= '0' && *p <= '9') {
                v = v * 10 + (*p - '0');
                if(v > 100) v = 100;
            }
            p++;
        }
        fan_set((u8)v);
    }
}

/* 主循环调用：收云端消息 + 每 5s 上报传感器状态 */
void my_ui_service(void)
{
    char *msg;
    char buf[48];
    double t = 0.0, rh = 0.0;
    u8 st;

    msg = wifi_get_msg();
    if(msg != NULL) my_ui_net_msg(msg);

    /* 首页联网状态（屏端与云端保持一致） */
    st = wifi_mqtt_ok ? 1 : 0;
    if(st != s_net_ui) {
        s_net_ui = st;
        if(lbl_net_state) {
            lv_label_set_text(lbl_net_state, st ? "已联网" : "离线");
            lv_obj_set_style_text_color(lbl_net_state,
                lv_color_hex(st ? C_GREEN : C_RED), 0);
        }
    }

    /* 断网自动恢复：首次 3s 连网，之后每 30s 重试一次 */
    if(!wifi_mqtt_ok && lv_tick_elaps(s_reconn_last) > s_net_gap) {
        bafayun_connect();
        s_reconn_last = lv_tick_get();
        s_net_gap = 30000;
        return;
    }

    if(lv_tick_elaps(s_pub_last) < 5000) return;
    s_pub_last = lv_tick_get();

    /* 人体传感器：MLX90614 体温 */
    if(MLX90615_get_data(&t) == 0) {
        sprintf(buf, "%.1f", t);
        wifi_publish(BAFA_Body, buf);
    }

    /* 门窗传感器：sg90 开合状态 */
    wifi_publish(BAFA_Door, s_door_open ? "on" : "off");

    /* 温湿度：SHT30 -> 传感器主题 */
    if(SHT30_get_data(&t, &rh) == 0) {
        sprintf(buf, "#%.2f#%.2f#", t, rh);
        wifi_publish(BAFA_Sesor, buf);
    }
}
