#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "HeaderFiles.h"

extern float Rotate_Angle_Real;
extern float Extend_Pulse_Real;
extern float Rotate_Angle_Tar;

//角度脉冲转换
uint16_t GetPulse(float Theta, uint16_t Angle);
//观测位
void Looking(int pos);
//设置云台角度
void set_rotate_angle(float Angle,uint16_t ms);
//设置延时角度
void set_extend_cm(float Data_cm,uint16_t ms);
void extend_cm(float Data_cm, uint16_t ms);
//设置爪子角度
void ZhuaZi_close(uint16_t ms);
void ZhuaZi_open(uint16_t ms);

#endif


