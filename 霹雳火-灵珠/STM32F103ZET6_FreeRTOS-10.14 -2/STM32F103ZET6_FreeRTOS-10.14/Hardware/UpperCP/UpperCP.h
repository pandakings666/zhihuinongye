#ifndef UPPERCP_H
#define UPPERCP_H

#include "HeaderFiles.h"

extern char *ret;

extern uint8_t PosFlag;
extern uint8_t fruits[8];
extern uint8_t fruits_count;

extern uint8_t CameraFlag;

void UpperCP_RX(void);

void cmd_func(void);
void speed_func(void);
void angle_func(void);
void face_func(void);
void voice_func(void);
void Arm_func(void);
void ErWeiMa_func(void);
void Move_func(void);

#endif

