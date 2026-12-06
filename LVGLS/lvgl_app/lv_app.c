#include "lv_app.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "my_ui.h"
#include "tim.h"

void lvgl_init(void)
{
	lv_init();				//lvgl的初始化
	lv_port_disp_init();	//lvgl lcd接口初始化
	lv_port_indev_init();	//lvgl 触摸接口初始化
	timer1_lvgl_init();		//lvgl 心跳包初始化
}

void lv_app_main(void)
{
	my_ui_init();			//构建智能家居界面
}
