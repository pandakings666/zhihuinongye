
/************************* 头文件 *************************/
#include "Arms.h"
#include "Servo.h"
#include "MyServo.h"
#include "Bujin.h"

/************************ 变量定义 ************************/
#define Pai 3.1416

#define X_R 0.01
#define Y_R 0.01

/************************ 函数定义 ************************/

void MoveX(float Data)
{
	uint8_t dir;
	uint16_t clk;
	if(Data > 0)
	{
		dir = 1;
	}else
	{
		dir = 0;
		Data = -Data;
	}
	
	clk = 3600*(Data/(2*Pai*X_R));
	Emm_V5_En_Control(5, 1, 0);
	Emm_V5_Pos_Control(5, dir, 50, 50, clk, 0, 1);
}

void MoveY(float Data)
{
	uint8_t dir;
	uint16_t clk;
	if(Data > 0)
	{
		dir = 1;
	}else
	{
		dir = 0;
		Data = -Data;
	}
	
	clk = 3600*(Data/(2*Pai*X_R));
	Emm_V5_En_Control(5, 1, 0);
	Emm_V5_Pos_Control(5, dir, 50, 50, clk, 0, 1);
}

void Move_L_Theta(float Theta)
{
	uint16_t Pulse = GetPulse(Theta);
	uint16_t Time = fabs(Pulse - L_Pulse_Real);
	L_Pulse_Real = Pulse;
	moveServo(0,Pulse,Time);
}