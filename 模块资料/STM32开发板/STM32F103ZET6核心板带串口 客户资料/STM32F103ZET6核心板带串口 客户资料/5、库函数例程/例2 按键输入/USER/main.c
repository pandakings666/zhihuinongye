#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"

 
/************************************************
//STM32F103ZE核心板
 按键输入实验  

************************************************/


 int main(void)
 {
 	vu8 key=0;	
	delay_init();	    	 //延时函数初始化	  
 	LED_Init();			     //LED端口初始化
	KEY_Init();          //初始化与按键连接的硬件接口
	
	LED0=0;					//先点LED0亮
	while(1)
	{
 		key=KEY_Scan(0);	//得到键值
	   	if(key)
		{						   
			switch(key)
			{				 
				case WKUP_PRES:	//同时控制LED0,LED1 翻转 
					LED0=!LED0;
				  LED1=!LED1;
					break;
				
				case KEY1_PRES:	//控制LED1翻转	 
					LED1=!LED1;
					break;
				
				case KEY0_PRES:	//控制LED0翻转 
					LED0=!LED0;
					
					break;
			}
		}else delay_ms(10); 
	}	 
}

