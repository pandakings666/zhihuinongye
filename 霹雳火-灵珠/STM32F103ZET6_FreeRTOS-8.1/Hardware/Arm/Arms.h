#ifndef ARMS_H
#define ARMS_H

#include "HeaderFiles.h"

extern float now_pos;

void Move_up(float Data_cm);
void Move_down(float Data_cm);
void Move_on(float Data_cm);
void Move_back(float Data_cm);

void Arm_put(void);
void Arm_init(void);
void Watch_Position(uint8_t num);


#endif
