/*
 * max31865.c
 *
 *  Created on: Aug 23, 2026
 *      Author: edwin
 */
#include "max31865.h"

/**
 * @brief initialize the IC
 * @param mode selects oneshot or continuous conversion mode
 * @param num_wire, 2-wire, 3-wire, 4-wire
 */
HAL_StatusTypeDef max31865_init(MAX31865_t dev,
		SPI_HandleTypeDef* hspi,
		GPIO_TypeDef *cs_port,
		uint8_t cs_pin,
		uint8_t type,
		uint8_t mode,
		uint8_t num_wire)
{

	if((dev != NULL) && (hspi != NULL)) {
		dev->hspi = hspi;
		dev->cs_port = cs_port;
		dev->cs_pin = cs_pin;
		dev->temp = 0.0;

		if(type == 1000) {
			dev->type = SENSOR_PT1000;
			dev->rref = 4300;
		} else if( type == 100) {
			dev->type = SENSOR_PT1000;
			dev->rref = 430;
		}

		uint8_t config_val = 0x00;

		/**
		 * BIT  | FUNCTION
		 * 7    | VBIAS
		 * 6    | conversion mode
		 * 5    | 1-shot
		 * 4    | 3-wire
		 * 3    | fault detection cycle control
		 * 2    | fault detection cycle control
		 * 1    | fault status clear1
		 * 0    | 50/60hz filter select
		 *  */

		switch(mode) {
			case ONE_SHOT:
				config_val |= (1 << BIAS_BIT);
				config_val |= (1 << ONE_SHOT_BIT);
				config_val |= (1 << FILTER_SELECT_BIT);
				break;

			case CONTINUOUS:
				config_val |= (1 << BIAS_BIT);
				config_val |= (1 << CONVERSION_MODE_BIT);
				config_val |= (1 << FILTER_SELECT_BIT);

				break;

			default:
				return HAL_ERROR;
		}

		// configure RTD wiring
		switch(num_wire){
			case TWO_FOUR_WIRE:
				config_val &= ~(1 << WIRE_COUNT_BIT);
				break;

			case THREE_WIRE:
				config_val |= (1 << WIRE_COUNT_BIT);
				break;

			default:
				return HAL_ERROR;
		}

		// commit to config register
		HAL_StatusTypeDef s = spi_send_byte(dev, dev->hspi, CONFIG_REG, config_val);
		return s;
	} else {
		return HAL_ERROR;
	}
}

// read and update temperature value
HAL_StatusTypeDef max31865_read_temperature(MAX31865_t dev) {
	if (dev == NULL) return HAL_ERROR;
	uint8_t raw_data[2] = {0};
	uint16_t data;
	HAL_StatusTypeDef s;

	s = spi_receive_bytes(dev, dev->hspi, RTD_MSB_REG, 2, raw_data);

	if(s == HAL_OK) {
		data =  ((uint16_t) raw_data[0] << 8 ) | (raw_data[1]);

		data = data >> 1;		// remove fault bit
		dev->r = data;

		float r_rtd = data *


	}

	return s;
}

// check fault register
HAL_StatusTypeDef max31865_check_fault(MAX31865_t dev, uint8_t reg) {
	uint8_t fault_status;
	HAL_StatusTypeDef status = spi_receive_byte(dev, dev->hspi, reg, &fault_status);
	dev->fault = fault_status;
	return status;
}

// send a single byte
HAL_StatusTypeDef spi_send_byte(MAX31865* dev, SPI_HandleTypeDef *hspi, uint8_t reg, uint8_t data) {
	HAL_StatusTypeDef status;
	uint8_t address = reg | 0x80; // bit 7 must be 1 for a write
	HAL_GPIO_WritePin(dev->cs_port,dev->cs_pin, GPIO_PIN_RESET);		// CS LOW
	status = HAL_SPI_Transmit(dev->hspi, &address, 1, HAL_SPI_TIMEOUT); // send address to write

	if(status == HAL_OK) {
		status = HAL_SPI_Transmit(dev->hspi, &data, 1, HAL_SPI_TIMEOUT); // send data
	}

	HAL_GPIO_WritePin(dev->cs_port,dev->cs_pin, GPIO_PIN_SET);			// CS HIGH

	return status;
}

// receive a single byte
HAL_StatusTypeDef spi_receive_byte(MAX31865* dev, SPI_HandleTypeDef *hspi, uint8_t reg, uint8_t* data) {
	HAL_StatusTypeDef status;
	uint8_t address = reg & (0x7F);

	HAL_GPIO_WritePin(dev->cs_port,dev->cs_pin, GPIO_PIN_RESET);
	status = HAL_SPI_Transmit(dev->hspi, &address, 1, HAL_SPI_TIMEOUT);

	if(status == HAL_OK) {
		status = HAL_SPI_Receive(dev->hspi, data, 1, HAL_SPI_TIMEOUT);
	}

	HAL_GPIO_WritePin(dev->cs_port,dev->cs_pin, GPIO_PIN_SET);
	return status;
}

// receive multiple bytes
HAL_StatusTypeDef spi_receive_bytes(MAX31865* dev, SPI_HandleTypeDef *hspi, uint8_t reg, uint16_t size, uint8_t* data) {
	HAL_StatusTypeDef status;
	uint8_t address = reg & ~(0x7F);

	HAL_GPIO_WritePin(dev->cs_port,dev->cs_pin, GPIO_PIN_RESET);
	status = HAL_SPI_Transmit(dev->hspi, &address, size, HAL_SPI_TIMEOUT);

	if(status == HAL_OK) {
		status = HAL_SPI_Receive(dev->hspi, data, size, HAL_SPI_TIMEOUT);
	}

	HAL_GPIO_WritePin(dev->cs_port,dev->cs_pin, GPIO_PIN_SET);
	return status;
}












































