#include "my_gui.h"
#include "delay.h"
#include "lcd.h"
#include "SPI.h"
#include "picture.h"

void my_gui_ShowPicture(u16 sx, u16 sy, u16 ex, u16 ey, const uint8_t *pic)
{
	u16 i,j;			
	u16 width=ex-sx+1; 		//得到填充的宽度
	u16 height=ey-sy+1;		//高度
	LCD_SetWindows(sx,sy,ex,ey);//设置显示窗口

	uint32_t p = 0;
	for(i=0;i<height;i++)
	{
		for(j=0;j<width;j++)
		{
			Lcd_WriteData_16Bit(((pic[p]<<8) | pic[p+1]));	//写入数据
			p+=2; 	 
		}

	}
	LCD_SetWindows(0,0,lcddev.width-1,lcddev.height-1);//恢复窗口设置为全屏
}

/**
 * @brief 多字节发送
 * 
 * @param sx 起始x坐标
 * @param sy 起始y坐标
 * @param ex 终点x坐标
 * @param ey 终点y坐标
 * @param pic 缓冲区指针 (const uint8_t*)
 */
void my_gui_ShowPicture_2(u16 sx, u16 sy, u16 ex, u16 ey, const uint8_t *pic)
{			
	u16 width=ex-sx+1; 			//得到填充的宽度
	u16 height=ey-sy+1;			//高度
	LCD_SetWindows(sx,sy,ex,ey);//设置显示窗口


	#if IS_DMA_SPI1 == 0

	Lcd_WriteData_MultiBit(pic, width * height * 2);
	

	#else			//使用DMA+SPI1


	//DMA最多只能一次性传输65535(uint16_t)
	// Lcd_WriteData_MultiBit(pic, width * height * 2);


	int EachTimeDataSize = 60000;											//每次传输字节的大小，注意不能超过65535			
	uint16_t count = (width * height * 2) / EachTimeDataSize;				//传输的总字节数计数
	uint16_t count_remaining = (width * height * 2) % EachTimeDataSize;		//最后一次需要传输的字节数
	while(1)
	{
		if(count <= 0)
		{
			break;
		}

		Lcd_WriteData_MultiBit(pic, EachTimeDataSize);

		count --;															//计次减一
		pic += EachTimeDataSize;											//指针偏移

	}

	//处理最后一次传输
	if(count_remaining > 0)
	{
		Lcd_WriteData_MultiBit(pic, count_remaining);
	}

	#endif			// IS_DMA_SPI1

	LCD_SetWindows(0,0,lcddev.width-1,lcddev.height-1);//恢复窗口设置为全屏
}

void test1(void)
{
	//有存在图片才使用此测试函数
	#if PIC_SELECT
	// my_gui_ShowPicture(0,0,240,320,gImage_Pic1);
    my_gui_ShowPicture_2(0,0,240,320,gImage_Pic2);
	#endif
}

