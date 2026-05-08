#ifndef __ANGLE_TO_MY_PWM__
#define __ANGLE_TO_MY_PWM__


float Range1_Get_PWM(float angel);
float Range2_Get_PWM(float angel);
float Range3_Get_PWM(float angel);
float Get_PWM(float angel);
void Get_uint8_PWM(float PWM,uint8_t *HighByte,uint8_t *LowByte);
#endif