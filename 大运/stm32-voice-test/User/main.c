#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Serial.h"
#include "Move.h"
#include "UpperCP.h"
#include "Voice.h"

void OLED_ShowData(void);
uint16_t time = 0;

int main(void)
{
		/*模块初始化*/
	OLED_Init();		//OLED初始化
	Key_Init();			//按键初始化
	Serial_Init();		//串口初始化
	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Apple);
	
	while(1)
	{
		UpperCP_RX();   	//蓝牙数据接收
		Move_Updata();      //移动数据更新
		OLED_ShowData();
	}
}

void OLED_ShowData(void)
{
	OLED_ShowNum(1, 1, cmd_RxPacket[0], 2);
	OLED_ShowNum(2, 1, cmd_RxPacket[1], 2);
}

