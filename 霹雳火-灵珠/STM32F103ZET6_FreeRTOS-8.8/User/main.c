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

#define TASK1_STACK_SIZE 2048	//上位机数据处理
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

#define TASK5_STACK_SIZE 2048	//主程序
#define Task5_Priority   12
TaskHandle_t Task5_Handle;
void Task5(void * pvParaeters);

void FreeRTOS_Task_Create(void);


/********************任务相关宏定义END******************/	


/********************其他函数声明BEGIN***************/
void OLED_ShowData(void);
void GetFruitSpot(uint8_t spot);

/********************其他函数声明END*****************/
typedef enum{ 
	STATE_A_Start=0,
	STATE_A1  =1,
	STATE_A2  =2,
	STATE_A3  =3,
	STATE_A_1 =4,
	STATE_B_Scan =5,
	STATE_B1  =6,
	STATE_B2  =7,
	STATE_B3  =8,
	STATE_B4  =9,
	STATE_B5  =10,
	STATE_B6  =11,
	STATE_B7  =12,
	STATE_B8  =13,
	STATE_B_1 =14,
	STATE_B_2 =15,
	STATE_C
}State;

State MyPos = STATE_A_1;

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

//C区变量
const uint16_t map[16]={0,30,50,50,50,30,0,80,0,30,50,50,50,30,0,80};//路程数组
int p_map = 0;
uint8_t now_spot=1;
uint8_t tar_spot;

uint16_t StateFlag=0;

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
        if (!is_moving) {
            Rotate_Updata();
            DiffX4_Wheel_Speed_Model_Config(speed.real, angle_speed.real);
//			Serial5_Printf("\r\nMoveOn\r\n");
//			Serial5_Printf("global_angle=%.2f\r\n",global_angle);
//			Serial5_Printf("angle_speed.real=%.2f\r\n\r\n",angle_speed.real);
        }
        LED2_Turn();
        vTaskDelay(100);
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
		vTaskDelay(200);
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
//	ZhuaZi_open(2000);
//	set_rotate_angle(0,2000);
//	set_extend_cm(12,2000);
//	vTaskDelay(1000);
	
	while(1)
	{
		#if 1	//调试
		switch(MyPos)
		{
			case STATE_A_Start:
			case STATE_A1: 
			case STATE_A2: 
			case STATE_A3:{
				//抓左侧果子
				set_rotate_angle(90,2000);
				set_extend_cm(12,2000);
				vTaskDelay(1000);
				Move_Pos(0);

				if(MyPos==STATE_A_Start){
					MoveOn(65,1);
				}else{
					MoveOn(50,1);
				}
				vTaskDelay(3000);
				is_moving = 0;
				/*到达点位*/
				//召唤上位机
				Serial5_Printf("发送串口指令");
				vTaskSuspend(NULL);//挂起等待上位机
//				Serial5_Printf("Back_task5\r\n");
				
				//抓右侧果子
				set_rotate_angle(-90,2000);
				set_extend_cm(12,2000);
				vTaskDelay(1000);
				Move_Pos(0);
				vTaskDelay(2500);
				
				//召唤上位机
				Serial5_Printf("发送串口指令");
				vTaskSuspend(NULL);//挂起等待上位机
								
				MyPos++;
				break;
			}
			case STATE_A_1:{
				//前往点位
				MoveOn(25,1);
				vTaskDelay(1500);
				is_moving = 0;
				//旋转
				TarAngle = -90;
				Serial5_Printf("TarAngle:%d",TarAngle);
				vTaskDelay(4000);
				
				//测距后前往下一个点位
				int dis_temp = 150-UltrasonicData/10.0-16;//额外减一个臂长
				Serial5_Printf("Move%d\r\n",dis_temp);
				if(dis_temp>120)
				{
					Serial5_Printf("Move Limit!!!");
					dis_temp = 100;
				}
				MoveOn(dis_temp,1);
				
//				set_rotate_angle(90,2000);//朝向二维码
				vTaskDelay(2500);
				is_moving = 0;
				
				MyPos++;
				break;
			}
			case STATE_B_Scan:{
				//旋转
				TarAngle = -180;
				vTaskDelay(4000);
				
				//召唤上位机
//				Serial5_Printf("扫码");
//				vTaskSuspend(NULL);//挂起等待上位机
				
				//测距后前往下一个点位,
//				MoveOn(50-UltrasonicData,1);
//				Move_Pos(15);
//				vTaskDelay(1500);
//				is_moving = 0;
//				set_rotate_angle(0,2000);
//				vTaskDelay(1000);
//				look_pos=1;	//先抓右边
//				StateFlag = 1;//开始抓树上
//				MyPos++;

				int dis_temp=260-UltrasonicData/10.0-16;
				MoveOn(dis_temp,1);
				Serial5_Printf("MoveOn:%d",dis_temp);
				vTaskDelay(dis_temp*25);
				is_moving = 0;
				
				//旋转
				TarAngle = -90;
				vTaskDelay(4000);
				
				MoveOn(175,1);
				vTaskDelay(4000);
				is_moving = 0;
				
				//旋转
				TarAngle = 0;
				vTaskDelay(1000);
				set_rotate_angle(-90,2000);
				Move_Pos(18);
				vTaskDelay(3000);
				
				//召唤上位机
				Serial5_Printf("扫码");
				vTaskSuspend(NULL);//挂起等待上位机
				
				set_rotate_angle(0,2000);
				Move_Pos(15);
				TarAngle = 0;
				
				MyPos=STATE_C;
				break;
			}
			case STATE_B1:
			case STATE_B3:
			case STATE_B5:
			case STATE_B7:
			{
				Watch_Position(0);
				//召唤上位机
				Serial5_Printf("判断");
				vTaskSuspend(NULL);//挂起等待上位机
				
				look_pos=0;
				MyPos++;
				break;
			}
			case STATE_B2:
			case STATE_B4:
			case STATE_B6:
			case STATE_B8:
			{
				look_pos=0;
				MyPos++;
				break;
			}
			
			case STATE_C:{
				//获取果子路径点
				GetFruitSpot(fruits[fruits_count]);
				Serial5_Printf("to %hhu\r\n",tar_spot);
				int diff=tar_spot-now_spot;
				//规整化，正逆负顺
				if(diff>6){
					diff-=12;
				}else if(diff<-6){
					diff+=12;
				}
				//若逆时针走
				if(diff>0)
				{
					uint8_t move_dis=0;
					bool dir_is_ture=0;
					//判断小车是否逆时针走
					if(now_spot<6){
						if(TarAngle==0){
							dir_is_ture=1;
						}
					}else{
						if(TarAngle==180||TarAngle==-180){
							dir_is_ture=1;
						}
					}
					while(diff){
						//逆时针先移指针再执行
						p_map=(p_map+1)%16;
						if(map[p_map]){				//累加路程
							move_dis+=map[p_map];
							diff--;
						}else{						//拐弯
							if(dir_is_ture)
							{
								MoveOn(move_dis,1);//方向正确
								Serial5_Printf("MoveOn:%hhu\r\n",move_dis);
							}else{
								MoveOn(move_dis,0);//方向错误
								Serial5_Printf("MoveBack:%hhu\r\n",move_dis);
							}
							vTaskDelay((uint16_t)move_dis*25+500);
							move_dis=0;

							is_moving = 0;
							if(dir_is_ture){
								TarAngle += 90;//逆时针转90度
							}else{
								TarAngle -= 90;//倒车抵达,顺时针转90度,纠正方向
								dir_is_ture=1;
							}
							Serial5_Printf("TarAngle:%d\r\n",TarAngle);
							vTaskDelay(4000);
						}
					}
					if(dir_is_ture){
						MoveOn(move_dis,1);
						Serial5_Printf("MoveOn:%hhu\r\n",move_dis);
					}else{
						MoveOn(move_dis,0);
						Serial5_Printf("MoveBack:%hhu\r\n",move_dis);
					}
					vTaskDelay((uint16_t)move_dis*25+500);
					is_moving = 0;
					now_spot = tar_spot;
					
					//判断抓取方向
					switch(fruits[fruits_count]){
						case 5:case 6:case 7:case 8:{
							if(dir_is_ture){
								//抓左侧果子
								Serial5_Printf("Left\r\n");
								set_rotate_angle(90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}else{
								//抓右侧果子
								Serial5_Printf("Right\r\n");
								set_rotate_angle(-90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}
							break;
						}
						default :{
							if(dir_is_ture){
								//抓右侧果子
								Serial5_Printf("Right\r\n");
								set_rotate_angle(-90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}else{
								//抓左侧果子
								Serial5_Printf("Left\r\n");
								set_rotate_angle(90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}
							break;
						}
					}
					fruits_count++;
				}else{	//按顺时针走 diff<0
					uint8_t move_dis=0;
					bool dir_is_ture=0;
					//判断小车是否顺时针走
					if(now_spot<6){
						if(TarAngle==180||TarAngle==-180){
							dir_is_ture=1;
						}
					}else{
						if(TarAngle==0){
							dir_is_ture=1;
						}
					}
					while(diff){
						//顺时针先执行后移指针
						if(map[p_map]){				//累加路程
							move_dis+=map[p_map];
							Serial5_Printf("dis+%hhu\r\n",map[p_map]);
							diff++;
						}else{						//拐弯
							if(dir_is_ture)
							{
								MoveOn(move_dis,1);//方向正确
								Serial5_Printf("MoveOn:%hhu\r\n",move_dis);
							}else{
								MoveOn(move_dis,0);//方向错误
								Serial5_Printf("MoveBack:%hhu\r\n",move_dis);
							}
							vTaskDelay((uint16_t)move_dis*25+500);
							move_dis=0;

							is_moving = 0;
							if(dir_is_ture){
								TarAngle -= 90;//顺时针转90度
							}else{
								TarAngle += 90;//倒车抵达,逆时针转90度,纠正方向
								dir_is_ture=1;
							}
							Serial5_Printf("TarAngle:%d\r\n",TarAngle);
							vTaskDelay(4000);
						}
						p_map--;
						if(p_map<0){
							p_map+=16;
						}

					}
					if(dir_is_ture){
						MoveOn(move_dis,1);
						Serial5_Printf("MoveOn:%hhu\r\n",move_dis);
					}else{
						MoveOn(move_dis,0);
						Serial5_Printf("MoveBack:%hhu\r\n",move_dis);
					}
					vTaskDelay((uint16_t)move_dis*25+500);
					is_moving = 0;
					now_spot = tar_spot;
					
					//判断抓取方向
					switch(fruits[fruits_count]){
						case 5:case 6:case 7:case 8:{
							if(dir_is_ture){
								//抓右侧果子
								Serial5_Printf("Right\r\n");
								set_rotate_angle(-90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}else{
								//抓左侧果子
								Serial5_Printf("Left\r\n");
								set_rotate_angle(90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}
							break;
						}
						default :{
							if(dir_is_ture){
								//抓左侧果子
								Serial5_Printf("Left\r\n");
								set_rotate_angle(90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}else{
								//抓右侧果子
								Serial5_Printf("Right\r\n");
								set_rotate_angle(-90,2000);
								set_extend_cm(12,2000);
								vTaskDelay(1000);
								Move_Pos(0);
								vTaskDelay(2000);
							}
							break;
						}
					}
					fruits_count++;					
				}
				//召唤上位机
				Serial5_Printf("发送串口指令");
				vTaskSuspend(NULL);//挂起等待上位机
				if(fruits_count>7)
					MyPos++;
				break;
			}
			default:
				break;
		}
		#endif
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
	UltrasonicData = get_mm();
//	Serial5_Printf("UltrasonicData=%.2f\r\n",UltrasonicData);
	OLED_ShowFloat(72,2,UltrasonicData,5,16);
	OLED_ShowFloat(16,4,speed.real,4,16);
	OLED_ShowFloat(80,4,angle_speed.real,4,16);

	OLED_ShowFloat(8,6,global_angle,5,16);
	OLED_ShowFloat(72,6,TarAngle,5,16);
}

void GetFruitSpot(uint8_t spot)
{
	switch(spot)
	{
		case 1: case 2: case 3: case 4:{
			tar_spot=spot+7;
			break;
		}
		case 5:case 6:case 7:case 8:{
			switch(now_spot)
			{
				case 1:case 2:case 3:case 4:case 5:case 6:{
					tar_spot=10-spot;
					break;
				}
				default :{
					tar_spot=spot+3;
					break;
				}
			}
			break;
		}
		case 9: case 10: case 11: case 12:{
			tar_spot=14-spot;
			break;
		}
	}
}

