#include "HeaderFiles.h"
#include "LED.h"
#include "OLED.h"
#include "Serial.h"
#include "Timer.h"
#include "Exti.h"
#include "Move.h"
#include "UpperCP.h"
#include "Voice.h"
#include "Servo.h"
#include "Bujin.h"
#include "MyServo.h"
#include "Arms.h"
#include "Ultrasonic.h"
#include "hwt101.h"
#include "TOF200F.h"

/********************任务相关宏定义BEGIN***************/
#define START_TASK_STACK_SIZE 128
#define Start_Task_Priority   2
TaskHandle_t Start_Task_Handle;
void Start_Task(void * pvParaeters);

#define TASK1_STACK_SIZE 128	//上位机数据处理
#define Task1_Priority   8
TaskHandle_t Task1_Handle;
void Task1(void * pvParaeters);
 
#define TASK2_STACK_SIZE 128	//步进电机速度刷新
#define Task2_Priority   9
TaskHandle_t Task2_Handle;
void Task2(void * pvParaeters);

#define TASK3_STACK_SIZE 128	//OLED刷新显示
#define Task3_Priority   7
TaskHandle_t Task3_Handle;
void Task3(void * pvParaeters);

#define TASK4_STACK_SIZE 128	//舵机位置刷新
#define Task4_Priority   6
TaskHandle_t Task4_Handle;
void Task4(void * pvParaeters);

#define TASK5_STACK_SIZE 256	//主程序
#define Task5_Priority   12
TaskHandle_t Task5_Handle;
void Task5(void * pvParaeters);

void FreeRTOS_Task_Create(void);


/********************任务相关宏定义END******************/	


/********************其他函数声明BEGIN***************/
void OLED_ShowData(void);
void GetFruitSpot(uint8_t spot);
void take_left(void);
void take_right(void);
void AutoDrive(void);
void StateC_Take(bool dir);
void Cal(float tar_pos);

/********************其他函数声明END*****************/

/********************其他变量定义声明BEGIN***************/
//陀螺仪变量
volatile float global_angle = 0.0;
volatile float angular_velocity_y = 0.0;
volatile float angular_velocity_z = 0.0;
volatile uint8_t new_data_received = 0;
uint8_t received_data_packet[11] = {0};

State MyPos = STATE_idle;

//C区变量
const uint16_t map_1[16]={0,35,50,50,50,40,0,70-0.0,0,40,50,50,50,35,0,70-0.0};//顺时针路程数组
const uint16_t map_0[16]={0,35,50,50,50,40,0,70+0.0,0,40,50,50,50,35,0,70+0.0};//逆时针路程数组

int p_map = 6;
uint8_t now_spot=6;
uint8_t tar_spot;
bool dir_is_ture;
bool dir;

uint16_t StateFlag=0;

uint16_t time = 0;
/********************其他变量定义声明END*****************/
int main(void)
{
	/*模块初始化*/
	LED_Init();
	OLED_Init();		//OLED初始化

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	Serial_Init();
	Exti_Init();
	PWM_Timer_Init();			//舵机定时器
	Usart_Timer_Init(100,7200);	//10ms串口定时器
	
//	Ultrasonic_Init();	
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
//					(char *          ) "Task4",      //函数名
//					(uint16_t        ) TASK4_STACK_SIZE,        //栈区大小
//					(void *          ) NULL, 
//					(UBaseType_t     ) Task4_Priority,   
//					(TaskHandle_t *  ) &Task4_Handle            //函数句柄
//					);    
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
	vTaskDelay(100);
//	vTaskSuspend(NULL);//挂起等待
	while(1)
	{
		get_dis();
		vTaskDelay(300);
		OLED_ShowData();
		LED3_Turn();
	}
}

/* 舵机控制程序 */
void Task4(void * pvParaeters)	// !!!!实际转动间隔比计算值长
{
	while(1)
	{
		vTaskDelay(100);
	}
}

#define SysState 1 	//0:无上位机,1:有上位机
#define SpeedMode 0	//0:正常模式,1:导航测试模式(SysState必须置0)
/* 主函数 */
void Task5(void * pvParaeters)
{
	float d1,d2;
	vTaskDelay(1000);
//	set_rotate_angle(0);
//	ExtendSetPWM(1600);
//	ZhuaZiSetPWM(1700);
//	CameraPWM(1800);
//	Voice_Num(1);
//	door_close();
	//初始化状态
	while(1)
	{
		#if 1	//调试
		switch(MyPos)
		{
			case STATE_Tast:{
				vTaskDelay(1000);
				MoveOn(240,1);
				vTaskDelay(4000);
				MoveOn(240,0);
				
//				Cal(30);
				
				MyPos = STATE_idle;
				break;
			}
			case STATE_A_Start:{
				vTaskDelay(1000);
				Move_up(1);
				now_pos=0;
				Voice_Num(17);
				vTaskDelay(500);
				
				Move_Pos(26);
				vTaskDelay(500);
				
				set_rotate_angle(92);
				ZhuaZi_open();
				door_close();
				CameraPWM(Camera_Pulse);
				vTaskDelay(1000);
				
				#if SpeedMode
				Arm_put();
				#endif

				MyPos++;
//				MyPos=STATE_B_Start;
				break;
			}
			case STATE_A1:
			case STATE_A2:
			case STATE_A3:
			case STATE_A4:{
				
				if(MyPos==STATE_A1){
					MoveOn(68,1);
				}else{
					MoveOn(50,1);
				}
				vTaskDelay(2000);
				
				#if SpeedMode
				vTaskDelay(2000);
				#else
				
				//抓左侧果子
				ArmState=0;
				set_extend_cm(8);
				float angle_dif1=(92-Rotate_Angle_Real)/100;
				for(int i=0; i<100; i++){
					set_rotate_angle(Rotate_Angle_Real+angle_dif1);
					vTaskDelay(fabs(angle_dif1)*18);
				}
				set_rotate_angle(92);
//				vTaskDelay(800);
				Move_Pos(0);
				vTaskDelay(1500);
//				is_moving = 0;
				
				
				/*到达点位*/
				#if SysState
				//召唤上位机
				Serial5_Printf("send");
				vTaskSuspend(NULL);//挂起等待上位机
				vTaskDelay(500);
				#else
				vTaskDelay(200);
				Move_Pos(22);
				vTaskDelay(1500);
				set_extend_cm(8);
				set_rotate_angle(0);
				vTaskDelay(500);
				#endif
				
				//抓右侧果子
				ArmState=1;
				set_extend_cm(8);
				float angle_dif2=(-84-Rotate_Angle_Real)/100;
				for(int i=0; i<100; i++){
					set_rotate_angle(Rotate_Angle_Real+angle_dif2);
					vTaskDelay(fabs(angle_dif2)*18);
				}
				set_rotate_angle(-84);
				
//				vTaskDelay(800);
				
				Move_Pos(0);
				vTaskDelay(1500);
				
				#if SysState
				//召唤上位机
				Serial5_Printf("send");
				vTaskSuspend(NULL);//挂起等待上位机
				#else
				vTaskDelay(200);
				Move_Pos(22);
				vTaskDelay(1500);
				set_extend_cm(8);
				set_rotate_angle(0);
				vTaskDelay(500);
				#endif
				
				#endif
				MyPos++;
				break;
			}
			case STATE_A_1:{								
				//退回起点
				MoveOn(202,0);
				vTaskDelay(4200);	
				is_moving = 0;
				
				//面向C区
				TarAngle=-90;
				while(fabs(270-global_angle+angle_fix)>1){
					vTaskDelay(100);
				}
				vTaskDelay(5000);
				
				//校准
				Cal(43);
				
				//测量初始值
				set_rotate_angle(-84);
				vTaskDelay(3000);
				d1 = TofData/10.0;
				
				//前往C区
				MoveOn(262,1);
				vTaskDelay(5500);
				//测量终点值
				vTaskDelay(3000);
				d2 = TofData/10.0;
				float rad=asin((d2-d1)/262.0);
				set_rotate_angle(0);
				vTaskDelay(1500);
				is_moving = 0;

				//朝向倾倒区
				angle_fix -= rad*180/Pai;
				vTaskDelay(3000);
				TarAngle = 0;
				while(global_angle>180 ? fabs(360-global_angle+angle_fix)>1 : fabs(0-global_angle+angle_fix)>1){
					vTaskDelay(100);
				}
				vTaskDelay(4000);
				
				//校准
				Cal(23);
				
				//扫码
				set_rotate_angle(-72);
				set_extend_cm(6);
				vTaskDelay(1000);
				
				//召唤上位机
				CameraPulse(1800);
				vTaskDelay(500);
				Serial5_Printf("scan");
				for(int i=0; i<100; i++){
					CameraPulse(Camera_Pulse-4);
					vTaskDelay(50);
					if(CameraFlag){
						CameraFlag=0;
						break;
					}
				}
				if(!CameraFlag){
					set_rotate_angle(-72+10);
					CameraPulse(1800);
					vTaskDelay(1000);
					for(int i=0; i<100; i++){
						CameraPulse(Camera_Pulse-4);
						vTaskDelay(50);
						if(CameraFlag){
						CameraFlag=0;
						break;
						}
					}
					set_rotate_angle(-72-10);
					CameraPulse(1800);
					vTaskDelay(1000);
					for(int i=0; i<100; i++){
						CameraPulse(Camera_Pulse-4);
						vTaskDelay(50);
						if(CameraFlag){
						CameraFlag=0;
						break;
						}
					}
				}
				CameraPulse(1750);
				
				//回正机械臂
				set_rotate_angle(0);
				set_extend_cm(8);
				vTaskDelay(1000);
				
				MyPos = STATE_C_Start;
				break;
			}
			case STATE_C_Start:{
				//前往倾倒区
				MoveOn(237,1);
				vTaskDelay(4500);
				is_moving = 0;
				now_spot = 6;
				
				//转向
				TarAngle=90;
				while(fabs(90-global_angle+angle_fix)>1){
					vTaskDelay(100);
				}
				vTaskDelay(4000);
				
				//倾倒
				MoveOn(20,0);
				vTaskDelay(1000);
				door_open();
				vTaskDelay(500);
				is_moving=0;

				#if SysState
				//召唤上位机
				Serial5_Printf("pour");
				vTaskSuspend(NULL);//挂起等待上位机
				#endif
				
				vTaskDelay(500);
				MoveOn(20,1);
				vTaskDelay(1500);
				door_close();
				is_moving=0;
				vTaskDelay(1000);
				MyPos = STATE_C;
				break;
			}
			case STATE_C:{
				//获取果子路径点
				GetFruitSpot(fruits[fruits_count]);	//转换点位
				AutoDrive();						//自动驾驶
				
				#if SpeedMode
				vTaskDelay(1000);
				fruits_count++;
				#else
				StateC_Take(dir);					//判断抓取方向
				vTaskDelay(1000);
				fruits_count++;
				
				#if SysState
				//召唤上位机
				Serial5_Printf("send");
				vTaskSuspend(NULL);	//挂起等待上位机
				#else
				vTaskDelay(200);
				Move_Pos(22);
				vTaskDelay(1500);
				set_extend_cm(8);
				set_rotate_angle(0);
				vTaskDelay(500);
				#endif
				#endif
				if(fruits_count>7)
					MyPos=STATE_C_1;
				break;
			}
			case STATE_C_1:{
				//前进到C区入口
				tar_spot = 12;
				AutoDrive();
				
				//背向AB区
				is_moving = 0;
				TarAngle = -90;
				while(fabs(270-global_angle+angle_fix)>1){
					vTaskDelay(100);
				}
				vTaskDelay(4000);
				
				//测量出发前的离墙距离值
				set_rotate_angle(-84);
				vTaskDelay(2000);
				d1 = TofData/10.0;
				
				//前往A区
				MoveOn(185,0);
				vTaskDelay(4000);
				
				//再次测量离墙值
				vTaskDelay(2000);
				d2 = TofData/10.0;
				
				//计算陀螺仪角度修正，进行校准
				float rad=asin((d2-d1)/185.0);
				angle_fix += rad*180/Pai;
				is_moving = 0;
				vTaskDelay(3000);
				
				//进行校准
				set_rotate_angle(0);
				vTaskDelay(1500);
				Cal(45);
				
				//向B区前进
				MoveOn(95,1);
				vTaskDelay(2500);
				is_moving = 0;
				
				//面向B区
				TarAngle = 0;
				while(global_angle>180 ? fabs(360-global_angle+angle_fix)>1 : fabs(0-global_angle+angle_fix)>1){
					vTaskDelay(100);
				}
				vTaskDelay(4000);
				
				MyPos=STATE_B_Start;
				break;
			}
			case STATE_B_Start:{
				//进行校准
				Cal(40);
				vTaskDelay(500);
				
				CameraPulse(1680);
				
				MoveOn(228,1);
				vTaskDelay(5000);
				set_rotate_angle(-84);
				vTaskDelay(1200);
				set_rotate_angle(0);
				vTaskDelay(1000);
				//开始抓树上
				StateFlag=1;
				MyPos=STATE_B1;
				break;
			}
			case STATE_B1:
			case STATE_B2:
			case STATE_B3:
			case STATE_B4:{
				//扫左边
				set_rotate_angle(45);
				vTaskDelay(1500);
				
				//识别
				Serial5_Printf("send");
				vTaskSuspend(NULL);//挂起等待上位机
				
				//前往
				MoveOn(30,0);
				vTaskDelay(2000);
				
				//扫右边
				set_rotate_angle(-45);
				vTaskDelay(1500);
				
				Serial5_Printf("send");
				vTaskSuspend(NULL);//挂起等待上位机
				
				//前往抓取
				MoveOn(20,0);
				vTaskDelay(1600);

				if(MyPos==STATE_B4){
					MyPos=STATE_idle;
				}else{
					MyPos++;
				}
				break;
			}
			default:
				break;
		}
		#endif
		vTaskDelay(20);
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
//	Serial5_Printf("UltrasonicData=%.2f\r\n",UltrasonicData);
	OLED_ShowFloat(72,2,TofData/10.0,5,16);
	OLED_ShowFloat(16,4,speed.real,4,16);
	OLED_ShowFloat(80,4,angle_speed.real,4,16);

	OLED_ShowFloat(8,6,global_angle,5,16);
	OLED_ShowFloat(72,6,TarAngle,5,16);
}

/* 获取果子点位 */
/*
	7	6
	8	5
	9   4
	10  3
	11  2
	12  1
*/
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

void AutoDrive(void)
{
	uint8_t move_dis=0;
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
		dir = 0;
		dir_is_ture=0;
		//判断小车是否是逆时针走				//!!!!!!!不完整可以改进
		if(now_spot<=6){	//在地图右侧
			if(TarAngle==0||TarAngle==90){
				dir_is_ture=1;
			}
		}else{				//在地图左侧
			if(TarAngle==180||TarAngle==-180){
				dir_is_ture=1;
			}
		}
		
		while(diff){
			//逆时针先移指针再执行
			p_map=(p_map+1)%16;
			if(map_0[p_map]){				//累加路程
				move_dis+=map_0[p_map];
				diff--;
			}else{						//拐弯
				if(dir_is_ture)
				{
					MoveOn(move_dis,1);//方向正确
				}else{
					MoveOn(move_dis,0);//方向错误
				}
				vTaskDelay((uint16_t)move_dis*25+1500);
				move_dis=0;

				is_moving = 0;
				if(dir_is_ture){
					TarAngle += 90;//逆时针转90度
				}else{
					TarAngle -= 90;//倒车抵达,顺时针转90度,纠正方向
					dir_is_ture=1;
				}
				if(TarAngle==0|TarAngle==360){
					while(global_angle>180 ? fabs(360-global_angle+angle_fix)>1 : fabs(0-global_angle+angle_fix)>1){
						vTaskDelay(100);
					}
				}else{
					while(fabs((360+TarAngle)%360-global_angle+angle_fix)>1){
						vTaskDelay(100);
					}
				}
				vTaskDelay(4000);
				if(TarAngle==0){
					Cal(23);
				}
				if(TarAngle==180){
					Cal(25);
				}
			}
		}
		if(dir_is_ture){
			MoveOn(move_dis,1);
		}else{
			MoveOn(move_dis,0);
		}
		vTaskDelay((uint16_t)move_dis*25+1500);
		is_moving = 0;
		
	}else{	//按顺时针走 diff<0
		dir = 1;
		dir_is_ture=0;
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
			if(map_1[p_map]){				//累加路程
				move_dis+=map_1[p_map];
				diff++;
			}else{						//拐弯
				if(dir_is_ture)
				{
					MoveOn(move_dis,1);//方向正确
				}else{
					MoveOn(move_dis,0);//方向错误
				}
				vTaskDelay((uint16_t)move_dis*25+1500);
				move_dis=0;

				is_moving = 0;
				if(dir_is_ture){
					TarAngle -= 90;//顺时针转90度
				}else{
					TarAngle += 90;//倒车抵达,逆时针转90度,纠正方向
					dir_is_ture=1;
				}
				while(fabs((360+TarAngle)%360-global_angle+angle_fix)>1){
					vTaskDelay(100);
				}
				vTaskDelay(4000);
				if(TarAngle==0){
					Cal(23);
				}
				if(TarAngle==180){
					Cal(25);
				}
			}
			p_map--;
			if(p_map<0){
				p_map+=16;
			}
		}
		if(dir_is_ture){
			MoveOn(move_dis,1);
		}else{
			MoveOn(move_dis,0);
		}
		vTaskDelay((uint16_t)move_dis*25+1500);
		is_moving = 0;
	}
	//END
	now_spot = tar_spot;
}

//抓左侧果子
void take_left(void)
{
	ArmState=0;
	set_rotate_angle(90);
	set_extend_cm(8);
	vTaskDelay(800);
	Move_Pos(0);
	vTaskDelay(1500);
}
//抓右侧果子
void take_right(void)
{
	ArmState=1;
	set_rotate_angle(-84);
	set_extend_cm(8);
	vTaskDelay(800);
	Move_Pos(0);
	vTaskDelay(1500);
}

//判断C区抓取方向
void StateC_Take(bool dir)
{
	if(dir){
		switch(fruits[fruits_count]){
			case 5:case 6:case 7:case 8:{
				if(dir_is_ture){
					//抓右侧果子
					take_right();
				}else{
					//抓左侧果子
					take_left();
				}
				break;
			}
			default :{
				if(dir_is_ture){
					//抓左侧果子
					take_left();
				}else{
					//抓右侧果子
					take_right();
				}
				break;
			}
		}
	}else{
		switch(fruits[fruits_count]){
			case 5:case 6:case 7:case 8:{
				if(dir_is_ture){
					//抓左侧果子
					take_left();
				}else{
					//抓右侧果子
					take_right();
				}
				break;
			}
			default :{
				if(dir_is_ture){
					//抓右侧果子
					take_right();
				}else{
					//抓左侧果子
					take_left();
				}
				break;
			}
		}
	}
}

void Cal(float tar_pos)
{
	int flag = 1;
	is_moving = 1;
	if(TofData/10.0 > tar_pos){	//走过头
		DiffX4_Wheel_Speed_Model_Config(0.5,0);
	}else{					//走过少
		DiffX4_Wheel_Speed_Model_Config(-0.5,0);
	}
	while(fabs(TofData/10.0 - tar_pos) >0.5){
		if(fabs(TofData/10.0 - tar_pos) <2 && flag==1){	//接近时再减速
			TofData/10.0 > tar_pos ? DiffX4_Wheel_Speed_Model_Config(0.1,0) : DiffX4_Wheel_Speed_Model_Config(-0.1,0);
			flag = 0;
		}
		vTaskDelay(100);
	}
	DiffX4_Wheel_Speed_Model_Config(0,0);
}

