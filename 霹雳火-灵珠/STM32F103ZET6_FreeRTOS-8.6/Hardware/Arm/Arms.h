#ifndef ARMS_H
#define ARMS_H

#include "HeaderFiles.h"

extern float now_pos;
extern bool look_pos;

void Move_up(float Data_cm);
void Move_down(float Data_cm);
void Move_Pos(float Tar_pos);

void Arm_put(void);
void Arm_init(void);
void Watch_Position(bool look_pos, uint8_t num);


#endif
