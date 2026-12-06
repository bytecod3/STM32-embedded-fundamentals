/*
 * debug.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Edwin
 */

#ifndef MAX31865_DEBUG_H_
#define MAX31865_DEBUG_H_

// replace with the STM family
#include "stm32f4xx_hal.h"
#include <stdint.h>

#define DEBUG_BUFFER_SIZE 200

void debug_printf(UART_HandleTypeDef* huart, const char* fmt, ...);


#endif /* MAX31865_DEBUG_H_ */
