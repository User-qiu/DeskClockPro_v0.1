#include "lvgl_gui.h"
//#include "key.h"



lv_obj_t *btn1;
lv_obj_t *btn2;
lv_obj_t *btn3;
lv_obj_t* switch1_obj;
lv_obj_t *obj1;

void one_btn_event_handler(lv_event_t *e);
void two_btn_event_handler(lv_event_t *e);

void lvgl_demo_gui(void)
{
//    obj1 = lv_obj_create(lv_scr_act());
//	lv_obj_set_size(obj1,120,160);
//    //lv_obj_set_style_bg_color(obj1,lv_color_hex(0x001f),0);
//    lv_obj_t *label = lv_label_create(obj1);
//    lv_label_set_text(label,"LVGL DEMO");
//    lv_obj_set_style_text_font(label,&lv_font_montserrat_14,LV_STATE_CHECKED);
//    lv_obj_align(label,LV_ALIGN_TOP_MID,0,-5);
//    
//    btn1 = lv_btn_create(obj1);
//    lv_obj_set_size(btn1,80,20);
//    lv_obj_align_to(btn1,label,LV_ALIGN_OUT_BOTTOM_MID,0,5);
//    lv_obj_t *btn1_label = lv_label_create(btn1);
//    lv_label_set_text(btn1_label,"btn1");
//    lv_obj_center(btn1_label);
//    
//    btn2 = lv_btn_create(obj1);
//    lv_obj_set_size(btn2,70,20);
//    lv_obj_align_to(btn2,btn1,LV_ALIGN_OUT_BOTTOM_MID,0,5);
//    lv_obj_t *btn2_label = lv_label_create(btn2);
//    lv_label_set_text(btn2_label,"btn2");
//    lv_obj_center(btn2_label);
//    
//    
//    btn3 = lv_btn_create(obj1);
//    lv_obj_set_size(btn3,60,20);
//    lv_obj_align_to(btn3,btn2,LV_ALIGN_OUT_BOTTOM_MID,0,5);
//    lv_obj_t *btn3_label = lv_label_create(btn3);
//    lv_label_set_text(btn3_label,"btn3");
//    lv_obj_center(btn3_label);
//    
//    lv_obj_t *obj2 = lv_obj_create(lv_scr_act());
//	lv_obj_set_size(obj2,120,160);
//	lv_obj_align(obj2,LV_ALIGN_TOP_RIGHT,0,0);
//	
//	switch1_obj=lv_switch_create(obj2);
//	lv_obj_set_size(switch1_obj,50, 20);
//	lv_obj_align(switch1_obj, LV_ALIGN_CENTER,0,0);


//    lv_obj_t * one = lv_obj_create(lv_scr_act());                  	//在默认屏上创建obj对象
//    lv_obj_set_style_bg_color(one,lv_color_hex(0xffff00), LV_STATE_DEFAULT); // obj背景色设成黄色
//    lv_obj_set_size(one, LV_HOR_RES, LV_VER_RES);       			// 设置到屏幕大小
//	
//	lv_obj_t * two = lv_obj_create(NULL);                          // 创建新屏幕但未加载到显示
//    lv_obj_set_style_bg_color(two,lv_color_hex(0x00d8db), LV_STATE_DEFAULT);    // 背影色设成蓝色
//    lv_obj_set_size(two, LV_HOR_RES, LV_VER_RES);       			//设置到屏幕大小

//	lv_obj_t* one_btn = lv_btn_create(one);
//    lv_obj_align(one_btn, LV_ALIGN_TOP_MID, 0, 20);

//    lv_obj_t* label = lv_label_create(one_btn);             // 创建label
//    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);         // label居屏幕中心对齐
//    lv_label_set_text(label, "ONE");                    // label显示ONE
//    lv_obj_add_event_cb(one_btn, one_btn_event_handler, LV_EVENT_CLICKED, two);

//    lv_obj_t* two_btn = lv_btn_create(two);
//    lv_obj_align(two_btn, LV_ALIGN_TOP_MID, 0, 20);

//    label = lv_label_create(two_btn);                       // 创建label
//    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);         // 居中对齐
//    lv_label_set_text(label, "TWO");                    // label上显示TWO
//    lv_obj_add_event_cb(two_btn, two_btn_event_handler, LV_EVENT_CLICKED, one);

    
}


//void one_btn_event_handler(lv_event_t *e)
//{
//    lv_obj_t * two = lv_event_get_user_data(e);
//    
//	// 加载屏幕TWO,动画效果为LV_SCR_LOAD_ANIM_FADE_ON,切换时间为100ms,延迟0ms后从第一屏开始切换，切换完成后隐藏屏幕二
//    lv_scr_load_anim(two, LV_SCR_LOAD_ANIM_FADE_ON, 100, 0, false); 
//}
//void two_btn_event_handler(lv_event_t *e)
//{
//    lv_obj_t * one = lv_event_get_user_data(e);
//    
//	// 加载屏幕one,动画效果为LV_SCR_LOAD_ANIM_FADE_ON,切换时间为100ms,延迟0ms后从第二屏开始切换，切换完成后隐藏屏幕一
//    lv_scr_load_anim(one, LV_SCR_LOAD_ANIM_FADE_ON, 100, 0, false); 
//}


void lvgl_my_handle(void)
{


//    static u8 key_value = 0;
//    key_value = KEY_Scan(1);
//    if(key_value == KEY_UP)
//    {
//        lv_obj_set_style_bg_color(btn1, lv_color_hex(0xf800), 0);      
//    }
//     if(key_value == KEY_DOWN)
//    {
//        lv_obj_set_style_bg_color(btn2, lv_color_hex(0xf800), 0);
//    }
//    else if(key_value == KEY_RIGHT)
//    {
//        lv_obj_set_style_bg_color(btn3, lv_color_hex(0xf800), 0);
//    }

}
