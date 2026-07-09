/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */
#include "Myconfg.h"

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_8) //PB8中断发生
	 { 
		 if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_8)  == GPIO_PIN_RESET) //PB8中断发生 排线机编码器过零信号触发
		  {
				 gTimer_PX = 0; //伺服电机工作监测
				 if(F_SifuDir == SET) //伺服电机上行
					{
						s_PX_Move_Puls ++;  //计数脉冲+1
						s_RealTimeLocation	= s_PX_Move_Puls/100; //100个脉冲上升或者下降1mm
						s_PX_circle_num	= s_PX_Move_Puls/1024;    //伺服螺杆转动的圈数
					 }
				 else //伺服电机下行
					{
						if(s_PX_Move_Puls >24)  
						 {
							 s_PX_Move_Puls --; 
							 s_RealTimeLocation	= s_PX_Move_Puls/100; //100个脉冲上升或者下降1mm
							 s_PX_circle_num	= s_PX_Move_Puls/1024;    //伺服螺杆转动的圈数
							}
						else //伺服电机下行
						 {
							 F_SifuWork = RESET;         //停止伺服电机  
							 SiFu_PulsOUT(1);
							}
					 }
					g_page0Infos.RealTimeLocation_data.isNewData=1;
					g_page0Infos.RealTimeLocation_data.iDATA = s_RealTimeLocation;
				}
		  }
//	else if(GPIO_Pin == GPIO_PIN_9)
//	 {
//		 if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9)  == GPIO_PIN_RESET) //PB9中断发生
//		 {     
//			 gTimer_PX = 0; //伺服电机工作监测
//			 if(F_SifuDir == SET) //伺服电机上行
//				{
//					s_PX_Move_data++; //排线距离脉冲加
//					}
//				else //伺服电机下行
//				{
//					if(s_PX_Move_data >100)  //预留100个脉冲的安全余量
//					 {
//						s_PX_Move_data--; //排线距离脉冲减
//						}
//					else
//					 {												 
//							My_key.Key_down = SET;
//							My_key.Key_Infos = SifuStop; //停止排线移动
//						}
//					}		
//		    }
//     }
	else if(GPIO_Pin == GPIO_PIN_0)
	 {
		 if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_0)  == GPIO_PIN_RESET) //PE0中断发生
		  {    				
			 gTimer_Rota =0 ; //主绕线机工作监测
			 if(F_ZhuraoDir == SET) //主绕线机正转
				{
					s_Rota_puls++;  //主绕线机圈数脉冲加
					s_centCoils ++;
					if(s_centCoils >=103)  //主绕线机绕过0.1圈
					 {
						 s_centCoils=0; 
					   s_NumberOfCoils +=1; //圈数+0.1	
						 g_page0Infos.NumberOfCoils_data.isNewData=1;
	           g_page0Infos.NumberOfCoils_data.iDATA = s_NumberOfCoils;
						}
					if(s_Rota_puls >=1024)  //主绕线机绕过一圈
					 {
						  s_Rota_puls=0; 					 	
							if(F_LDong == SET)  //联动状态	
								{
									s_SifuOFF_time=500; //伺服电机较大速度运行
									s_PX_inc_puls =0;								
									if((F_SifuDir == SET)&&(s_RealTimeLocation<s_UpwardRevValue)) //向上运行 没有到上行换向值
									 {
											My_key.Key_down = SET;
											My_key.Key_Infos = SifuUP; //排线向上移动
										 }						
									else if((F_SifuDir == RESET)&&(s_RealTimeLocation>s_DownWardRevValue)) //向下运行 没有到下行换向值
									 {
										  My_key.Key_down = SET;
										  My_key.Key_Infos = SifuDOW;	//排线向下移动
										 }
									}
						}
					}
				else //主绕线机反转
				 {
					 ;
					}		
		    }
     }
//	else if(GPIO_Pin == GPIO_PIN_1)
//	 {
//		 if(HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_1)  == GPIO_PIN_RESET) //PE1中断发生 赋主绕线机编码器过零信号触发
//		  {  							
//				s_Rota_puls =0;
//				if(F_ZhuraoDir == SET) //主绕线机正转
//				 {
//					 s_Rota_circle_num ++; //主绕线机转动圈数+ 
//					 s_Rota_puls = 0;
//					 }
//				else //主绕线机反转
//				 {
//					 if(s_Rota_circle_num >0)  //主绕线机圈数为正
//					  {
//						 s_Rota_circle_num--; //主绕线机转动圈数-							
//					   s_Rota_puls = 1024;
//						 }
//					 }	
//				if(F_LDong == SET)  //联动状态	
//					{
//						s_SifuOFF_time=500; //伺服电机较大速度运行
//						s_PX_inc_puls =0;
//						if((F_SifuDir == SET)&&(s_PX_Move_data<s_PX_MAX_data)) //向上运行 没有到最大值
//						  {
//								My_key.Key_down = SET;
//			          My_key.Key_Infos = SifuUP; //排线向上移动
//							 }						
//						else if((F_SifuDir == RESET)&&(s_PX_Move_data>s_PX_offset_data)) //向下运行 没有到设定零点
//						 {
//							 My_key.Key_down = SET;
//			         My_key.Key_Infos = SifuDOW;	//排线向下移动
//							 }
//						}
//		    }
//     }
	else if(GPIO_Pin == GPIO_PIN_4)
	 {
		 if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_4)  == GPIO_PIN_RESET) //PB4中断发生 排线到达基准点
		  {  
				    s_PX_Move_Puls = 3072;		//预设伺服螺杆转动的圈数为3圈(1圈1024)
				    s_RealTimeLocation = s_PX_Move_Puls/100;
				    g_page0Infos.RealTimeLocation_data.isNewData=1;
	          g_page0Infos.RealTimeLocation_data.iDATA = s_RealTimeLocation;
		    }
     }
}

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
        * Free pins are configured automatically as Analog (this feature is enabled through
        * the Code Generation settings)
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_9, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8|GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4|GPIO_PIN_5, GPIO_PIN_SET);

  /*Configure GPIO pin : PE2 */
  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PE3 PE4 */
  GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PE5 PE6 */
  GPIO_InitStruct.Pin = GPIO_PIN_5|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PC13 PC14 PC10 PC11 */
  GPIO_InitStruct.Pin = GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_10|GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PC15 PC0 PC1 PC2
                           PC3 PC4 PC5 */
  GPIO_InitStruct.Pin = GPIO_PIN_15|GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2
                          |GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA4 PA5 PA6 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 PB2 PB12
                           PB13 PB14 PB15 PB3
                           PB5 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_12
                          |GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15|GPIO_PIN_3
                          |GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PE7 PE8 PE10 PE12
                           PE14 PE15 */
  GPIO_InitStruct.Pin = GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_10|GPIO_PIN_12
                          |GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : PE9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PD8 PD9 PD10 PD11
                           PD7 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11
                          |GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15
                           PD0 PD1 PD3 PD6 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15
                          |GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_3|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : PC8 PC9 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA12 PA15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PD4 PD5 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : PB4 PB8 PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_8|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PE0 PE1 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* EXTI interrupt init*/
	
  HAL_NVIC_SetPriority(EXTI0_IRQn, 7, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 7, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_IRQn, 7, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 7, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
