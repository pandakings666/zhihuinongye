#include "HeaderFiles.h"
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
#include "hwt101.h"

/********************任务相关宏定义BEGIN***************/
#define START_TASK_STACK_SIZE 128
#define Start_Task_Priority   2
TaskHandle_t Start_Task_Handle;
void Start_Task(void * pvParaeters);

#define TASK1_STACK_SIZE 1024	//上位机数据处理
#define Task1_Priority   8
TaskHandle_t Task1_Handle;
void Task1(void * pvParaeters);
 
#define TASK2_STACK_SIZE 1024	//步进电机速度刷新
#define Task2_Priority   9
TaskHandle_t Task2_Handle;
void Task2(void * pvParaeters);

#define TASK3_STACK_SIZE 1024	//OLED刷新显示
#define Task3_Priority   5
TaskHandle_t Task3_Handle;
void Task3(void * pvParaeters);

#define TASK4_STACK_SIZE 1024	//舵机位置刷新
#define Task4_Priority   10
TaskHandle_t Task4_Handle;
void Task4(void * pvParaeters);

#define TASK5_STACK_SIZE 1024	//主程序
#define Task5_Priority   7
TaskHandle_t Task5_Handle;
void Task5(void * pvParaeters);

void FreeRTOS_Task_Create(void);


/********************任务相关宏定义END******************/	


/********************其他函数声明BEGIN***************/
void OLED_ShowData(void);

/********************其他函数声明END*****************/
typedef enum{ 
	STATE_Star=0,
	STATE_A1  =1,
	STATE_A2  =2,
	STATE_A3  =3,
	STATE_A4  =4
}State;

State MyPos = STATE_Star;

/********************其他变量定义声明BEGIN***************/
/*****  陀螺仪定义  *****/
//hwt101变量定义
//配置命令数组
//解锁寄存器 FF AA 69 88 B5
//Z轴角度归零FF AA 76 00 00
//设置200HZ输出 FF AA 03 0B 00
//设置波特率115200 FF AA 04 06 00
//保存 FF AA 00 00 00
//重启 FF AA 00 FF 00
uint8_t unlock_register[] = {0xFF, 0xAA, 0x69, 0x88, 0xB5};
uint8_t reset_z_axis[] = {0xFF, 0xAA, 0x76, 0x00, 0x00};
uint8_t set_output_200Hz[] = {0xFF, 0xAA, 0x03, 0x0B, 0x00};
uint8_t set_baudrate_115200[] = {0xFF, 0xAA, 0x04, 0x06, 0x00};
uint8_t save_settings[] = {0xFF, 0xAA, 0x00, 0x00, 0x00};
uint8_t restart_device[] = {0xFF, 0xAA, 0x00, 0xFF, 0x00};

volatile float global_angle = 0.0;
volatile float angular_velocity_y = 0.0;
volatile float angular_velocity_z = 0.0;
volatile uint8_t new_data_received = 0;
uint8_t received_data_packet[11] = {0};

//Serial4_SendArray(unlock_register, sizeof(unlock_register));
//Serial4_SendArray(reset_z_axis, sizeof(reset_z_axis));
//Serial4_SendArray(set_output_200Hz, sizeof(set_output_200Hz));
//Serial4_SendArray(set_baudrate_115200, sizeof(set_baudrate_115200));
//Serial4_SendArray(save_settings, sizeof(save_settings));
//Serial4_SendArray(restart_device, sizeof(restart_device));

uint16_t StateFlag=0;
float UltrasonicData=0;

uint16_t time = 0;
/********************其他变量定义声明END*****************/
int main(void)
{
	/*模块初始化*/
	Delay_init();
	LED_Init();
	OLED_Init();		//OLED初始化
	Ultrasonic_Init();	

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	Serial_Init();
	PWM_Timer_Init();			//舵机定时器
	Usart_Timer_Init(100,7200);	//10ms串口定时器
//	Move_Timer_Init();
		
	FreeRTOS_Task_Create();
}


void FreeRTOS_Task_Create(void)
{
		xTaskCreate(	(TaskFunction_t  ) Start_Task,   		 //函数入口
						(char *          ) "Start_Task",		 //函数名
						(uint16_t        ) START_TASK_STACK_SIZE,//Task栈区大小
						(void *          ) NULL, 				 //传递参数
						(UBaseType_t     ) Start_Task_Priority,  //任务优先级
						(TaskHandle_t *  ) &Start_Task_Handle    //函数句柄
						);
		vTaskStartScheduler();
}

void Start_Task(void * pvParaeters)
{
	taskENTER_CRITICAL();        //进去临界区
	xTaskCreate(	(TaskFunction_t  ) Task1,   				//函数入口
					(char *          ) "Task1", 			//函数名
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
	xTaskCreate(	(TaskFunction_t  ) Task4,                   //函数入口
					(char *          ) "Task4",      //函数名
					(uint16_t        ) TASK4_STACK_SIZE,        //栈区大小
					(void *          ) NULL, 
					(UBaseType_t     ) Task4_Priority,   
					(TaskHandle_t *  ) &Task4_Handle            //函数句柄
					);    
	xTaskCreate(	(TaskFunction_t  ) Task5,                   //函数入口
					(char *          ) "Task5",                  //函数名
					(uint16_t        ) TASK5_STACK_SIZE,        //栈区大小
					(void *          ) NULL, 
					(UBaseType_t     ) Task5_Priority,   
					(TaskHandle_t *  ) &Task5_Handle            //函数句柄
					);  
	taskEXIT_CRITICAL();        //退出临界区
	vTaskDelete(NULL);
}

/* 上位机命令接收程序 */
void Task1(void * pvParaeters)
{
	while(1)
	{
		UpperCP_RX();
		LED1_Turn();
		vTaskDelay(10);
	}
}


/* 小车底盘状态更新函数 */
void Task2(void * pvParaeters)
{
	while(1)
	{
		TickType_t t_start = xTaskGetTickCount();
		// 检查运动状态
        if (is_moving) {
            TickType_t now = xTaskGetTickCount();
            if (now - t_move_start >= move_delay_ticks) {
                is_moving = 0;
            }
        }
		taskENTER_CRITICAL();
        if (!is_moving) {
            Rotate_Updata();
            DiffX4_Wheel_Speed_Model_Config(speed.real, angle_speed.real);
        }
		taskEXIT_CRITICAL();
        LED2_Turn();
        vTaskDelayUntil(&t_start, 100);
	}
}

/* OLED刷新函数 */
void Task3(void * pvParaeters)
{
	while(1)
	{
		taskENTER_CRITICAL();
		OLED_ShowData();
		taskEXIT_CRITICAL();
		LED3_Turn();
		vTaskDelay(500);
	}
}

/* 多舵机控制程序 */
void Task4(void * pvParaeters)	// !!!!实际转动间隔比计算值长
{
	while(1)
	{
        // 遍历所有舵机，计算步长
        for (uint8_t i = 0; i < 3; i++) {  // 3个舵机
            if (servos[i].current_angle != servos[i].target_angle && servos[i].move_flag == 0) {	//未到目标值并且未在移动才计算
                // 计算步长
				servos[i].step_angle  = (servos[i].target_angle - servos[i].current_angle)/100.0;	//均分100步长
				servos[i].delay_count = 0;
				servos[i].move_flag = 100;
				Serial5_Printf("Move\r\n");
            }
        }
		// 遍历所有舵机，控制移动
		for (uint8_t i = 0; i < 3; i++) {  // 3个舵机
			if(servos[i].move_flag){
				if(servos[i].delay_count % (servos[i].step_delay/5) == 0){
					servos[i].current_angle += servos[i].step_angle;
					// 设置对应通道的PWM（根据通道区分舵机）
					servo_set_angle(servos[i].pwm_channel, servos[i].current_angle);
					servos[i].move_flag--;
				}else{
					servos[i].delay_count++;
				}
			}
		}
        // 短延时(非阻塞，释放CPU，延时取所有舵机中最小的step_delay)
        vTaskDelay(pdMS_TO_TICKS(5));  // 10ms刷新一次
	}
}
/* 主函数 */
void Task5(void * pvParaeters)
{
	//初始化抓状态
	vTaskDelay(1000);
//	Move_Pos(15);
//	vTaskDelay(1000);
//	set_rotate_angle(0,2000);
//	set_extend_cm(15,2000);
//	ZhuaZi_open(2000);
//	vTaskDelay(1500);
	
	//抓左侧果子
//	set_rotate_angle(90,2000);
//	Move_Pos(0);
//	vTaskDelay(4000);
//	start_ultrasonic();
//	vTaskDelay(500);
//	UltrasonicData = get_mm();
//	extend_cm(UltrasonicData/10.0,2000);
//	Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//	vTaskDelay(1500);
//	ZhuaZi_close(2000);
//	vTaskDelay(1000);
//	set_extend_cm(12,2000);
	set_extend_cm(10,2000);
	ZhuaZi_open(2000);
	vTaskDelay(2000);
	
	start_ultrasonic();
	
	vTaskDelay(2000);
	UltrasonicData = get_mm();
	Serial5_Printf("Dis=%f\r\n",UltrasonicData);
	extend_cm(UltrasonicData/10.0,2000);
	vTaskDelay(2000);
	ZhuaZi_close(2000);
	vTaskDelay(1000);
	set_extend_cm(10,2000);
	while(1)
	{
//		switch(MyPos)
//		{
//			case STATE_Star:{
//				MoveOn(65);
//				vTaskDelay(4000);
//				/*到达点位*/
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);		
//				//end
//				Arm_put();
//				
//				//抓右侧果子
//				set_rotate_angle(-90,2000);
//				vTaskDelay(1000);
//				Move_Pos(1);
//				vTaskDelay(2000);
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				//end
//				Arm_put();
//				
//				//抓左侧果子
//				set_rotate_angle(90,2000);
//				Move_Pos(1);
//				
//				MyPos = STATE_A1;
//				break;
//			}
//			case STATE_A1:{
//				MoveOn(50);
//				vTaskDelay(4000);
//				
//				/*到达点位*/
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				
//				//end
//				Arm_put();
//				
//				//抓右侧果子
//				set_rotate_angle(-90,2000);
//				vTaskDelay(1000);
//				Move_Pos(1);
//				vTaskDelay(2000);
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				//end
//				Arm_put();
//				
//				//抓左侧果子
//				set_rotate_angle(90,2000);
//				Move_Pos(1);

//				MyPos = STATE_A2;
//				break;
//			}
//			case STATE_A2:{
//				MoveOn(50);
//				vTaskDelay(4000);
//				
//				/*到达点位*/
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				
//				//end
//				Arm_put();
//				
//				//抓右侧果子
//				set_rotate_angle(-90,2000);
//				vTaskDelay(1000);
//				Move_Pos(1);
//				vTaskDelay(2000);
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				//end
//				Arm_put();
//				
//				//抓左侧果子
//				set_rotate_angle(90,2000);
//				Move_Pos(1);

//				MyPos = STATE_A3;
//				break;
//			}
//			case STATE_A3:{
//				MoveOn(50);
//				vTaskDelay(4000);
//				
//				/*到达点位*/
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				
//				//end
//				Arm_put();
//				
//				//抓右侧果子
//				set_rotate_angle(-90,2000);
//				vTaskDelay(1000);
//				Move_Pos(1);
//				vTaskDelay(2000);
//				//召唤上位机
//				vTaskDelay(2000);
//				vTaskSuspendAll();
//				UltrasonicData = get_mm();
//				xTaskResumeAll();
//				vTaskDelay(500);
//				extend_cm(UltrasonicData/10.0,2000);
//				Serial5_Printf("Dis=%f\r\n",UltrasonicData);
//				vTaskDelay(1500);
//				ZhuaZi_close(2000);
//				vTaskDelay(1000);
//				//end
//				Arm_put();
//				
//				//抓左侧果子
//				set_rotate_angle(90,2000);
//				Move_Pos(1);
//				
//				MyPos = STATE_A4;
//				break;
//			}
//			case STATE_A4:{
//				break;
//			}
//			
//			default:
//				break;
//		}
		vTaskDelay(10);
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
		OLED_ShowString(0 ,4,(uint8_t *)"S:",16);
		OLED_ShowString(64,4,(uint8_t *)"A:",16);

		once_flag = 0;
	}
//	UltrasonicData = get_mm();
	OLED_ShowFloat(72,2,UltrasonicData,5,16);
	OLED_ShowFloat(16,4,speed.real,4,16);
	OLED_ShowFloat(80,4,angle_speed.real,4,16);

	OLED_ShowFloat(8,6,global_angle,5,16);
	OLED_ShowFloat(72,6,TarAngle,5,16);
}


