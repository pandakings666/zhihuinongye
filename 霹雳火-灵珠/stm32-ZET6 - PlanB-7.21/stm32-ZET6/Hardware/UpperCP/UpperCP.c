
/************************* 头文件 *************************/
#include "UpperCP.h"
#include "Function.h"
#include "Serial.h"
#include "Move.h"
#include "Voice.h"
#include "Servo.h"
#include "MyServo.h"
#include "Bujin.h"
#include "QR.h"
#include "Timer.h"
#include "LED.h"
#include "OLED.h"
#include "Arms.h"
#include "Ultrasonic.h"
#include "Fake_delay.h"
#define Pai	3.1415926

/************************ 变量定义 ************************/
char *ret=NULL;

/************************ 函数定义 ************************/
void cmd_func(void);
void speed_func(void);
void angle_speed_func(void);
void navigation_func(void);
void L_rotate_func(void);

/************************ 函数代码 ************************/

void UpperCP_RX(void)
{ 
	char Rx_buffer[256];	//接收缓存区
	uint8_t p_buff=0;		//接收缓存区指针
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
	navigation_func();
	L_rotate_func();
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

/* 导航结束 */
void navigation_func(void)
{
	if(memcmp(ret,"导航",4) == 0)
	{
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
		}
		/****** 执行程序 ******/
		if(temp_num == 1)	//地上抓取
		{
			//发送视觉识别指令
			Serial5_Printf("地上\r\n");
			StateFlag = 2;
		}
//		if(temp_num == 2)	//树上抓取
//			//到达观测位
//			L_set_angle(20);
//			L_Angle_Tar = 20;
//			L_Move_up(4);
//			Delay_ms(222);
//			//发送视觉识别指令
//			Serial5_SendByte(0x0D);
//			StateFlag = 3;
		/******   END   ******/
		*ret = 0;
	}
}

void L_rotate_func(void)
{
	if(memcmp(ret,"左旋转",6) == 0)
	{
		
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
		}
		/****** 执行程序 ******/
		if(temp_num == 1)		//目标偏右
		{
			L_Angle_Tar += 2;
			L_set_angle(L_Angle_Tar);
			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Tar);
		}
		if(temp_num == 2)		//目标偏左
		{
			L_Angle_Tar -= 2;
			L_set_angle(L_Angle_Tar);
			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Tar);
		}
		if(temp_num == 0)		//对准目标
		{
			if(StateFlag == 2)
			{
				float distance = get_mm();	//超声波测距
				OLED_ShowFloat(0,1,distance,5,16);
				L_Move_on(distance/10.0-4);//机械臂前移并抓取
				Delay_Reset(&FakeDelay,3000);//等待机械臂前伸
				while(Delay_Check(&FakeDelay) == 0);
				
				L_ZhuaZi_close(1000);		//爪子夹住
				Arm_put();
//				Arm_init();
				StateFlag = 1;
				//置准备状态
				//开启导航
			}
			if(StateFlag == 3)
			{
				/* 还需要一个标志位判断当前位置 */
				//上升到观测位
				//超声波测距
				//机械臂前移并抓取
				//下一个状态准备
				//开启视觉
			}
		}		
		/******   END   ******/
		*ret = 0;
	}
}


