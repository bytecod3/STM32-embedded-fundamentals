/*
 * debug.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Edwin
 */

#include "debug.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

void debug_printf(UART_HandleTypeDef* huart, const char* fmt, ...) {
	char buffer[DEBUG_BUFFER_SIZE];
	va_list args;
	va_start(args, fmt);

	int len = vsnprintf(buffer, sizeof(buffer), fmt, args);
	va_end(args);

	if(len < 0) return;

	if(len >= DEBUG_BUFFER_SIZE) {
		len = DEBUG_BUFFER_SIZE - 1;
	}

	HAL_UART_Transmit(huart, (uint8_t*)buffer, (uint16_t) len, HAL_MAX_DELAY);

}

