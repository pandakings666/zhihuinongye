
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
//	motor_to_angle_control(2,20,50,50);
//	Emm_V5_Pos_Control(2,  1, 50, 50, 3200 * (20 / 360.0f), 0, 0);
//	Delay_ms(1000);
//	motor_to_angle_control(2,-20,50,50);
//	Emm_V5_Pos_Control(2,  1, 50, 50, 3200 * (-20 / 360.0f), 0, 0);
//	Delay_ms(1000);
	GetPulse(25,25,0);
	moveServo(0, Pulse0_Tar, 1000);
	moveServo(1, Pulse1_Tar, 1000);
	moveServo(2, Pulse2_Tar, 1000);
	moveServo(3, Pulse3_Tar, 1000);
	ZhuaZi_open();
	Delay_ms(1000);
	GetPulse(25,10,-90);
	moveServo(0, Pulse0_Tar, 2000);
	moveServo(1, Pulse1_Tar, 2000);
	moveServo(2, Pulse2_Tar, 2000);
	moveServo(3, Pulse3_Tar, 2000);
	Delay_ms(2000);
	GetPulse(32,10,-90);
	moveServo(0, Pulse0_Tar, 500);
	moveServo(1, Pulse1_Tar, 500);
	moveServo(2, Pulse2_Tar, 500);
	moveServo(3, Pulse3_Tar, 500);
	Delay_ms(500);
	ZhuaZi_close();
	Delay_ms(500);
	GetPulse(25,10,-90);
	moveServo(0, Pulse0_Tar, 500);
	moveServo(1, Pulse1_Tar, 500);
	moveServo(2, Pulse2_Tar, 500);
	moveServo(3, Pulse3_Tar, 500);
	Delay_ms(500);
	GetPulse(25,25,0);
	moveServo(0, Pulse0_Tar, 2000);
	moveServo(1, Pulse1_Tar, 2000);
	moveServo(2, Pulse2_Tar, 2000);
	moveServo(3, Pulse3_Tar, 2000);
	Delay_ms(2000);
	ZhuaZi_open();
	Delay_ms(500);
	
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

