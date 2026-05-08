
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

extern TaskHandle_t Task5_Handle;

/************************ 变量定义 ************************/
char *ret=NULL;
uint8_t PosFlag = 1;

uint8_t fruits[9]={7,10,6,9,3,1,8,11,12};
uint8_t fruits_count=0;
/************************ 函数定义 ************************/
void cmd_func(void);
void speed_func(void);
void angle_func(void);
void face_func(void);
void voice_func(void);
void Arm_func(void);
void ErWeiMa_func(void);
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
		face_func();
		voice_func();
        Arm_func();
		ErWeiMa_func();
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
//			Serial5_Printf("speed = %d\r\n",temp_num);
		}

		/****** 执行程序 ******/
		speed.tar = temp_num;
		speed.diff = (speed.tar - speed.real)/8;
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 角速度 */
void angle_func(void)
{                
	if(memcmp(ret,"角速度",6) == 0)
	{
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
//			Serial5_Printf("angle_speed = %d\r\n",temp_num);
		}

		/****** 执行程序 ******/
		angle_speed.tar = temp_num;
		angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
		
		/******   END   ******/
		*ret = 0;
	}
}

/* 朝向 */
void face_func(void)
{                
	if(memcmp(ret,"朝向",4) == 0)
	{
		float temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%f",&temp_num);
//			Serial5_Printf("angle_speed = %d\r\n",temp_num);
		}

		/****** 执行程序 ******/
		TarAngle = temp_num;
		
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

void Arm_func(void)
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
			Rotate_Angle_Tar = Rotate_Angle_Real+1;
			set_rotate_angle(Rotate_Angle_Tar,200);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Real);
		}else
		if(temp_num == 2)		//目标偏左
		{
			Rotate_Angle_Tar = Rotate_Angle_Real-1;
			set_rotate_angle(Rotate_Angle_Tar,200);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",L_Angle_Real);
		}else
		if(temp_num == 3)		//目标偏上
		{
			Move_up(1);
		}else
		if(temp_num == 4)		//目标偏下
		{
			Move_down(1);
		}
		if(temp_num == 0)		//对准目标抓取
		{
			vTaskDelay(200);
			extend_cm(UltrasonicData/10.0-1,2000);//机械臂前移
			Serial5_Printf("Dis=%.2f",UltrasonicData);
			vTaskDelay(1500);
			ZhuaZi_close(1500);		//爪子夹住
			vTaskDelay(1000);
			Arm_put();				//放置果子
			vTaskDelay(1000);
			if(StateFlag == 0)//抓地上
			{
				vTaskResume(Task5_Handle);
				while(eTaskGetState(Task5_Handle) == eSuspended){
					vTaskResume(Task5_Handle);
					Serial5_Printf("Resume\r\n");
				}
				Serial5_Printf("Resume Task5\r\n");
			}
			if(StateFlag == 1)//抓树上
			{
				if(PosFlag < 5){
					Watch_Position(PosFlag++);		//到达观测位
					Serial5_Printf("发送串口指令\r\n");
				}else{
					Arm_init();					//机械臂归位//到另一边观测位1
					Serial5_Printf("导航\r\n");
					StateFlag = 1;				//置导航状态
					PosFlag = 1;
				}
			}
		}else
		if(temp_num == 5)	//机械臂跳过
		{
			if(StateFlag == 0)
			{
				vTaskDelay(200);
				Move_Pos(15);
				vTaskDelay(2000);
				set_extend_cm(12,2000);
				set_rotate_angle(0,2000);
				vTaskResume(Task5_Handle);
			}
			if(StateFlag == 1)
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
		}else
		if(temp_num == 6)	//开始抓树上
		{
			Watch_Position(PosFlag++);		//到达观测位
			Serial5_Printf("发送串口指令\r\n");
		}
		
		/******   END   ******/
		*ret = 0;
	}
}

void ErWeiMa_func(void)
{
	if(memcmp(ret,"二维码",6) == 0)
	{
		float temp_num;
		char *p_num;
		int i=0;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%f",&temp_num);
			fruits[i++] = temp_num;
		}
		/****** 执行程序 ******/
		vTaskResume(Task5_Handle);
		
		/******   END   ******/
		//清除串口缓存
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
		MoveOn(temp_num,1);

		//清除串口缓存
		*ret = 0;
	}
}
