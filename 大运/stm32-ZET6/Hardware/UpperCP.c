#include "UpperCP.h"
#include "Delay.h"
#include "Serial.h"
#include "Move.h"
#include "Voice.h"
#include "Servo.h"
#include "QR.h"
#include "MyServo.h"
#include <math.h>

/*********************************************************************************
 *	cmd_RxPacket[0]:
 *	0x01:Speed;
 *	0x02:AngleSpeed;
 *	0x03:Voice
 *	0x04:Servo
 *	0x05:QR
 *	0x06:
 *
 **********************************************************************************/


void UpperCP_RX(void)
{ 
	switch(cmd_RxPacket[0]){
		case 0x01:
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
		case 0x02:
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
		case 0x03:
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
			}
			break;
		}
		case 0x04:
		{
			cmd_RxPacket[0] = 0x00;
			MoveArm(cmd_RxPacket[1], cmd_RxPacket[2]);
			break;
		}
		case 0x05:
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
					Serial1_SendArray(Serial4_RxPacket, Serial4_RxPacketLen);
					
				}else							//接收失败，关闭QR，发送失败信息
				{
					QR_Stop();
//					Delay_ms(100);
					Serial1_SendByte(0xDD);
				}
			}
			break;
		}
		default: break;
	}
}



