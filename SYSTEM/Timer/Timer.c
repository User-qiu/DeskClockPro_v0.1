#include "stm32f4xx.h"                  // Device header
#include "stm32f4xx_conf.h"				//所有头文件

void Timer4_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
	TIM_TimeBaseStruct.TIM_ClockDivision=TIM_CKD_DIV1;		//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseStruct.TIM_CounterMode=TIM_CounterMode_Up;	//计数器模式，选择向上计数
	TIM_TimeBaseStruct.TIM_Period=5000-1;					//计数周期，即ARR的值
	TIM_TimeBaseStruct.TIM_Prescaler=168-1;				//预分频器，即PSC的值			
	TIM_TimeBaseStruct.TIM_RepetitionCounter=0x00;			//高级定时器的重复计数器
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseStruct);
	
	TIM_ClearFlag(TIM4,TIM_FLAG_Update);					//清除定时器更新标志位//让定时器复位后从0开始
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);				//开启TIM4的更新中断
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel = TIM4_IRQn;		//选择配置NVIC的TIM4线
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;	//指定NVIC线路的抢占优先级为2
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;			//指定NVIC线路的响应优先级为1
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;		//指定NVIC线路使能
	NVIC_Init(&NVIC_InitStruct);
	
	/*TIM使能*/
	TIM_Cmd(TIM4, ENABLE);			//使能TIM4，定时器开始运行
}

/**
 * @brief 用于LCD的亮度控制(PWM)
 * 
 */
void Timer2_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
	TIM_TimeBaseStruct.TIM_ClockDivision=TIM_CKD_DIV1;			//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseStruct.TIM_CounterMode=TIM_CounterMode_Up;		//计数器模式，选择向上计数
	TIM_TimeBaseStruct.TIM_Period=1000-1;						//计数周期，即ARR的值
	TIM_TimeBaseStruct.TIM_Prescaler=168-1;						//预分频器，即PSC的值			
	TIM_TimeBaseStruct.TIM_RepetitionCounter=0x00;				//高级定时器的重复计数器
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseStruct);
	
	TIM_OCInitTypeDef TIM_OCInitStruct;							//配置输出比较部分
	TIM_OCStructInit(&TIM_OCInitStruct);						//为结构体赋值初始值后再修改
	
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;				//配置输出比较部分的模式 PWN1模式
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;		//配置输出比较的极性 【配置有效电平为高电平】
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;	//设置输出使能 【使能整个输出单元模块】
	TIM_OCInitStruct.TIM_Pulse = 50;							//设置CCR比较寄存器
	
	//初始化定时器输出单元部分
	TIM_OC3Init(TIM2, &TIM_OCInitStruct);
	
	TIM_Cmd(TIM2, ENABLE);			//使能TIM2，定时器开始运行
}


/**
 * @brief 调节LCD背光亮度
 * 
 * @param light_level 亮度占空比【范围0~1000】
 */
void LCD_intensity_control(uint16_t light_level)
{
	if(light_level > 0 && light_level < 1000)
	{
		TIM2->CCR3 = (uint32_t)light_level;
	}
}

