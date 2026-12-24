/**
* @file           : control.c
* @brief          : source file for all control functions
*/

#include "control.h"

#include "tim.h"

static int clamped_duty_cycle(int duty_cycle, int max_duty){
  if (duty_cycle < 0) {
    // [ ] show error messege: duty_cycle clamped -> value <0
    return 0;
  }
  if (duty_cycle > max_duty) {
    // [ ] show error messege: duty_cycle clamped -> value > max_duty
    return max_duty;
  }
  return duty_cycle;
}

void duty_cycle_set_A_motor(int duty_cycle){
  // HW_DEP
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, clamped_duty_cycle(duty_cycle, htim2.Init.Period));
}

void duty_cycle_set_B_motor(int duty_cycle){
  // HW_DEP
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, clamped_duty_cycle(duty_cycle, htim2.Init.Period));
}