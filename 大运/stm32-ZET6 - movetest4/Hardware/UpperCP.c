#include "UpperCP.h"
#include "Delay.h"
#include "Serial.h"
#include "Move.h"
#include "Voice.h"
#include "Servo.h"
#include "QR.h"
#include "MyServo.h"
#include "Timer.h"
#include <math.h>

/*********************************************************************************
 *	cmd_RxPacket[0]:
 *	0x01:Speed;
 *	0x02:AngleSpeed;
 *	0x03:Voice
 *	0x04:Servo
 *	0x05:QR
 *	0x06:ZhuaZi
 *
 **********************************************************************************/

static uint8_t Timer_Count = 0;
float A1;
float A2;
float B1;
float B2;
float C1;
float C2;
float D1;
float D2;

void UpperCP_RX(void)
{ 
	switch(cmd_RxPacket[0]){
		case 0x01:	//速度
		{
			cmd_RxPacket[0] = 0x00;//只执行一次则加上此句
			if(cmd_RxPacket[1] == 0x01)//方向为正
			{
			  speed.tar = cmd_RxPacket[2];
			  speed.diff = (speed.tar - speed.real)/8;
			}
			if(cmd_RxPacket[1] == 0x00)//方向为负
			{
			speed.tar = -cmd_RxPacket[2];
			speed.diff = (speed.tar - speed.real)/8;
			}
			break;
		}
		case 0x02:	//角速度
		{
			cmd_RxPacket[0] = 0x00;
			if(cmd_RxPacket[1] == 0x01)//右转
			{
			angle_speed.tar = cmd_RxPacket[2];
			angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
			}
			if(cmd_RxPacket[1] == 0x00)//左转
			{
			angle_speed.tar = -cmd_RxPacket[2];
			angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
			}
			break;
		}
		case 0x03:	//语音播报
		{
			cmd_RxPacket[0] = 0x00;
			switch(cmd_RxPacket[1]){
				case 0x01:{
					if(cmd_RxPacket[2] == 0x01)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Apple);
					break;
				}
				case 0x02:{
					if(cmd_RxPacket[2] == 0x02)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Pear);
					break;
				}
				case 0x03:{
					if(cmd_RxPacket[2] == 0x03)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Pumpkin);
					break;
				}
				case 0x04:{
					if(cmd_RxPacket[2] == 0x04)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Pepper);
					break;
				}
				case 0x05:{
					if(cmd_RxPacket[2] == 0x05)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Tomato);
					break;
				}
				case 0x06:{
					if(cmd_RxPacket[2] == 0x06)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, Eggplant);
					break;
				}
				case 0x07:{
					if(cmd_RxPacket[2] == 0x07)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, team_infor);
					break;
				}
				case 0x08:{
					if(cmd_RxPacket[2] == 0x08)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num1);
					break;
				}case 0x09:{
					if(cmd_RxPacket[2] == 0x09)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num2);
					break;
				}
				case 0x10:{
					if(cmd_RxPacket[2] == 0x10)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num3);
					break;
				}
				case 0x11:{
					if(cmd_RxPacket[2] == 0x11)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num4);
					break;
				}
				case 0x12:{
					if(cmd_RxPacket[2] == 0x12)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num5);
					break;
				}
				case 0x13:{
					if(cmd_RxPacket[2] == 0x13)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num6);
					break;
				}
				case 0x14:{
					if(cmd_RxPacket[2] == 0x14)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num7);
					break;
				}
				case 0x15:{
					if(cmd_RxPacket[2] == 0x15)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num8);
					break;
				}
				case 0x16:{
					if(cmd_RxPacket[2] == 0x16)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num9);
					break;
				}
				case 0x17:{
					if(cmd_RxPacket[2] == 0x17)	JQ8x00_RandomPathPlay(JQ8X00_FLASH, num10);
					break;
				}
			}
			Serial5_SendByte(0xAA);	//发送
			break;
		}
		case 0x04:	//机械臂
		{
			static FlagStatus OnceFlag = 1;
			uint8_t T;
			if(OnceFlag == 1)
			{
				T = 12;
				GetPulse(cmd_RxPacket[1],cmd_RxPacket[2], cmd_RxPacket[3], cmd_RxPacket[4]);
				OnceFlag = 0;
				A1 =  3.0*(Pulse1_Tar - Pulse1_Real)/T/T;
				A2 = -2.0*(Pulse1_Tar - Pulse1_Real)/T/T/T;
				B1 =  3.0*(Pulse2_Tar - Pulse2_Real)/T/T;
				B2 = -2.0*(Pulse2_Tar - Pulse2_Real)/T/T/T;
				C1 =  3.0*(Pulse3_Tar - Pulse3_Real)/T/T;
				C2 = -2.0*(Pulse3_Tar - Pulse3_Real)/T/T/T;
				D1 =  3.0*(Pulse0_Tar - Pulse0_Real)/T/T;
				D2 = -2.0*(Pulse0_Tar - Pulse0_Real)/T/T/T;
				
				TIM_Cmd(TIM2, ENABLE);
			}
			if(Timer_Flag == 1)
			{
				Timer_Count++;
				uint16_t T2 = Timer_Count*Timer_Count;
				uint16_t T3 = Timer_Count*Timer_Count*Timer_Count;
				moveServo(0, (uint16_t)(Pulse0_Real + D1*T2 + D2*T3), 200);//运动时间为200*Timer_Count
 				moveServo(1, (uint16_t)(Pulse1_Real + A1*T2 + A2*T3), 200);
				moveServo(2, (uint16_t)(Pulse2_Real + B1*T2 + B2*T3), 200);
				moveServo(3, (uint16_t)(Pulse3_Real + C1*T2 + C2*T3), 200);
				Timer_Flag = 0;
			}
			if(Timer_Count == T)
			{
				TIM_Cmd(TIM2, DISABLE);
				Pulse0_Real = Pulse0_Tar;
				Pulse1_Real = Pulse1_Tar;
				Pulse2_Real = Pulse2_Tar;
				Pulse3_Real = Pulse3_Tar;
				cmd_RxPacket[0] = 0x00;		//!!!只有cmd_RxPacket[0] = 0x00时上位机才可以发下一个指令
				Timer_Count = 0;
				OnceFlag = 1;
			}
			break;
		}
		case 0x05:	//二维码
		{
			cmd_RxPacket[0] = 0x00;	//只执行一次
			if(cmd_RxPacket[1] == 0x01 && cmd_RxPacket[2] == 0x01)
			{
				QR_Star();
				Delay_ms(800);//扫描时间+接收时间
				if(Serial4_GetRxFlag() == 1)	//接收成功，关闭QR，发送二维码信息
				{
					QR_Stop();
//					Delay_ms(100);
					Serial5_SendArray(Serial4_RxPacket, Serial4_RxPacketLen);
					
				}else							//接收失败，关闭QR，发送失败信息
				{
					QR_Stop();
//					Delay_ms(100);
					Serial5_SendByte(0xDD);
				}
			}
			break;
		}
		case 0x06:	//爪子
		{
			cmd_RxPacket[0] = 0x00;	//只执行一次
			if(cmd_RxPacket[1] == 0x00 && cmd_RxPacket[2] == 0x00)
			{
				ZhuaZi_close();
			}
			if(cmd_RxPacket[1] == 0x01 && cmd_RxPacket[2] == 0x01)
			{
				ZhuaZi_open();
			}
			break;
		}
		default: break;
	}
}



