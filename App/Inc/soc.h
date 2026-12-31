/**
* @file           : soc.h
* @brief          : header file for reading state of charge of the battery
*/

#ifndef __SOC_H__
#define __SOC_H__

/** 
* @brief gets state of charge of the battery pack 
* @returns state of charge value from [0..100]
*/
int get_soc(void);


#endif