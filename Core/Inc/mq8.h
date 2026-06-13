/*
 * mq8.h
 *
 *  Created on: May 18, 2026
 *      Author: amine
 */

#ifndef INC_MQ8_H_
#define INC_MQ8_H_

#include "main.h" // Needed for HAL_ADC types

// Function prototype
float MQ8_GetPPM(ADC_HandleTypeDef *hadc);

#endif /* INC_MQ8_H_ */
