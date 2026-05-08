#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "HeaderFiles.h"

extern float Rotate_Angle_Real;
extern float Extend_Pulse_Real;
extern uint16_t Camera_Pulse;

//角度脉冲转换
uint16_t GetPulse(float Theta, uint16_t Angle);
//设置云台角度
void set_rotate_angle(float Angle);
//设置延时角度
void set_extend_cm(float Data_cm);
void extend_cm(float Data_cm);
//设置爪子角度
void ZhuaZi_close(void);
void ZhuaZi_open(void);
//设置门角度
void door_close(void);
void door_open(void);

void CameraPulse(uint16_t pulse);

#endif


