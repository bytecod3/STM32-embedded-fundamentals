/*
 * max31865.h
 *
 *  Created on: Aug 23, 2026
 *      Author: edwin
 */

#ifndef MAX31865_MAX31865_H_
#define MAX31865_MAX31865_H_

#include "stm32f4xx.h"

extern SPI_HandleTypeDef hspi1;

////////////////// register addresses
#define CONFIG_REG 								(0x00)
#define RTD_MSB_REG								(0x01)
#define RTD_LSB_REG								(0x02)
#define HIGH_FAULT_THRESHOLD_MSB_REG			(0x03)
#define HIGH_FAULD_THRESHOLD_LSB_REG			(0x04)
#define LOW_FAULT_THRESHOLD_MSB_REG				(0x05)
#define LOW_FAULT_THRESHOLD_LSB_REG				(0x06)
#define FAULT_STATUS_REG						(0x07)
#define HAL_SPI_TIMEOUT							(1000)

////////////////// settings
#define PRECISION_MODE							(1)

#define BIAS_BIT								(7)		// 1 enables bias, 0 turn it off
#define CONVERSION_MODE_BIT   					(6)		// 1 sets automatic conversion, 0 sets Normally off
#define ONE_SHOT_BIT							(5)		// if Normally Off, write 1 to start conversion
#define WIRE_COUNT_BIT							(4)		// set 1 for 3-wire, 0 for 2-wire and 4-wire
#define FAULT_DETECT_BIT_1						(3)		//
#define FAULT_DETECT_BIT_0						(2)		//
#define FAULT_STATUS_CLEAR_BIT 					(1)
#define FILTER_SELECT_BIT						(0)		// set 1 for 50Hz, 0 for 60Hz

#define SENSOR_PT1000 1
#define SENSOR_PT100 0

// temperature lookup table
typedef struct {
	float resistance;
	float temperature;
} RTD_Lookup_t;

extern const RTD_Lookup_t pt100_table[];

#define PT100_TABLE_SIZE (sizeof(pt100_table) / sizeof(pt100_table[0]))

enum conversion_mode {
	ONE_SHOT = 0,
	CONTINUOUS = 1
};

enum wire_count {
	TWO_FOUR_WIRE = 0,
	THREE_WIRE = 1
};

// sensor device
typedef struct{
	SPI_HandleTypeDef *hspi;
	GPIO_TypeDef* cs_port;
	uint8_t cs_pin;
	uint8_t temp_raw[2];
	uint8_t fault;
	uint8_t type;
	uint16_t rref;
	uint16_t raw;
	float temp;
} MAX31865;

typedef MAX31865* MAX31865_t;

////////////////// function declarations
HAL_StatusTypeDef max31865_init(MAX31865_t dev, SPI_HandleTypeDef* hspi, GPIO_TypeDef *CS_port,  uint8_t cs_pin, uint8_t type, uint8_t mode, uint8_t num_wire);
HAL_StatusTypeDef max31865_read_temperature(MAX31865_t dev);
HAL_StatusTypeDef max31865_check_fault(MAX31865_t dev, uint8_t reg);

float linear_interpolation(uint16_t val);

////////////////// communication functions
HAL_StatusTypeDef spi_send_byte(MAX31865* dev, SPI_HandleTypeDef *hspi, uint8_t reg, uint8_t data);
HAL_StatusTypeDef spi_receive_byte(MAX31865* dev, SPI_HandleTypeDef *hspi, uint8_t reg, uint8_t* data);
HAL_StatusTypeDef spi_receive_bytes(MAX31865* dev, SPI_HandleTypeDef *hspi, uint8_t reg, uint16_t size, uint8_t* data);


#endif /* MAX31865_MAX31865_H_ */
