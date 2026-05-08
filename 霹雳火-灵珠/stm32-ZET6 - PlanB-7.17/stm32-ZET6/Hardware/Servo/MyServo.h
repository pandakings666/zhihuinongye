#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "HeaderFiles.h"

extern uint16_t L_Pulse_Real;
extern uint16_t R_Pulse_Real;
extern uint16_t L_Pulse_Tar;
extern uint16_t R_Pulse_Tar;


uint16_t GetPulse(float Theta);
void ZhuaZi_close(void);
void ZhuaZi_open(void);
void Put_Down(void);
void Looking(int pul);

#endif


