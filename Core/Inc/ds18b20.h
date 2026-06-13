/*
 * ds18b20.h
 *
 *  Created on: May 18, 2026
 *      Author: amine
 */

#ifndef INC_DS18B20_H_
#define INC_DS18B20_H_

#include "stm32f1xx_hal.h" // Change this if using F4, L4, etc.

// Configuration: Change these to match your setup
#define DS18B20_PORT GPIOB
#define DS18B20_PIN  GPIO_PIN_0

// Function Prototypes
void DS18B20_Init(TIM_HandleTypeDef *htim);
float DS18B20_GetTemp(void);

#endif /* INC_DS18B20_H_ */
