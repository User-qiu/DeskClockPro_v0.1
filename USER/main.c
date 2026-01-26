#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "Timer.h"

#include "FreeRTOS.h"
#include "task.h"

#include "lvgl.h"
#include "lv_port_disp_template.h"
#include "lv_port_indev_template.h"
#include "lv_demo_widgets.h"

#include "lcd.h"
#include "my_gui.h"
#include "App.h"

#include "ESP8266.h"
#include "my_RTC.h"


/*初始任务*/
#define START_TASK_PRIO		1                   //任务优先级
#define START_STK_SIZE 		128                 //任务堆栈大小
TaskHandle_t StartTask_Handler;                 //任务句柄
void start_task(void *pvParameters);            //任务函数

/*PC13指示灯*/
#define LED0_TASK_PRIO		1                   //任务优先级
#define LED0_STK_SIZE 		50                  //任务堆栈大小	
TaskHandle_t LED0Task_Handler;                  //任务句柄
void led0_task(void *pvParameters);             //任务函数

/*处理LVGL事件*/
#define LGVL_TICK_TASK_PRIO		3               //任务优先级
#define LGVL_TICK_STK_SIZE 		500             //任务堆栈大小【特别注意，此处过小会导致程序卡死】	
TaskHandle_t LGVL_TICKTask_Handler;             //任务句柄
void LVGL_Handler_task(void *pvParameters);     //任务函数

/*串口1发送函数*/
#define Serial_1_TASK_PRIO		1               //任务优先级
#define Serial_1_STK_SIZE 		50              //任务堆栈大小	
TaskHandle_t Serial_1_Task_Handler;             //任务句柄
void Serial_1_task(void *pvParameters);         //任务函数



//PC13指示灯初始化函数
void GPIO_Config(void);

int main(void)
{ 
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);//设置系统中断优先级分组4
	delay_init(168);		//初始化延时函数

    //PC13指示灯
    GPIO_Config();

    //LVGL初始化
	lv_init();
    lv_port_disp_init();
	lv_port_indev_init();
    
    //TIM初始化
    Timer4_Init();
    Timer2_Init();

    //Serial1初始化
    uart_init(115200);

    //ESP8266初始化
//    ESP8266_Init();
//    ESP8266_Function_Init();

    //设置LCD背光初始亮度
    LCD_intensity_control(50);

	LCD_Clear(0xf319);

    // printf("delay start!\r\n");
    // delay_ms(10000);
   RTC_Config();
//    My_Time_Init();

    App_Enter();
    
    // RTC_TimeTypeDef myRTC_time;
    // int i = 5;
    // while(i--)
    // {
    //     RTC_GetTime(RTC_Format_BIN, &myRTC_time);
    //     printf("RTC读取:  %02u:%02u:%02u\r\n",
    //            myRTC_time.RTC_Hours, myRTC_time.RTC_Minutes, myRTC_time.RTC_Seconds);
    //     delay_ms(1000);
    // }


	
	//创建开始任务
    xTaskCreate((TaskFunction_t )start_task,            //任务函数
                (const char*    )"start_task",          //任务名称
                (uint16_t       )START_STK_SIZE,        //任务堆栈大小
                (void*          )NULL,                  //传递给任务函数的参数
                (UBaseType_t    )START_TASK_PRIO,       //任务优先级
                (TaskHandle_t*  )&StartTask_Handler);   //任务句柄              
    vTaskStartScheduler();          //开启任务调度
}
 
//开始任务任务函数
void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();           //进入临界区
    //创建LED0任务
    xTaskCreate((TaskFunction_t )led0_task,     	
                (const char*    )"led0_task",   	
                (uint16_t       )LED0_STK_SIZE, 
                (void*          )NULL,				
                (UBaseType_t    )LED0_TASK_PRIO,	
                (TaskHandle_t*  )&LED0Task_Handler);
    
    //创建LGVL处理任务
    xTaskCreate((TaskFunction_t )LVGL_Handler_task,     	
                (const char*    )"LVGL_Handler_task",   	
                (uint16_t       )LGVL_TICK_STK_SIZE, 
                (void*          )NULL,				
                (UBaseType_t    )LGVL_TICK_TASK_PRIO,	
                (TaskHandle_t*  )&LGVL_TICKTask_Handler);
                
                
    //创建串口发送任务
    xTaskCreate((TaskFunction_t )Serial_1_task,     	
                (const char*    )"Serial_1_task",   	
                (uint16_t       )Serial_1_STK_SIZE, 
                (void*          )NULL,				
                (UBaseType_t    )Serial_1_TASK_PRIO,	
                (TaskHandle_t*  )&Serial_1_Task_Handler);
    
                taskEXIT_CRITICAL();                        //退出临界区
                vTaskDelete(StartTask_Handler);             //删除开始任务
}

//LED0任务函数 
void led0_task(void *pvParameters)
{
    while(1)
    {
        // PC13输出高电平
        GPIO_SetBits(GPIOC, GPIO_Pin_13);
        vTaskDelay(500);
       // PC13输出低电平
       GPIO_ResetBits(GPIOC, GPIO_Pin_13);
       vTaskDelay(500);
    }
}   

// GPIO配置函数
void GPIO_Config(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  
  // 1. 使能GPIOC时钟
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
  
  // 2. 配置PC13引脚参数
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;				
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;			//普通输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;			//推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Medium_Speed;		
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;		
  
  // 3. 初始化GPIO
  GPIO_Init(GPIOC, &GPIO_InitStructure);

  //4.初始化关闭指示灯
  GPIO_WriteBit(GPIOC,GPIO_Pin_13,Bit_SET);
}


//LVGL事件处理函数
void LVGL_Handler_task(void *pvParameters)
{
    while(1)
    {
        lv_timer_handler();
        vTaskDelay(3);
    }
}


//TIM4中断函数，period == 5ms
void TIM4_IRQHandler()
{
	if(TIM_GetITStatus(TIM4, TIM_IT_Update) == SET)
	{
		
        lv_tick_inc(5);
		
	}
	TIM_ClearITPendingBit(TIM4, TIM_IT_Update);//清除中断标志位(更新中断)
}

//串口发送函数
void Serial_1_task(void *pvParameters)
{
    static uint32_t count = 0;
    while (1)
    {
        // printf("testing...\r\n");
        printf("tick is %d \r\n",count++);
        vTaskDelay(900);
    }
    
}

