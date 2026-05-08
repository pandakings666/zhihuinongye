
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

bool look_pos;	//左0右1
/************************ 函数定义 ************************/

/***** 机械臂相对位移 *****/
void Move_up(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 0, 300, 200, pul, 0, 1);
	Emm_V5_Synchronous_motion(0);
	now_pos += Data_cm;
}
void Move_down(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 1, 300, 200, pul, 0, 1);
	Emm_V5_Synchronous_motion(0);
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
	Move_Pos(40);
	vTaskDelay(500);
	set_extend_cm(4);
	vTaskDelay(1000);
	float angle_dif1=(0-Rotate_Angle_Real)/100;
	for(int i=0; i<100; i++){
		set_rotate_angle(Rotate_Angle_Real+angle_dif1);
		vTaskDelay(fabs(angle_dif1)*12);
	}
	set_rotate_angle(0);
	//开爪
	ZhuaZi_open();
//	vTaskDelay(500);
}

/***** 机械臂回初始状态 *****/
void Arm_init(void)
{
	vTaskDelay(200);
	Move_Pos(21);
	vTaskDelay(1500);
	set_extend_cm(12);
	set_rotate_angle(0);
	vTaskDelay(500);
}

void Watch_Position(uint8_t num)
{
	if(look_pos)	//抓右边
	{
		switch(num)
		{
			case 0:{
				set_rotate_angle(-90);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 1:{
				set_rotate_angle(-70);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 2:{
				set_rotate_angle(-110);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 3:{
				set_rotate_angle(-110);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 4:{
				set_rotate_angle(-70);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			default:
				break;
		}
		vTaskDelay(2000);
	}else{			//抓左边
		switch(num)
		{
			case 0:{
				set_rotate_angle(90);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 1:{
				set_rotate_angle(70);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 2:{
				set_rotate_angle(110);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 3:{
				set_rotate_angle(110);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			case 4:{
				set_rotate_angle(90);
				set_extend_cm(12);
				vTaskDelay(1000);
				Move_Pos(21);
				break;
			}
			default:
				break;
		}
		vTaskDelay(2000);
	}
}

