#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define Angle_fix 0

#define open_pulse  1300
#define close_pulse 1800

float Angle_Real = -90;
float Angle_Tar;


uint16_t GetPulse(float Theta)
{
	uint16_t Pulse = 1500-Theta*1000/90;	//180度舵机
	return Pulse;
}


void Looking( int pos) {
    switch(pos)
	{
		default:
		break;
	}		
}	

void set_angle(float Angle, uint16_t ms)
{
	if(Angle+Angle_fix > 90){
		Angle = 90-Angle_fix;
	}
	if(Angle+Angle_fix < -90){
		Angle = -90-Angle_fix;
	}
	uint16_t pulse = GetPulse(Angle+Angle_fix);
	uint16_t delay = ms/100;
	float stepSize = (Angle-Angle_Real)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
			Angle_Real += stepSize;
			TIM_SetCompare1(TIM8, GetPulse(Angle_Real+Angle_fix));
			vTaskDelay(delay);  // 需要实现毫秒延时函数
	}	
	
	PWM_SetCompare1(pulse);
	Angle_Real = Angle;
}

void ZhuaZi_close(uint16_t ms)
{
	uint16_t pulse = close_pulse;
	uint16_t delay = ms/10;
	
	for(uint16_t i = open_pulse; i < pulse; i+=50)
	{
			TIM_SetCompare2(TIM8, i);
			vTaskDelay(delay);
	}	
	PWM_SetCompare2(close_pulse);
}

void ZhuaZi_open(uint16_t ms)
{	
	uint16_t pulse = open_pulse;
	uint16_t delay = ms/10;
	
	for(uint16_t i = close_pulse; i < pulse; i-=50)
	{
			TIM_SetCompare2(TIM8, i);
			vTaskDelay(delay);
	}	
	PWM_SetCompare2(open_pulse);
}
