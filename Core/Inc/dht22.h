/*
 * dht22.h
 *
 *  Created on: May 18, 2026
 *      Author: amine
 */

#ifndef INC_DHT22_H_
#define INC_DHT22_H_

#include "stm32f1xx_hal.h"

#define DHT22_PORT  GPIOB
#define DHT22_PIN   GPIO_PIN_9

void DHT22_Init(TIM_HandleTypeDef *htim);
float DHT22_GetHumidity(void);

#endif /* INC_DHT22_H_ */
