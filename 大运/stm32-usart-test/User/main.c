#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Serial.h"
#include "Move.h"
#include "UpperCP.h"
//#include "voice_JQ8X00.h"

void OLED_ShowData(void);

uint16_t time = 0;

int main(void)
{
	Serial3_SendByte(0xff);
	//	/*模块初始化*/
	OLED_Init();		//OLED初始化
	Key_Init();			//按键初始化
	Serial_Init();		//串口初始化
//	uint8_t a[]={0xaa, 0x07, 0x02, 0x00, 0x01, 0xb4};
//	UART3_SendCode(a, 6);
	OLED_ShowCHinese(0,0,6);
	OLED_ShowCHinese(16,0,0);//显示汉字
	OLED_ShowCHinese(32,0,1);
	OLED_ShowCHinese(48,0,2);
	OLED_ShowCHinese(64,0,3);
	OLED_ShowCHinese(80,0,4);
	OLED_ShowCHinese(96,0,5);
	OLED_ShowCHinese(112,0,6);
//	JQ8x00_RandomPathPlay(JQ8X00_FLASH, "\00001");

	
	
	while(1)
	{
		UpperCP_RX();   	//蓝牙数据接收
		Move_Updata();      //移动数据更新
		OLED_ShowData();
		
		
	}
}

void OLED_ShowData(void)
{
		OLED_ShowNum(56,2,time++, 4, 16, 0);
		
		OLED_ShowNum(0,2,Serial_RxPacket[0], 2, 16, 0);
		OLED_ShowNum(0,4,Serial_RxPacket[1], 2, 16, 0);
		OLED_ShowNum(0,6,Serial_RxPacket[2], 2, 16, 0);
		
		OLED_ShowFloat(32, 4, speed.real, 4, 16);
		OLED_ShowFloat(32, 6, angle_speed.real, 4, 16);
}

