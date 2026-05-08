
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
#include "OLED.h"
#include "Arms.h"
#include "Ultrasonic.h"
#include "Fake_delay.h"
#define Pai	3.1416

/************************ 变量定义 ************************/
char *ret=NULL;
uint8_t PosFlag = 1;

/************************ 函数定义 ************************/
void cmd_func(void);
void speed_func(void);
void angle_speed_func(void);
void arm_init_func(void);
void navigation_func(void);
void L_rotate_func(void);

/************************ 函数代码 ************************/

void UpperCP_RX(void)
{ 
	char Rx_buffer[RingBuff_Lenth];	//接收缓存区
	uint8_t p_buff=0;		//接收缓存区指针
	if(Ring_tail!=Ring_head && Timer7_Flag==1)
	{
		Serial5_Printf("head=%hu,tail=%hu\r\n",Ring_head,Ring_tail);
		while(Ring_tail!=Ring_head)
		{
			uint8_t ch = RingBuff[Ring_tail];
			Ring_tail = (Ring_tail+1)%RingBuff_Lenth;
;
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
	arm_init_func();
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

/* 机械臂初始化 */
void arm_init_func(void)
{
	if(memcmp(ret,"初始化",6) == 0)
	{
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
			Serial5_Printf("num = %d\r\n",temp_num);
		}
		/****** 执行程序 ******/
		if(temp_num == 1)
		{
			L_Move_up(2);//抬升一下防蹭
			vTaskDelay(2000);
			L_set_angle(0,1500);//旋转机械臂
			
			Emm_V5_Vel_Control(5,0,30,30,0);//机械臂抬到最低
			vTaskDelay(1500);

			Emm_V5_Vel_Control(5,0,10,10,0);
			L_ZhuaZi_open(500);
			
			LX_now_pos = 0;
			LY_now_pos = 0;

			StateFlag = 1;
		}
		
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
			Serial5_Printf("发送串口指令\r\n");
			StateFlag = 2;
		}
		if(temp_num == 2)	//树上抓取
		{
			//到观测位1
			Watch_Position(PosFlag++);
			//发送视觉识别指令
			Serial5_Printf("发送串口指令\r\n");
			StateFlag = 3;
		}
		/******   END   ******/
		*ret = 0;
	}
}

void L_rotate_func(void)
{
	if(memcmp(ret,"左臂",4) == 0)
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
			L_Angle_Tar = L_Angle_Real+2;
			L_set_angle(L_Angle_Tar,200);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Real);
		}
		if(temp_num == 2)		//目标偏左
		{
			L_Angle_Tar = L_Angle_Real-2;
			L_set_angle(L_Angle_Tar,200);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Real);
		}
		if(temp_num == 3)		//目标偏上
		{
			L_Move_up(1);
		}
		if(temp_num == 4)		//目标偏下
		{
			L_Move_down(1);
		}
		
		if(temp_num == 0 || temp_num == 5)		//对准目标或跳过
		{
			if(temp_num == 0)	//机械臂抓取
			{
				float distance = get_mm();	//超声波测距
				L_Move_on(distance/10.0-3);//机械臂前移
				vTaskDelay(3000);
				L_ZhuaZi_close(1000);		//爪子夹住
				Arm_put();					//放置果子
				
				if(StateFlag == 2)
				{
					Arm_init();					//机械臂归位
					Serial5_Printf("导航\r\n");	//发送导航指令
					StateFlag = 1;				//置导航状态
				}
				if(StateFlag == 3)
				{
					if(PosFlag < 5){
						Watch_Position(PosFlag++);		//到达观测位
						Serial5_Printf("发送串口指令\r\n");
					}else{
						Arm_init();					//机械臂归位
						Serial5_Printf("导航\r\n");
						StateFlag = 1;				//置导航状态
						PosFlag = 1;
					}
				}
			}else if(temp_num == 5)	//机械臂跳过抓取
			{
				if(StateFlag == 2)
				{
					Arm_init();					//机械臂归位
					Serial5_Printf("导航\r\n");	//发送导航指令
					StateFlag = 1;				//置导航状态
				}
				if(StateFlag == 3)
				{
					if(PosFlag < 5){
						Watch_Position(PosFlag++);
						Serial5_Printf("发送串口指令\r\n");
					}else{
						Arm_init();					//机械臂归位
						Serial5_Printf("导航\r\n");
						StateFlag = 1;				//置导航状态
						PosFlag = 1;
					}
				}
			}
		}
		
		/******   END   ******/
		*ret = 0;
	}
}


