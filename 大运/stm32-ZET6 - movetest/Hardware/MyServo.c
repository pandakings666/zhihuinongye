//#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Delay.h"
#include <math.h>

#define L1	32.5
#define L2	27.5
#define L3	0.5
#define Pai	3.1415926

#define Servo_time	6

double theta0, theta1, theta2, theta3;

uint16_t Pulse0_Real = 1900;
uint16_t Pulse1_Real = 1500;
uint16_t Pulse2_Real = 1200;
uint16_t Pulse3_Real = 1500;

uint16_t Pulse0_Tar;
uint16_t Pulse1_Tar;
uint16_t Pulse2_Tar;
uint16_t Pulse3_Tar;


/* 弧度 -> 角度 */
double TurnAngle(double theta)
{
	return theta*180/Pai;
}

/* 改变机械臂朝向，单位为度 */
void MoveFace(uint8_t theta)
{
	
}

/* 机械臂逆解算,单位为厘米/200ms */
void MoveArm(double X, double Y, double Theta)
{
	/* 运动学解算 */
	double fai;
	theta2 = acos((X*X+Y*Y-L1*L1-L2*L2)/(2*L1*L2));
	fai = acos( (L2*L2 - (X*X+Y*Y) - L1*L1)/( (-2)*L1*sqrt(X*X+Y*Y) ) );
	theta1 = atan(Y/X) + fai;
	theta3 = theta1 - theta2;
		
	/* 弧度转角度 */
	double Angle0 = Theta;
	double Angle1 = TurnAngle(theta1);
	double Angle2 = TurnAngle(theta2);
	double Angle3 = TurnAngle(theta3);
		
	/* 角度转脉冲 */
	Pulse0_Tar = 1900+Angle0*2000/180;
	Pulse1_Tar = 1500-(90-Angle1)*2000/270;
	Pulse2_Tar = 1500+Angle2*2000/270;
	Pulse3_Tar = 1500-Angle3*2000/270;
	
	/* 脉冲保护 */
//	if(Pulse1 >1700)	Pulse1 = 1700;
//	if(Pulse1 <900)		Pulse1 = 900;
//	if(Pulse2 >2400)	Pulse2 = 2400;
//	if(Pulse2 <650)		Pulse2 = 650;
//	if(Pulse3 >2400)	Pulse3 = 2400;
//	if(Pulse3 <650)		Pulse3 = 650;
	

//	/* 计算旋转时间 */
//	uint16_t ServoTime1 = abs((LastPulse1-Pulse1)*Servo_time);
//	uint16_t ServoTime2 = abs((LastPulse2-Pulse2)*Servo_time);
//	uint16_t ServoTime3 = abs((LastPulse3-Pulse3)*Servo_time);
//	
//	Serial3_Printf("%d\r\n",ServoTime1);
//	Serial3_Printf("%d\r\n",ServoTime2);
//	Serial3_Printf("%d\r\n",ServoTime3);	
//	
//	/* 速度保护 */
//	if(ServoTime1 < 1500)	ServoTime1 = 1500;
//	if(ServoTime2 < 1500)	ServoTime2 = 1500;
//	if(ServoTime3 < 1500)	ServoTime3 = 1500;
//	if(ServoTime1 > 3600)	ServoTime1 = 3600;
//	if(ServoTime2 > 3600)	ServoTime2 = 3600;
//	if(ServoTime3 > 3600)	ServoTime3 = 3600;

	/* 舵机运动 */
//	moveServo(1, Pulse1, ServoTime1);//(LastPulse1-Pulse1)*Servo_time
//	moveServo(2, Pulse2, ServoTime2);
//	moveServo(3, Pulse3, ServoTime3);
//	moveServo(15, 2500, 3200);
	
	
//	Serial3_Printf("%lf\r\n",Angle1);
//	Serial3_Printf("%lf\r\n",Angle2);
//	Serial3_Printf("%lf\r\n",Angle3);
//	
//	Serial3_Printf("%d\r\n",Pulse1);
//	Serial3_Printf("%d\r\n",Pulse2);
//	Serial3_Printf("%d\r\n",Pulse3);
	
//	Serial3_Printf("%d\r\n",ServoTime1);
//	Serial3_Printf("%d\r\n",ServoTime2);
//	Serial3_Printf("%d\r\n",ServoTime3);	
}


	

