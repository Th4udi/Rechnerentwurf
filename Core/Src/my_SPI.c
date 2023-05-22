/*
 * my_SPI.c
 *
 *  Created on: May 10, 2023
 *      Author: Basti
 */

#include "main.h"
#include "my_SPI.h"
#include "my_UART.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart2;
extern SPI_HandleTypeDef hspi1;


/**
  * @brief Sends a SPI message with a register address and receives a response
  *
  * This function sends a SPI message with the specified register address and receives
  * a response. The function sets the chip select (CS) pin low.
  *
  * @param register_address The register address to send over SPI
  * @return The response received over SPI
  */
void send_and_receive_SPI(uint8_t register_adress){
	uint8_t spi_data;
	register_adress = register_adress | (1<<7);

	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, &register_adress, SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	HAL_SPI_Receive(&hspi1, &spi_data, SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_SET);
	HAL_UART_Transmit(&huart2, &spi_data, sizeof(spi_data), UART_TIMEOUT_MS);
}
