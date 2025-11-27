/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : command_parser.c
  * @brief          : Command parser FSM module implementation
  *                   Handles UART command parsing for !RST# and !OK# commands
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "command_parser.h"
#include "string.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static cmd_parser_state_t cmd_state = CMD_PARSER_IDLE;
static char command_buffer[CMD_BUFFER_SIZE];
static uint8_t cmd_index = 0;

/* Exported variables --------------------------------------------------------*/
uint8_t command_flag = 0;
command_type_t command_data = CMD_NONE;

/* Private function prototypes -----------------------------------------------*/
static void reset_parser_state(void);
static void parse_command(void);

/* Private user code ---------------------------------------------------------*/

/**
  * @brief  Initialize command parser module
  * @retval None
  */
void command_parser_init(void) {
    cmd_state = CMD_PARSER_IDLE;
    cmd_index = 0;
    command_flag = 0;
    command_data = CMD_NONE;
    memset(command_buffer, 0, CMD_BUFFER_SIZE);
}

/**
  * @brief  Reset parser state to idle
  * @retval None
  */
static void reset_parser_state(void) {
    cmd_state = CMD_PARSER_IDLE;
    cmd_index = 0;
    memset(command_buffer, 0, CMD_BUFFER_SIZE);
}

/**
  * @brief  Parse completed command and set flags
  * @retval None
  */
static void parse_command(void) {
    command_buffer[cmd_index] = '\0';
    
    if(strcmp(command_buffer, "RST") == 0) {
        command_data = CMD_RST;
        command_flag = 1;
    } else if(strcmp(command_buffer, "OK") == 0) {
        command_data = CMD_OK;
        command_flag = 1;
    }
    // If command not recognized, ignore
    
    reset_parser_state();
}

/**
  * @brief  Process buffer for command parsing
  * @param  buffer: Pointer to received data buffer
  * @param  buffer_size: Size of data in buffer
  * @retval None
  */
void command_parser_process_buffer(uint8_t *buffer, uint8_t buffer_size) {
    for(uint8_t i = 0; i < buffer_size; i++) {
        char ch = buffer[i];
        
        switch(cmd_state) {
            case CMD_PARSER_IDLE:
                if(ch == '!') {
                    cmd_state = CMD_PARSER_EXCLAMATION;
                    cmd_index = 0;
                }
                break;
                
            case CMD_PARSER_EXCLAMATION:
            case CMD_PARSER_COMMAND:
                if(ch == '#') {
                    parse_command();
                } else if(cmd_index < (CMD_BUFFER_SIZE - 1)) {
                    command_buffer[cmd_index++] = ch;
                    cmd_state = CMD_PARSER_COMMAND;
                } else {
                    // Buffer overflow, reset
                    reset_parser_state();
                }
                break;
                
            case CMD_PARSER_HASH:
            default:
                // Should not reach here, reset to idle
                reset_parser_state();
                break;
        }
    }
}

/**
  * @brief  Command parser FSM main function (legacy interface)
  * @note   This function maintains compatibility with existing code
  * @retval None
  */
void command_parser_fsm(void) {
    // This function is kept for compatibility
    // The actual parsing is done in command_parser_process_buffer
    // which should be called from UART callback with proper buffer
}

/**
  * @brief  Clear command flag after processing
  * @retval None
  */
void command_parser_clear_flag(void) {
    command_flag = 0;
}