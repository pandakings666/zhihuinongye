#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "stm32f10x.h"                  // Device header

extern uint16_t Pulse0_Real;
extern uint16_t Pulse1_Real;
extern uint16_t Pulse2_Real;
extern uint16_t Pulse3_Real;
extern uint16_t Pulse0_Tar;
extern uint16_t Pulse1_Tar;
extern uint16_t Pulse2_Tar;
extern uint16_t Pulse3_Tar;

double TurnAngle(double theta);
void GetPulse(uint8_t X, uint8_t Y, FlagStatus Y_state, uint8_t Theta);
void ZhuaZi_close(void);
void ZhuaZi_open(void);
void Put_Down(void);

#endif


