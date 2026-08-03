/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "i2c.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Myconfg.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint32_t s_Rota_puls;
volatile uint32_t s_PX_Move_data;
volatile uint32_t s_PX_offset_data;
volatile uint32_t s_Rota_offset_data;
volatile uint32_t s_PX_MAX_data;
volatile uint32_t s_PX_Move_Puls;


volatile uint32_t s_CoilHeight;
volatile uint32_t s_UpwardRevValue;
volatile uint32_t s_RealTimeLocation;
volatile uint32_t s_DownWardRevValue;

volatile uint32_t s_NumberOfCoils;
volatile uint32_t s_centCoils;
volatile uint16_t s_MainRoatControlWord;
volatile uint16_t s_MainRoatSpeedSetpoint;

volatile uint16_t s_Rota_circle_num;
volatile uint16_t s_PX_circle_num;
volatile uint32_t s_PX_step_puls;   //联动时排线单次需要运行的脉冲数
volatile uint32_t s_PX_inc_puls;    //排线单次运行实时脉冲数
volatile uint32_t s_diameter;       //排线直径

volatile EC11_Info_TypeDef  g_EC1_Info;
volatile EC11_Info_TypeDef  g_EC2_Info;
volatile EC11_Info_TypeDef  g_EC3_Info;
volatile EC11_Info_TypeDef  g_EC4_Info;
volatile EC11_Info_TypeDef  g_EC5_Info;
volatile EC11_Info_TypeDef  g_EC6_Info;

volatile uint16_t  temp_EC1_data;
volatile uint16_t  temp_EC2_data;
volatile uint16_t  temp_EC3_data;
volatile uint16_t  temp_EC4_data;
volatile uint16_t  temp_EC5_data;
volatile uint16_t  temp_EC6_data;

volatile uint16_t s_SifuON_time;
volatile uint16_t s_SifuOFF_time;
volatile uint32_t s_SifuPUL_num;

FlagStatus F_SifuWork; 
FlagStatus F_SifuDir; 
FlagStatus F_Sifu_PulsON; 

FlagStatus F_ZhuraoWork; 
FlagStatus F_ZhuraoDir; 

//*******************************************  
FlagStatus F_ProxSwitch; //接近开关动作标志
FlagStatus F_UPXwei;     //上限位标志
FlagStatus F_DOWXwei;   //下限位标志
FlagStatus F_LDong;     //联动手动标志
//*******************************************  
uint8_t    I2Cdata[8];   
uint16_t   VoutData[8];  

HAL_StatusTypeDef ret; 

uint8_t    START_NEW; 
//*******************************************  
Key_Info_TypeDef My_key;
//*******************************************  
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  //MX_I2C1_Init();
  MX_IWDG_Init();
  MX_UART4_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_USART6_UART_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
	START_NEW = 0;
	gTimer_xms = 2;
	GP8403_INI(); 
	MainRoat_SiemensInit();
	s_Rota_circle_num = 0;
	s_PX_circle_num = 3;
	s_PX_MAX_data =9000000;   //设置排线最大距离脉冲数
	s_Rota_offset_data = 0;   //设置排线实际零点编码器过零点的距离
	s_PX_offset_data = 200;  //设置排线实际零点与基准点的距离
	s_PX_Move_data = s_PX_offset_data+100;//上电给排线器设定一个大于零点的数值，否则不可控
	s_diameter =100;       //排线直径为伺服电机运行100个脉冲的距离
  s_PX_step_puls = s_diameter *10000;   //联动时排线单次需要运行的脉冲数
	
	s_CoilHeight = 1500;
  s_UpwardRevValue = 1400;
  s_RealTimeLocation = 30;
  s_DownWardRevValue = 6;
  s_NumberOfCoils = 0;
	SiFu_CRT(0);

//	if(PULS_W<20)PULS_W=20;
//	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, PULS_W); 
//	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1); 
  MX_IWDG_Init();
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */

//************************************************************************************
void Main_Contrl(void)
{      
	if(My_key.Key_down == SET )
	 {
	   if(My_key.Key_Infos == ZhuraoStop)
		  {			 		 
				s_MainRoatControlWord = SIEMENS_STW1_STOP;
				MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);	//停止主绕电机
				osDelay(200);
				s_MainRoatControlWord = SIEMENS_STW1_STOP;
				MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);	//停止主绕电机
				F_ZhuraoWork = RESET;         //主绕电机停止工作标志
				g_page0Infos.WindMachWorkSt_data.isNewData=1;
				g_page0Infos.WindMachWorkSt_data.iDATA=1;     //主绕电机停止 				
				while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(1);  
					}			 
			  }
	   else if(My_key.Key_Infos == ZhuraoReverse)
		  {
				F_ZhuraoDir = RESET;  //设置主绕电机反转标志
				g_page0Infos.WindMachWorkSt_data.isNewData=1;
				g_page0Infos.WindMachWorkSt_data.iDATA=0;    //主绕电机工作 
				g_page0Infos.WindMachRunDir_data.isNewData=1;
				g_page0Infos.WindMachRunDir_data.iDATA=1;  
				s_MainRoatControlWord = SIEMENS_STW1_REVERSE;
				MainRoat_data_send2(SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord, s_MainRoatSpeedSetpoint);	//主绕电机反转
				F_ZhuraoWork = SET;         //设置主绕电机工作标志	
				while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4) == GPIO_PIN_RESET)
					{
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(1);  
					 }
			 }
	   else if(My_key.Key_Infos == ZhuraoForward)
		  {		 				
				F_ZhuraoDir = SET
				
				; //设置主绕电机正转标志
				g_page0Infos.WindMachWorkSt_data.isNewData=1;
				g_page0Infos.WindMachWorkSt_data.iDATA=0;     //主绕电机工作 
				g_page0Infos.WindMachRunDir_data.isNewData=1;
				g_page0Infos.WindMachRunDir_data.iDATA=0;  
				F_ZhuraoWork = SET;         //设置主绕电机工作标志 
				s_MainRoatControlWord = SIEMENS_STW1_FORWARD;
				MainRoat_data_send2(SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord, s_MainRoatSpeedSetpoint);	//主绕电机正转			
				while(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1) == GPIO_PIN_RESET)
					{
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(1);  
					}			 
			 }		
	   else if(My_key.Key_Infos == SifuStop)
		  {			 
				F_SifuWork = RESET;       
				SiFu_PulsOUT(1);
				g_page0Infos.CableWorkSt_data.isNewData=1;
				g_page0Infos.CableWorkSt_data.iDATA=1;      //伺服电机停止
				while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(10);  
				 }			 
			  }			 
	   else if(My_key.Key_Infos == SifuUP)
		  {
				if(s_RealTimeLocation<s_UpwardRevValue) //向上运行 没有到上行换向值
					{
						F_SifuWork = RESET;         //停止伺服电机  
						osDelay(10);
						__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
						SiFu_PulsOUT(1);
						F_SifuDir = SET; //设置伺服电机上行标志
						SiFu_DIR(1);     //伺服电机上行
						g_page0Infos.CableWorkSt_data.isNewData=1;
						g_page0Infos.CableWorkSt_data.iDATA=0;     //伺服电机工作 
						g_page0Infos.CableRunDir_data.isNewData=1;
						g_page0Infos.CableRunDir_data.iDATA=0;     //显示伺服电机上行
						SiFu_CRT(0);
						__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 
						F_SifuWork = SET;         //启动伺服电机 	
						while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_15) == GPIO_PIN_RESET)
						 {
							__HAL_IWDG_RELOAD_COUNTER(&hiwdg);
							osDelay(10);  
							}						
						}											 
			   }					 
	   else if(My_key.Key_Infos == SifuDOW)
		  { 							
				if(s_RealTimeLocation>s_DownWardRevValue)//没有到下行换向值
				{
					F_SifuWork = RESET;         //停止伺服电机  
					osDelay(10);
					SiFu_PulsOUT(1);
					F_SifuDir = RESET; //设置伺服电机下行标志
					SiFu_DIR(0);     //伺服电机下行
					g_page0Infos.CableWorkSt_data.isNewData=1;
					g_page0Infos.CableWorkSt_data.iDATA=0;     //伺服电机工作	
					g_page0Infos.CableRunDir_data.isNewData=1;
					g_page0Infos.CableRunDir_data.iDATA=1; 	   //显示伺服电机下行
					SiFu_CRT(0);     //伺服电机工作使能	
					F_SifuWork = SET;         //启动伺服电机 
					__HAL_IWDG_RELOAD_COUNTER(&hiwdg); 	
				   }
				while(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_14) == GPIO_PIN_RESET)
				 {
					 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
					 osDelay(10);  
					}
			 }			 				 
	   else if(My_key.Key_Infos == QBWorkOUT)
		  {		       
				 QB_DIR(1);               //推杆外推  
				 QB_WORKON(1);            //启动推杆  
				 g_page0Infos.PutteSt_data.isNewData=1;
				 g_page0Infos.PutteSt_data.iDATA=1;     //显示推杆外推	
				 while(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7) == GPIO_PIN_RESET)
					 {
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(10);  
					  }		
				 QB_WORKON(0);          //推杆停止 
				 g_page0Infos.PutteSt_data.isNewData=1;
				 g_page0Infos.PutteSt_data.iDATA=2;     //无显示			  
			   }					 				 
	   else if(My_key.Key_Infos == QBWorkIN)
		  {			          
				 QB_DIR(0);              //擎臂内行 
				 QB_WORKON(1);           //启动气泵   
				 g_page0Infos.PutteSt_data.isNewData=1;
				 g_page0Infos.PutteSt_data.iDATA=0;     //显示推杆内收	
				 while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14) == GPIO_PIN_RESET)
					{
						 __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
						 osDelay(1);  
			 		  }
				 QB_WORKON(0);          //推杆停止 
				 g_page0Infos.PutteSt_data.isNewData=1;
				 g_page0Infos.PutteSt_data.iDATA=2;     //无显示		
			   }			
		   My_key.Key_Infos = NOKEY;
       My_key.Key_down = RESET;			
	   }
//   Old encoder timeout stop logic is disabled.
   //***********************************************************************	
 }   
//***********************************************************************	
//***********************************************************************	
void Read_IOinput(void)
{    
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)  == GPIO_PIN_RESET)  //控制主绕电机停止
	{
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)  == GPIO_PIN_RESET)
		 {     		
        My_key.Key_down = SET;
			  My_key.Key_Infos = ZhuraoStop;
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)  == GPIO_PIN_RESET)  //控制主绕电机反转
	{
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)  == GPIO_PIN_RESET)
		 {  		
        My_key.Key_down = SET;
			  My_key.Key_Infos = ZhuraoReverse;
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1)  == GPIO_PIN_RESET)  //控制主绕电机正转
	{
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1)  == GPIO_PIN_RESET)
		 {		
        My_key.Key_down = SET;
			  My_key.Key_Infos = ZhuraoForward;
		    }
	   }	   
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)  == GPIO_PIN_RESET)  //停止伺服电机
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)  == GPIO_PIN_RESET)
		 { 	
        My_key.Key_down = SET;
			  My_key.Key_Infos = SifuStop;
		  }
	  }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_15)  == GPIO_PIN_RESET)  //伺服电机上行方向控制
	{
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_15)  == GPIO_PIN_RESET)
		 {     	
			 if(s_PX_Move_data<s_PX_MAX_data) //向上运行 没有到最大值	
			  {
           My_key.Key_down = SET;
			     My_key.Key_Infos = SifuUP;	
			    }				 
		    }
	   }	  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_14)  == GPIO_PIN_RESET)  //伺服电机下行方向控制
	{
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_14)  == GPIO_PIN_RESET)
		 {    
			  if(s_PX_Move_data>s_PX_offset_data) //向下运行 没有到设定零点
			   {
           My_key.Key_down = SET;
			     My_key.Key_Infos = SifuDOW;		
		       }
			 }
	   }	 
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)  == GPIO_PIN_RESET)  //气泵向内
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)  == GPIO_PIN_RESET)
		 {  
        My_key.Key_down = SET;
			  My_key.Key_Infos = QBWorkOUT;		
		  }
	  }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14)  == GPIO_PIN_RESET)  //气泵向外
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14)  == GPIO_PIN_RESET)
		 { 
        My_key.Key_down = SET;
			  My_key.Key_Infos = QBWorkIN;	
		  }
	  }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_7)  == GPIO_PIN_RESET)  //上限位动作
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_7)  == GPIO_PIN_RESET)
		 { 
			 if(F_UPXwei == RESET)
				{
						F_UPXwei = SET;   
						if(F_SifuWork == SET)
						 {					
								F_SifuWork = RESET; //定时器停止输出伺服控制脉冲 
								SiFu_PulsOUT(1);
								F_Sifu_PulsON = SET;	
								g_page0Infos.CableWorkSt_data.isNewData=1;
								g_page0Infos.CableWorkSt_data.iDATA=1;     //伺服电机停止		
							}					 
						//************************************************************ 
						if(F_ZhuraoWork == SET)
						 {					
								s_MainRoatControlWord = SIEMENS_STW1_STOP;
								MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);	//停止主绕电机
								osDelay(200);
								s_MainRoatControlWord = SIEMENS_STW1_STOP;
								MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);	//停止主绕电机
								F_ZhuraoWork = RESET;         //主绕电机停止工作标志
								g_page0Infos.WindMachWorkSt_data.isNewData=1;
								g_page0Infos.WindMachWorkSt_data.iDATA=1;     //主绕电机停止 	
								}					 
						g_page0Infos.LimitSwitchSt_data.isNewData=1;
						g_page0Infos.LimitSwitchSt_data.iDATA=0;     //显示上限位动作	
					 }						
		   }
	  }
	else 
	 {
		 if(F_UPXwei == SET)
			{
		     F_UPXwei = RESET; 
				 g_page0Infos.LimitSwitchSt_data.isNewData=1;
				 g_page0Infos.LimitSwitchSt_data.iDATA=1;     //显示上限位未动作
				}					
	     }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_3)  == GPIO_PIN_RESET)  //下限位动作
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_3)  == GPIO_PIN_RESET)
		 { 
			  if(F_DOWXwei == RESET)
				{
						F_DOWXwei = SET;    
						if(F_SifuWork == SET)
						 {					
								F_SifuWork = RESET; //定时器停止输出伺服控制脉冲 
								SiFu_PulsOUT(1);
								F_Sifu_PulsON = SET;	
								g_page0Infos.CableWorkSt_data.isNewData=1;
								g_page0Infos.CableWorkSt_data.iDATA=1;     //伺服电机停止		
							}					 
						//************************************************************ 
						if(F_ZhuraoWork == SET)
						 {					
								s_MainRoatControlWord = SIEMENS_STW1_STOP;
								MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);	//停止主绕电机
								osDelay(200);
								s_MainRoatControlWord = SIEMENS_STW1_STOP;
								MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);	//停止主绕电机
								F_ZhuraoWork = RESET;         //主绕电机停止工作标志
								g_page0Infos.WindMachWorkSt_data.isNewData=1;
								g_page0Infos.WindMachWorkSt_data.iDATA=1;     //主绕电机停止 	
								}					   
						g_page0Infos.LimitSwitchSt_data.isNewData=1;
						g_page0Infos.LimitSwitchSt_data.iDATA=0;     //显示上限位动作	
					 }						
		   }
	  }
	else 
	 {
		  if(F_DOWXwei == SET)
				{
					F_DOWXwei = RESET; 
					g_page0Infos.LimitSwitchSt_data.isNewData=1;
					g_page0Infos.LimitSwitchSt_data.iDATA=1;     //显示上限位未动作	
				 }
	     }
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_5)  == GPIO_PIN_RESET)  //联动按下
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_5)  == GPIO_PIN_RESET)
			{ 
				if(F_LDong == RESET)
				 {
						F_LDong = SET;  
						g_page0Infos.OperationMode_data.isNewData=1;
						g_page0Infos.OperationMode_data.iDATA=0;     //显示联动
				   }					
			 }
	  }
  else 
	{
			if(F_LDong == SET)
			 {
			    F_LDong = RESET; 
					g_page0Infos.OperationMode_data.isNewData=1;
					g_page0Infos.OperationMode_data.iDATA=1;     //显示单动
				 }		
		}		  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_4)  == GPIO_PIN_RESET)  //接近开关动作
	{									
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_4)  == GPIO_PIN_RESET)
			{ 
				if(F_ProxSwitch == RESET)
				 {
						F_ProxSwitch = SET;  
						g_page0Infos.ApproachSwitchSt_data.isNewData=1;
						g_page0Infos.ApproachSwitchSt_data.iDATA=0;     //显示接近开关动作
				   }					
			 }
	  }
  else 
	{
			if(F_ProxSwitch == SET)
			 {
			      F_ProxSwitch = RESET; 
						g_page0Infos.ApproachSwitchSt_data.isNewData=1;
						g_page0Infos.ApproachSwitchSt_data.iDATA=1;     //显示接近开关未动作
				 }		
		}		  
  //***************************************************
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13)  == GPIO_PIN_RESET)  //计数清零
	{
	  osDelay(2);											//延时
	  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13)  == GPIO_PIN_RESET)
		 {  		
        s_NumberOfCoils = 0;
		s_centCoils = 0;
		    }
	   }	  
  //***************************************************
}	
//************************************************************************************
void MainRoat_data_send(uint8_t comdata ,uint16_t HDReg , uint16_t RegData)
{      
	uint8_t COUNT=0;     
	g_USART2_Info.Tstream[COUNT]=SIEMENS_VFD_ADDR;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=comdata;COUNT+=1;		
	g_USART2_Info.Tstream[COUNT]= HDReg>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]= HDReg &0x00ff;COUNT+=1;	
	g_USART2_Info.Tstream[COUNT]= RegData>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]= RegData &0x00ff;COUNT+=1;		
	g_USART2_Info.tempcksum = cup_ComCrc16(g_USART2_Info.Tstream,COUNT);
	g_USART2_Info.Tstream[COUNT]=g_USART2_Info.tempcksum>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=g_USART2_Info.tempcksum&0x00ff;COUNT+=1;
	HAL_UART_Transmit(&huart2,(uint8_t*)g_USART2_Info.Tstream,COUNT,600);	
 }   
//***********************************************************************	
void MainRoat_data_send2(uint16_t HDReg, uint16_t RegData1, uint16_t RegData2)
{
	uint8_t COUNT=0;
	g_USART2_Info.Tstream[COUNT]=SIEMENS_VFD_ADDR;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=0x10;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=HDReg>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=HDReg & 0x00ff;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=0x00;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=0x02;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=0x04;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=RegData1>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=RegData1 & 0x00ff;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=RegData2>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=RegData2 & 0x00ff;COUNT+=1;
	g_USART2_Info.tempcksum = cup_ComCrc16(g_USART2_Info.Tstream,COUNT);
	g_USART2_Info.Tstream[COUNT]=g_USART2_Info.tempcksum>>8;COUNT+=1;
	g_USART2_Info.Tstream[COUNT]=g_USART2_Info.tempcksum&0x00ff;COUNT+=1;
	HAL_UART_Transmit(&huart2,(uint8_t*)g_USART2_Info.Tstream,COUNT,600);
}
//***********************************************************************	
//***********************************************************************	
static uint16_t MainRoat_SpeedPercentToSetpoint(uint16_t knobValue)
{
	if(knobValue > 100U)
	{
		knobValue = 100U;
	}
	return (uint16_t)(((uint32_t)knobValue * SIEMENS_SPEED_25_PERCENT) / 100U);
}
//***********************************************************************	
void MainRoat_SiemensInit(void)
{
	s_MainRoatControlWord = SIEMENS_STW1_STOP;
	s_MainRoatSpeedSetpoint = MainRoat_SpeedPercentToSetpoint(g_EC1_Info.EC11_data);
	MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, SIEMENS_STW1_FAULT_ACK);
	HAL_Delay(100);
	MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);
	HAL_Delay(100);
	MainRoat_data_send(0x06, SIEMENS_REG_SPEED_SETPOINT, s_MainRoatSpeedSetpoint);
}
//***********************************************************************	
void MainRoat_RefreshCommand(void)
{
	MainRoat_data_send(0x06, SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord);
	osDelay(5);
	MainRoat_data_send(0x06, SIEMENS_REG_SPEED_SETPOINT, s_MainRoatSpeedSetpoint);
}
//***********************************************************************	
void Write_VoutData(void) 
{  	//*****************************************************************************
	   g_page0Infos.MPB1_data.isNewData=1;
	   g_page0Infos.MPB1_data.iDATA= (g_EC3_Info.EC11_data *500)/100;
	   __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, g_EC3_Info.EC11_data*24); 
	   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1); 
	
	   g_page0Infos.MPB2_data.isNewData=1;
	   g_page0Infos.MPB2_data.iDATA= (g_EC4_Info.EC11_data *500)/100;
	   __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, g_EC4_Info.EC11_data*24); 
	   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2); 
	
	   g_page0Infos.MPB3_data.isNewData=1;
	   g_page0Infos.MPB3_data.iDATA= (g_EC5_Info.EC11_data *500)/100;
	   __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, g_EC5_Info.EC11_data*24); 
	   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3); 
	
	   g_page0Infos.MPB4_data.isNewData=1;
	   g_page0Infos.MPB4_data.iDATA= (g_EC6_Info.EC11_data *500)/100;
	   __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, g_EC6_Info.EC11_data*24); 
	   HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4); 
}      
//***********************************************************************	
void GP8403_INI(void) 
{  
  volatile uint16_t i;  
	temp_EC1_data = g_EC1_Info.EC11_data = 1;
	temp_EC2_data = g_EC2_Info.EC11_data = 1;
	temp_EC3_data = g_EC3_Info.EC11_data = 8;
	temp_EC4_data = g_EC4_Info.EC11_data = 8;
	temp_EC5_data = g_EC5_Info.EC11_data = 8;
	temp_EC6_data = g_EC6_Info.EC11_data = 8;
 
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, temp_EC1_data*100); 
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1); 
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, temp_EC1_data*100); 
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2); 
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, temp_EC1_data*100); 
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3); 
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, temp_EC1_data*100); 
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4); 
}      
//***********************************************************************	
void BMQ_PRO(void)
{ 	
	uint16_t  d;	
	//*****************************************************************************
	if(temp_EC1_data != g_EC1_Info.EC11_data)  	
		{	
			temp_EC1_data = g_EC1_Info.EC11_data;
			g_page0Infos.WindingSpeed_data.isNewData=1;
			g_page0Infos.WindingSpeed_data.iDATA= g_EC1_Info.EC11_data;
			d = MainRoat_SpeedPercentToSetpoint(g_EC1_Info.EC11_data);
			s_MainRoatSpeedSetpoint = d;
			if(F_ZhuraoWork == SET)
			{
				MainRoat_data_send2(SIEMENS_REG_CONTROL_WORD, s_MainRoatControlWord, s_MainRoatSpeedSetpoint);
			}
			else
			{
				MainRoat_data_send(0x06, SIEMENS_REG_SPEED_SETPOINT, s_MainRoatSpeedSetpoint);
			}	  //设置大盘速度	
		 }	
	//*****************************************************************************
	if(temp_EC2_data != g_EC2_Info.EC11_data)  	
		{	
			temp_EC2_data = g_EC2_Info.EC11_data;
			g_page0Infos.WireSpeed_data.isNewData=1;
			g_page0Infos.WireSpeed_data.iDATA= g_EC2_Info.EC11_data;
			s_SifuON_time=2;
			if(g_EC2_Info.EC11_data<10){d=g_EC2_Info.EC11_data;}
			else if(g_EC2_Info.EC11_data<20){d=g_EC2_Info.EC11_data*6+109;}//229-409
			else if(g_EC2_Info.EC11_data<60){d=g_EC2_Info.EC11_data*5+164;}//464-509
			else if(g_EC2_Info.EC11_data<70){d=g_EC2_Info.EC11_data*4+229;}//509-545
			else if(g_EC2_Info.EC11_data<80){d=g_EC2_Info.EC11_data*3+305;}//545-572
			else if(g_EC2_Info.EC11_data<90){d=g_EC2_Info.EC11_data*2+412;}//572-590
			else if(g_EC2_Info.EC11_data<=100){d=g_EC2_Info.EC11_data*1+500;}//591-600
			s_SifuOFF_time=602-d;      
		 }		
//	//*****************************************************************************
	if(temp_EC3_data != g_EC3_Info.EC11_data)  	
		{	
			temp_EC3_data = g_EC3_Info.EC11_data;
			g_page0Infos.MPB1_data.isNewData=1;
			g_page0Infos.MPB1_data.iDATA= g_EC3_Info.EC11_data;
		 }			
	//*****************************************************************************
	if(temp_EC4_data != g_EC4_Info.EC11_data)  	
		{	
			temp_EC4_data = g_EC4_Info.EC11_data;
			g_page0Infos.MPB2_data.isNewData=1;
			g_page0Infos.MPB2_data.iDATA= g_EC4_Info.EC11_data;
		 }				
	//*****************************************************************************
	if(temp_EC5_data != g_EC5_Info.EC11_data)  	
		{	
			temp_EC5_data = g_EC5_Info.EC11_data;
			g_page0Infos.MPB3_data.isNewData=1;
			g_page0Infos.MPB3_data.iDATA= g_EC5_Info.EC11_data;
		 }					
	//*****************************************************************************
	if(temp_EC6_data != g_EC6_Info.EC11_data)  	
		{	
			temp_EC6_data = g_EC6_Info.EC11_data;
			g_page0Infos.MPB4_data.isNewData=1;
			g_page0Infos.MPB4_data.iDATA= g_EC6_Info.EC11_data;
		 }		
}
//***********************************************************************	
void BMQ_GPI_READ(void)
{ 		
		//************************ 1 *****************************************************
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15) == GPIO_PIN_RESET)	
			 {
				 g_EC1_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC1_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0) == GPIO_PIN_RESET)	
			 {
				 g_EC1_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC1_Info.EC11_B = SET;
				}	
		//*********************** 2 ******************************************************
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_2) == GPIO_PIN_RESET)	
			 {
				 g_EC2_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC2_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_3) == GPIO_PIN_RESET)	
			 {
				 g_EC2_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC2_Info.EC11_B = SET;
				}			
		//*********************** 3 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET)	
			 {
				 g_EC3_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC3_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6) == GPIO_PIN_RESET)	
			 {
				 g_EC3_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC3_Info.EC11_B = SET;
				}		
		//*********************** 4 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) == GPIO_PIN_RESET)	
			 {
				 g_EC4_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC4_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_5) == GPIO_PIN_RESET)	
			 {
				 g_EC4_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC4_Info.EC11_B = SET;
				}	
		//*********************** 5 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET)	
			 {
				 g_EC5_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC5_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2) == GPIO_PIN_RESET)	
			 {
				 g_EC5_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC5_Info.EC11_B = SET;
				}	
		//*********************** 6 ******************************************************			 
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_8) == GPIO_PIN_RESET)	
			 {
				 g_EC6_Info.EC11_A = RESET;
				}
			else
			 {
				 g_EC6_Info.EC11_A = SET;
				}			
		 if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_10) == GPIO_PIN_RESET)	
			 {
				 g_EC6_Info.EC11_B = RESET;
				}
			else
			 {
				 g_EC6_Info.EC11_B = SET;
				}	
}	
//***********************************************************************	
void BMQ_JUST(void)
{
  //****************************** 1 *****************************************************	
		if ((g_EC1_Info.EC11_A != g_EC1_Info.EC11_B) && (g_EC1_Info.EC11_A_flag==SET))
			{
				if ((g_EC1_Info.EC11_A == RESET) && (g_EC1_Info.EC11_B == SET))
				 {
					 g_EC1_Info.EC11_data +=1;
					 if (g_EC1_Info.EC11_data >= 100)
						{
							g_EC1_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC1_Info.EC11_data <= 1)
							{
							 g_EC1_Info.EC11_data = 1;
							 }
						else
							{
								g_EC1_Info.EC11_data -=1;
							 }
					}
					g_EC1_Info.EC11_A_flag = RESET;
				}
		if (g_EC1_Info.EC11_A == g_EC1_Info.EC11_B)
			{
				if (g_EC1_Info.EC11_A == RESET)
				 {
					 g_EC1_Info.EC11_B_flag = SET;
					 g_EC1_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC1_Info.EC11_A != g_EC1_Info.EC11_B) && (g_EC1_Info.EC11_B_flag == SET))
			{
				if ((g_EC1_Info.EC11_B == RESET) && (g_EC1_Info.EC11_A == SET))
					{
						g_EC1_Info.EC11_data +=1;
						if (g_EC1_Info.EC11_data >= 100)
						{
						 g_EC1_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC1_Info.EC11_data <= 1)
						{
						 g_EC1_Info.EC11_data = 1;
						 }
					else
						{
							g_EC1_Info.EC11_data -=1;
						 }
				 }
			 g_EC1_Info.EC11_B_flag = RESET;
			 }
		if (g_EC1_Info.EC11_A == g_EC1_Info.EC11_B)
			{
				if (g_EC1_Info.EC11_A == SET)
				 {
					 g_EC1_Info.EC11_B_flag = RESET;
					 g_EC1_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 2 *****************************************************	
		if ((g_EC2_Info.EC11_A != g_EC2_Info.EC11_B) && (g_EC2_Info.EC11_A_flag==SET))
			{
				if ((g_EC2_Info.EC11_A == RESET) && (g_EC2_Info.EC11_B == SET))
				 {
					 g_EC2_Info.EC11_data +=1;
					 if (g_EC2_Info.EC11_data >= 100)
						{
							g_EC2_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC2_Info.EC11_data <= 1)
							{
							 g_EC2_Info.EC11_data = 1;
							 }
						else
							{
								g_EC2_Info.EC11_data -=1;
							 }
					}
					g_EC2_Info.EC11_A_flag = RESET;
				}
		if (g_EC2_Info.EC11_A == g_EC2_Info.EC11_B)
			{
				if (g_EC2_Info.EC11_A == RESET)
				 {
					 g_EC2_Info.EC11_B_flag = SET;
					 g_EC2_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC2_Info.EC11_A != g_EC2_Info.EC11_B) && (g_EC2_Info.EC11_B_flag == SET))
			{
				if ((g_EC2_Info.EC11_B == RESET) && (g_EC2_Info.EC11_A == SET))
					{
						g_EC2_Info.EC11_data +=1;
						if (g_EC2_Info.EC11_data >= 100)
						{
						 g_EC2_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC2_Info.EC11_data <= 1)
						{
						 g_EC2_Info.EC11_data = 1;
						 }
					else
						{
							g_EC2_Info.EC11_data -=1;
						 }
				 }
			 g_EC2_Info.EC11_B_flag = RESET;
			 }
		if (g_EC2_Info.EC11_A == g_EC2_Info.EC11_B)
			{
				if (g_EC2_Info.EC11_A == SET)
				 {
					 g_EC2_Info.EC11_B_flag = RESET;
					 g_EC2_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 3 *****************************************************	
		if ((g_EC3_Info.EC11_A != g_EC3_Info.EC11_B) && (g_EC3_Info.EC11_A_flag==SET))
			{
				if ((g_EC3_Info.EC11_A == RESET) && (g_EC3_Info.EC11_B == SET))
				 {
					 g_EC3_Info.EC11_data +=1;
					 if (g_EC3_Info.EC11_data >= 100)
						{
							g_EC3_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC3_Info.EC11_data <= 1)
							{
							 g_EC3_Info.EC11_data = 1;
							 }
						else
							{
								g_EC3_Info.EC11_data -=1;
							 }
					}
					g_EC3_Info.EC11_A_flag = RESET;
				}
		if (g_EC3_Info.EC11_A == g_EC3_Info.EC11_B)
			{
				if (g_EC3_Info.EC11_A == RESET)
				 {
					 g_EC3_Info.EC11_B_flag = SET;
					 g_EC3_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC3_Info.EC11_A != g_EC3_Info.EC11_B) && (g_EC3_Info.EC11_B_flag == SET))
			{
				if ((g_EC3_Info.EC11_B == RESET) && (g_EC3_Info.EC11_A == SET))
					{
						g_EC3_Info.EC11_data +=1;
						if (g_EC3_Info.EC11_data >= 100)
						{
						 g_EC3_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC3_Info.EC11_data <= 1)
						{
						 g_EC3_Info.EC11_data = 1;
						 }
					else
						{
							g_EC3_Info.EC11_data -=1;
						 }
				 }
			 g_EC3_Info.EC11_B_flag = RESET;
			 }
		if (g_EC3_Info.EC11_A == g_EC3_Info.EC11_B)
			{
				if (g_EC3_Info.EC11_A == SET)
				 {
					 g_EC3_Info.EC11_B_flag = RESET;
					 g_EC3_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 4 *****************************************************	
		if ((g_EC4_Info.EC11_A != g_EC4_Info.EC11_B) && (g_EC4_Info.EC11_A_flag==SET))
			{
				if ((g_EC4_Info.EC11_A == RESET) && (g_EC4_Info.EC11_B == SET))
				 {
					 g_EC4_Info.EC11_data +=1;
					 if (g_EC4_Info.EC11_data >= 100)
						{
							g_EC4_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC4_Info.EC11_data <= 1)
							{
							 g_EC4_Info.EC11_data = 1;
							 }
						else
							{
								g_EC4_Info.EC11_data -=1;
							 }
					}
					g_EC4_Info.EC11_A_flag = RESET;
				}
		if (g_EC4_Info.EC11_A == g_EC4_Info.EC11_B)
			{
				if (g_EC4_Info.EC11_A == RESET)
				 {
					 g_EC4_Info.EC11_B_flag = SET;
					 g_EC4_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC4_Info.EC11_A != g_EC4_Info.EC11_B) && (g_EC4_Info.EC11_B_flag == SET))
			{
				if ((g_EC4_Info.EC11_B == RESET) && (g_EC4_Info.EC11_A == SET))
					{
						g_EC4_Info.EC11_data +=1;
						if (g_EC4_Info.EC11_data >= 100)
						{
						 g_EC4_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC4_Info.EC11_data <= 1)
						{
						 g_EC4_Info.EC11_data = 1;
						 }
					else
						{
							g_EC4_Info.EC11_data -=1;
						 }
				 }
			 g_EC4_Info.EC11_B_flag = RESET;
			 }
		if (g_EC4_Info.EC11_A == g_EC4_Info.EC11_B)
			{
				if (g_EC4_Info.EC11_A == SET)
				 {
					 g_EC4_Info.EC11_B_flag = RESET;
					 g_EC4_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 5 *****************************************************	
		if ((g_EC5_Info.EC11_A != g_EC5_Info.EC11_B) && (g_EC5_Info.EC11_A_flag==SET))
			{
				if ((g_EC5_Info.EC11_A == RESET) && (g_EC5_Info.EC11_B == SET))
				 {
					 g_EC5_Info.EC11_data +=1;
					 if (g_EC5_Info.EC11_data >= 100)
						{
							g_EC5_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC5_Info.EC11_data <= 1)
							{
							 g_EC5_Info.EC11_data = 1;
							 }
						else
							{
								g_EC5_Info.EC11_data -=1;
							 }
					}
					g_EC5_Info.EC11_A_flag = RESET;
				}
		if (g_EC5_Info.EC11_A == g_EC5_Info.EC11_B)
			{
				if (g_EC5_Info.EC11_A == RESET)
				 {
					 g_EC5_Info.EC11_B_flag = SET;
					 g_EC5_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC5_Info.EC11_A != g_EC5_Info.EC11_B) && (g_EC5_Info.EC11_B_flag == SET))
			{
				if ((g_EC5_Info.EC11_B == RESET) && (g_EC5_Info.EC11_A == SET))
					{
						g_EC5_Info.EC11_data +=1;
						if (g_EC5_Info.EC11_data >= 100)
						{
						 g_EC5_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC5_Info.EC11_data <= 1)
						{
						 g_EC5_Info.EC11_data = 1;
						 }
					else
						{
							g_EC5_Info.EC11_data -=1;
						 }
				 }
			 g_EC5_Info.EC11_B_flag = RESET;
			 }
		if (g_EC5_Info.EC11_A == g_EC5_Info.EC11_B)
			{
				if (g_EC5_Info.EC11_A == SET)
				 {
					 g_EC5_Info.EC11_B_flag = RESET;
					 g_EC5_Info.EC11_A_flag = SET;
					} 
			 }
  //****************************** 6 *****************************************************	
		if ((g_EC6_Info.EC11_A != g_EC6_Info.EC11_B) && (g_EC6_Info.EC11_A_flag==SET))
			{
				if ((g_EC6_Info.EC11_A == RESET) && (g_EC6_Info.EC11_B == SET))
				 {
					 g_EC6_Info.EC11_data +=1;
					 if (g_EC6_Info.EC11_data >= 100)
						{
							g_EC6_Info.EC11_data = 100;
						 }
					 }
				else
				 {					
						 if (g_EC6_Info.EC11_data <= 1)
							{
							 g_EC6_Info.EC11_data = 1;
							 }
						else
							{
								g_EC6_Info.EC11_data -=1;
							 }
					}
					g_EC6_Info.EC11_A_flag = RESET;
				}
		if (g_EC6_Info.EC11_A == g_EC6_Info.EC11_B)
			{
				if (g_EC6_Info.EC11_A == RESET)
				 {
					 g_EC6_Info.EC11_B_flag = SET;
					 g_EC6_Info.EC11_A_flag = RESET;
					} 
			 }
		if ((g_EC6_Info.EC11_A != g_EC6_Info.EC11_B) && (g_EC6_Info.EC11_B_flag == SET))
			{
				if ((g_EC6_Info.EC11_B == RESET) && (g_EC6_Info.EC11_A == SET))
					{
						g_EC6_Info.EC11_data +=1;
						if (g_EC6_Info.EC11_data >= 100)
						{
						 g_EC6_Info.EC11_data = 100;
						}
					}
				else
					{
					 if (g_EC6_Info.EC11_data <= 1)
						{
						 g_EC6_Info.EC11_data = 1;
						 }
					else
						{
							g_EC6_Info.EC11_data -=1;
						 }
				 }
			 g_EC6_Info.EC11_B_flag = RESET;
			 }
		if (g_EC6_Info.EC11_A == g_EC6_Info.EC11_B)
			{
				if (g_EC6_Info.EC11_A == SET)
				 {
					 g_EC6_Info.EC11_B_flag = RESET;
					 g_EC6_Info.EC11_A_flag = SET;
					} 
			 }
  //***********************************************************************************			
}

/* USER CODE END 4 */

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM2 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
