/**
* @file           : transmit.h
* @brief          : header file for functions for transmitting data over uart (radio)
*
* @details Public API of the queue based, non-blocking UART transmitter built on
*          FreeRTOS and the STM32 HAL. Frames are queued by App_UartTx_Send()
*          and sent one after another by the dedicated "UartTx" task using DMA
*          on @c huart4.
*/

#ifndef __TRANSMIT_H__
#define __TRANSMIT_H__

#include <stdbool.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

/**
* @brief Maximum length of a single transmitted frame in bytes.
* @details Sizes the TX queue item and the DMA staging buffer. Frames longer
*          than this value are rejected by App_UartTx_Send().
*/
#define UART_TX_MAX_LEN   128U

/**
* @brief Number of frames that may wait in the TX queue.
* @details When the queue is full, App_UartTx_Send() blocks for at most
*          @c timeout ticks.
*/
#define UART_TX_QUEUE_LEN 8U

/**
* @brief Creates the TX queue and the DMA-completion semaphore.
* @details Must be called before App_UartTx_Send() is used. App_UartTx_Start()
*          calls it automatically, so an explicit call is only needed when frames
*          have to be queued before the scheduler is started.
* @return None - allocation failures are reported by App_UartTx_Start().
* @note Not thread safe: call it once, before the transmitter is used.
* @see App_UartTx_Start()
*/
void App_UartTx_Init(void);

/**
* @brief Queues a frame for transmission over UART.
* @details The payload is copied into the queue item, so the caller may reuse
*          the @p data buffer as soon as the function returns. The frame is
*          actually transmitted asynchronously by the "UartTx" task.
* @param data    Pointer to the payload to transmit.
* @param len     Payload length in bytes, valid range [1 .. UART_TX_MAX_LEN].
* @param timeout Ticks to wait for free space in the queue
*                    (0 - return immediately, portMAX_DELAY - wait forever).
* @retval true  Frame was queued successfully.
* @retval false Invalid arguments (@p data is NULL, @p len is 0 or greater than
*               UART_TX_MAX_LEN), transmitter not initialised or the timeout
*               expired before space became available.
* @note Task context only - never call from an ISR.
* @see App_UartTx_Init(), App_UartTx_Start(), App_UartTx_Cplt_ISR()
*/
bool App_UartTx_Send(const uint8_t *data, uint16_t len, TickType_t timeout);

/**
* @brief DMA transfer-complete notification of the UART transmitter.
* @details Releases the semaphore on which the TX task waits after
*          HAL_UART_Transmit_DMA(), thus allowing the next queued frame to be
*          sent. Shall be called from HAL_UART_TxCpltCallback() for @c huart4.
* @warning ISR context only - must never be called from task code.
*/
void App_UartTx_Cplt_ISR(void);

/**
* @brief Initialises the transmitter (if not done yet) and starts the TX task.
* @details Creates the queue and the semaphore if App_UartTx_Init() has not been
*          called before, then spawns the "UartTx" FreeRTOS task which drains the
*          queue and drives the DMA based transmission.
* @param priority    Priority of the created task.
* @param stack_words Task stack size in stack words (not bytes).
* @retval pdPASS The task was created successfully.
* @retval pdFAIL Queue/semaphore allocation failed or the task could not be
*                created (e.g. insufficient heap).
* @note Call before the scheduler is started, or from a task context.
* @see App_UartTx_Init(), App_UartTx_Send()
*/
BaseType_t App_UartTx_Start(UBaseType_t priority, uint16_t stack_words);


#endif /* __TRANSMIT_H__ */