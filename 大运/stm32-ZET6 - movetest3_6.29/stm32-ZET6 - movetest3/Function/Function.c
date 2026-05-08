
/************************* 头文件 *************************/
#include "Function.h"
#include "LED.h"
#include "OLED.h"
#include "Serial.h"
#include "Timer.h"
#include "Move.h"
#include "UpperCP.h"
#include "Voice.h"
#include "Servo.h"
#include "Bujin.h"
#include "MyServo.h"

/************************* 宏定义 *************************/

/************************ 变量定义 ************************/
uint16_t time=0;

/************************ 函数定义 ************************/


/*模块初始化*/
void System_Init(void)
{
	LED_Init();
//	OLED_Init();		//OLED初始化
	Serial_Init();
	Timer2_Init(5000,7200);
}

void UsrFunction(void)
{
	Serial5_SendByte(1);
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
	OLED_ShowNum(72,2,time++, 4, 16, 0);
	
	OLED_ShowNum(0,6,cmd_RxPacket[0], 2, 16, 0);
	OLED_ShowNum(24,6,cmd_RxPacket[1], 2, 16, 0);
	OLED_ShowNum(48,6,cmd_RxPacket[2], 2, 16, 0);
	OLED_ShowNum(72,6,cmd_RxPacket[3], 2, 16, 0);
	OLED_ShowNum(96,6,cmd_RxPacket[4], 2, 16, 0);
	
	OLED_ShowFloat(0, 2, speed.real, 3, 16);
	OLED_ShowFloat(0, 4, angle_speed.real, 3, 16);
}

/****************************End*****************************/

