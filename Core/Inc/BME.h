/*
 * BME.h
 *
 *  Created on: Jun 2, 2026
 *      Author: windows
 */
#ifndef BME_H
#define BME_H

#include "stm32f1xx_hal.h"

void BME_Init(I2C_HandleTypeDef *hi2c);
int BME_Read(I2C_HandleTypeDef *hi2c);

#endif/* INC_BME_H_ */
