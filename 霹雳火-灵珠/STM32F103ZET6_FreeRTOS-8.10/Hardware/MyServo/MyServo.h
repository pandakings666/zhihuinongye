#ifndef MYSERVO_H_
#define MYSERVO_H_

#include "HeaderFiles.h"

typedef struct {
    float current_angle;  // 当前角度
    float target_angle;   // 目标角度
    float step_angle;     // 步长
    uint16_t step_delay;  // 步时ms
    uint8_t pwm_channel;  // 对应PWM通道
	uint8_t delay_count;  //延时计数
	uint8_t move_flag;	  // 移动标志位
} Servo_t;
extern Servo_t servos[];

extern float Rotate_Angle_Real;
extern float Extend_Pulse_Real;


//角度脉冲转换
uint16_t GetPulse(float Theta, uint16_t Angle);
//观测位
void Looking(int pos);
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

void servo_set_angle(uint8_t channel, float Angle);
void set_servo_angle(uint8_t channel, float Angle, uint16_t ms);

#endif


