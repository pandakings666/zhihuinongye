#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define L_Angle_fix -5

uint16_t L_Pulse_Real = 1500;
uint16_t R_Pulse_Real = 1500;
uint16_t L_Pulse_Tar;
uint16_t R_Pulse_Tar;


uint16_t GetPulse(float Theta)
{
	L_Pulse_Tar = 1500-Theta*1000/90;	//180¶È¶æ»ú
	return L_Pulse_Tar;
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
	if(Angle > 45){
		Angle = 45;
	}
	if(Angle < -45){
		Angle = -45;
	}
	uint16_t pulse = GetPulse(Angle+L_Angle_fix);
	PWM_SetCompare1(pulse);
}

void R_set_angle(float Angle)
{
	if(Angle > 45){
		Angle = 45;
	}
	if(Angle < -45){
		Angle = -45;
	}
	uint16_t pulse = GetPulse(Angle);
	PWM_SetCompare1(GetPulse(Angle));
}

void L_ZhuaZi_close(void)
{
	PWM_SetCompare1(2300);
}

void L_ZhuaZi_open(void)
{
	PWM_SetCompare1(700);
}
