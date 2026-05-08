//#include "MyServo.h"
#include "HeaderFiles.h"
#include "Serial.h"
#include "Servo.h"
#include "AngleSwitch_PWM.h"

#define L1	23.8	//大臂长度
#define L2	19.3	//小臂长度
#define L3	22.94	//爪子长度
#define L4	0		//爪子偏移
#define Pai	3.1415926
/***抓取中心左偏1cm***/
#define Servo_time	6

double theta0, theta1, theta2, theta3;

uint16_t Pulse0_Real = 540;
uint16_t Pulse1_Real = 1500;
uint16_t Pulse2_Real = 1500;
uint16_t Pulse3_Real = 1500;

uint16_t Pulse0_Tar;
uint16_t Pulse1_Tar;
uint16_t Pulse2_Tar;
uint16_t Pulse3_Tar;


/* 弧度 -> 角度 */
double TurnAngle(double theta)
{
	return theta*180.0/Pai;
}

/* 机械臂逆解算,单位为厘米/100ms,state:地0树1 */
void GetPulse(float X, float Y, FlagStatus Y_state, float Theta)
{	
	//坐标系偏移计算
//	Serial5_Printf("X:%d\r\n",X);
//	Serial5_Printf("Y:%d\r\n",Y);
	
	//爪子偏移计算
	FlagStatus state;
	if(Y_state==0)
	{
		Y=-Y+L3;
		X+=L4;
		state =0;
	}	
	else
	{
		//Y+=L4;
		//X-=L3;
		state = 1;
	}
	
	/* 运动学解算 */
	double fai;
	theta2 = acos(((double)(X*X+Y*Y)-L1*L1-L2*L2)/(2.0*L1*L2));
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
	

	
	
	/* 角度转脉冲 */
	Pulse0_Tar = 540+Angle0*2000/360*1.5;//2000.0/360*Angle0+500;540---0度
	
	/**角度1**/
	Pulse1_Tar = Get_PWM(Angle1);
	
	
	

	/**角度2**/
	if(0.0 < Angle2 && Angle2 < 45.0)
	{
		Pulse2_Tar = 1500.0+Angle2*300.0/45.0;
		Serial5_Printf("0.0<Angle2<45.0:%d\r\n",Pulse2_Tar);
		
	}	
	if(45.0 < Angle2 && Angle2 < 90.0)
	{
		Pulse2_Tar = 1800.0+(Angle2-45.0)*300.0/45.0;
		Serial5_Printf("45.0<Angle2<90.0:%d\r\n",Pulse2_Tar);

	}	
	if(90.0 < Angle2 && Angle2 < 135.0)
	{
		Pulse2_Tar = 2100.0+(Angle2-90.0)*200.0/30.0;
		Serial5_Printf("90.0<Angle2<135.0:%d\r\n",Pulse2_Tar);
	}	
//	/**角度3**/

//	Pulse3_Tar = 1500-Angle3*2000/270;	



//	Serial5_Printf("Pulse3_Tar:%d\r\n",Pulse3_Tar);

	//脉冲保护
	/*if(Pulse2_Tar >2400)	Pulse2_Tar = 2400, Serial5_SendByte(0xA1);
	if(Pulse2_Tar <600)		Pulse2_Tar = 600 , Serial5_SendByte(0xA1);
	if(Pulse3_Tar <800)		Pulse3_Tar = 800 , Serial5_SendByte(0xA1);*/
}

/* 爪子关闭 */
void ZhuaZi_close(void)
{
	moveServo(15,2400,1000);
}

/* 爪子打开 */
void ZhuaZi_open(void)
{
	moveServo(15,1000,1000);
}

/* 爪子闭合 */
void Put_Down(void)
{
	moveServo(15,2400,1000);
}
