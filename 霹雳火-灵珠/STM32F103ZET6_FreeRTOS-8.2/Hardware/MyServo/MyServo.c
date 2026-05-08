#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define Angle_fix -8.0

#define open_pulse  1000
#define close_pulse 1730

#define L0 1.05f
#define L1 6.44f
#define L2 6.3f

float Rotate_Angle_Real = 0;
float Rotate_Angle_Tar;

float Extend_Pulse_Real = 700;
float Extend_Now_cm = 6;

uint16_t GetPulse(float Theta, uint16_t Angle)
{
	uint16_t Pulse = 1500-Theta*1000/(float)(Angle/2.0);
	return Pulse;
}


void Looking( int pos) {
    switch(pos)
	{
		default:
		break;
	}		
}	

void set_rotate_angle(float Angle, uint16_t ms)	//时间最好是100的整除
{
	if(Angle > 180){
		Angle = 180-Angle_fix;
	}
	if(Angle < -180){
		Angle = -180-Angle_fix;
	}
	uint16_t pulse = GetPulse(Angle+Angle_fix,360);
	uint16_t delay = ms/100;
	float stepSize = (Angle-Rotate_Angle_Real)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
			Rotate_Angle_Real += stepSize;
			RotateSetPWM(GetPulse(Rotate_Angle_Real+Angle_fix,360));
			vTaskDelay(delay);  // 需要实现毫秒延时函数
	}	
	RotateSetPWM(pulse);
	Rotate_Angle_Real = Angle;
}

void set_extend_cm(float Data_cm, uint16_t ms)
{
	if(Data_cm < 6){
		Data_cm = 6;
	}else if(Data_cm > (L1+L2)*0.9*2){
		Data_cm = (L1+L2)*0.9*2;
	}
	Data_cm = Data_cm/2.0;
	float theta1 = atanf(L0/Data_cm);
	float long1 = sqrt(Data_cm*Data_cm + L0*L0);
	float theta2 = acos((L2*L2 + long1*long1 - L1*L1)/(2*L2*long1));
	float theta = (theta1 + theta2)*2;
	
	uint16_t pulse = 2500-theta/Pai*2000 - 170;	//居中时1330
	
	Serial5_Printf("theta1 = %.2f\r\n",theta1);
	Serial5_Printf("theta2 = %.2f\r\n",theta2);
	Serial5_Printf("long1 = %.2f\r\n",long1);
	Serial5_Printf("acos = %.2f\r\n",cos(theta2));
	Serial5_Printf("pulse = %u\r\n",pulse);

	uint16_t delay = ms/100;
	float stepSize = (pulse-Extend_Pulse_Real)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
			Extend_Pulse_Real += stepSize;
			ExtendSetPWM(Extend_Pulse_Real);
			vTaskDelay(delay);  // 需要实现毫秒延时函数
	}
	ExtendSetPWM(pulse);
	Extend_Now_cm = Data_cm*2;
}

void extend_cm(float Data_cm, uint16_t ms)
{
	Extend_Now_cm += Data_cm;
	set_extend_cm(Extend_Now_cm, ms);
}


void ZhuaZi_close(uint16_t ms)
{
	uint16_t pulse = close_pulse;
	uint16_t delay = ms/100;
	float stepSize = (open_pulse-close_pulse)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
		pulse += stepSize;
		ZhuaZiSetPWM(pulse);
		vTaskDelay(delay);
	}	
	ZhuaZiSetPWM(close_pulse);
}

void ZhuaZi_open(uint16_t ms)
{	
	uint16_t pulse = open_pulse;
	uint16_t delay = ms/100;
	float stepSize = (close_pulse-open_pulse)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
		pulse += stepSize;
		ZhuaZiSetPWM(pulse);
		vTaskDelay(delay);
	}	
	ZhuaZiSetPWM(open_pulse);
}
