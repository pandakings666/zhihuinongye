
/************************* 头文件 *************************/
#include "HeaderFiles.h"
#include "UpperCP.h"
#include "Serial.h"
#include "Move.h"
#include "Voice.h"
#include "Servo.h"
#include "QR.h"
#include "MyServo.h"
#include "Timer.h"
#include "AngleSwitch_PWM.h"
#include "LED.h"

/*********************************************************************************
 *	cmd_RxPacket[0]:
 *	0x01:Speed;
 *	0x02:AngleSpeed;
 *	0x03:Voice
 *	0x04:Servo
 *	0x05:QR
 *	0x06:ZhuaZi  800-2400
 *  0x07:Count
 *  0x08:Put dowm
 *  0x09:观测位
 *  0x10:放置位
 **********************************************************************************/

/************************ 变量定义 ************************/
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
	cmd_func();
	speed_func();
	angle_speed_func();
	voice_func();
	servo_func();
	QR_func();
	ZhuaZi_func();
	ActGroup_func();
}

/* 测试命令 */
void cmd_func(void)
{
	if(memcmp(Serial5_RxPacket,"cmd:",4) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];	//数字字符串缓存
		//提取数字字符串
		for(int i=0; Serial5_RxPacket[i+4] !='\0'; i++){
			Rx_buffer[i] = Serial5_RxPacket[i+4];
		}
		float temp_num;					 //定义浮点数变量
		sscanf(Rx_buffer,"%f",&temp_num);//提取浮点数
		
		/****** 测试程序 ******/
		Serial5_Printf("num = %f\r\n",temp_num);
		LED3_Turn();
		
		//清除串口缓存
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}

/* 速度 */
void speed_func(void)
{
	if(memcmp(Serial5_RxPacket,"速度:",5) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];
		for(int i=0; Serial5_RxPacket[i+5] !='\0'; i++)
		{
			Rx_buffer[i] = Serial5_RxPacket[i+5];
		}
		uint8_t temp_num;
		sscanf(Rx_buffer,"%hhu",&temp_num);
		
		/****** 执行程序 ******/
		speed.tar = temp_num;
		speed.diff = (speed.tar - speed.real)/8;
		
		/******   END   ******/
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}

/* 角速度 */
void angle_speed_func(void)
{
	if(memcmp(Serial5_RxPacket,"角速度:",7) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];
		for(int i=0; Serial5_RxPacket[i+7] !='\0'; i++)
		{
			Rx_buffer[i] = Serial5_RxPacket[i+7];
		}
		uint8_t temp_num;
		sscanf(Rx_buffer,"%hhu",&temp_num);

		/****** 执行程序 ******/
		angle_speed.tar = temp_num;
		angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
		
		/******   END   ******/
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}

/* 数字播报 */
void voice_func(void)
{
	if(memcmp(Serial5_RxPacket,"语音:",5) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];
		for(int i=0; Serial5_RxPacket[i+5] !='\0'; i++)
		{
			Rx_buffer[i] = Serial5_RxPacket[i+5];
		}
		int temp_num;
		sscanf(Rx_buffer,"%d",&temp_num);
		
		/****** 执行程序 ******/
		Voice_Num(temp_num);
		
		/******   END   ******/
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}

/* 舵机 */
void servo_func(void)
{
	if(memcmp(Serial5_RxPacket,"舵机:",5) == 0)
	{		
		/****** 执行一次 ******/
		static FlagStatus OnceFlag = 1;
		if(OnceFlag == 1)
		{
			/****** 提取数字 ******/
			char Rx_buffer[100];
			float Data[4];
			char* token;
			int i=0;
			for(int i=0; Serial5_RxPacket[i+5] !='\0'; i++)
			{
				Rx_buffer[i] = Serial5_RxPacket[i+5];
			}
			token = strtok(Rx_buffer,", ");
			while(token!=NULL && i<4)
			{
				Data[i++] = atof(token);
				token = strtok(NULL,", ");
			}
			
			/****** 测试程序 ******/
			#if 0
			Serial5_Printf("Data1 = %f\r\n",Data[0]);
			Serial5_Printf("Data2 = %f\r\n",Data[1]);
			Serial5_Printf("Data3 = %f\r\n",Data[2]);
			Serial5_Printf("Data4 = %f\r\n",Data[3]);
			#endif
			
			/****** 执行程序 ******/
			uint8_t T = 12;
			GetPulse(Data[0],Data[1], Data[2], Data[3]);
			OnceFlag = 0;
			A1 =  3.0*(Pulse1_Tar - Pulse1_Real)/T/T;
			A2 = -2.0*(Pulse1_Tar - Pulse1_Real)/T/T/T;
			B1 =  3.0*(Pulse2_Tar - Pulse2_Real)/T/T;
			B2 = -2.0*(Pulse2_Tar - Pulse2_Real)/T/T/T;
			C1 =  3.0*(Pulse3_Tar - Pulse3_Real)/T/T;
			C2 = -2.0*(Pulse3_Tar - Pulse3_Real)/T/T/T;
			D1 =  3.0*(Pulse0_Tar - Pulse0_Real)/T/T;
			D2 = -2.0*(Pulse0_Tar - Pulse0_Real)/T/T/T;
			
			Timer2_Init(2000,7200);
			LED2_Turn();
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
		if(Timer_Count == 12)
		{
			TIM_Cmd(TIM2, DISABLE);
			Pulse0_Real = Pulse0_Tar;
			Pulse1_Real = Pulse1_Tar;
			Pulse2_Real = Pulse2_Tar;
			Pulse3_Real = Pulse3_Tar;
			memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
			Timer_Count = 0;
			OnceFlag = 1;
			LED2_Turn();
		}
	}
}

/* 二维码 */
void QR_func(void)
{
	if(memcmp(Serial5_RxPacket,"二维码:",7) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];
		for(int i=0; Serial5_RxPacket[i+7] !='\0'; i++)
		{
			Rx_buffer[i] = Serial5_RxPacket[i+7];
		}
		int temp_num;
		sscanf(Rx_buffer,"%d",&temp_num);
		
		/****** 执行程序 ******/
		if(temp_num == 1)
		{
			QR_Star();
			Delay_ms(800);//扫描时间+接收时间
			if(Serial4_GetRxFlag() == 1)	//接收成功，关闭QR，发送二维码信息
			{
				QR_Stop();
				Delay_ms(100);
				Serial5_SendArray(Serial4_RxPacket, Serial4_RxPacketLen);
				
			}else							//接收失败，关闭QR，发送失败信息
			{
				QR_Stop();
				Delay_ms(100);
				Serial5_SendByte(0xDD);
			}		
		}
		/******   END   ******/
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}

/* 爪子 */
void ZhuaZi_func(void)
{
	if(memcmp(Serial5_RxPacket,"爪子:",5) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];
		for(int i=0; Serial5_RxPacket[i+5] !='\0'; i++)
		{
			Rx_buffer[i] = Serial5_RxPacket[i+5];
		}
		int temp_num;
		sscanf(Rx_buffer,"%d",&temp_num);
		
		/****** 执行程序 ******/
		if(temp_num == 0)
		{
			ZhuaZi_close();
			LED1_Turn();
		}
		if(temp_num == 1)
		{
			ZhuaZi_open();
			LED1_Turn();
		}
		/******   END   ******/
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}

/* 动作组 */
void ActGroup_func(void)
{
	if(memcmp(Serial5_RxPacket,"动作组:",7) == 0)
	{
		/****** 提取数字 ******/
		char Rx_buffer[100];
		for(int i=0; Serial5_RxPacket[i+7] !='\0'; i++)
		{
			Rx_buffer[i] = Serial5_RxPacket[i+7];
		}
		uint8_t temp_num;
		sscanf(Rx_buffer,"%hhu",&temp_num);
		
		/****** 执行程序 ******/
		runActionGroup(temp_num,1);
		
		/******   END   ******/
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
}
