#ifndef __HEADERFILES_H
#define __HEADERFILES_H

#include "stm32f10x.h"
#include "Delay.h"
#include "FreeRTOS.h"
#include "task.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdbool.h>

#define Pai	3.1416f

extern uint16_t StateFlag;
extern volatile float global_angle;
extern volatile float angular_velocity_y;
extern volatile float angular_velocity_z;

//×´Ì¬»ú
typedef enum{ 
	STATE_Tast = 99,
	STATE_A_Start=0,
	STATE_A1  =1,
	STATE_A2  =2,
	STATE_A3  =3,
	STATE_A4 = 4,
	STATE_A_1 =5,
	STATE_B_Start = 6,
	STATE_B1  =7,
	STATE_B2  =8,
	STATE_B3  =9,
	STATE_B4  =10,
	STATE_C_Start,
	STATE_C,
	STATE_C_1,
	STATE_idle = -1
}State;
extern State MyPos;


void OLED_ShowData(void);

#endif

