#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define L_Angle_fix -8
#define R_Angle_fix 0

#define L_open_pulse  1300
#define L_close_pulse 1800

float L_Angle_Real = -90;
float R_Angle_Real = -90;
float L_Angle_Tar;
float R_Angle_Tar;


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

void L_set_angle(float Angle, uint16_t ms)
{
	if(Angle+L_Angle_fix > 90){
		Angle = 90-L_Angle_fix;
	}
	if(Angle+L_Angle_fix < -90){
		Angle = -90-L_Angle_fix;
	}
	uint16_t pulse = GetPulse(Angle+L_Angle_fix);
	uint16_t delay = ms/100;
	float stepSize = (Angle-L_Angle_Real)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
			L_Angle_Real += stepSize;
			TIM_SetCompare1(TIM8, GetPulse(L_Angle_Real+L_Angle_fix));
			vTaskDelay(delay);  // 需要实现毫秒延时函数
	}	
	
	PWM_SetCompare1(pulse);
	L_Angle_Real = Angle;
}

void R_set_angle(float Angle, uint16_t ms)
{
	if(Angle+R_Angle_fix > 90){
		Angle = 90-R_Angle_fix;
	}
	if(Angle+R_Angle_fix < -90){
		Angle = -90-R_Angle_fix;
	}
	uint16_t pulse = GetPulse(Angle+R_Angle_fix);
	uint16_t delay = ms/100;
	float stepSize = (Angle-R_Angle_Real)/100.0;
	
	for(uint16_t i = 0; i < 100; i++)
	{
			R_Angle_Real += stepSize;
			TIM_SetCompare3(TIM8, GetPulse(R_Angle_Real+R_Angle_fix));
			vTaskDelay(delay);  // 需要实现毫秒延时函数
	}	
	
	PWM_SetCompare3(pulse);
	R_Angle_Real = Angle;
}

void L_ZhuaZi_close(uint16_t ms)
{
	uint16_t pulse = L_close_pulse;
	uint16_t delay = ms/10;
	float stepSize = 10;
	
	for(uint16_t i = L_open_pulse; i < pulse; i+=40)
	{
			TIM_SetCompare2(TIM8, i);
			vTaskDelay(delay);
	}	
	PWM_SetCompare2(L_close_pulse);
}

void L_ZhuaZi_open(uint16_t ms)
{	
	uint16_t pulse = L_open_pulse;
	uint16_t delay = ms/10;
	float stepSize = 10;
	
	for(uint16_t i = L_close_pulse; i < pulse; i-=40)
	{
			TIM_SetCompare2(TIM8, i);
			vTaskDelay(delay);
	}	
	PWM_SetCompare2(L_open_pulse);
}
