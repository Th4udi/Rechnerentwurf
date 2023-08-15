/*
 * clear_RX_buffer.c
 *
 *  Created on: May 3, 2023
 *      Author: Basti
 */
#include "main.h"
#include "my_UART.h"
#include "my_SPI.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart2;

/*
 * Format the output string "Temperatur in Grad: xx.xx"
 * print temperature string via UART
 * @param temperature value
 */
void show_Temp_deg_on_call(float Temp_deg){
	char tx_buffer[TX_BUFFER_SIZE];
	sprintf(tx_buffer, "Temperatur in Grad: %.2f\n", Temp_deg);
	HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
}

/*
 * Format the output string "Frequenz in Hz: xx.xx"
 * print frequency string via UART
 * @param frequency value
 */
void show_Freq_on_call(float freq){
	char tx_buffer[TX_BUFFER_SIZE];
	sprintf(tx_buffer, "Frequenz in Hz: %.2f\n", freq);
	HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
}


