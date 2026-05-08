
/************************* 头文件 *************************/
#include "UpperCP.h"
#include "Serial.h"
#include "Move.h"
#include "Voice.h"
#include "Servo.h"
#include "MyServo.h"
#include "Bujin.h"
#include "QR.h"
#include "Timer.h"
#include "LED.h"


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

/************************ 函数定义 ************************/
void UpperCP_RX(void)
{ 
	char Rx_buffer[256];
	uint8_t p_buff=0;
	if(Ring_tail!=Ring_head)
	{
		Serial5_Printf("head=%hu,tail=%hu\r\n",Ring_head,Ring_tail);
		while(Ring_tail!=Ring_head)
		{
			uint8_t ch = RingBuff[Ring_tail];
			Ring_tail = (Ring_tail+1)%256;
			if(ch == ';'){
				Rx_buffer[p_buff] = '\0';
				break;
			}else{
				Rx_buffer[p_buff++] = ch;
			}
		}
		ret = strtok(Rx_buffer,":");
//		Serial5_Printf("ret = %s\r\n",ret);
	}
	cmd_func();
	speed_func();
	angle_speed_func();
	voice_func();
	voice_set_func();
	servo_func();
	QR_func();
	ZhuaZi_func();
	ActGroup_func();
	Look_func();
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
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
			Serial5_Printf("speed = %d\r\n",temp_num);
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
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
			Serial5_Printf("angle_speed = %d\r\n",temp_num);
		}

		/****** 执行程序 ******/
		angle_speed.tar = temp_num;
		angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 语音播报 */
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
			Serial5_Printf("voice_num = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		Voice_Num(temp_num);
		/******   END   ******/
		*ret = 0;
	}
}

/* 音量设置 */
void voice_set_func(void)
{
	if(memcmp(ret,"音量",4) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("volumn_set = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		JQ8x00_Volumn(temp_num);
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 机械臂 */
void servo_func(void)
{
	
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
//			Serial5_Printf("num = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		if(temp_num == 1)
		{
			QR_Star();
			Delay_ms(1000);//扫描时间+接收时间
			if(Serial4_GetRxFlag() == 1)	//接收成功，关闭QR，发送二维码信息
			{
				QR_Stop();
//				Delay_ms(100);
				Serial5_SendArray(Serial4_RxPacket+4, Serial4_RxPacketLen);
				memset(Serial4_RxPacket,0,sizeof(Serial4_RxPacket));
			}else							//接收失败，关闭QR，发送失败信息
			{
				QR_Stop();
//				Delay_ms(100);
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

/* 观测位 */
void Look_func(void)
{
	if(memcmp(ret,"观测位",6) == 0)
	{
		uint8_t temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%hhu",&temp_num);
			Serial5_Printf("look_pos = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		Looking(temp_num);
		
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
			Serial5_Printf("action = %hhu\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		runActionGroup(temp_num,1);
		
		/******   END   ******/
		*ret = 0;
	}
}
