/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : uart_communication.c
  * @brief          : UART communication FSM module implementation
  *                   Handles protocol communication with timeout management
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "uart_communication.h"
#include "stdio.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static comm_state_t comm_state = COMM_IDLE;
static uint32_t timeout_start = 0;
static uint32_t adc_value_to_send = 0;
static char response_buffer[RESPONSE_BUFFER_SIZE];

/* Hardware handles */
static UART_HandleTypeDef *huart_handle = NULL;
static ADC_HandleTypeDef *hadc_handle = NULL;

/* Private function prototypes -----------------------------------------------*/
static void send_adc_response(void);
static void handle_timeout(void);

/* Private user code ---------------------------------------------------------*/

/**
  * @brief  Initialize UART communication module
  * @param  huart: Pointer to UART handle
  * @param  hadc: Pointer to ADC handle
  * @retval None
  */
void uart_communication_init(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc) {
    huart_handle = huart;
    hadc_handle = hadc;
    comm_state = COMM_IDLE;
    timeout_start = 0;
    adc_value_to_send = 0;
}

/**
  * @brief  Send ADC response via UART
  * @retval None
  */
static void send_adc_response(void) {
    if(huart_handle != NULL && hadc_handle != NULL) {
        adc_value_to_send = HAL_ADC_GetValue(hadc_handle);
        int response_length = sprintf(response_buffer, "\n !ADC=%lu#\r\n", adc_value_to_send);
        HAL_UART_Transmit(huart_handle, (uint8_t *)response_buffer, response_length, 1000);
    }
}

/**
  * @brief  Handle timeout condition
  * @retval None
  */
static void handle_timeout(void) {
    // Resend the same ADC value
    if(huart_handle != NULL) {
        int response_length = sprintf(response_buffer, "!ADC=%lu#\r\n", adc_value_to_send);
        HAL_UART_Transmit(huart_handle, (uint8_t *)response_buffer, response_length, 1000);
        timeout_start = HAL_GetTick(); // Reset timeout
    }
}

/**
  * @brief  UART communication FSM main function
  * @retval None
  */
void uart_communication_fsm(void) {
    switch(comm_state) {
        case COMM_IDLE:
            if(command_flag == 1 && command_data == CMD_RST) {
                // Send ADC response
                send_adc_response();
                
                // Start waiting for OK
                comm_state = COMM_WAIT_OK;
                timeout_start = HAL_GetTick();
                
                // Clear command flag
                command_flag = 0;
            }
            break;
            
        case COMM_WAIT_OK:
            if(command_flag == 1 && command_data == CMD_OK) {
                // OK received, back to idle
                comm_state = COMM_IDLE;
                command_flag = 0;
            } else if(HAL_GetTick() - timeout_start > TIMEOUT_3SEC) {
                // Timeout, resend packet
                handle_timeout();
            }
            break;
            
        case COMM_TIMEOUT:
        default:
            // Handle timeout or unknown state
            comm_state = COMM_IDLE;
            break;
    }
}

/**
  * @brief  Reset communication state to idle
  * @retval None
  */
void uart_communication_reset(void) {
    comm_state = COMM_IDLE;
    timeout_start = 0;
}

/**
  * @brief  Get current communication state
  * @retval Current communication state
  */
comm_state_t uart_communication_get_state(void) {
    return comm_state;
}
