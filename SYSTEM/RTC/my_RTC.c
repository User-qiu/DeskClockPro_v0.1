#include "sys.h"

#include "my_RTC.h"
#include "delay.h"

#include <string.h>
#include <stdio.h>

#include "ESP8266.h"


#define RTC_SET_OK 0
#define RTC_SET_ERROR 1

typedef u8 RTC_SETTING_STATE;

// RTC时间结构体
typedef struct {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t weekday;  // 0=Sunday, 1=Monday, ..., 6=Saturday
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
} RTC_DateTime_t;

// 月份名称到数字的映射
const char *month_names[] = {
    "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

// 星期名称到数字的映射
const char *weekday_names[] = {
    "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
};



/**
 * @brief 解析NTP时间字符串
 * @param time_str 时间字符串，格式: "Sun Dec 07 20:53:13 2025"
 * @param datetime 输出的时间结构体
 * @return 0:成功, -1:失败
 */
int8_t parse_NTP_time(const char *time_str, RTC_DateTime_t *datetime) {
    if (time_str == NULL || datetime == NULL) {
        return -1;
    }
    
    char weekday[4], month[4];
    uint16_t day, year;
    uint8_t hour, minute, second;
    
    // 解析格式: "Sun Dec 07 20:53:13 2025"
    if (sscanf(time_str, "%3s %3s %2hu %2hhu:%2hhu:%2hhu %4hu", 
               weekday, month, &day, 
               &hour, &minute, &second, &year) != 7) {
        return -1;
    }
    
    // 转换星期几
    datetime->weekday = 0;
    for (int i = 0; i < 7; i++) {
        if (strncmp(weekday, weekday_names[i], 3) == 0) {
            datetime->weekday = i;
            break;
        }
    }
    
    // 转换月份
    datetime->month = 1;  // 默认1月
    for (int i = 0; i < 12; i++) {
        if (strncmp(month, month_names[i], 3) == 0) {
            datetime->month = i + 1;  // 1-12
            break;
        }
    }
    
    // 填充其他字段
    datetime->day = day;
    datetime->year = year;
    datetime->hour = hour;
    datetime->minute = minute;
    datetime->second = second;
    
    return 0;
}


/**
 * @brief 根据日期计算星期几（Zeller公式）
 * @param year 年（完整年份，如2025）
 * @param month 月（1-12）
 * @param day 日（1-31）
 * @return 星期几：0=周日，1=周一，...，6=周六
 */
uint8_t calculate_weekday(uint16_t year, uint8_t month, uint8_t day) {
    if (month < 3) {
        month += 12;
        year--;
    }
    
    uint16_t century = year / 100;
    uint16_t year_in_century = year % 100;
    
    // Zeller公式
    uint16_t h = (day + (13 * (month + 1)) / 5 + year_in_century + 
                  year_in_century / 4 + century / 4 + 5 * century) % 7;
    
    // 转换为0=周日，1=周一，...，6=周六
    return (h + 5) % 7;
}


/**
 * @brief 简化版解析函数（只解析日期时间，不计算星期）
 * @param time_str 时间字符串
 * @param date 输出日期结构体 (RTC_DateTypeDef)
 * @param time 输出时间结构体 (RTC_TimeTypeDef)
 * @return 状态
 */
RTC_SETTING_STATE parse_NTP_time_simple(const char *time_str, 
                                        RTC_DateTypeDef *date, 
                                        RTC_TimeTypeDef *time) {
    char month[4];
    uint16_t year;
    
    // 解析字符串
    if (sscanf(time_str, "%*3s %3s %2hhu %2hhu:%2hhu:%2hhu %4hu", 
               month, &date->RTC_Date, &time->RTC_Hours, 
               &time->RTC_Minutes, &time->RTC_Seconds, &year) != 6) {
        return RTC_SET_ERROR;
    }
    
    // 月份转换
    if (strncmp(month, "Jan", 3) == 0) date->RTC_Month = 1;
    else if (strncmp(month, "Feb", 3) == 0) date->RTC_Month = 2;
    else if (strncmp(month, "Mar", 3) == 0) date->RTC_Month = 3;
    else if (strncmp(month, "Apr", 3) == 0) date->RTC_Month = 4;
    else if (strncmp(month, "May", 3) == 0) date->RTC_Month = 5;
    else if (strncmp(month, "Jun", 3) == 0) date->RTC_Month = 6;
    else if (strncmp(month, "Jul", 3) == 0) date->RTC_Month = 7;
    else if (strncmp(month, "Aug", 3) == 0) date->RTC_Month = 8;
    else if (strncmp(month, "Sep", 3) == 0) date->RTC_Month = 9;
    else if (strncmp(month, "Oct", 3) == 0) date->RTC_Month = 10;
    else if (strncmp(month, "Nov", 3) == 0) date->RTC_Month = 11;
    else if (strncmp(month, "Dec", 3) == 0) date->RTC_Month = 12;
    else return RTC_SET_ERROR;
    
    // 年份转换（RTC通常需要减去2000）
    date->RTC_Year = year - 2000;  // RTC年份从2000开始
    // date->WeekDay = RTC_WEEKDAY_MONDAY;  // 这里需要根据日期计算，或者忽略
    
    return RTC_SET_OK;
}


// 从串口接收并设置RTC
void process_NTP_time(const char *response) {
    RTC_DateTypeDef date = {0};
    RTC_TimeTypeDef time = {0};
    RTC_DateTypeDef read_date = {0};
    RTC_TimeTypeDef read_time = {0};
    
    // 查找时间字符串
    char *time_ptr = strstr(response, "+CIPSNTPTIME:");
    if (time_ptr == NULL) return;
    
    time_ptr += 13;  // 跳过"+CIPSNTPTIME:"
    
    // 解析时间
    if (parse_NTP_time_simple(time_ptr, &date, &time) == RTC_SET_OK) 
    {
        // 使能备份寄存器访问
        PWR_BackupAccessCmd(ENABLE);
        RTC_WriteProtectionCmd(DISABLE);
        
        // 设置RTC
        RTC_SetTime(RTC_Format_BIN, &time);
        RTC_SetDate(RTC_Format_BIN, &date);
        
        // 立即读取验证
        RTC_GetTime(RTC_Format_BIN, &read_time);
        RTC_GetDate(RTC_Format_BIN, &read_date);
        
        //开启备份区保护
        RTC_WriteProtectionCmd(ENABLE);
        PWR_BackupAccessCmd(DISABLE);
        
        // 验证设置是否成功
        if(read_time.RTC_Hours == time.RTC_Hours && 
           read_time.RTC_Minutes == time.RTC_Minutes &&
           read_date.RTC_Year == date.RTC_Year &&
           read_date.RTC_Month == date.RTC_Month)
        {
            printf("RTC设置成功: %04u-%02u-%02u %02u:%02u:%02u\r\n",
                   read_date.RTC_Year + 2000, read_date.RTC_Month, read_date.RTC_Date,
                   read_time.RTC_Hours, read_time.RTC_Minutes, read_time.RTC_Seconds);
        }
        else
        {
            printf("RTC设置失败! 期望:%02u:%02u 实际:%02u:%02u\r\n",
                   time.RTC_Hours, time.RTC_Minutes,
                   read_time.RTC_Hours, read_time.RTC_Minutes);
        }
    }
}

/**
 * @brief 使用sntp协议获取网络时间
 * 
 */
void My_Time_Init(void)
{

    printf("wait for MyTime_Init\r\n");
    delay_ms(4000);

    RTC_TimeTypeDef myRTC_time;
    RTC_DateTypeDef myRTC_date;

    printf("My_Time_Init start:---\r\n");

    // ESP8266_Send_Command(SNTP_SERVICES,"OK",500);                        //设置时间地域
    ESP8266_Send_Command("AT+CIPSNTPCFG=1,8\r\n","OK",500);                        //设置时间地域
    
    delay_ms(4000);                                                         /*此处的延时必须添加，否则获取的时间错误*/

    ESP8266_Send_Command("AT+CIPSNTPTIME?\r\n","+CIPSNTPTIME:",5000);               //获取时间
    process_NTP_time(ESP8266_Receive_Buffer);                                   //缓读取冲区并写入RTC

    RTC_GetTime(RTC_Format_BIN, &myRTC_time);
    RTC_GetDate(RTC_Format_BIN, &myRTC_date);



    // printf("RTC读取成功: %04u-%02u-%02u %02u:%02u:%02u\r\n",
    //     myRTC_date.RTC_Year + 2000, myRTC_date.RTC_Month, myRTC_date.RTC_Date,
    //     myRTC_time.RTC_Hours, myRTC_time.RTC_Minutes, myRTC_time.RTC_Seconds);

    printf("My_Time_Init end:---\r\n");
}


/**
 * @brief 初始化RTC
 * 
 */
void RTC_Config(void)
{
    RTC_InitTypeDef RTC_InitStructure;
    RTC_TimeTypeDef RTC_TimeStructure;
    RTC_DateTypeDef RTC_DateStructure;


    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
    PWR_BackupAccessCmd(ENABLE);                                //使能备份寄存器操作
    
    RCC_LSICmd(ENABLE);                                         //使用LSI时钟
    while(RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET);
    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
    RCC_RTCCLKCmd(ENABLE);
    RTC_WaitForSynchro();
    
    if(RTC_ReadBackupRegister(RTC_BKP_DR0) != 0x9527)           //一个变量，看看RTC初始化没
    {
    
        RTC_WriteProtectionCmd(DISABLE);                        //关闭写保护
    
        RTC_EnterInitMode();
        RTC_InitStructure.RTC_HourFormat = RTC_HourFormat_24;
        RTC_InitStructure.RTC_AsynchPrediv = 0x7D-1;
        RTC_InitStructure.RTC_SynchPrediv = 0xFF-1;
        RTC_Init(&RTC_InitStructure);
    
        RTC_TimeStructure.RTC_Seconds = 0x00;
        RTC_TimeStructure.RTC_Minutes = 0x00;
        RTC_TimeStructure.RTC_Hours = 0x00;
        RTC_TimeStructure.RTC_H12 = RTC_H12_AM;
        RTC_SetTime(RTC_Format_BIN,&RTC_TimeStructure);
    
        RTC_DateStructure.RTC_Date = 1;
        RTC_DateStructure.RTC_Month = 1;
        RTC_DateStructure.RTC_WeekDay= RTC_Weekday_Thursday;
        RTC_DateStructure.RTC_Year = 1;
        RTC_SetDate(RTC_Format_BIN,&RTC_DateStructure);
    
        RTC_ExitInitMode();
        RTC_WriteBackupRegister(RTC_BKP_DR0,0X9527);
        RTC_WriteProtectionCmd(ENABLE);
        RTC_WriteBackupRegister(RTC_BKP_DR0,0x9527);  //初始化完成，设置标志
    }
    PWR_BackupAccessCmd(DISABLE);
}
