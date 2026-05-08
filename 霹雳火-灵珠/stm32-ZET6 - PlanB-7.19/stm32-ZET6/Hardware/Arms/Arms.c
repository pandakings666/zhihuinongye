
/************************* 头文件 *************************/
#include "Arms.h"
#include "Servo.h"
#include "MyServo.h"
#include "Bujin.h"
#include "math.h"

/************************ 变量定义 ************************/

#define Pai 3.1416f
#define UP_Bujin_half_radius 1.13447f	//上下传动轮半径
#define ON_Bujin_half_radius 1.939f		//左右传动轮半径

/************************ 函数定义 ************************/

void L_Move_up(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 1, 10, 10, pul, 0, 0);
}
void L_Move_down(float Data_cm)
{
	float pul = Data_cm/(2*Pai*UP_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(5, 0, 10, 10, pul, 0, 0);
}
void L_Move_on(float Data_cm)
{
	float pul = Data_cm/(2*Pai*ON_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(6, 0, 10, 10, pul, 0, 0);
}
void L_Move_back(float Data_cm)
{
	float pul = Data_cm/(2*Pai*ON_Bujin_half_radius)*3200;
	Emm_V5_Pos_Control(6, 1, 10, 10, pul, 0, 0);
}

