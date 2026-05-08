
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


/************************ 变量定义 ************************/
char *ret=NULL;
uint8_t PosFlag = 1;

/************************ 函数定义 ************************/
void cmd_func(void);
void speed_func(void);
void angle_func(void);
void arm_init_func(void);
void navigation_func(void);
void Arm_func(void);
void Move_func(void);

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
	if(ret != NULL) {
        cmd_func();
        speed_func();
        angle_func();
        arm_init_func();
        navigation_func();
        Arm_func();
        Move_func();
    }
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

/* 角度 */
void angle_func(void)
{
	if(memcmp(ret,"角度",4) == 0)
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
			Move_up(2);//抬升一下防蹭
			vTaskDelay(2000);
			set_rotate_angle(0,1500);//旋转机械臂
			
			Emm_V5_Vel_Control(5,0,30,30,0);//机械臂抬到最低
			vTaskDelay(1500);

			Emm_V5_Vel_Control(5,0,10,10,0);
			ZhuaZi_open(500);
			
			now_pos = 0;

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

void Arm_func(void)
{
	if(memcmp(ret,"机械臂",6) == 0)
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
			Rotate_Angle_Tar = Rotate_Angle_Real+2;
			set_rotate_angle(Rotate_Angle_Tar,200);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Real);
		}
		if(temp_num == 2)		//目标偏左
		{
			Rotate_Angle_Tar = Rotate_Angle_Real-2;
			set_rotate_angle(Rotate_Angle_Tar,200);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Real);
		}
		if(temp_num == 3)		//目标偏上
		{
			Move_up(1);
		}
		if(temp_num == 4)		//目标偏下
		{
			Move_down(1);
		}
		
		if(temp_num == 0 || temp_num == 5)		//对准目标或跳过
		{
			if(temp_num == 0)	//机械臂抓取
			{
				float distance = get_mm();	//超声波测距
				extend_cm(distance/10.0-3,2000);//机械臂前移
				vTaskDelay(3000);
				ZhuaZi_close(1000);		//爪子夹住
				Arm_put();				//放置果子
				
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

void Move_func(void)
{
	if(memcmp(ret,"移动",4) == 0)
	{
		float temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%f",&temp_num);
			Serial5_Printf("移动%.2f\r\n",temp_num);
		}
		//防止任务二抢占串口
		MoveOn(temp_num);

		//清除串口缓存
		*ret = 0;
	}
}
