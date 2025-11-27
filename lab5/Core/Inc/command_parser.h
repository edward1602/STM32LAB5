/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : command_parser.h
  * @brief          : Header for command_parser.c file
  *                   Command parser FSM module for UART protocol
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __COMMAND_PARSER_H
#define __COMMAND_PARSER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
    CMD_PARSER_IDLE,
    CMD_PARSER_EXCLAMATION,
    CMD_PARSER_COMMAND,
    CMD_PARSER_HASH
} cmd_parser_state_t;

typedef enum {
    CMD_NONE,
    CMD_RST,
    CMD_OK
} command_type_t;

/* Exported constants --------------------------------------------------------*/
#define CMD_BUFFER_SIZE 10

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes --------------------------------------------*/
void command_parser_init(void);
void command_parser_fsm(void);
void command_parser_process_buffer(uint8_t *buffer, uint8_t buffer_size);

/* Exported variables --------------------------------------------------------*/
extern uint8_t command_flag;
extern command_type_t command_data;

#ifdef __cplusplus
}
#endif

#endif /* __COMMAND_PARSER_H */