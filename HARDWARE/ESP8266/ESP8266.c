#include "sys.h"
#include "delay.h"
#include <stdio.h>
#include <string.h>
#include "stm32f4xx_gpio.h"
#include "ESP8266.h"



//接收缓冲区
uint8_t ESP8266_Receive_Buffer[MAX_BYTE_RECEIVE];


static uint16_t Byte_Count_before = 0;  //计数上次接收到的字节数  
static uint16_t Byte_Count = 0;         //计数接收到的字节数         


/**
 * @brief 清空缓冲区
 * 
 */
void ESP8266_Clear(void)
{
    memset(ESP8266_Receive_Buffer, 0, MAX_BYTE_RECEIVE);
    Byte_Count = 0;
}



void USART3_IRQHandler(void)                	                //串口3中断服务程序
{
	u8 Receive_Byte;
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)           //接收中断
	{        
        
        if(Byte_Count >= MAX_BYTE_RECEIVE)                          //防止越界
        {
            Byte_Count = 0;
        }

		Receive_Byte = USART3->DR;	//读取接收到的数据
        ESP8266_Receive_Buffer[Byte_Count++] = Receive_Byte;        //存入缓冲区

		USART1->DR = Receive_Byte;									/*调试用*/
        

        USART_ClearITPendingBit(USART3, USART_IT_RXNE);             //已经处理就清除标志位 
	} 
} 



/**
 * @brief 串口发送一个字符串
 * 
 * @param str 字符串
 */
void ESP8266_Send_String(char *str)
{
    uint8_t count = strlen(str);      //获取字符长度
    while(count--)
    {
        while((USART3->SR&0x40)==0);        //等待发送完成
        USART3->DR = (u8)(*str++);          //发送字节
    }        
}

/**
 * @brief 等待发送完成
 * 
 * @return u8 是否发送完成
 */
u8 ESP8266_WaitRecive(void)
{
	if(Byte_Count == 0) 							//如果发送命令数据长度为0
		return REV_WAIT;							//REV_WAIT=1
        
	if(Byte_Count == Byte_Count_before)				//判断上一次命令数据长度和这一次相等，长度赋值为USART3_IRQHandler 串口中断函数中	ESP8266_Receive_Buffer[Byte_Count++] = USART3->DR; 语句在 Byte_Count++ ,自增中完成赋值
	{
		Byte_Count = 0;							    //将 Byte_Count 置为0	
		return REV_OK;								//REV_OK = 0
	}		
	Byte_Count_before = Byte_Count;					//一般使用该函数，都是使用 while 循环语句，第一次收到的命令数据长度，赋值给 Byte_Count_before,再一次进入该函数，再进行上个 if判断
	return REV_WAIT;								//返回 1 ，表示循环继续
}

/**
 * @brief ESP8266发送命令
 * 
 * @param cmd 
 * @param res 
 * @param timeout 
 * @return uint8_t 
 */
uint8_t ESP8266_Send_Command(char *cmd, char *res, uint16_t timeout)
{

	ESP8266_Clear();									//清空ESP8266串口缓存	

	//发送指令
    ESP8266_Send_String(cmd);

	//检查回复
    while(timeout--)
	{
		if(ESP8266_WaitRecive() == REV_OK)							//发送是否完成  
		{
			if(strstr((const char *)ESP8266_Receive_Buffer, res) != NULL)		//检索到关键词（根据 AT 指令手册可以查询到 输入不同命令，所返回不同的值）
			{
				// printf("command is success, receive is : %s\r\n",ESP8266_Receive_Buffer);				/*用于调试*/
				// ESP8266_Clear();									//清空ESP8266串口缓存
				return REV_OK;
			}
		}
		delay_ms(10);
	}
	// printf("ESP8266_Send_Command is Time out,ESP8266_Receive_Buffer : %s\r\n",ESP8266_Receive_Buffer);	/*用于调试*/
	return REV_ERROR;
}

/**
 * @brief 重置ESP8266-RST
 * 
 */
void ESP8266_RST(void)
{
	GPIO_WriteBit(GPIOC,GPIO_Pin_1,Bit_RESET);
	delay_ms(500);
	GPIO_WriteBit(GPIOC,GPIO_Pin_1,Bit_SET);
	delay_ms(2500);
}

/**
 * @brief ESP8266功能初始化
 * 
 */
void ESP8266_Function_Init(void)
{
	printf("ESP8266_Function_Init\r\n");

	ESP8266_RST();
	// delay_ms(2500);
	// while(ESP8266_Send_Command("AT+RST\r\n", "ready", 5000))			//重启
	// printf("ESP8266 is ready\r\n");
	delay_ms(10000);

   	printf("AT\r\n");
	while(ESP8266_Send_Command("AT\r\n", "OK", 500))			//AT 指令测试 模块是否正常
	delay_ms(1000);
	

	printf("CWMODE\r\n");
	while(ESP8266_Send_Command("AT+CWMODE=1\r\n", "OK", 500))	//设置成 STA 模式
	delay_ms(1000);


	printf("AT+CWDHCP\r\n");								//串口调试打印相关信息						
	while(ESP8266_Send_Command("AT+CWDHCP=1,1\r\n", "OK", 500))	//STA 运行 DHCPC，使得运行 DHCPC  设备具有上网的能力，后面一个 1 ，代表设置成 STA,前面一个 1 代表开启 DHCP，DHCP 是自动给内网机器分配 IP 地址的协议！
	delay_ms(1000);
	
	
	printf("CWJAP(WIFI connect)\r\n");																					
	while(ESP8266_Send_Command(ESP8266_WIFI_INFO, "OK", 1500))   //设定wifi账号和密码
	delay_ms(1000);


	printf("AT+CIPSTATUS\r\n");
	while(ESP8266_Send_Command("AT+CIPSTATUS\r\n\r", "2", 5000))			//AT 检测网络状态
	delay_ms(1000);
	
	printf("ESP8266_Function_Init OK\r\n"); 
}



/**
 * @brief ESP8266初始化
 * @attention 使用USART3 波特率115200
 */
void ESP8266_Init(void)
{
    //GPIO端口设置
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE); //使能GPIOB时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); //使能GPIOC时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);//使能USART3时钟
 
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource10,GPIO_AF_USART3); //GPIOB10复用为USART3
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource11,GPIO_AF_USART3); //GPIOB11复用为USART3
	
	//USART3端口配置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOB10与GPIOB11
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
	GPIO_Init(GPIOB,&GPIO_InitStructure); //初始化PA10，PA11

	//ESP8266 RST引脚 GPIOC1
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
	GPIO_Init(GPIOC,&GPIO_InitStructure);

   //USART3 初始化设置
	USART_InitStructure.USART_BaudRate = 115200;//波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	USART_Init(USART3, &USART_InitStructure); //初始化串口3
	
	USART_Cmd(USART3, ENABLE);  //使能串口3
	
	//USART_ClearFlag(USART3, USART_FLAG_TC);
	
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启相关中断

	//USART3 NVIC 配置
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;//串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =3;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
}
