/*
 * clear_RX_buffer.c
 *
 *  Created on: May 3, 2023
 *      Author: Basti
 */
#include "main.h"

void clear_RX_buffer(uint8_t *p_rx_buffer) {
	for (int i = 0; i < RX_BUFFER_SIZE; i++) {
		*(p_rx_buffer + i) = 0;
	}
}
