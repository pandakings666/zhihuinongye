#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Serial.h"
#include "Timer.h"
#include "Move.h"
#include "UpperCP.h"
#include "Voice.h"
#include "Servo.h"
#include "MyServo.h"

void OLED_ShowData(void);
uint16_t time = 0;

int main(void)
{
	/*模块初始化*/
	LED_Init();
//	OLED_Init();		//OLED初始化
	Serial_Init();
	Timer_Init();
		
//	moveServo(0, 1000, 2400);
//	moveServo(1, 1500, 2400);
//	moveServo(2, 1800, 2400);
//	moveServo(3, 1790, 2400);
//	moveServo(15,500 , 2000);
	DiffX4_Wheel_Speed_Model_Config(0,0);	//上电电机停止
	while(1)
	{
		UpperCP_RX();   	//上位机数据接收
		Move_Updata();      //移动数据更新
//		OLED_ShowData();
	}
}

void OLED_ShowData(void)
{
	static uint8_t once_flag = 1;
	if(once_flag)
	{
		OLED_ShowCHinese(0,0,6);
		OLED_ShowCHinese(16,0,0);//显示汉字
		OLED_ShowCHinese(32,0,1);
		OLED_ShowCHinese(48,0,2);
		OLED_ShowCHinese(64,0,3);
		OLED_ShowCHinese(80,0,4);
		OLED_ShowCHinese(96,0,5);
		OLED_ShowCHinese(112,0,6);
		once_flag = 0;
	}
	OLED_ShowNum(72,2,time++, 4, 16, 0);

	OLED_ShowNum(0,6,cmd_RxPacket[0], 2, 16, 0);
	OLED_ShowNum(24,6,cmd_RxPacket[1], 2, 16, 0);
	OLED_ShowNum(48,6,cmd_RxPacket[2], 2, 16, 0);
	OLED_ShowNum(72,6,cmd_RxPacket[3], 2, 16, 0);
	OLED_ShowNum(96,6,cmd_RxPacket[4], 2, 16, 0);

	OLED_ShowFloat(0, 2, speed.real, 3, 16);
	OLED_ShowFloat(0, 4, angle_speed.real, 3, 16);
}

