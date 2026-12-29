/**
* @file           : receive.h
* @brief          : header file for functions for receiving data over uart (radio)
*
* @details Public API of the DMA based UART receiver built on FreeRTOS and the
*          STM32 HAL. HAL_UARTEx_ReceiveToIdle_DMA() collects data on @c huart4,
*          the RX event callback hands the received chunk over to the "UartRx"
*          task, which reassembles newline terminated lines and passes them to
*          the command parser.
*/

#ifndef __RECEIVE_H__
#define __RECEIVE_H__

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "usart.h"

/**
* @brief Size of the DMA receive buffer and of a single queued chunk in bytes.
* @details Also the maximum number of bytes reported by one RX event; larger
*          @c size values are clamped to this limit.
*/
#define UART_RX_CHUNK_SIZE   128U

/**
* @brief Number of received chunks that may wait in the RX queue.
* @details Chunks that do not fit are dropped by App_UartRx_EventISR().
*/
#define UART_RX_QUEUE_LEN    8U

/**
* @brief Maximum length of a reassembled line in bytes, including the
*        terminating null character.
* @details Longer lines are treated as corrupted and discarded up to the next
*          newline character.
*/
#define UART_RX_LINE_MAX     128U

/**
* @brief Creates the RX queue and starts the UART receiver task.
* @details The task arms the first HAL_UARTEx_ReceiveToIdle_DMA() reception and
*          then continuously converts the received chunks into lines, calling
*          the internal line handler for every complete frame.
* @param priority    Priority of the created task.
* @param stack_words Task stack size in stack words (not bytes).
* @retval pdPASS The task was created successfully.
* @retval pdFAIL Queue allocation failed or the task could not be created
*                (e.g. insufficient heap).
* @note Call once, before the scheduler is started (or from a task context).
* @see App_UartRx_EventISR()
*/
BaseType_t App_UartRxTask_Start(UBaseType_t priority, uint16_t stack_words);

/**
* @brief RX event notification of the UART receiver (IDLE / half / complete).
* @details Copies the newly received bytes out of the DMA buffer, pushes them to
*          the RX queue and re-arms the reception (the DMA runs in Normal mode).
*          Shall be called from HAL_UARTEx_RxEventCallback().
* @param huart Pointer to the UART handle that generated the event; events
*                  from any handle other than @c huart4 are ignored.
* @param size  Number of bytes received in this event, clamped to
*                  UART_RX_CHUNK_SIZE.
* @warning ISR context only - must never be called from task code.
* @note The reception is re-armed even when the queue is full, therefore the
*       chunk is silently lost in that case.
* @see App_UartRxTask_Start()
*/
void App_UartRx_EventISR(UART_HandleTypeDef *huart, uint16_t size);

#endif /* __RECEIVE_H__ */