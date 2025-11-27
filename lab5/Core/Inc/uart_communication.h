/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : uart_communication.h
  * @brief          : Header for uart_communication.c file
  *                   UART communication FSM module with timeout management
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __UART_COMMUNICATION_H
#define __UART_COMMUNICATION_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "command_parser.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
    COMM_IDLE,
    COMM_WAIT_OK,
    COMM_TIMEOUT
} comm_state_t;

/* Exported constants --------------------------------------------------------*/
#define TIMEOUT_3SEC 3000
#define RESPONSE_BUFFER_SIZE 50

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes --------------------------------------------*/
void uart_communication_init(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc);
void uart_communication_fsm(void);
void uart_communication_reset(void);
comm_state_t uart_communication_get_state(void);

#ifdef __cplusplus
}
#endif

#endif /* __UART_COMMUNICATION_H */