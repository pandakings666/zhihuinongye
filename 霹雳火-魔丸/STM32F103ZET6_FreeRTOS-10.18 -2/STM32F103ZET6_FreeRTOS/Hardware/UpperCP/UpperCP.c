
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
#include "TOF200F.h"


extern TaskHandle_t Task5_Handle;
/************************ 变量定义 ************************/
char *ret=NULL;
uint8_t PosFlag = 1;
uint8_t CameraFlag=0;

//uint8_t fruits[8]={3,5,7,1,6,10,12,9};
uint8_t fruits[8]={4,3,1,10,8,9,2,11};
//uint8_t fruits[8]={12,2,9,4,5,11,1,7};

uint8_t fruits_count=0;
/************************ 函数定义 ************************/

/************************ 函数代码 ************************/

void UpperCP_RX(void)
{ 
	char Rx_buffer[RingBuff_Lenth];	//接收缓存区
	uint8_t p_buff=0;		//接收缓存区指针
	if(Ring_tail!=Ring_head && Timer7_Flag==1)
	{
//		Serial5_Printf("head=%hu,tail=%hu\r\n",Ring_head,Ring_tail);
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
	if(memcmp(ret,"speed",5) == 0)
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
	if(memcmp(ret,"angle",5) == 0)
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
	if(memcmp(ret,"face",4) == 0)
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
	if(memcmp(ret,"voice",5) == 0)
	{
		int temp_num;
		char *p_num;
		/****** 提取数字 ******/
		for(p_num = strtok(NULL,",");p_num != NULL;p_num = strtok(NULL,","))
		{
			sscanf(p_num,"%d",&temp_num);
//			Serial5_Printf("voice_num = %d\r\n",temp_num);
		}
		
		/****** 执行程序 ******/
		Voice_Num(temp_num);
		/******   END   ******/
		*ret = 0;
	}
}

void Arm_func(void)
{
	if(memcmp(ret,"arm",3) == 0)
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
			set_rotate_angle(Rotate_Angle_Real+1);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",Rotate_Angle_Real);
		}else
		if(temp_num == 2)		//目标偏左
		{
			set_rotate_angle(Rotate_Angle_Real-1);
//			Serial5_Printf("L_Angle_Tar=%f\r\n",Rotate_Angle_Real);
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
			if(StateFlag == 0)	//抓地上
			{
				get_dis();
				vTaskDelay(500);
				//计算长度
				float dis_diff_temp = (TofData/10.0-1)/100.0;
				
				uint8_t i=100;
				while(i--){
					extend_cm(dis_diff_temp);//机械臂前移
					vTaskDelay(15);
				}
	//			Serial5_Printf("Dis_diff=%.2f",dis_diff_temp);
				ZhuaZi_close();		//爪子夹住
				vTaskDelay(800);
				Arm_put();			//放置果子
				vTaskResume(Task5_Handle);
			}
			if(StateFlag == 1)	//抓树上
			{
				vTaskResume(Task5_Handle);
			}
		}else
		if(temp_num == 5)	//机械臂跳过
		{
			if(StateFlag == 0)
			{
				vTaskDelay(200);
				Move_Pos(35);//不需要抬太高
				vTaskDelay(2000);
				set_extend_cm(10);
				float angle_dif1=(0-Rotate_Angle_Real)/100;
				for(int i=0; i<100; i++){
					set_rotate_angle(Rotate_Angle_Real+angle_dif1);
					vTaskDelay(fabs(angle_dif1)*18);
				}
				set_rotate_angle(0);
				vTaskResume(Task5_Handle);
			}
			if(StateFlag == 1)
			{
				set_rotate_angle(0);
				vTaskResume(Task5_Handle);
			}
		}else
		if(temp_num == 6)	//移除坏果
		{
			if(StateFlag == 0){	//抓地上
				get_dis();
				vTaskDelay(500);
				//计算长度
				float dis_diff_temp = (TofData/10.0-2)/100.0;
				
				uint8_t i=100;
				while(i--){
					extend_cm(dis_diff_temp);//机械臂前移
					vTaskDelay(15);
				}
				ZhuaZi_close();		//爪子夹住
				vTaskDelay(800);
				if(ArmState==0){
					float angle_dif1=30/100.0;
					for(int i=0; i<100; i++){
						set_rotate_angle(Rotate_Angle_Real+angle_dif1);
						vTaskDelay(fabs(angle_dif1)*18);
					}
				}else{
					float angle_dif1=-30/100.0;
					for(int i=0; i<100; i++){
						set_rotate_angle(Rotate_Angle_Real+angle_dif1);
						vTaskDelay(fabs(angle_dif1)*18);
					}
				}
				vTaskDelay(500);
				ZhuaZi_open();
				vTaskDelay(800);
				Arm_put();
				vTaskDelay(500);
				vTaskResume(Task5_Handle);
			}
			if(StateFlag == 1)	//抓树上
			{
				set_rotate_angle(0);
				vTaskResume(Task5_Handle);
			}
		}
		/******   END   ******/
		*ret = 0;
	}
}

void ErWeiMa_func(void)
{
	if(memcmp(ret,"QR",2) == 0)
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
		CameraFlag=1;
		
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
