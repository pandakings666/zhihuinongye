#ifndef __TIMER_H
#define __TIMER_H

#include "HeaderFiles.h"

extern bool Timer_Flag;
extern bool Timer7_Flag;
extern uint16_t Tim2_count;

extern float real_pos;

//超声波定时器
void Ultrasonic_Timer_Init(void);
//程序运行定时器
void Func_Timer_Init(uint16_t ARR, uint16_t PSC);	
//串口定时器
void Usart_Timer_Init(uint16_t ARR, uint16_t PSC);	
//PWM定时器
void PWM_Timer_Init(void);	
//里程计定时器
void Move_Timer_Init(void);


void PWM_SetCompare1(uint16_t Compare);
void PWM_SetCompare2(uint16_t Compare);
void PWM_SetCompare3(uint16_t Compare);
void PWM_SetCompare4(uint16_t Compare);

#endif

