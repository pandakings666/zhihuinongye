
/************************* 头文件 *************************/
#include "Arms.h"
#include "Servo.h"
#include "Serial.h"
#include "MyServo.h"
#include "Bujin.h"
#include "Timer.h"
#include "math.h"

/************************ 变量定义 ************************/

#define UP_Bujin_half_radius 1.02f	//上下传动轮半径

float now_pos = 0;
/************************ 函数定义 ************************/

/***** 机械臂相对位移 *****/
void Move_up(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 0, 100, 50, pul, 0, 0);
	now_pos += Data_cm;
}
void Move_down(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 1, 100, 50, pul, 0, 0);
	now_pos -= Data_cm;
}

/***** 机械臂绝对位移 *****/
void Move_Pos(float Tar_pos)
{
	float Move_pos = Tar_pos-now_pos;
	if(Move_pos > 0){
		Move_up(Move_pos);
	}else{
		Move_down(-Move_pos);
	}
	now_pos = Tar_pos;
}

/***** 机械臂放果子动作组 *****/
void Arm_put(void)
{
	//缩回抬升后旋转
	set_extend_cm(12,2000);
	Move_Pos(15);
	vTaskDelay(2000);
	set_rotate_angle(0,2000);
	vTaskDelay(1000);
	//开爪
	ZhuaZi_open(2000);
	vTaskDelay(1000);
}

/***** 机械臂回初始状态 *****/
void Arm_init(void)
{
}

void Watch_Position(uint8_t num)
{
	switch(num)
	{
		case 1:{
			break;
		}
		case 2:{
			break;
		}
		case 3:{
			break;
		}
		case 4:{
			break;
		}
		default:
			
			break;
	}
}

