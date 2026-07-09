/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.h
  * @brief   This file contains all the function prototypes for
  *          the usart.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern UART_HandleTypeDef huart4;

extern UART_HandleTypeDef huart5;

extern UART_HandleTypeDef huart1;

extern UART_HandleTypeDef huart2;

extern UART_HandleTypeDef huart3;

extern UART_HandleTypeDef huart6;

/* USER CODE BEGIN Private defines */

void MX_UART4_Init(void);
void MX_UART5_Init(void);
void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void MX_USART3_UART_Init(void);
void MX_USART6_UART_Init(void);

void HandleUSART1Byte(uint16_t pp);
void HandleUSART2Byte(uint16_t pp);
void HandleUSART3Byte(uint16_t pp);
void HandleUSART4Byte(uint16_t pp);
void HandleUSART5Byte(uint16_t pp);
void HandleUSART6Byte(uint16_t pp);

uint16_t cup_ComCrc16(uint8_t * buf,uint16_t count);

extern uint16_t cup_ComCrc16(uint8_t * buf,uint16_t count);

/* USER CODE END Private defines */

void MX_UART4_Init(void);
void MX_UART5_Init(void);
void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void MX_USART3_UART_Init(void);
void MX_USART6_UART_Init(void);

/* USER CODE BEGIN Prototypes */
extern volatile USART_Info_TypeDef       g_USART1_Info;
extern volatile USART_Info_TypeDef       g_USART2_Info; 
extern volatile USART_Info_TypeDef       g_USART3_Info;
extern volatile USART_Info_TypeDef       g_USART4_Info; 
extern volatile USART_Info_TypeDef       g_USART5_Info; 
extern volatile USART_Info_TypeDef       g_USART6_Info; 

extern volatile uint8_t s_Uart1Rxdata;
extern volatile uint8_t s_Uart2Rxdata;
extern volatile uint8_t s_Uart3Rxdata;
extern volatile uint8_t s_Uart4Rxdata;
extern volatile uint8_t s_Uart5Rxdata;
extern volatile uint8_t s_Uart6Rxdata;

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

