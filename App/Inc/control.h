/**
* @file           : control.h
* @brief          : header file for all control functions
*/

#ifndef __CONTROL_H__
#define __CONTROL_H__

/**
 * @brief changes PWM duty cycle for A motor (right)
 * @param duty cycle values [0, 1000] where 0 is 0% and 1000 is 100%
 * @return 1 for success, 0 for failure
 */
void duty_cycle_set_A_motor(int duty_cycle);

/**
 * @brief changes PWM duty cycle for B motor (left)
 * @param duty_cycle values [0, 1000] where 0 is 0% and 1000 is 100%
 * @return 1 for success, 0 for failure
 */
void duty_cycle_set_B_motor(int duty_cycle);

#endif

