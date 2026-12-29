/**
* @file           : receive.c
* @brief          : implementation for functions for receiving data over uart (radio)
*/

#include "receive.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "usart.h"
#include <stdbool.h>
#include <string.h>

/**
* @brief Chunk of bytes received by one DMA idle/half/complete event.
*/
typedef struct {
    uint16_t len;                        /**< Number of valid bytes in @ref UartRxChunk_t::data */
    uint8_t  data[UART_RX_CHUNK_SIZE];   /**< Received bytes */
} UartRxChunk_t;

/** @brief DMA receive buffer; filled by HAL_UARTEx_ReceiveToIdle_DMA() */
static uint8_t s_dma_buf[UART_RX_CHUNK_SIZE];

/** @brief Queue of received chunks (created by App_UartRxTask_Start()) */
static QueueHandle_t s_rx_queue = NULL;

/** @brief Handle of the "UartRx" task (created by App_UartRxTask_Start()) */
static TaskHandle_t s_rx_task_handle = NULL;

/**
* @brief Handles a single complete (newline terminated) received line.
* @param line Received line, null terminated, without CR/LF characters.
* @param len  Length of @p line in bytes, excluding the null terminator.
* @todo Implement the command parser (e.g. HC-12) and refresh the failsafe timer.
*/
static void handle_line(const char *line, size_t len)
{
    (void)line;
    (void)len;
    /* Tu wywołaj swój parser komend (np. HC-12) i odśwież timer failsafe */
}

/**
* @brief Receiver task - reassembles lines out of the received chunks.
* @details Arms the first DMA reception, then blocks on the RX queue. Every
*          received chunk is scanned byte by byte; on '\n' the accumulated line
*          is passed to handle_line(), '\r' characters are ignored and lines
*          longer than UART_RX_LINE_MAX - 1 are discarded as corrupted.
* @param arg Unused FreeRTOS task argument.
*/
static void TaskUartRx(void *arg)
{
    (void)arg;

    UartRxChunk_t chunk;
    char line_buf[UART_RX_LINE_MAX];
    size_t line_len = 0U;

    /* Uzbrój pierwszy odbiór po starcie schedulera */
    (void)HAL_UARTEx_ReceiveToIdle_DMA(&huart4, s_dma_buf, UART_RX_CHUNK_SIZE);

    for (;;) {
        if (xQueueReceive(s_rx_queue, &chunk, portMAX_DELAY) != pdTRUE) {
            continue;
        }

        for (uint16_t i = 0U; i < chunk.len; ++i) {
            char c = (char)chunk.data[i];

            if (c == '\n') {
                line_buf[line_len] = '\0';
                handle_line(line_buf, line_len);
                line_len = 0U;
            } else if (c != '\r') {
                if (line_len < (UART_RX_LINE_MAX - 1U)) {
                    line_buf[line_len++] = c;
                } else {
                    /* Przepełnienie linii: odrzuć uszkodzoną ramkę i zacznij od nowa */
                    line_len = 0U;
                }
            }
        }
    }
}

BaseType_t App_UartRxTask_Start(UBaseType_t priority, uint16_t stack_words)
{
    s_rx_queue = xQueueCreate(UART_RX_QUEUE_LEN, sizeof(UartRxChunk_t));
    if (s_rx_queue == NULL) {
        return pdFAIL;
    }

    return xTaskCreate(TaskUartRx,
                       "UartRx",
                       stack_words,
                       NULL,
                       priority,
                       &s_rx_task_handle);
}

void App_UartRx_EventISR(UART_HandleTypeDef *huart, uint16_t size)
{
    if ((huart != &huart4) || (s_rx_queue == NULL)) {
        return;
    }

    BaseType_t hp_woken = pdFALSE;
    UartRxChunk_t chunk;

    if (size > UART_RX_CHUNK_SIZE) {
        size = UART_RX_CHUNK_SIZE;
    }

    chunk.len = size;
    memcpy(chunk.data, s_dma_buf, size);
    (void)xQueueSendFromISR(s_rx_queue, &chunk, &hp_woken);

    /* W trybie DMA Normal trzeba ponownie uzbroić odbiór */
    (void)HAL_UARTEx_ReceiveToIdle_DMA(&huart4, s_dma_buf, UART_RX_CHUNK_SIZE);

    portYIELD_FROM_ISR(hp_woken);
}