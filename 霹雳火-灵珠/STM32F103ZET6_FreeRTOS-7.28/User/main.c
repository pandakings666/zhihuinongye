#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "LED.h"
#include "OLED.h"
#include "Serial.h"
#include "Timer.h"
#include "Move.h"
#include "UpperCP.h"
#include "Voice.h"
#include "Servo.h"
#include "Bujin.h"
#include "MyServo.h"
#include "Arms.h"
#include "Ultrasonic.h"
#include "Fake_delay.h"

/********************任务相关宏定义BEGIN***************/
#define START_TASK_STACK_SIZE 128
#define Start_Task_Priority   2
TaskHandle_t Start_Task_Handle;
void Start_Task(void * pvParaeters);

#define TASK1_STACK_SIZE 128
#define Task1_Priority   7
TaskHandle_t Task1_Handle;
void Task1(void * pvParaeters);
 
#define TASK2_STACK_SIZE 128
#define Task2_Priority   6
TaskHandle_t Task2_Handle;
void Task2(void * pvParaeters);

#define TASK3_STACK_SIZE 128
#define Task3_Priority   5
TaskHandle_t Task3_Handle;
void Task3(void * pvParaeters);

void FreeRTOS_Task_Create(void);
/********************任务相关宏定义END******************/	


/********************其他函数声明BEGIN***************/
void OLED_ShowData(void);

/********************其他函数声明END*****************/


/********************其他变量定义声明BEGIN***************/
uint16_t StateFlag=0;

uint16_t time = 0;
/********************其他变量定义声明END*****************/
int main(void)
{
	/*模块初始化*/
	Delay_init();
	LED_Init();
	OLED_Init();		//OLED初始化
	Serial_Init();
	FakeDelay_Init();
	Ultrasonic_Init();	
	Touch_Init();

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	Serial_Init();
	Timer6_Init(5000,7200);
	Timer8_Init();
	
	Delay_ms(1000);	//等待上电初始化
	FreeRTOS_Task_Create();
}


void FreeRTOS_Task_Create(void)
{
		xTaskCreate(	(TaskFunction_t  ) Start_Task,   		 //函数入口
						(char *          ) "Start_Task",		 //函数名
						(uint16_t        ) START_TASK_STACK_SIZE,//Task栈区大小
						(void *          ) NULL, //
						(UBaseType_t     ) Start_Task_Priority,  //
						(TaskHandle_t *  ) &Start_Task_Handle    //函数句柄
						);
		vTaskStartScheduler();
}

void Start_Task(void * pvParaeters)
{
	taskENTER_CRITICAL();        //进去临界区
	xTaskCreate(	(TaskFunction_t  ) Task1,   				//函数入口
					(char *          ) "Task1", 				//函数名
					(uint16_t        ) TASK1_STACK_SIZE,        //栈区大小
					(void *          ) NULL, 
					(UBaseType_t     ) Task1_Priority,   			
					(TaskHandle_t *  ) &Task1_Handle            //函数句柄
					);
	xTaskCreate(	(TaskFunction_t  ) Task2,                   //函数入口
					(char *          ) "Task2",                 //函数名
					(uint16_t        ) TASK2_STACK_SIZE,        //栈区大小
					(void *          ) NULL,     
					(UBaseType_t     ) Task2_Priority, 
					(TaskHandle_t *  ) &Task2_Handle            //函数句柄
					);
	xTaskCreate(	(TaskFunction_t  ) Task3,                   //函数入口
					(char *          ) "Task3",                 //函数名
					(uint16_t        ) TASK3_STACK_SIZE,        //栈区大小
					(void *          ) NULL, 
					(UBaseType_t     ) Task3_Priority,   
					(TaskHandle_t *  ) &Task3_Handle            //函数句柄
					);                                     
	taskEXIT_CRITICAL();        //退出临界区
	vTaskDelete(NULL);
}

void Task1(void * pvParaeters)
{
	while(1)
	{
		switch(StateFlag)
		{
			case 0:	//小车自检初始化
			{
				UpperCP_RX();
				break;
			}
			case 1:	//导航模式
			{
				UpperCP_RX();   	//上位机数据接收
				Move_Updata();      //移动数据更新
				OLED_ShowData();
				break;
			}
			case 2:	//地上抓取
			{
				UpperCP_RX();
				OLED_ShowData();
				break;
			}
			case 3:	//树上抓取
			{
				UpperCP_RX();
				OLED_ShowData();
				break;
			}
			default:
				break;
		}//switch
	}
}

void Task2(void * pvParaeters)
{
	while(1)
	{
		Move_Updata();
		vTaskDelay(200);
	}
}

void Task3(void * pvParaeters)
{
	while(1)
	{
		taskENTER_CRITICAL();
		OLED_ShowData();
		taskEXIT_CRITICAL();
		vTaskDelay(100);
//		LED1_Turn();
//		vTaskDelay(500);
	}
}


void OLED_ShowData(void)
{
	static uint8_t once_flag = 1;
	if(once_flag)
	{
		OLED_ShowCHinese(0,0,6);
		OLED_ShowCHinese(16,0,0);//显示汉字
		OLED_ShowCHinese(32,0,1);
		OLED_ShowCHinese(48,0,2);
		OLED_ShowCHinese(64,0,3);
		OLED_ShowCHinese(80,0,4);
		OLED_ShowCHinese(96,0,5);
		OLED_ShowCHinese(112,0,6);
		once_flag = 0;
	}
	OLED_ShowNum(72,2,time++, 4, 16, 0);

	OLED_ShowNum(0,6,cmd_RxPacket[0], 2, 16, 0);
	OLED_ShowNum(24,6,cmd_RxPacket[1], 2, 16, 0);
	OLED_ShowNum(48,6,cmd_RxPacket[2], 2, 16, 0);
	OLED_ShowNum(72,6,cmd_RxPacket[3], 2, 16, 0);
	OLED_ShowNum(96,6,cmd_RxPacket[4], 2, 16, 0);

	OLED_ShowFloat(0, 2, speed.real, 3, 16);
	OLED_ShowFloat(0, 4, angle_speed.real, 3, 16);
}

