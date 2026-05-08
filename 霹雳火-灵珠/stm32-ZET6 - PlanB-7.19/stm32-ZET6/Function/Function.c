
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
	Timer6_Init(5000,7200);
	Ultrasonic_Init();
	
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
	while(1)
	{	
		switch(StateFlag)
		{
			case 0:	//小车自检
			{
				StateFlag = 1;
				break;
			}
			case 1:	//导航模式
			{
				UpperCP_RX();   	//上位机数据接收
				Move_Updata();      //移动数据更新
				break;
			}
			case 2:	//左边地上抓取
			{
				UpperCP_RX();
				
				break;
			}
			case 3:	//右边地上抓取
			{
				break;
			}
			case 4:	//左边树上抓取
			{
				break;
			}
			case 5:	//右边树上抓取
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
		once_flag = 0;
	}
	OLED_ShowNum(72,2,time++, 4, 16, 0);
		
	OLED_ShowFloat(0, 2, speed.real, 3, 16);
	OLED_ShowFloat(0, 4, angle_speed.real, 3, 16);
}

/****************************End*****************************/

