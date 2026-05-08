#include "Move.h"
#include "Bujin.h"
#include "OLED.h"
#include "LED.h"
#include "Timer.h"
#define half_wide_size  0.2f

float angle_fix = 0;	//偏航角修正

struct move speed = {0, 0, 0};
struct move angle_speed = {0, 0, 0};

float v[2] = {0}; //0为左轮，1为右轮
                  //地址1,4为左轮，2,3为右轮

float TarAngle=0;
float TarPos = 360.0;

bool is_moving = 0;


TickType_t t_move_start;
TickType_t move_delay_ticks;

//旋转PID参数设置定义
float SpeedError0 = 0;     //角度误差
float SpeedError1 = 0;//上次误差
float SpeedErrorInt = 0;
float SpeedResult = 0;   //输出结果

float AngleError0 = 0;     //角度误差
float AngleError1 = 0;//上次误差
float AngleErrorInt = 0;
float AngleResult = 0;   //输出结果

float kp_A1 = 0.5; //旋转kp	0.5
float ki_A1 = 0.00;//旋转ki 0
float kd_A1 = 0.5; //旋转kd	0.5
//旋转pid
float kp_A2 = 0.5; //旋转kp	0.5
float ki_A2 = 0.000;//旋转ki 0
float kd_A2 = 0.5; //旋转kd	0.5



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
		Emm_V5_Vel_Control(left_head, 1, v[0]*10, 255, 1);
		Emm_V5_Vel_Control(left_tail, 1, v[0]*10, 255, 1);
	}
	else         //左轮反转
	{
		Emm_V5_Vel_Control(left_head, 0, (-v[0])*10, 255, 1);
		Emm_V5_Vel_Control(left_tail, 0, (-v[0])*10, 255, 1);
	}

	if(v[1] > 0) //右轮正转
	{
		Emm_V5_Vel_Control(right_head, 1, v[1]*10, 255, 1);
		Emm_V5_Vel_Control(right_tail, 1, v[1]*10, 255, 1);
	}
	else         //右轮反转
	{
		Emm_V5_Vel_Control(right_head, 0, (-v[1])*10, 255, 1);
		Emm_V5_Vel_Control(right_tail, 0, (-v[1])*10, 255, 1);
	}
	Emm_V5_Synchronous_motion(0);
}

/* 直行速度更新 */
void Move_Updata(void)
{
	static float Last_Speed=0;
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
		if(fabs(speed.real - speed.tar) < 1.2)	
			speed.real = speed.tar;
    }
	
    
    //速度限幅
	if(fabs(speed.real) > 12)
	{
		if(speed.real > 0)	speed.real = 12;
		if(speed.real < 0)	speed.real = -12;
	}
	//四轮差速赋值
	if(Last_Speed != speed.real)
	{
		Last_Speed = speed.real;
	}
}

int DetermineRotationDirection(float current_angle, float target_angle) {
    // 1. 计算角度差值 (规范化到[-180, 180]范围)
    float diff = target_angle - current_angle;
    
    // 2. 处理角度跨越360°边界的情况
    if (diff > 180.0f) {
        diff -= 360.0f;
    } else if (diff < -180.0f) {
        diff += 360.0f;
    }
    
    // 3. 根据差值符号判断方向
    if (diff > 0.1f) {        // 添加死区避免抖动
        return 1;   // 需要逆时针旋转
    } else if (diff < -0.1f) {
        return -1;  // 需要顺时针旋转
    } else {
        return 0;   // 已在目标角度
    }
}
// 规范化角度到0-360范围
float NormalizeAngle(float angle) {
    angle = fmod(angle, 360.0f);
    if (angle < 0) angle += 360.0f;
    return angle;
}
/* 旋转速度更新 */
void Rotate_Updata(void)
{
	// 规范化当前角度和目标角度
    global_angle = NormalizeAngle(global_angle);
    TarAngle = NormalizeAngle(TarAngle);
    
    float Angle_Difference;  // 定义角度误差
    
    // 计算角度差（考虑最短路径）
    Angle_Difference = TarAngle - global_angle;
    
    // 处理跨越360°边界的情况
    if (Angle_Difference > 180.0f) {
        Angle_Difference -= 360.0f;
    } else if (Angle_Difference < -180.0f) {
        Angle_Difference += 360.0f;
    }
    
    // 应用角度修正
    Angle_Difference += angle_fix;
    
    // 角度死区判断
    if (fabs(Angle_Difference) < 0.1) 
    {
        angle_speed.tar = 0;
        angle_speed.diff = (angle_speed.tar - angle_speed.real);
    }
    else
    {
        // 累积误差
        AngleError0 = AngleError1;
        AngleError1 = Angle_Difference;
        AngleErrorInt += AngleError1;
        
        // PID计算
        AngleResult = kp_A2 * AngleError1 + ki_A2 * AngleErrorInt + kd_A2 * (AngleError1 - AngleError0);
        
        // 变化死区限制
        if (AngleResult > 30) 
            AngleResult = 30;
        if (AngleResult < -30) 
            AngleResult = -30;
        
        angle_speed.real = AngleResult;
    }
	
}

/* 小车前进更新 */
void MovePos(void)
{	
	float pos_diff;  //定义角度误差
	pos_diff = TarPos - real_pos;	
	 //角度死区判断
	if (fabs(pos_diff)<0.01) 
	{
		speed.tar = 0;
		speed.diff = (speed.tar - speed.real);
	}
	else
	{
		//累积误差
		SpeedError0=SpeedError1;
		SpeedError1=pos_diff;
		SpeedErrorInt += SpeedError1;
		//PID计算
		SpeedResult = kp_A1 * SpeedError1 + ki_A1 * SpeedErrorInt + kd_A1 * (SpeedError1 - SpeedError0);
		
		//变化死区限制
		if (SpeedResult > 10)
		SpeedResult = 10;
		if (SpeedResult < -10)
		SpeedResult = -10;
		
		float speed_diff = SpeedResult-speed.real;
		if(speed_diff > 0.004){
			speed.real += speed_diff;
		}else if(speed_diff < -0.004){
			speed.real += speed_diff;
		}else{
			speed.real = SpeedResult;
		}
	}
}

#define wheel_half 4.15
#define time_cof 0.098
void MoveOn(float cm)
{
	is_moving = 1;
 // 启动运动
	taskENTER_CRITICAL();
	Emm_V5_Pos_Control(left_head,0,100,50,cm*3200/(wheel_half*2*Pai),0,1);
	Emm_V5_Pos_Control(left_tail,0,100,50,cm*3200/(wheel_half*2*Pai),0,1);
	Emm_V5_Pos_Control(right_head,1,100,50,cm*3200/(wheel_half*2*Pai),0,1);
	Emm_V5_Pos_Control(right_tail,1,100,50,cm*3200/(wheel_half*2*Pai),0,1);
	Emm_V5_Synchronous_motion(0);
	taskEXIT_CRITICAL();
	Serial5_Printf("Send\r\n");
	// 设置运动状态
	t_move_start = xTaskGetTickCount();
	move_delay_ticks = (TickType_t)(1000 * time_cof * cm); // 注意：这里要确保计算出来的ticks是整数，且单位与系统tick一致}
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

