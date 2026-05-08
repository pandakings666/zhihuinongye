#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "HeaderFiles.h"

extern uint16_t L_Angle_Real;
extern uint16_t R_Angle_Real;
extern uint16_t L_Angle_Tar;
extern uint16_t R_Angle_Tar;


uint16_t GetPulse(float Theta);
void Looking(int pul);
void L_set_angle(float Angle);
void R_set_angle(float Angle);
void L_ZhuaZi_close(uint16_t ms);
void L_ZhuaZi_open(uint16_t ms);

#endif


