/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for myTask_Disply */
osThreadId_t myTask_DisplyHandle;
const osThreadAttr_t myTask_Disply_attributes = {
  .name = "myTask_Disply",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for myTask_SFCRT */
osThreadId_t myTask_SFCRTHandle;
const osThreadAttr_t myTask_SFCRT_attributes = {
  .name = "myTask_SFCRT",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for myTask_VFD */
osThreadId_t myTask_VFDHandle;
const osThreadAttr_t myTask_VFD_attributes = {
  .name = "myTask_VFD",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for myQueue01 */
osMessageQueueId_t myQueue01Handle;
const osMessageQueueAttr_t myQueue01_attributes = {
  .name = "myQueue01"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void Start_APP_Disply(void *argument);
void Start_APP_SFCRT(void *argument);
void Start_APP_VFD(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of myQueue01 */
  myQueue01Handle = osMessageQueueNew (16, sizeof(uint16_t), &myQueue01_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of myTask_Disply */
  myTask_DisplyHandle = osThreadNew(Start_APP_Disply, NULL, &myTask_Disply_attributes);

  /* creation of myTask_SFCRT */
  myTask_SFCRTHandle = osThreadNew(Start_APP_SFCRT, NULL, &myTask_SFCRT_attributes);

  /* creation of myTask_VFD */
  myTask_VFDHandle = osThreadNew(Start_APP_VFD, NULL, &myTask_VFD_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);   
	  BMQ_GPI_READ();	   
	  BMQ_JUST();	 
	  BMQ_PRO();
	//***************************************************		
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_Start_APP_Disply */
/**
* @brief Function implementing the myTask_Disply thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_APP_Disply */
void Start_APP_Disply(void *argument)
{
  /* USER CODE BEGIN Start_APP_Disply */
  /* Infinite loop */
  for(;;)
  {
	//*****************************************************************************
	if(START_NEW <5)
	 {
		START_NEW ++;
		gTimer_xms = 2;
		osDelay(500);
		GP8403_INI(); 
		LcdPage0Init();
		FlushLcdPage0();
		SiFu_CRT(0);
	  }
	 else 
	 {
		START_NEW = 6;
		Write_VoutData(); 
		FlushLcdPage0();
		osDelay(200);
	  }
  }
  /* USER CODE END Start_APP_Disply */
}

/* USER CODE BEGIN Header_Start_APP_SFCRT */
/**
* @brief Function implementing the myTask_SFCRT thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_APP_SFCRT */
void Start_APP_SFCRT(void *argument)
{
  /* USER CODE BEGIN Start_APP_SFCRT */
  /* Infinite loop */
  for(;;)
  {
    osDelay(20);
	  __HAL_IWDG_RELOAD_COUNTER(&hiwdg);
	  Read_IOinput();	
	  Main_Contrl();
   }
  /* USER CODE END Start_APP_SFCRT */
}

/* USER CODE BEGIN Header_Start_APP_VFD */
/**
* @brief Function implementing the myTask_VFD thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_APP_VFD */
void Start_APP_VFD(void *argument)
{
  /* USER CODE BEGIN Start_APP_VFD */
  osDelay(300);
  /* Infinite loop */
  for(;;)
  {
	  MainRoat_RefreshCommand();
	  osDelay(40);
  }
  /* USER CODE END Start_APP_VFD */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

