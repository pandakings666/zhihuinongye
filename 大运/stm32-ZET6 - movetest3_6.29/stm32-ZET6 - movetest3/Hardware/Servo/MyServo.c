#include "MyServo.h"
#include "HeaderFiles.h"
#include "Serial.h"
#include "Servo.h"
#include "AngleSwitch_PWM.h"

#define L1	19.4	//大臂长度
#define L2	17.2	//小臂长度
#define L3	15	//爪子长度
#define L4	0		//爪子偏移
#define Pai	3.1415926
/***抓取中心左偏1cm***/
#define Servo_time	6

double theta0, theta1, theta2, theta3;

uint16_t Pulse0_Real = 1500;
uint16_t Pulse1_Real = 1200;
uint16_t Pulse2_Real = 1300;
uint16_t Pulse3_Real = 1850;
uint16_t Pulse4_Real = 1700;

uint16_t Pulse0_Tar;
uint16_t Pulse1_Tar;
uint16_t Pulse2_Tar;
uint16_t Pulse3_Tar;


/* 弧度 -> 角度 */
double TurnAngle(double theta)
{
	return theta*180.0/Pai;
}

/* 机械臂逆解算,theta>0顺时针 */
void GetPulse(double X, double Y, double Theta)
{	
	//爪子偏移计算
	X = X-L3;
	
	/* 运动学解算 */
	double fai;
	double acos_temp = (X*X+Y*Y-L1*L1-L2*L2)/(2.0*L1*L2);
	theta2 = acos(acos_temp);
	fai = acos( (L2*L2 - (X*X+Y*Y) - L1*L1)/( (-2)*L1*sqrt(X*X+Y*Y) ) );
	
	Serial5_Printf("acos:%lf\r\n",acos_temp);	
	Serial5_Printf("theta2:%lf\r\n",theta2);
	Serial5_Printf("acos:%lf\r\n",(L2*L2 - (X*X+Y*Y) - L1*L1)/( (-2)*L1*sqrt(X*X+Y*Y)));
	Serial5_Printf("fai:%lf\r\n",fai);
	
	if(Y>=0)
	{
		theta1 = atan2(Y,X) + fai;
	}else
	{
		theta1 = -atan2(Y,X) + fai;
	}
	theta3 = theta1 - theta2;
	
	Serial5_Printf("atan:%lf\r\n",atan2(Y,X));
	Serial5_Printf("theta1:%lf\r\n",theta1);
	Serial5_Printf("theta3:%lf\r\n",theta3);
		
	/* 弧度转角度 */
	double Angle0 = Theta;
	double Angle1 = TurnAngle(theta1);
	double Angle2 = TurnAngle(theta2);
	double Angle3 = TurnAngle(theta3);;
	
	Serial5_Printf("Angle1:%lf\r\n",Angle1);
	Serial5_Printf("Angle2:%lf\r\n",Angle2);
	Serial5_Printf("Angle3:%lf\r\n",Angle3);
	

	
	
	/* 角度转脉冲 */
	Pulse0_Tar = 1500-Angle0*1000/135;
	
	/**角度1**/
//	Pulse1_Tar = Get_PWM(Angle1);
	Pulse1_Tar = 1465+(90-Angle1)*2000/180;
	
	/**角度2**/
	Pulse2_Tar = 535+Angle2*(1460-535)/90.0;
//	/**角度3**/

	Pulse3_Tar = 1500+Angle3*2000/270;	



//	Serial5_Printf("Pulse3_Tar:%d\r\n",Pulse3_Tar);

	//脉冲保护
	/*if(Pulse2_Tar >2400)	Pulse2_Tar = 2400, Serial5_SendByte(0xA1);
	if(Pulse2_Tar <600)		Pulse2_Tar = 600 , Serial5_SendByte(0xA1);
	if(Pulse3_Tar <800)		Pulse3_Tar = 800 , Serial5_SendByte(0xA1);*/
}

/* 爪子关闭 */
void ZhuaZi_close(void)
{
	moveServo(4,2390,500);
}

/* 爪子打开 */
void ZhuaZi_open(void)
{
	moveServo(4,1700,500);
}

/* 爪子闭合 */
void Put_Down(void)
{
	moveServo(4,2390,500);
}
