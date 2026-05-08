#ifndef __TIMER_H
#define __TIMER_H

#include "HeaderFiles.h"

extern FlagStatus Timer_Flag;
extern FlagStatus Timer4_Flag;
extern uint16_t Tim2_count;

void Timer2_Init(void);
void Timer3_Init(void);
void Timer6_Init(uint16_t ARR, uint16_t PSC);
void Timer7_Init(uint16_t ARR, uint16_t PSC);
void Timer8_Init(void);

void PWM_SetCompare1(uint16_t Compare);
void PWM_SetCompare2(uint16_t Compare);
void PWM_SetCompare3(uint16_t Compare);
void PWM_SetCompare4(uint16_t Compare);

#endif

