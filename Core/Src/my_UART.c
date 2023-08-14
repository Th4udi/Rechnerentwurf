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

void clear_RX_buffer(uint8_t *p_rx_buffer) {
	for (int i = 0; i < RX_BUFFER_SIZE; i++) {
		*(p_rx_buffer + i) = 0;
	}
}

void switch_UART_LED() {
	uint8_t rx_buffer[RX_BUFFER_SIZE];

	HAL_UART_Receive(&huart2, rx_buffer, RX_BUFFER_SIZE, UART_TIMEOUT_MS);
	if(rx_buffer[0] != '\0'){
		if (rx_buffer[0] == 'A' && rx_buffer[1] == 'T' && rx_buffer[2] == '+'
				&& rx_buffer[3] == 'L' && rx_buffer[4] == 'E'
				&& rx_buffer[5] == 'D') {
			if (rx_buffer[8] == 'e' && rx_buffer[9] == 'i'
					&& rx_buffer[10] == 'n') {
				switch (rx_buffer[6]) {
				case '1':
					HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
					break;
				case '2':
					HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
					break;
				case '3':
					HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET);
					break;
				case '4':
					HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_RESET);
					break;
				default:
					clear_RX_buffer(rx_buffer);	// RX enthält nicht 1...4 --> clear buffer
					HAL_UART_Transmit(&huart2, (uint8_t*) LED_NUMBER_RANGE, strlen(LED_NUMBER_RANGE), UART_TIMEOUT_MS);
					break;
				}
			} else if (rx_buffer[8] == 'a' && rx_buffer[9] == 'u'
					&& rx_buffer[10] && 's') {
				switch (rx_buffer[6]) {
				case '1':
					HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
					break;
				case '2':
					HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
					break;
				case '3':
					HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET);
					break;
				case '4':
					HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_SET);
					break;
				default:
					clear_RX_buffer(rx_buffer);	// RX enthält nicht 1...4 --> clear buffer
					HAL_UART_Transmit(&huart2, (uint8_t*) LED_NUMBER_RANGE,
							strlen(LED_NUMBER_RANGE), UART_TIMEOUT_MS);
					break;
				}
			} else {				// weder "ein" noch "aus" --> clear buffer
				clear_RX_buffer(rx_buffer);
				HAL_UART_Transmit(&huart2, (uint8_t*) MESSAGE_END, strlen(MESSAGE_END), UART_TIMEOUT_MS);
			}
		} else {				// RX beginnt nicht mit "AT+LED --> clear buffer
			clear_RX_buffer(rx_buffer);
			HAL_UART_Transmit(&huart2, (uint8_t*) MESSAGE_BEGIN, strlen(MESSAGE_BEGIN), UART_TIMEOUT_MS);
		}
	}
}

void show_Temp_deg_on_call(float Temp_deg){
	char tx_buffer[TX_BUFFER_SIZE];
	sprintf(tx_buffer, "Temperatur in Grad: %.2f\n", Temp_deg);
	HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
}

void show_Freq_on_call(float freq){
	char tx_buffer[TX_BUFFER_SIZE];
	sprintf(tx_buffer, "Frequenz in Hz: %.2f\n", freq);
	HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
}


