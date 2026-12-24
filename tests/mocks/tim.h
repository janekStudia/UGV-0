#ifndef TIM_H_STUB
#define TIM_H_STUB

#include <stdint.h>

typedef struct {
  uint32_t Period;
} TIM_InitTypeDef;

typedef struct {
  TIM_InitTypeDef Init;
} TIM_HandleTypeDef;

extern TIM_HandleTypeDef htim2;

#define TIM_CHANNEL_1 1
#define TIM_CHANNEL_2 2

#define __HAL_TIM_SET_COMPARE(htim, channel, val) \
  do {                                            \
    (void)(htim);                                 \
    (void)(channel);                              \
    (void)(val);                                  \
  } while (0)

#endif