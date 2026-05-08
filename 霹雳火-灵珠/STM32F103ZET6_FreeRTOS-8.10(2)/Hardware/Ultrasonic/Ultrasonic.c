#include "Ultrasonic.h"
#include "Timer.h"

/*卡尔曼滤波数值配置*/
float P=1;
float P_;  //对应公式中的p'
float X=0;
float X_;  //X'
float K=0;
float Q=0.01;//噪声
float R=0.06;	//R如果很大，更相信预测值，那么传感器反应就会迟钝，反之相反

/*卡尔曼函数*/
float KLM(float Z)
{
  X_=X+0;
  P_=P+Q;
  K=P_/(P_+R);
  X=X_+K*(Z-X_);
  P=P_-K*P_;
  return X;
}

float distance;
float Distance_mm;
float Last_dis=0;

float UltrasonicData=0;

void Ultrasonic_Init(void)
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	//开启GPIOA的时钟
															//使用各个外设前必须开启时钟，否则对外设的操作无效
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;					//定义结构体变量
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		//GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;				//GPIO引脚，赋值为第0号引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//GPIO速度，赋值为50MHz
	
	GPIO_Init(GPIOB, &GPIO_InitStructure);					//将赋值后的构体变量传递给GPIO_Init函数
															//函数内部会自动根据结构体的参数配置相应寄存器
															//实现GPIOA的初始化
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;		//GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;				//GPIO引脚，赋值为第0号引脚
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);
	
	/*模块初始化*/	
	Ultrasonic_Timer_Init();
	RCC_APB2PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
}

float get_mm(void)
{
	uint16_t count_end;

	GPIO_SetBits(GPIOB,GPIO_Pin_0);
	Delay_us(50);
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0);		// 等待超声波发送开始
	Tim2_count = 0;
	TIM_SetCounter(TIM2,0);                             // 清空定时器的计数器
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 1);		// 等待超声波接收完毕
	count_end = Tim2_count;									// time以us为单位 time每经过10us加一次值，所以实际的时间值需要乘于10
														// 66ms 为超声波能测量的最大值,超过即可视为超时
	if(count_end/100.0 <= 10)//3.4mm/ms		            //  要求超声波一来一回的时间不超过66ms
	{
		distance = (count_end * 346) / 2.0;               // 单位转换： 声速340m/s -> 340000 mm / 1000 ms = 340 mm/ms
		Distance_mm = distance/100.0;                  // 再一次单位转换 ms -> us 由于Distance的单位没化完，所以再除以100 将ms化为us
	}
	
	Distance_mm = KLM(Distance_mm);
	return Distance_mm;
}
