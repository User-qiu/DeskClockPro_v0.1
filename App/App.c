#include "delay.h"
#include "my_app.h"

#include "FreeRTOS.h"
#include "task.h"


/**
 * @brief LVGL主功能部分
 * @attention 对于可能重复名字的函数需要使用static标明作用域
 */
void App_Enter(void)
{
    my_app_home();
}

