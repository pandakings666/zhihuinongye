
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
	Delay_ms(500);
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
	
	Delay_Init(&FakeDelay, 1500);
	while(Delay_Check(&FakeDelay) == 0);
	
	
	while(1)
	{	
		switch(StateFlag)
		{
			case 0:	//小车自检
			{
				L_Move_up(1);//抬升一下防蹭
				Delay_Reset(&FakeDelay,2000);
				while(Delay_Check(&FakeDelay) == 0);
				
				L_set_angle(0);//旋转机械臂
				Delay_Reset(&FakeDelay,1500);
				while(Delay_Check(&FakeDelay) == 0);
				
				Emm_V5_Vel_Control(5,0,10,10,0);//机械臂抬到最低
				Delay_Reset(&FakeDelay,1500);
				while(Delay_Check(&FakeDelay) == 0);
				
				LX_now_pos = 0;
				LY_now_pos = 0;

				StateFlag = 1;
				break;
			}
			case 1:	//导航模式
			{
				UpperCP_RX();   	//上位机数据接收
				Move_Updata();      //移动数据更新
				OLED_ShowData();
				break;
			}
			case 2:	//地上抓取
			{
				UpperCP_RX();
				float Data = get_mm();
				OLED_ShowFloat(0,1,Data,5,16);
				break;
			}
			case 3:	//树上抓取
			{
				break;
			}
			default:
				break;
		}//switch
		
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
		
		OLED_ShowString(0,2,"Distance:",16);
		OLED_ShowString(0,4,"X:",16);
		OLED_ShowString(56,4,"Y:",16);

		once_flag = 0;
	}
	float Data = get_mm();
	
	OLED_ShowFloat(72,2,Data,5,16);
	OLED_ShowFloat(16,4,LX_now_pos,3,16);
	OLED_ShowFloat(72,4,LY_now_pos,3,16);
}

/****************************End*****************************/

