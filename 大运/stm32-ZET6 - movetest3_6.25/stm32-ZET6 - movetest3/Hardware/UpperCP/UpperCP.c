
/************************* 头文件 *************************/
#include "HeaderFiles.h"
#include "UpperCP.h"
#include "Serial.h"
#include "Move.h"
#include "Voice.h"
#include "Servo.h"
#include "Bujin.h"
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

#define Pai	3.1415926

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

double thet1=90,thet2=0;
char *ret=NULL;

void UpperCP_RX(void)
{ 
	char Rx_buffer[100];
	if(Timer4_Flag == 1)
	{
		strcpy(Rx_buffer,(char*)Serial5_RxPacket);
		ret = strtok(Rx_buffer,":");
		Serial5_Printf("ret = %s\r\n",ret);
		Timer4_Flag = 0;
		memset(Serial5_RxPacket,0,sizeof(Serial5_RxPacket));
	}
	cmd_func();
	speed_func();
	angle_speed_func();
	voice_func();
	servo_func();
	QR_func();
	ZhuaZi_func();
	ActGroup_func();
	ArmTest_func();
}

/* 测试命令 */
void cmd_func(void)
{
	if(memcmp(ret,"cmd",3) == 0)
	{
		float temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%f",&temp_num);
			Serial5_Printf("num = %f\r\n",temp_num);
		}
		
		LED3_Turn();
		
		//清除串口缓存
		*ret = 0;
	}
}

/* 速度 */
void speed_func(void)
{
	if(memcmp(ret,"速度",4) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("num = %hhu\r\n",temp_num);
		}

		/****** 执行程序 ******/
		speed.tar = temp_num;
		speed.diff = (speed.tar - speed.real)/8;
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 角速度 */
void angle_speed_func(void)
{
	if(memcmp(ret,"角速度",6) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("num = %hhu\r\n",temp_num);
		}

		/****** 执行程序 ******/
		angle_speed.tar = temp_num;
		angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 数字播报 */
void voice_func(void)
{
	if(memcmp(ret,"语音",4) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("num = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		Voice_Num(temp_num);
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 舵机 */
void servo_func(void)
{
	if(memcmp(ret,"舵机",4) == 0)
	{		
		/****** 执行一次 ******/
		static FlagStatus OnceFlag = 1;
		if(OnceFlag == 1)
		{
			float temp_num;
			char *p_num;
			float Data[4];
			int i=0;
			/****** 提取数字 ******/
			for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
			{
				sscanf(p_num,"%f",&temp_num);
				Data[i++] = temp_num;
				Serial5_Printf("num = %f\r\n",temp_num);
			}
			
			/****** 测试程序 ******/
			#if 1
			Serial5_Printf("\r\nData1 = %f\r\n",Data[0]);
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
			LED2_Turn();
			Timer_Count = 0;
			OnceFlag = 1;
			*ret = 0;
		}
	}
}

/* 二维码 */
void QR_func(void)
{
	if(memcmp(ret,"二维码",6) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("num = %hhu\r\n",temp_num);
		}
		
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
		*ret = 0;
	}
}

/* 爪子 */
void ZhuaZi_func(void)
{
	if(memcmp(ret,"爪子",4) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("num = %hhu\r\n",temp_num);
		}
		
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
		*ret = 0;
	}
}

/* 动作组 */
void ActGroup_func(void)
{
	if(memcmp(ret,"动作组",6) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("num = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		runActionGroup(temp_num,1);
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 机械臂 */
void ArmTest_func(void)
{
	if(memcmp(ret,"机械臂",6) == 0)
	{
		float temp_num;
		char *p_num;
		float Data[2];
		int i=0;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%f",&temp_num);
			Data[i++] = temp_num;
			Serial5_Printf("num = %f\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		float fai,theta1_temp,theta2_temp;
		float X=Data[0];
		float Y=Data[1];
		float L=14.1;
				
		theta2_temp = acos(((double)(X*X+Y*Y)-L*L-L*L)/(2*L*L));
		fai = acos( (L*L - (X*X+Y*Y) - L*L)/( (-2)*L*sqrt(X*X+Y*Y) ) );
				
		if(Y>=0){
			theta1_temp = atan2(Y,X) + fai;
		}else{
			theta1_temp = -atan2(Y,X) + fai;
		}
		theta1_temp = theta1_temp*180.0/Pai;
		theta2_temp = theta2_temp*180.0/Pai;
		theta2_temp = theta1_temp - theta2_temp;
		
		Serial5_Printf("X = %lf\r\n",X);
		Serial5_Printf("Y = %lf\r\n",Y);
		
		Serial5_Printf("theta1_temp = %lf\r\n",theta1_temp);
		Serial5_Printf("theta2_temp = %lf\r\n",theta2_temp);
		
		Serial5_Printf("theta1_diff = %lf\r\n",thet1-theta1_temp);
		Serial5_Printf("theta2_diff = %lf\r\n",theta2_temp-thet2);
		
		//记录位置
		thet1 = theta1_temp;
		thet2 = theta2_temp;
		
		//按照偏差theta1_diff，theta2_diff转动电机
		motor_to_angle_control(2,(thet1-theta1_temp)*9.0/2,50,50);
		motor_to_angle_control(1,(theta2_temp-thet2)*9.0/2,50,50);
		/******   END   ******/
		*ret = 0;
	}
}
