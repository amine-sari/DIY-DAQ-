/*
 * acs712.h
 *
 *  Created on: May 18, 2026
 *      Author: amine
 */

#ifndef INC_ACS712_H_
#define INC_ACS712_H_

#include "main.h" // Needed for HAL_ADC types

// Function prototype
float ACS712_GetCurrentv(ADC_HandleTypeDef *hadc);
float ACS712_GetCurrent(ADC_HandleTypeDef *hadc);

#endif /* INC_ACS712_H_ */
