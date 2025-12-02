#include "my_gui.h"
#include "delay.h"
#include "GUI.h"
#include "picture.h"


#include "FreeRTOS.h"
#include "task.h"

#include "lvgl.h"
#include "lv_port_disp_template.h"
#include "lv_port_indev_template.h"
#include "lv_demo_widgets.h"



void test1(void)
{
	//有存在图片才使用此测试函数
	#if PIC_SELECT
	// my_gui_ShowPicture(0,0,240,320,gImage_Pic1);
    Gui_Show_bmpPicture_2(0,0,240,320,gImage_Pic2);
	#endif
}


void test2(void)
{
	
}