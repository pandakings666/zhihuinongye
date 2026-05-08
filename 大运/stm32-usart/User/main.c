#include "stm32f10x.h"                  // Device header
#include <math.h>
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Serial.h"
#include "Move.h"
#include "UpperCP.h"
#include "MPU6050.h"
#include "Bujin.h"

int main(void)
{
	//	/*模块初始化*/
	OLED_Init();		//OLED初始化
	Key_Init();			//按键初始化
	Serial_Init();		//串口初始化

	uint16_t time = 0;
	
	OLED_ShowString(2, 6, ".");
	OLED_ShowString(3, 6, ".");

	while(1)
	{
		UpperCP_RX();   	//蓝牙数据接收
		Move_Updata();      //移动数据更新
		
		OLED_ShowNum(1,7,time++, 4);
		
		OLED_ShowNum(1,1,Serial_RxPacket[0], 2);
		OLED_ShowNum(2,1,Serial_RxPacket[1], 2);
		OLED_ShowNum(3,1,Serial_RxPacket[2], 2);
		
		OLED_ShowSignedNum(2,4,speed.real, 1);
		OLED_ShowSignedNum(3,4,angle_speed.real, 1);
		
		OLED_ShowNum(2,7,speed.real*1000, 3);
		OLED_ShowNum(3,7,angle_speed.real*1000, 3);
	}
}

