#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define Angle_fix -16.0 //云台角度修正

//爪子脉冲
#define zhuazi_open_pulse  1350
#define zhuazi_close_pulse 1750
//门脉冲
#define door_open_pulse  1200
#define door_close_pulse 1900

#define L0 1.05f
#define L1 7.2f	//6.2 越小越长
#define L2 8.4f	//7.0 越小越长


/*****  舵机定义  *****/
float Rotate_Angle_Real = 0;

float Extend_Pulse_Real = 1400.0;
float Extend_Now_cm = 20.0;

uint16_t Camera_Pulse=1900;	//越大越高

//角度脉冲转换
uint16_t GetPulse(float Theta, uint16_t Angle)
{
	uint16_t Pulse = 1500-Theta*1000/(float)(Angle/2.0);
	return Pulse;
}

//云台角度设置
void set_rotate_angle(float Angle)	//时间最好是100的整除
{
	if(Angle+Angle_fix > 180){
		Angle = 180-Angle_fix;
	}
	if(Angle+Angle_fix < -180){
		Angle = -180-Angle_fix;
	}
	uint16_t pulse = GetPulse(Angle+Angle_fix,360);
	RotateSetPWM(pulse);
	Rotate_Angle_Real = Angle;
}

//伸缩长度设置
void set_extend_cm(float Data_cm)
{
//	if(Data_cm < 10){
//		Data_cm = 0;
//	}else if(Data_cm > (L1+L2)*0.9*2){
//		Data_cm = (L1+L2)*0.9*2;
//	}
	Data_cm = Data_cm/2.0;
	float theta1 = atanf(L0/Data_cm);
	float long1 = sqrt(Data_cm*Data_cm + L0*L0);
	float theta2 = acos((L2*L2 + long1*long1 - L1*L1)/(2*L2*long1));
	float theta = (theta1 + theta2)*2;
	
	uint16_t pulse = 2500-theta/Pai*2000 + 200;	//居中时1700
	
	ExtendSetPWM(pulse);
	Extend_Now_cm = Data_cm*2;
}

//伸缩相对距离
void extend_cm(float Data_cm)
{
	Extend_Now_cm += Data_cm;
	set_extend_cm(Extend_Now_cm);
}

//爪子关闭
void ZhuaZi_close(void)
{
	ZhuaZiSetPWM(zhuazi_close_pulse);
}
//爪子张开
void ZhuaZi_open(void)
{	
	ZhuaZiSetPWM(zhuazi_open_pulse);
}

//门关闭
void door_close(void)
{
	DoorSetPWM(door_close_pulse);
}
//门打开
void door_open(void)
{	
	DoorSetPWM(door_open_pulse);
}

void CameraPulse(uint16_t pulse)
{
	Camera_Pulse = pulse;
	CameraPWM(Camera_Pulse);
}
