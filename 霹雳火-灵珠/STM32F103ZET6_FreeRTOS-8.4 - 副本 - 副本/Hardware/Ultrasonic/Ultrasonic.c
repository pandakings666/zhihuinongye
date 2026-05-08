#include "Ultrasonic.h"
#include "Timer.h"

/*卡尔曼滤波数值配置*/
float P=1;
float P_;  //对应公式中的p'
float X=0;
float X_;  //X'
float K=0;
float Q=0.01;//噪声
float R=1;	//R如果很大，更相信预测值，那么传感器反应就会迟钝，反之相反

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

bool Ultrasonic_flag = 0;

void Ultrasonic_Init(void)
{	
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);		//开启GPIOB的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);		//开启AFIO的时钟，外部中断必须开启AFIO的时钟
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		//GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;				//GPIO引脚，赋值为第0号引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//GPIO速度，赋值为50MHz
	
	GPIO_Init(GPIOB, &GPIO_InitStructure);					//将赋值后的构体变量传递给GPIO_Init函数

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);						//将PB0引脚初始化为上拉输入
	
	GPIO_ResetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);

	/*AFIO选择中断引脚*/
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);//将外部中断的14号线映射到GPIOB，即选择PB14为外部中断引脚
	
	/*EXTI初始化*/
	EXTI_InitTypeDef EXTI_InitStructure;						//定义结构体变量
	EXTI_InitStructure.EXTI_Line = EXTI_Line1;					//选择配置外部中断的14号线
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;					//指定外部中断线使能
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;			//指定外部中断线为中断模式
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;		//指定外部中断线为上升沿触发
	EXTI_Init(&EXTI_InitStructure);								//将结构体变量交给EXTI_Init，配置EXTI外设
	
	/*NVIC配置*/
	NVIC_InitTypeDef NVIC_InitStructure;						//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;		//选择配置NVIC的EXTI15_10线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	//指定NVIC线路的抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;			//指定NVIC线路的响应优先级为1
	NVIC_Init(&NVIC_InitStructure);								//将结构体变量交给NVIC_Init，配置NVIC外设
	
	Ultrasonic_Timer_Init();
	RCC_APB2PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
}

void start_ultrasonic(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_0);
	Delay_us(50);
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0);		// 等待超声波发送开始
	Serial5_Printf("start\r\n");
	Tim2_count = 0;
	TIM_SetCounter(TIM2,0);                             // 清空定时器的计数器
}

float get_mm(void)
{
	if(Ultrasonic_flag == 1){
		Ultrasonic_flag = 0;
		return Distance_mm;
	}else{
		return 0;
	}
}

void EXTI1_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line1) == SET)		//判断是否是外部中断0号线触发的中断
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
		{
			uint16_t count_end;
			count_end = Tim2_count;									// time以us为单位 time每经过10us加一次值，所以实际的时间值需要乘于10
														// 66ms 为超声波能测量的最大值,超过即可视为超时
			if(count_end/100.0 <= 20)		                       //  要求超声波一来一回的时间不超过66ms
			{
				distance = (count_end * 346) / 2.0;               // 单位转换： 声速340m/s -> 340000 mm / 1000 ms = 340 mm/ms
				Distance_mm = distance/100.0;                  // 再一次单位转换 ms -> us 由于Distance的单位没化完，所以再除以100 将ms化为us
				Ultrasonic_flag = 1;
				Distance_mm = KLM(Distance_mm);
				Serial5_Printf("get:%.2f\r\n",Distance_mm);
			}
		}
		EXTI_ClearITPendingBit(EXTI_Line1);		//清除外部中断14号线的中断标志位
													//中断标志位必须清除
													//否则中断将连续不断地触发，导致主程序卡死
	}
}

