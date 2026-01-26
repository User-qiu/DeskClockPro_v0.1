#include "lvgl/lvgl.h"
#include "my_app.h"
// #include "stdio.h"

#include "Timer.h"
#include "stm32f4xx_rtc.h"



LV_IMG_DECLARE(usb_icon)
LV_IMG_DECLARE(setting_icon)
LV_IMG_DECLARE(pic3_background)
LV_IMG_DECLARE(wifi_icon)


lv_obj_t *background_screen_home;

static lv_obj_t *pic_background;

static lv_obj_t *time_shower;
static lv_obj_t *label_time;
static lv_obj_t *label_date;


static lv_obj_t *imgbtn_setting;
static lv_obj_t *imgbtn_usb;
static lv_obj_t *imgbtn_wifi;

static lv_obj_t *imgbtn_setting_label;
static lv_obj_t *imgbtn_usb_label;
static lv_obj_t *imgbtn_wifi_label;


static lv_obj_t *win_setting_close_button;
static lv_obj_t *win_setting_icon;
static lv_obj_t *win_setting_title;
static lv_obj_t *win_setting;
static lv_obj_t *content_1;
static lv_obj_t *slider_setting_LED;


void setting_windows_Init(void);


/**
 * @brief 获取时间，需要结合RTC
 * 
 * @param timer 
 */
void timer_ch(void)
{
    RTC_TimeTypeDef myRTC_time;
    RTC_GetTime(RTC_Format_BIN, &myRTC_time);
    lv_label_set_text_fmt(label_time,"%2d : %2d : %2d",myRTC_time.RTC_Hours,myRTC_time.RTC_Minutes,myRTC_time.RTC_Seconds);
}

static void event_cb(lv_event_t *e)
{
    lv_obj_t *target = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    if(target == imgbtn_setting)                             //打开设置窗口
    {
        printf("setting\n");
        lv_obj_clear_flag(win_setting, LV_OBJ_FLAG_HIDDEN);

    }
    else if(target == imgbtn_usb)                           //进入usb界面
    {
        printf("usb\n");
    }
    else if(target == win_setting_close_button)              //关闭设置窗口
    {
        if(code == LV_EVENT_CLICKED)
        {
            lv_obj_add_flag(win_setting,LV_OBJ_FLAG_HIDDEN);
        }
    }
    else if(target == slider_setting_LED)
    {
        if(code == LV_EVENT_VALUE_CHANGED)                  //设置LED背光亮度
        {
            LCD_intensity_control(lv_slider_get_value(slider_setting_LED));
        }
    }
    else if(target == imgbtn_wifi)
    {
        printf("wifi\n");
    }
}

void my_app_home(void)
{
    background_screen_home = lv_obj_create(lv_scr_act());
    lv_obj_set_size(background_screen_home,320,240);


    //设置显示时间
    time_shower = lv_obj_create(background_screen_home);
    lv_obj_set_size(time_shower,240,70);
    lv_obj_set_align(time_shower,LV_ALIGN_TOP_MID);
    lv_obj_set_style_border_width(time_shower,5,LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(time_shower,50,LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(time_shower,lv_color_hex(0x23a0e7),LV_STATE_DEFAULT);

    label_time = lv_label_create(time_shower);
    lv_obj_set_align(label_time,LV_ALIGN_CENTER);
    lv_label_set_text(label_time,"00:00:00");
    lv_obj_set_style_text_color(label_time, lv_color_hex(0x9b73ec), LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(label_time, &lv_font_montserrat_30, LV_STATE_DEFAULT);

    //设定定时器
    lv_timer_create(timer_ch,500,NULL);

    //创建设置按键
    imgbtn_setting = lv_imgbtn_create(background_screen_home);
    lv_imgbtn_set_src(imgbtn_setting,LV_IMGBTN_STATE_RELEASED,NULL, &setting_icon, NULL);
    lv_obj_set_size(imgbtn_setting,32,32);
    lv_obj_align(imgbtn_setting,LV_ALIGN_CENTER,-120,0);
    lv_obj_add_event_cb(imgbtn_setting,event_cb,LV_EVENT_PRESSED,NULL);
    lv_obj_set_style_img_recolor(imgbtn_setting, lv_color_hex(0xff4a40),LV_STATE_DEFAULT);
    lv_obj_set_style_img_recolor_opa(imgbtn_setting, 150, LV_STATE_DEFAULT);

    imgbtn_setting_label = lv_label_create(background_screen_home);
    lv_obj_align_to(imgbtn_setting_label,imgbtn_setting,LV_ALIGN_CENTER,-10,30);
    lv_label_set_text(imgbtn_setting_label,"Setting");


    //创建usb按键
    imgbtn_usb = lv_imgbtn_create(background_screen_home);
    lv_imgbtn_set_src(imgbtn_usb,LV_IMGBTN_STATE_RELEASED,NULL, &usb_icon, NULL);
    lv_obj_set_size(imgbtn_usb,32,32);
    lv_obj_align(imgbtn_usb,LV_ALIGN_CENTER,-50,0);
    lv_obj_add_event_cb(imgbtn_usb,event_cb,LV_EVENT_PRESSED,NULL);
    lv_obj_set_style_img_recolor(imgbtn_usb, lv_color_hex(0x007abb),LV_STATE_DEFAULT);
    lv_obj_set_style_img_recolor_opa(imgbtn_usb, 150, LV_STATE_DEFAULT);

    imgbtn_usb_label = lv_label_create(background_screen_home);
    lv_obj_align_to(imgbtn_usb_label,imgbtn_usb,LV_ALIGN_CENTER,0,30);
    lv_label_set_text(imgbtn_usb_label,"usb");


    //创建WIFI按键
    imgbtn_wifi = lv_imgbtn_create(background_screen_home);
    lv_imgbtn_set_src(imgbtn_wifi,LV_IMGBTN_STATE_RELEASED,NULL, &wifi_icon, NULL);
    lv_obj_set_size(imgbtn_wifi,32,32);
    lv_obj_align(imgbtn_wifi,LV_ALIGN_CENTER,20,0);
    lv_obj_add_event_cb(imgbtn_wifi,event_cb,LV_EVENT_PRESSED,NULL);
    // lv_obj_set_style_img_recolor(imgbtn_wifi, lv_color_hex(0x007abb),LV_STATE_DEFAULT);
    // lv_obj_set_style_img_recolor_opa(imgbtn_wifi, 150, LV_STATE_DEFAULT);

    imgbtn_wifi_label = lv_label_create(background_screen_home);
    lv_obj_align_to(imgbtn_wifi_label,imgbtn_wifi,LV_ALIGN_CENTER,0,30);
    lv_label_set_text(imgbtn_wifi_label,"WIFI");


    //创建设置窗口
    setting_windows_Init();
}

/**
 * @brief Set the ting windows Init object
 * 
 */
void setting_windows_Init(void)
{
    win_setting = lv_win_create(lv_scr_act(),20);

    //设置样式
    lv_obj_set_size(win_setting,250,150);
    lv_obj_center(win_setting);

    //边框样式
    lv_obj_set_style_border_width(win_setting,1,LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(win_setting,lv_color_hex(0x585858),LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(win_setting,100,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(win_setting,5,LV_STATE_DEFAULT);




    /*---------------------------------------头部样式-------------------------------------*/

    //左侧图标
    win_setting_icon = lv_win_add_btn(win_setting,LV_SYMBOL_SETTINGS,20);
    lv_obj_set_style_bg_opa(win_setting_icon,0,LV_STATE_DEFAULT);                              //关闭背景
    lv_obj_set_style_shadow_width(win_setting_icon,0,LV_STATE_DEFAULT);                        //关闭阴影
    lv_obj_set_style_text_color(win_setting_icon,lv_color_hex(0x00000000),LV_STATE_DEFAULT);   //设置图标为黑色


    //标题
    win_setting_title = lv_win_add_title(win_setting,"Setting");
    

    //右侧关闭按钮
    win_setting_close_button = lv_win_add_btn(win_setting,LV_SYMBOL_CLOSE,20);
    lv_obj_set_style_bg_opa(win_setting_close_button,0,LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(win_setting_close_button,0,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(win_setting_close_button,lv_color_hex(0x00000000),LV_STATE_DEFAULT);   //默认黑色
    lv_obj_set_style_text_color(win_setting_close_button,lv_color_hex(0xff2628),LV_STATE_PRESSED);     //按下为红色

    //添加关闭窗口回调函数
    lv_obj_add_event_cb(win_setting_close_button,event_cb,LV_EVENT_CLICKED,NULL);


    /*添加设置窗口*/

    //添加主体内容
    content_1 = lv_win_get_content(win_setting);

    //添加滑块控制LED灯光亮度
    slider_setting_LED = lv_slider_create(content_1);
    lv_obj_set_size(slider_setting_LED,150,10);
    lv_obj_set_style_pad_all(slider_setting_LED, 5, LV_PART_KNOB);
    lv_obj_align(slider_setting_LED,LV_ALIGN_TOP_LEFT,20,0);
    lv_slider_set_range(slider_setting_LED,0,1000);
    lv_slider_set_value(slider_setting_LED,50,LV_ANIM_OFF);
    lv_slider_set_mode(slider_setting_LED,LV_SLIDER_MODE_NORMAL);
    //设置LED亮度
    lv_obj_add_event_cb(slider_setting_LED,event_cb,LV_EVENT_VALUE_CHANGED,NULL);

    //默认隐藏窗口
    lv_obj_add_flag(win_setting,LV_OBJ_FLAG_HIDDEN);
}



