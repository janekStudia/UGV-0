/**
* @file           : soc.c
* @brief          : implementation of functions for reading state of charge of the battery
*/

#include "soc.h"

/** @brief division ratio of voltage divider between bms output and analog input */
#define VOLTAGE_DIVIDER_BMS 3

/** @brief size of a lookup table for soc estimation */
#define SOC_LOOKUP_SIZE 11

/** @brief how many 18650 cells are in the battery pack */
#define NUM_OF_18650_CELLS 2

/**
* @brief estimate state of charge from voltage from battery through a voltage divider.
* Algorithm is based on a lookup table that estimates soc at several voltages,
* between points in the lookup table a piecewise linear interpolation algorithm is implemented
* @param voltage_mV voltage divided
* @returns state of charge in [0..100], -1 should never be returned
*/
static int get_soc_from_voltage(int voltage_mV)
{
  static const int lookup_soc[SOC_LOOKUP_SIZE][2] = {
      {3000 * NUM_OF_18650_CELLS, 0},
      {3450 * NUM_OF_18650_CELLS, 10},
      {3600 * NUM_OF_18650_CELLS, 20},
      {3680 * NUM_OF_18650_CELLS, 30},
      {3730 * NUM_OF_18650_CELLS, 40},
      {3780 * NUM_OF_18650_CELLS, 50},
      {3840 * NUM_OF_18650_CELLS, 60},
      {3900 * NUM_OF_18650_CELLS, 70},
      {3980 * NUM_OF_18650_CELLS, 80},
      {4080 * NUM_OF_18650_CELLS, 90},
      {4200 * NUM_OF_18650_CELLS, 100}};

  if (voltage_mV <= lookup_soc[0][0])
  {
    return 0;
  }
  if (voltage_mV >= lookup_soc[SOC_LOOKUP_SIZE - 1][0])
  {
    return 100;
  }

  for (int i = 0; i < SOC_LOOKUP_SIZE; i++)
  {
    if (voltage_mV > lookup_soc[i][0] && voltage_mV <= lookup_soc[i + 1][0])
    {
      int x0 = lookup_soc[i][0];
      int x1 = lookup_soc[i + 1][0];

      int y0 = lookup_soc[i][1];
      int y1 = lookup_soc[i + 1][1];

      return y0 + (((y1 - y0) * (voltage_mV - x0)) / (x1 - x0));
    }
  }
  return -1;
}

/**
* @brief gets value from adc input 
* and scales it to true valeus
* @returns battery pack voltage in mV 
*/
static int get_battery_voltage_mV(void){
  // [ ] implement adc read and calibration
}

int get_soc(void){
  return get_soc_from_voltage(get_battery_voltage_mV());
}