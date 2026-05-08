#ifndef ARMS_H
#define ARMS_H

#include "HeaderFiles.h"

extern float LX_now_pos;
extern float LY_now_pos;

void L_Move_up(float Data_cm);
void L_Move_down(float Data_cm);
void L_Move_on(float Data_cm);
void L_Move_back(float Data_cm);

void Arm_put(void);
void Arm_init(void);
void Watch_Position(uint8_t num);


#endif
