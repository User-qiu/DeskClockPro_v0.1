/**
 * @file lv_port_indev_templ.c
 *
 */

 /*Copy this file as "lv_port_indev.c" and set this value to "1" to enable content*/
#if 1

/*********************
 *      INCLUDES
 *********************/
#include "lv_port_indev_template.h"
#include "../../lvgl.h"

#include "touch.h"
#include "lcd.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void touchpad_init(void);
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);
static bool touchpad_is_pressed(void);
static void touchpad_get_xy(lv_coord_t * x, lv_coord_t * y);


/**********************
 *  STATIC VARIABLES
 **********************/
lv_indev_t * indev_touchpad;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_port_indev_init(void)
{

    static lv_indev_drv_t indev_drv;

    /*------------------
     * Touchpad
     * -----------------*/

    /*Initialize your touchpad if you have*/
    touchpad_init();

    /*Register a touchpad input device*/
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touchpad_read;
    indev_touchpad = lv_indev_drv_register(&indev_drv);

}



/*------------------
 * Touchpad
 * -----------------*/

/*Initialize your touchpad*/
static void touchpad_init(void)
{
	
	tp_dev.init();
	tp_dev.xfac=(float)(lcddev.width-40)/(3500-500);//得到xfac		 
	tp_dev.xoff=(lcddev.width-tp_dev.xfac*4060)/2;//得到xoff
						  
	tp_dev.yfac=(float)(lcddev.height-40)/(521-3685);//得到yfac
	tp_dev.yoff=(lcddev.height-tp_dev.yfac*(521+3685))/2;//得到yoff 
    /*Your code comes here*/

    //初始化屏幕触摸方向旋转后的x、y系数
    switch(USE_HORIZONTAL)
    {
        case 3: /*处理屏幕翻转270°的触摸屏坐标转换*/  
        {
            tp_dev.x_factor = (double)LCD_H / (double)LCD_W;
            tp_dev.y_factor = (double)LCD_W / (double)LCD_H;
        }break;
        default: break;
    }
}

/*Will be called by the library to read the touchpad*/
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    static lv_coord_t last_x = 0;
    static lv_coord_t last_y = 0;

    /*Save the pressed coordinates and the state*/
    if(touchpad_is_pressed()) {
        touchpad_get_xy(&last_x, &last_y);
        data->state = LV_INDEV_STATE_PR;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }

    //处理屏幕触摸方向翻转
    switch(USE_HORIZONTAL)
    {
        case 3: /*处理屏幕翻转270°的触摸屏坐标转换*/  
        {
            lv_coord_t temp_x_y = last_x;

            // last_x = (int16_t)((double)(240 - last_y) * ((double)320 / (double)240));
            // last_y = (int16_t)((double)temp_x_y * ((double)240 / (double)320));

            last_x = (int16_t)((double)(240 - last_y) * tp_dev.x_factor);
            last_y = (int16_t)((double)temp_x_y * tp_dev.y_factor);
        }break;
        default: break;
    }


    /*Set the last pressed coordinates*/
    data->point.x = last_x;
    data->point.y = last_y;
}

/*Return true is the touchpad is pressed*/
static bool touchpad_is_pressed(void)
{
	tp_dev.scan(0);
	if(tp_dev.sta & TP_PRES_DOWN )
	{
		return true;
	}
    /*Your code comes here*/

    return false;
}

/*Get the x and y coordinates if the touchpad is pressed*/
static void touchpad_get_xy(lv_coord_t * x, lv_coord_t * y)
{
    /*Your code comes here*/

    (*x) = tp_dev.x;
    (*y) = tp_dev.y;
}


#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif
