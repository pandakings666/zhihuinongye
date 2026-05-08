#include "Move.h"
#include "Bujin.h"
#include "OLED.h"
#include "LED.h"
#define half_wide_size  0.2f


struct move speed = {0, 0, 0};
struct move angle_speed = {0, 0, 0};

float v[2] = {0}; //0为左轮，1为右轮
                  //地址1,4为左轮，2,3为右轮
float TarAngle=0;

//旋转PID参数设置定义
float error = 0;     //角度误差
float last_error = 0;//上次误差
float ErrorInt = 0;
float Result = 0;   //输出结果
float kp_A2 = 0.04; //旋转kp
float ki_A2 = 0.001;//旋转ki
float kd_A2 = 0.03; //旋转kd


/**
* @brief	 4轮差速
* @param	 Velocity 小车整体速度
* @param	 Palstance 小车旋转角速度，大于0右转，小于0左转
* @retval  None
*/
void DiffX4_Wheel_Speed_Model_Config(float Velocity, float Palstance)
{ 
  Palstance = -Palstance;

  v[0] = Velocity+Palstance*half_wide_size;
  v[1] = -(Velocity-Palstance*half_wide_size);

    if(v[0] > 0) //左轮正转
  {
    Emm_V5_Vel_Control(1, 1, v[0]*10, 255, 1);
    Emm_V5_Vel_Control(4, 1, v[0]*10, 255, 1);
    Emm_V5_Synchronous_motion(0);
  }
  else         //左轮反转
  {
    Emm_V5_Vel_Control(1, 0, (-v[0])*10, 255, 1);
    Emm_V5_Vel_Control(4, 0, (-v[0])*10, 255, 1);
    Emm_V5_Synchronous_motion(0);
  }

  if(v[1] > 0) //右轮正转
  {
    Emm_V5_Vel_Control(2, 1, v[1]*10, 255, 1);
    Emm_V5_Vel_Control(3, 1, v[1]*10, 255, 1);
    Emm_V5_Synchronous_motion(0);
  }
  else         //右轮反转
  {
    Emm_V5_Vel_Control(2, 0, (-v[1])*10, 255, 1);
    Emm_V5_Vel_Control(3, 0, (-v[1])*10, 255, 1);
    Emm_V5_Synchronous_motion(0);
  }
}

/**
* @brief	 原地旋转
* @param	 dir 小车旋转方向，大于0右转，小于0左转
* @param	 angle 小车旋转角速度
* @retval  None
*/
void XuanZhuan(FlagStatus dir, uint8_t angle)
{
  if(dir == 0)
  {
    Emm_V5_Pos_Control(1, 0, 20, 25, angle*36, 0, 1);
    Delay_ms(10);
    Emm_V5_Pos_Control(2, 0, 20, 25, angle*36, 0, 1);
    Delay_ms(10);
    Emm_V5_Pos_Control(3, 0, 20, 25, angle*36, 0, 1);
    Delay_ms(10);
    Emm_V5_Pos_Control(4, 0, 20, 25, angle*36, 0, 1);
    Delay_ms(10);

    Emm_V5_Synchronous_motion(0);
  }
  else
  {
    Emm_V5_Pos_Control(1, 1, 20, 25, angle*36, 0, 1);
    Delay_ms(10);
    Emm_V5_Pos_Control(2, 1, 20, 25, angle*36, 0, 1);
    Delay_ms(10);
    Emm_V5_Pos_Control(3, 1, 20, 25, angle*36, 0, 1);
    Delay_ms(10);
    Emm_V5_Pos_Control(4, 1, 20, 25, angle*36, 0, 1);
    Delay_ms(10);

    Emm_V5_Synchronous_motion(0);
  }
}


void Move_Updata(void)
{
	static float Last_Speed=0;
	static float Last_AngleSpeed=0;
	/***** 速度限幅 *****/
    if(fabs(speed.real - speed.tar) > 1e-4)//if(speed.real - speed.tar >0.01 | speed.real - speed.tar <-0.01)//
    {
		//最低限幅
		if(speed.diff < -1.2)	speed.diff = -1.2;
		//最高限幅
		if(speed.diff > 1.2)	speed.diff = 1.2;
		//最小限幅
		if(fabs(speed.diff) < 0.1)
		{
			if(speed.diff > 0)	speed.diff = 0.1;
			if(speed.diff < 0)	speed.diff = -0.1;
		}
		//速度赋值
        speed.real += speed.diff;
		//极限消除
		if(fabs(speed.real - speed.tar) < 1.2)	speed.real = speed.tar;
    }
	
	/***** 角速度限幅 *****/
    if(fabs(angle_speed.real - angle_speed.tar) > 1e-4)//if(angle_speed.real - angle_speed.tar >0.01 | angle_speed.real - angle_speed.tar <-0.01)//
    {
		//最低限幅
		if(angle_speed.diff < -2)	angle_speed.diff = -2;
		//最高限幅
		if(angle_speed.diff > 2)	angle_speed.diff = 2;
		//最小限幅
		if(fabs(angle_speed.diff) < 0.1)
		{
			if(angle_speed.diff > 0)	angle_speed.diff = 0.1;
			if(angle_speed.diff < 0)	angle_speed.diff = -0.1;
		}
		//角速度赋值
        angle_speed.real += angle_speed.diff;
		//极限消除
		if(fabs(angle_speed.real - angle_speed.tar) < 2)	angle_speed.real = angle_speed.tar;
    }
    
    //速度限幅
	if(fabs(speed.real) > 12)
	{
		if(speed.real > 0)	speed.real = 12;
		if(speed.real < 0)	speed.real = -12;
	}
	if(fabs(angle_speed.real) > 24)
	{
		if(angle_speed.real > 0)	angle_speed.real = 24;
		if(angle_speed.real < 0)	angle_speed.real = -24;
	}
	//四轮差速赋值
	if(Last_Speed != speed.real | Last_AngleSpeed != angle_speed.real)
	{
		Last_Speed = speed.real;
		Last_AngleSpeed = angle_speed.real;
		DiffX4_Wheel_Speed_Model_Config(speed.real, angle_speed.real);

	}
}

void Rotate_Updata(float tar_angle)
{
	double Angle_Difference;  //定义角度误差
	Angle_Difference = tar_angle - global_angle;

	 //角度死区判断
	if (fabs(Angle_Difference)<0.2) 
	{
		angle_speed.tar = 0;
		angle_speed.diff = (angle_speed.tar - angle_speed.real);
	}
	else
	{
		//累积误差
		error=tar_angle-global_angle;
		ErrorInt += error;
		//PID计算
		Result = kp_A2 * error + ki_A2 * ErrorInt + kd_A2 * (error - last_error);
		//变化死区限制
		if (Result > 3) 
		Result = 3;
		if (Result < -3) 
		Result = -3;
		
		last_error=error;
		
		angle_speed.tar = Result;
		angle_speed.diff = (angle_speed.tar - angle_speed.real);
	}
	DiffX4_Wheel_Speed_Model_Config(speed.real, angle_speed.real);
}

void Touch_Init(void)	//Pin8
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		//开启GPIOB的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);		//开启AFIO的时钟，外部中断必须开启AFIO的时钟
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);						//将PA8引脚初始化为上拉输入
	
	/*AFIO选择中断引脚*/
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource8);//将外部中断的8号线映射到GPIOA，即选择PA8为外部中断引脚
	
	/*EXTI初始化*/
	EXTI_InitTypeDef EXTI_InitStructure;						//定义结构体变量
	EXTI_InitStructure.EXTI_Line = EXTI_Line8;		//选择配置外部中断的0号线和1号线
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;					//指定外部中断线使能
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;			//指定外部中断线为中断模式
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;		//指定外部中断线为下降沿触发
	EXTI_Init(&EXTI_InitStructure);								//将结构体变量交给EXTI_Init，配置EXTI外设
		
	/*NVIC配置*/
	NVIC_InitTypeDef NVIC_InitStructure;						//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;			//选择配置NVIC的EXTI0线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	//指定NVIC线路的抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;			//指定NVIC线路的响应优先级为1
	NVIC_Init(&NVIC_InitStructure);								//将结构体变量交给NVIC_Init，配置NVIC外设
}

void EXTI9_5_IRQHandler(void) {
  if (EXTI_GetITStatus(EXTI_Line8) != RESET) {
    Emm_V5_Vel_Control(5,0,0,0,0);
	LED2_Turn();
    EXTI_ClearITPendingBit(EXTI_Line8);  // 清除中断标志
  }
}

