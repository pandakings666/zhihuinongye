#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define L_Angle_fix -5

uint16_t L_Angle_Real = 0;
uint16_t R_Angle_Real = 0;
uint16_t L_Angle_Tar;
uint16_t R_Angle_Tar;


uint16_t GetPulse(float Theta)
{
	uint16_t Pulse = 1500-Theta*1000/90;	//180¶È¶æ»ú
	return Pulse;
}


void Looking( int pos) {
    switch(pos)
	{
		default:
		break;
	}		
}	

void L_set_angle(float Angle)
{
	if(Angle > 90){
		Angle = 90;
	}
	if(Angle < -90){
		Angle = -90;
	}
	uint16_t pulse = GetPulse(Angle+L_Angle_fix);
	PWM_SetCompare1(pulse);
}

void R_set_angle(float Angle)
{
	if(Angle > 90){
		Angle = 90;
	}
	if(Angle < -90){
		Angle = -90;
	}
	uint16_t pulse = GetPulse(Angle);
	PWM_SetCompare1(GetPulse(Angle));
}

void L_ZhuaZi_close(uint16_t ms)
{
	PWM_SetCompare2(2000);
	Delay_ms(ms);
}

void L_ZhuaZi_open(uint16_t ms)
{
	PWM_SetCompare2(1000);
	Delay_ms(ms);
}
