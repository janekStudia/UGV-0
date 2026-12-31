/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "projdefs.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "transmit.h"
// #include "receive.h"
#include "soc.h"
#include "control.h"
#include "usart.h"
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
/* Definitions for Task_Uart_Tx */
osThreadId_t Task_Uart_TxHandle;
const osThreadAttr_t Task_Uart_Tx_attributes = {
  .name = "Task_Uart_Tx",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for Task_Uart_Rx */
osThreadId_t Task_Uart_RxHandle;
const osThreadAttr_t Task_Uart_Rx_attributes = {
  .name = "Task_Uart_Rx",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal1,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void Start_Task_Uart_Tx(void *argument);
void Start_Task_Uart_Rx(void *argument);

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

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of Task_Uart_Tx */
  Task_Uart_TxHandle = osThreadNew(Start_Task_Uart_Tx, NULL, &Task_Uart_Tx_attributes);

  /* creation of Task_Uart_Rx */
  Task_Uart_RxHandle = osThreadNew(Start_Task_Uart_Rx, NULL, &Task_Uart_Rx_attributes);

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
  const unsigned char test_msg[] = "msg\r\n";

  for(;;)
  {
    App_UartTx_Send(test_msg, sizeof(test_msg), pdMS_TO_TICKS(2000));
    // HAL_UART_Transmit(&huart1, test_msg, 5, pdMS_TO_TICKS(2000));
    HAL_GPIO_TogglePin(testPIN_GPIO_Port, testPIN_Pin);
    osDelay(pdMS_TO_TICKS(1000));
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_Start_Task_Uart_Tx */
/**
* @brief Function implementing the Task_Uart_Tx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_Task_Uart_Tx */
__weak void Start_Task_Uart_Tx(void *argument)
{
  /* USER CODE BEGIN Start_Task_Uart_Tx */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END Start_Task_Uart_Tx */
}

/* USER CODE BEGIN Header_Start_Task_Uart_Rx */
/**
* @brief Function implementing the Task_Uart_Rx thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_Task_Uart_Rx */
__weak void Start_Task_Uart_Rx(void *argument)
{
  /* USER CODE BEGIN Start_Task_Uart_Rx */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END Start_Task_Uart_Rx */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

