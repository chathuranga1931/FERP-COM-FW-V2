// hsys_queue.cpp
#include "hsys_queue.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <stdlib.h>

bool hsys_queue_init(hsys_queue_handle_t* queue, uint32_t queueLength, size_t itemSize) {
    if (!queue) return false;
    queue->queueHandle = xQueueCreate(queueLength, itemSize);
    if (!queue->queueHandle) return false;
    queue->queueLength = queueLength;
    return true;
}

void hsys_queue_deinit(hsys_queue_handle_t* queue) {
    if (queue && queue->queueHandle) {
        vQueueDelete((QueueHandle_t)queue->queueHandle);
        queue->queueHandle = NULL;
    }
}

bool hsys_queue_send(hsys_queue_handle_t* queue, const void* item, uint32_t ticksToWaitms) {
    if (!queue || !queue->queueHandle || !item) return false;
    return xQueueSend((QueueHandle_t)queue->queueHandle, item, pdMS_TO_TICKS(ticksToWaitms)) == pdPASS;
}

bool hsys_queue_receive(hsys_queue_handle_t* queue, void* item, uint32_t ticksToWaitms) {
    if (!queue || !queue->queueHandle || !item) return false;
    return xQueueReceive((QueueHandle_t)queue->queueHandle, item, pdMS_TO_TICKS(ticksToWaitms)) == pdPASS;
}

bool hsys_queue_peek(hsys_queue_handle_t* queue, void* item, uint32_t ticksToWaitms) {
    if (!queue || !queue->queueHandle || !item) return false;
    return xQueuePeek((QueueHandle_t)queue->queueHandle, item, pdMS_TO_TICKS(ticksToWaitms)) == pdPASS;
}

uint32_t hsys_queue_size(hsys_queue_handle_t* queue) {
    if (!queue || !queue->queueHandle) return 0;
    return uxQueueMessagesWaiting((QueueHandle_t)queue->queueHandle);
}

bool hsys_queue_is_empty(hsys_queue_handle_t* queue) {
    return hsys_queue_size(queue) == 0;
}

bool hsys_queue_is_full(hsys_queue_handle_t* queue) {
    if (!queue || !queue->queueHandle) return false;
    return hsys_queue_size(queue) >= queue->queueLength;
}
