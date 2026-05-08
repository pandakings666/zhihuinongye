#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"


uint16_t L_Pulse_Real = 1500;
uint16_t R_Pulse_Real = 1500;
uint16_t L_Pulse_Tar;
uint16_t R_Pulse_Tar;


uint16_t GetPulse(float Theta)
{
	L_Pulse_Tar = 1500-Theta*1000/180;	//360度舵机
	return L_Pulse_Tar;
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


void Looking( int pos) {
    switch(pos)
	{
		default:
		break;
	}		
}	
