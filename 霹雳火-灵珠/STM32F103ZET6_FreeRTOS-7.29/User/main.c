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

#define TASK1_STACK_SIZE 1024	//上位机数据处理
#define Task1_Priority   10
TaskHandle_t Task1_Handle;
void Task1(void * pvParaeters);
 
#define TASK2_STACK_SIZE 1024	//步进电机速度刷新
#define Task2_Priority   6
TaskHandle_t Task2_Handle;
void Task2(void * pvParaeters);

#define TASK3_STACK_SIZE 1024	//OLED刷新显示
#define Task3_Priority   5
TaskHandle_t Task3_Handle;
void Task3(void * pvParaeters);

#define TASK4_STACK_SIZE 1024	//
#define Task4_Priority   5
TaskHandle_t Task4_Handle;
void Task4(void * pvParaeters);


void FreeRTOS_Task_Create(void);
/********************任务相关宏定义END******************/	


/********************其他函数声明BEGIN***************/
void OLED_ShowData(void);

/********************其他函数声明END*****************/


/********************其他变量定义声明BEGIN***************/
uint16_t StateFlag=0;
float UltrasonicData=0;

uint16_t time = 0;
/********************其他变量定义声明END*****************/
int main(void)
{
	/*模块初始化*/
	Delay_init();
	LED_Init();
	OLED_Init();		//OLED初始化q
	Ultrasonic_Init();	

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	Serial_Init();
	FakeDelay_Init();
//	Timer6_Init(5000,7200);
	Timer8_Init();			//舵机定时器
	Timer7_Init(100,7200);	//10ms串口定时器
	Touch_Init();
	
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
	
	L_Move_up(2);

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
//	xTaskCreate(	(TaskFunction_t  ) Task4,                   //函数入口
//					(char *          ) "Task4",                 //函数名
//					(uint16_t        ) TASK4_STACK_SIZE,        //栈区大小
//					(void *          ) NULL, 
//					(UBaseType_t     ) Task4_Priority,   
//					(TaskHandle_t *  ) &Task4_Handle            //函数句柄
//					);                                     
	taskEXIT_CRITICAL();        //退出临界区
	vTaskDelete(NULL);
}

void Task1(void * pvParaeters)
{
	while(1)
	{
		UpperCP_RX();
		LED1_Turn();
		vTaskDelay(10);
	}
}

void Task2(void * pvParaeters)
{
	while(1)
	{
		Move_Updata();
		LED2_Turn();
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
		LED3_Turn();
		vTaskDelay(200);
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
		
		OLED_ShowString(0 ,2,(uint8_t *)"Distance:",16);
		OLED_ShowString(0 ,4,(uint8_t *)"X:",16);
		OLED_ShowString(56,4,(uint8_t *)"Y:",16);

		once_flag = 0;
	}
	UltrasonicData = get_mm();
	OLED_ShowFloat(72,2,UltrasonicData,5,16);
	OLED_ShowFloat(16,4,LX_now_pos,3,16);
	OLED_ShowFloat(72,4,LY_now_pos,3,16);
	
	OLED_ShowFloat(16,6,L_Angle_Real,4,16);
	OLED_ShowFloat(72,6,R_Angle_Real,4,16);
}

