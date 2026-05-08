#include "MyServo.h"
#include "Serial.h"
#include "Servo.h"
#include "Timer.h"

#define Angle_fix -8.0

#define open_pulse  1000
#define close_pulse 1650

#define L0 1.05f
#define L1 6.2f	//6.2 越小越长
#define L2 7.4f	//7.0 越小越长

/*****  舵机定义  *****/
// 初始化多个舵机
Servo_t servos[3] = {
    {0 , 0 , 0, 10, 1, 0, 0},  // 云台：初始90°,目标,步长,步时ms，通道1, 计数, 停止
    {120, 120, 0, 10, 2, 0, 0},  // 伸缩：初始60°,目标,步长,步时ms, 通道2, 计数, 停止
	{36, 36, 0, 10, 4, 0, 0},  // 爪子：初始90°,目标,步长,步时ms, 通道4, 计数, 停止
};

float Rotate_Angle_Real = 0;
float Rotate_Angle_Tar;

float Extend_Pulse_Real = 1500.0;
float Extend_Now_cm = 15.0;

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
void set_rotate_angle(float Angle, uint16_t ms)	//时间最好是100的整除
{
	if(Angle > 180){
		Angle = 180-Angle_fix;
	}
	if(Angle < -180){
		Angle = -180-Angle_fix;
	}
	set_servo_angle(0,Angle,ms);
	Rotate_Angle_Real = Angle;
}

//伸缩长度设置
void set_extend_cm(float Data_cm, uint16_t ms)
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
	
	Serial5_Printf("cm=%.2f\r\n",Data_cm);
	Serial5_Printf("theta1=%.2f\r\n",theta1);
	Serial5_Printf("theta2=%.2f\r\n",theta2);
	Serial5_Printf("theta=%.2f\r\n",theta/Pai*180);
	
	set_servo_angle(1,theta/Pai*180,ms);
	Extend_Now_cm = Data_cm*2;
}

//伸缩相对距离
void extend_cm(float Data_cm, uint16_t ms)
{
	float temp_cm = Extend_Now_cm+Data_cm;
	Serial5_Printf("Extend_Now_cm=%.2f\r\n",Extend_Now_cm);
	Serial5_Printf("Data_cm=%.2f\r\n",Data_cm);
	Serial5_Printf("temp_cm=%.2f\r\n",temp_cm);
	
	set_extend_cm(temp_cm, ms);
}

//爪子关闭
void ZhuaZi_close(uint16_t ms)
{
	set_servo_angle(2,-5,ms);
}

//爪子张开
void ZhuaZi_open(uint16_t ms)
{	
	set_servo_angle(2,45,ms);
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
			uint16_t pulse = 2500-Angle/180.0*2000 - 100;	//居中时1400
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
