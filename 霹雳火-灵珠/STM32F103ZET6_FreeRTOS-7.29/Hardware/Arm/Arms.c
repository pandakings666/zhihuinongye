
/************************* 头文件 *************************/
#include "Arms.h"
#include "Servo.h"
#include "Serial.h"
#include "MyServo.h"
#include "Bujin.h"
#include "Timer.h"
#include "math.h"

/************************ 变量定义 ************************/

#define Pai 3.1416f
#define UP_Bujin_half_radius 1.13447f	//上下传动轮半径
#define ON_Bujin_half_radius 1.939f		//左右传动轮半径

float LX_now_pos = 0;
float LY_now_pos = 0;
/************************ 函数定义 ************************/

/***** 左机械臂相对位移 *****/
void L_Move_up(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 1, 30, 10, pul, 0, 0);
	LY_now_pos += Data_cm;
}
void L_Move_down(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 0, 30, 10, pul, 0, 0);
	LY_now_pos -= Data_cm;
}
void L_Move_on(float Data_cm)
{
	float pul = Data_cm/(2*Pai*ON_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(6, 0, 30, 10, pul, 0, 0);
	LX_now_pos += Data_cm;
}
void L_Move_back(float Data_cm)
{
	float pul = Data_cm/(2*Pai*ON_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(6, 1, 30, 10, pul, 0, 0);
	LX_now_pos -= Data_cm;
}

/***** 左机械臂绝对位移 *****/
void L_X_Move_Pos(float Tar_pos)
{
	float Move_pos = Tar_pos-LX_now_pos;
	if(Move_pos > 0)
	{
		L_Move_on(Move_pos);
	}else
	{
		L_Move_back(-Move_pos);
	}
	LX_now_pos = Tar_pos;
}
void L_Y_Move_Pos(float Tar_pos)
{
	float Move_pos = Tar_pos-LY_now_pos;
	if(Move_pos > 0)
	{
		L_Move_up(Move_pos);
	}else
	{
		L_Move_down(-Move_pos);
	}
	LY_now_pos = Tar_pos;
}

/***** 左机械臂放果子动作组 *****/
void Arm_put(void)
{
	L_X_Move_Pos(0);
	OLED_ShowData();
	vTaskDelay(1500);
	L_Y_Move_Pos(20);
	vTaskDelay(6000);
	L_set_angle(-60,1500);
	
	L_ZhuaZi_open(1000);
	vTaskDelay(500);
}

/***** 左机械臂回初始状态 *****/
void Arm_init(void)
{
	L_set_angle(0,1500);
	vTaskDelay(1000);

	L_X_Move_Pos(0);
	L_Y_Move_Pos(0);
}

void Watch_Position(uint8_t num)
{
	switch(num)
	{
		case 1:{
			L_set_angle(-30,1000);
			vTaskDelay(1000);
			L_Y_Move_Pos(8);
			vTaskDelay(1000);
			break;
		}
		case 2:{
			L_set_angle(-30,1000);
			vTaskDelay(1000);
			L_Y_Move_Pos(16);
			vTaskDelay(1000);
			break;
		}
		case 3:{
			L_set_angle(30,1500);
			vTaskDelay(1000);
			L_Y_Move_Pos(16);
			vTaskDelay(3000);
			break;
		}
		case 4:{
			L_set_angle(30,1500);
			vTaskDelay(1000);
			L_Y_Move_Pos(8);
			vTaskDelay(3000);
			break;
		}
		default:
			
			break;
	}
}

