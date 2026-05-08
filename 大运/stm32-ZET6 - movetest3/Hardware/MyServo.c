//#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Delay.h"
#include <math.h>

#define L1	30.9	//大臂长度
#define L2	27.4	//小臂长度
#define L3	19		//爪子长度
#define L4	3		//爪子偏移
#define Pai	3.1415926

#define Servo_time	6

double theta0, theta1, theta2, theta3;

uint16_t Pulse0_Real = 1000;
uint16_t Pulse1_Real = 1000;
uint16_t Pulse2_Real = 1800;
uint16_t Pulse3_Real = 1790;

uint16_t Pulse0_Tar;
uint16_t Pulse1_Tar;
uint16_t Pulse2_Tar;
uint16_t Pulse3_Tar;


/* 弧度 -> 角度 */
double TurnAngle(double theta)
{
	return theta*180/Pai;
}

/* 机械臂逆解算,单位为厘米/100ms,state:地0树1 */
void GetPulse(uint8_t X, uint8_t Y, FlagStatus Y_state, uint8_t Theta)
{
	//坐标系偏移计算
	
	
	//爪子偏移计算
	FlagStatus state;
	if(Y_state==0)
	{
		Y=-Y+L3+4;
		X+=L4;
		state =0;
	}	
	else
	{
		Y+=L4;
		X-=L3;
		state = 1;
	}
	
	/* 运动学解算 */
	double fai;
	theta2 = acos((X*X+Y*Y-L1*L1-L2*L2)/(2.0*L1*L2));
	fai = acos( (L2*L2 - (X*X+Y*Y) - L1*L1)/( (-2)*L1*sqrt(X*X+Y*Y) ) );
	Serial5_Printf("acos:%lf\r\n",(X*X+Y*Y-L1*L1-L2*L2)/(2*L1*L2));
	Serial5_Printf("theta2:%lf\r\n",theta2);
	Serial5_Printf("acos:%lf\r\n",(L2*L2 - (X*X+Y*Y) - L1*L1)/( (-2)*L1*sqrt(X*X+Y*Y)));
	Serial5_Printf("fai:%lf\r\n",fai);
	if(Y>=0)
	{
		theta1 = atan2(Y,X) + fai;
		state = 1;
	}else
	{
		theta1 = -atan2(Y,X) + fai;
		state = 0;
	}
	theta3 = theta1 - theta2;
	Serial5_Printf("atan:%lf\r\n",atan2(Y,X));
	Serial5_Printf("theta1:%lf\r\n",theta1);
	Serial5_Printf("theta3:%lf\r\n",theta3);
		
	/* 弧度转角度 */
	double Angle0 = Theta;
	double Angle1 = TurnAngle(theta1);
	double Angle2 = TurnAngle(theta2);
	double Angle3;
	if(Y_state){
		Angle3 = TurnAngle(theta3);
	}else{
		Angle3 = TurnAngle(theta3)+80;
	}
	
	Serial5_Printf("Angle1:%lf\r\n",Angle1);
	Serial5_Printf("Angle2:%lf\r\n",Angle2);
	Serial5_Printf("Angle3:%lf\r\n",Angle3);
	
	//角度保护...
	
	/* 角度转脉冲 */
	Pulse0_Tar = 500+Angle0*2000/360*1.5;//2000.0/360*Angle0+500;
	Pulse1_Tar = 1500-(90-Angle1)*2000/180;
	Pulse2_Tar = 1500+Angle2*2000/270;
	Pulse3_Tar = 1790+Angle3*2000/270;	
	
	//脉冲保护
	if(Pulse2_Tar >2400)	Pulse2_Tar = 2400, Serial5_SendByte(0xA1);
	if(Pulse2_Tar <600)		Pulse2_Tar = 600 , Serial5_SendByte(0xA1);
	if(Pulse3_Tar <800)		Pulse3_Tar = 800 , Serial5_SendByte(0xA1);
}

/* 爪子关闭 */
void ZhuaZi_close(void)
{
	moveServo(15,2500,1000);
}

/* 爪子打开 */
void ZhuaZi_open(void)
{
	moveServo(15,500,1000);
}

/* 放下果子 */
void Put_Down(void)
{
	
}
