#include "delay.h"

extern uint32_t systick_num;
static u8  fac_us=0;//us延时倍乘数
static u16 fac_ms=0;//ms延时倍乘数

/* 添加公共头文件 (FreeRTOS 需要用到) */
#include "FreeRTOS.h"
#include "task.h"

extern void xPortSysTickHandler(void);  // FreeRTOS 的 SysTick 处理函数
 
void Delay_init(void)	 
{
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);	//选择外部时钟  HCLK/8
	fac_us=SystemCoreClock/8000000;	//为系统时钟的1/8  
	fac_ms=(uint16_t)fac_us*1000;//非ucos下,代表每个ms需要的systick时钟数   
}		
	

void Delay_us(uint32_t nus)
{		
	uint32_t ticks;
    uint32_t told,tnow,reload,tcnt=0;
    reload = SysTick->LOAD;                     //获取重装载寄存器值
    ticks = nus * (SystemCoreClock / 1000000);  //计数时间值   括号里的代表1us秒嘀嗒定时器的value会向下降多少值
    told=SysTick->VAL;                          //获取当前数值寄存器值（开始时数值）
 
    while(1)
    {
		 tnow=SysTick->VAL;          //获取当前数值寄存器值
		 if(tnow!=told)              //当前值不等于开始值说明已在计数
		 {         
			 if(tnow<told)             //当前值小于开始数值，说明未计到0
				  tcnt+=told-tnow;     //计数值=开始值-当前值
			 else                  //当前值大于开始数值，说明已计到0并重新计数
					tcnt+=reload-tnow+told;   //计数值=重装载值-当前值+开始值  （已
											//从开始值计到0） 
			 told=tnow;                //更新开始值
			 if(tcnt>=ticks)break;     //时间超过/等于要延迟的时间,则退出.
		 } 
    }
}

void Delay_ms(uint16_t nms)
{	 		 
	Delay_us(nms*1000);
} 

