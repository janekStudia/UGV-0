/**
* @file           : transmit.c
* @brief          : implementation for functions for transmitting data over uart (radio)
*/

#include "transmit.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "usart.h"
#include <stdbool.h>
#include <string.h>

/**
* @brief Single frame waiting in the TX queue.
* @details The payload is copied into the queue item so that the caller's buffer
*          may be reused immediately after App_UartTx_Send() returns.
*/
typedef struct {
    uint16_t len;                   /**< Number of valid bytes in @ref UartTxPacket_t::data */
    uint8_t  data[UART_TX_MAX_LEN]; /**< Frame payload */
} UartTxPacket_t;

/** @brief Queue of frames waiting for transmission (created by App_UartTx_Init()) */
static QueueHandle_t     q_uart_tx = NULL;

/** @brief Released from the DMA complete ISR for every finished frame */
static SemaphoreHandle_t sem_dma_done = NULL;

/** @brief Staging buffer for DMA; the DMA keeps using it until the frame is sent */
static uint8_t           dma_buf[UART_TX_MAX_LEN];

/** @brief Handle of the "UartTx" task (created by App_UartTx_Start()) */
static TaskHandle_t      s_tx_task_handle = NULL;

void App_UartTx_Init(void)
{
    if (q_uart_tx == NULL) {
        q_uart_tx = xQueueCreate(UART_TX_QUEUE_LEN, sizeof(UartTxPacket_t));
    }
    if (sem_dma_done == NULL) {
        sem_dma_done = xSemaphoreCreateBinary();
    }
}

bool App_UartTx_Send(const uint8_t *data, uint16_t len, TickType_t timeout)
{
    if ((data == NULL) || (len == 0U) || (len > UART_TX_MAX_LEN) || (q_uart_tx == NULL)) {
        return false;
    }

    UartTxPacket_t msg;
    msg.len = len;
    memcpy(msg.data, data, len);

    return (xQueueSend(q_uart_tx, &msg, timeout) == pdTRUE);
}

void App_UartTx_Cplt_ISR(void)
{
    BaseType_t hp_woken = pdFALSE;
    xSemaphoreGiveFromISR(sem_dma_done, &hp_woken);
    portYIELD_FROM_ISR(hp_woken);
}

/**
* @brief Transmitter task - drains the TX queue and sends frames over DMA.
* @details Blocks on the TX queue, copies one frame into the static DMA buffer,
*          starts HAL_UART_Transmit_DMA() and waits for App_UartTx_Cplt_ISR() to
*          signal the end of the transfer before taking the next frame.
* @param arg Unused FreeRTOS task argument.
*/
static void TaskUartTx(void *arg)
{
    /* ucisza kompilator przed bledem o nieuzytym arg - ktory jest wymaganym parametrem od FreeRTOS */
    (void)arg;
    UartTxPacket_t msg;

    for (;;) {
        if (xQueueReceive(q_uart_tx, &msg, portMAX_DELAY) == pdTRUE) {
            memcpy(dma_buf, msg.data, msg.len);

            if (HAL_UART_Transmit_DMA(&huart4, dma_buf, msg.len) == HAL_OK) {
                /* Czekaj az DMA skonczy wysylac biezoca paczke */
                (void)xSemaphoreTake(sem_dma_done, portMAX_DELAY);
            }
        }
    }
}

BaseType_t App_UartTx_Start(UBaseType_t priority, uint16_t stack_words)
{
    App_UartTx_Init();
    if ((q_uart_tx == NULL) || (sem_dma_done == NULL)) {
        return pdFAIL;
    }

    return xTaskCreate(TaskUartTx,
                       "UartTx",
                       stack_words,
                       NULL,
                       priority,
                       &s_tx_task_handle);
}
