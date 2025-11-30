#ifndef _PICTURE_H_
#define _PICTURE_H_

#include "sys.h"


//选择图片
#define PIC_SELECT 1

#if PIC_SELECT == 1
extern const uint8_t gImage_Pic1[153600];

#elif PIC_SELECT == 2
extern const uint8_t gImage_Pic2[153600];

#elif PIC_SELECT == 3
extern const uint8_t gImage_Pic3[153600];


#endif              //选择图片       


#endif              //picture.h

