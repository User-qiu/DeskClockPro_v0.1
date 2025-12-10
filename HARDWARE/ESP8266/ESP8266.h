#ifndef _ESP8266_H_
#define _ESP8266_H_

#include "sys.h"

#define REV_WAIT 1
#define REV_ERROR 2
#define REV_OK 0


#define ESP8266_WIFI_INFO "AT+CWJAP=\"青青草原\",\"lsfmzhqzh309\"\r\n"
// #define ESP8266_WIFI_INFO "AT+CWJAP=\"iPhone.Q\",\"12345676\"\r\n"




//一次最多接收字节数
#define MAX_BYTE_RECEIVE 300
extern uint8_t ESP8266_Receive_Buffer[MAX_BYTE_RECEIVE];


void ESP8266_Init(void);
void ESP8266_Function_Init(void);



u8 ESP8266_WaitRecive(void);

uint8_t ESP8266_Send_Command(char *cmd, char *res, uint16_t timeout);
void ESP8266_Send_String(char *str);
void ESP8266_Clear(void);



#endif