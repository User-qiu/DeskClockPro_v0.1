#ifndef _MY_RTC_H_
#define _MY_RTC_H_

#include "stm32f4xx_rcc.h"
#include "stm32f4xx_rtc.h"
#include "stm32f4xx_pwr.h"

void My_Time_Init(void);
void RTC_Config(void);


// #define SNTP_SERVICES "AT+CIPSNTPCFG=1,8 \"time1.cloud.tencent.com\"\r\n"


#endif

