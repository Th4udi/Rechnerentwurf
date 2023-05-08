/*
 * clear_RX_buffer.h
 *
 *  Created on: May 3, 2023
 *      Author: Basti
 */

#ifndef INC_MY_UART_H_
#define INC_MY_UART_H_
#define TIMEOUT_MS 1000

#define LED_NUMBER_RANGE "LED number is out of range!"
#define	MESSAGE_BEGIN  "message begin is not 'AT+LED'"
#define	MESSAGE_END "message end is not 'ein' or 'aus'"
#define MESSAGE_DUMMY "AT+LEDx ein"


void clear_RX_buffer(uint8_t *p_rx_buffer);
void switch_UART_LED();

#endif /* INC_MY_UART_H_ */
