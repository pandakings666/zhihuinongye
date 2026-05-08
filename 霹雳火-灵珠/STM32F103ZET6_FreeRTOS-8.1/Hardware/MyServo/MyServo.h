#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "HeaderFiles.h"

extern float Angle_Real;
extern float Angle_Tar;


uint16_t GetPulse(float Theta);
void Looking(int pul);
void set_angle(float Angle,uint16_t ms);
void ZhuaZi_close(uint16_t ms);
void ZhuaZi_open(uint16_t ms);

#endif


