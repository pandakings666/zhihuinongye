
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
#include "Arms.h"
#include "Ultrasonic.h"
#include "Fake_delay.h"

/************************* 宏定义 *************************/

/************************ 变量定义 ************************/

uint16_t time=0;	//OLED时间计数

uint16_t StateFlag=0;

FakeDelay_t FakeDelay;
/************************ 函数定义 ************************/


/*模块初始化*/
void System_Init(void)
{
	LED_Init();
	OLED_Init();		//OLED初始化
	Serial_Init();
	FakeDelay_Init();
	Timer6_Init(5000,7200);
	Timer8_Init();
	Ultrasonic_Init();	
	Touch_Init();
	
	#if 0		//超声波测试
	float Data = get_mm();
	Delay_ms(200);
	Serial5_Printf("mm = %f\r\n",Data);
	#endif
}

void UsrFunction(void)
{
//	DiffX4_Wheel_Speed_Model_Config(0,0);	//上电电机停止
	//状态机控制
	Emm_V5_Vel_Control(5,1,10,10,0);//抬升一下防蹭
//	OLED_ShowNum(0,0,1,1,12,1);
//	Delay_Init(&FakeDelay, 500);
//	while(Delay_Check(&FakeDelay) == 0);
	
	OLED_ShowNum(0,0,2,1,12,1);
	L_set_angle(0);	
//	Delay_Reset(&FakeDelay,1500);
//	while(Delay_Check(&FakeDelay) == 0);
	
	OLED_ShowNum(0,0,3,1,12,1);
	Emm_V5_Vel_Control(5,0,10,10,0);	//机械臂抬到最低
//	Delay_Reset(&FakeDelay,1500);
//	while(Delay_Check(&FakeDelay) == 0);
	
	Emm_V5_Vel_Control(5,0,0,0,0);
	while(1)
	{	
//		switch(StateFlag)
//		{
//			case 0:	//小车自检
//			{
//				Delay_ms(500);
//				L_Move_up(2);//抬升一下防蹭
//				Delay_ms(500);
//				L_set_angle(0);	
//				Delay_ms(1500);
//				Emm_V5_Vel_Control(5,0,10,10,0);	//机械臂抬到最低
//				StateFlag = 1;
//				break;
//			}
//			case 1:	//导航模式
//			{
//				UpperCP_RX();   	//上位机数据接收
//				Move_Updata();      //移动数据更新
//				break;
//			}
//			case 2:	//地上抓取
//			{
//				UpperCP_RX();
//				
//				break;
//			}
//			case 3:	//树上抓取
//			{
//				break;
//			}
//			default:
//				break;
//		}//switch
		
	}//while
}

/*** OLED刷新函数 ****/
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
		
	OLED_ShowFloat(0, 2, speed.real, 3, 16);
	OLED_ShowFloat(0, 4, angle_speed.real, 3, 16);
}

/****************************End*****************************/

