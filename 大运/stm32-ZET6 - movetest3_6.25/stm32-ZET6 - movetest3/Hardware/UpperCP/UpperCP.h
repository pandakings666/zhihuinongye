#ifndef UPPERCP_H
#define UPPERCP_H

#include "stm32f10x.h"                  // Device header

void UpperCP_RX(void);

void cmd_func(void);
void speed_func(void);
void angle_speed_func(void);
void voice_func(void);
void servo_func(void);
void QR_func(void);
void ZhuaZi_func(void);
void ActGroup_func(void);
void ArmTest_func(void);

#endif

