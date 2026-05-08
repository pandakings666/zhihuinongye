#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define Angle_fix -4.0

//爪子脉冲
#define zhuazi_open_pulse  1000
#define zhuazi_close_pulse 1500
//门脉冲
#define door_open_pulse  500
#define door_close_pulse 1500

#define L0 1.05f
#define L1 7.2f	//6.2 越小越长
#define L2 8.4f	//7.0 越小越长

/*****  舵机定义  *****/
// 初始化多个舵机
Servo_t servos[3] = {
    {0 , 0 , 0, 10, 1, 0, 0},  // 云台：初始90°,目标,步长,步时ms，通道1, 计数, 停止
    {120, 120, 0, 10, 2, 0, 0},  // 伸缩：初始60°,目标,步长,步时ms, 通道2, 计数, 停止
	{36, 36, 0, 10, 4, 0, 0},  // 爪子：初始90°,目标,步长,步时ms, 通道4, 计数, 停止
};

float Rotate_Angle_Real = 0;

float Extend_Pulse_Real = 1400.0;
float Extend_Now_cm = 20.0;

//角度脉冲转换
uint16_t GetPulse(float Theta, uint16_t Angle)
{
	uint16_t Pulse = 1500-Theta*1000/(float)(Angle/2.0);
	return Pulse;
}

//观测位
void Looking( int pos) {
    switch(pos)
	{
		default:
		break;
	}		
}	

//云台角度设置
void set_rotate_angle(float Angle)	//时间最好是100的整除
{
	if(Angle+Angle_fix > 135){
		Angle = 135-Angle_fix;
	}
	if(Angle+Angle_fix < -135){
		Angle = -135-Angle_fix;
	}
	uint16_t pulse = GetPulse(Angle+Angle_fix,270);
	RotateSetPWM(pulse);
	Rotate_Angle_Real = Angle;
}

//伸缩长度设置
void set_extend_cm(float Data_cm)
{
	if(Data_cm < 10){
		Data_cm = 0;
	}else if(Data_cm > (L1+L2)*0.9*2){
		Data_cm = (L1+L2)*0.9*2;
	}
	Data_cm = Data_cm/2.0;
	float theta1 = atanf(L0/Data_cm);
	float long1 = sqrt(Data_cm*Data_cm + L0*L0);
	float theta2 = acos((L2*L2 + long1*long1 - L1*L1)/(2*L2*long1));
	float theta = (theta1 + theta2)*2;
	
	uint16_t pulse = 2500-theta/Pai*2000 - 50;	//居中时1450
	
	ExtendSetPWM(pulse);
	Extend_Now_cm = Data_cm*2;
}

//伸缩相对距离
void extend_cm(float Data_cm)
{
	Extend_Now_cm += Data_cm;
	set_extend_cm(Extend_Now_cm);
}

//爪子关闭
void ZhuaZi_close(void)
{
	ZhuaZiSetPWM(zhuazi_close_pulse);
}
//爪子张开
void ZhuaZi_open(void)
{	
	ZhuaZiSetPWM(zhuazi_open_pulse);
}

//门关闭
void door_close(void)
{
	ZhuaZiSetPWM(door_close_pulse);
}
//门打开
void door_open(void)
{	
	ZhuaZiSetPWM(door_open_pulse);
}

//舵机设置角度
void servo_set_angle(uint8_t channel, float Angle)
{
	switch(channel)
	{
		case 1:{
			uint16_t pulse = GetPulse(Angle+Angle_fix,270);
			RotateSetPWM(pulse);
			break;
		}
		case 2:{
			uint16_t pulse = 2500-Angle/180.0*2000 + 50;	//居中时1550
			ExtendSetPWM(pulse);
			break;
		}
		case 3:{
			break;
		}
		case 4:{
			uint16_t pulse = GetPulse(Angle,180);
			ZhuaZiSetPWM(pulse);
			break;
		}
	}
}

//设置舵机角度
void set_servo_angle(uint8_t i, float Angle, uint16_t ms)
{
	servos[i].target_angle = Angle;
	servos[i].step_delay = ms/100.0;
}
