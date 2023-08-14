/*
 * clear_RX_buffer.h
 *
 *  Created on: May 3, 2023
 *      Author: Basti
 */

#ifndef INC_MY_UART_H_
#define INC_MY_UART_H_
#define UART_TIMEOUT_MS 0
#define UART_TX_TIMEOUT_MS 10

#define RX_BUFFER_SIZE 1
#define COMMAND_LENGTH 3
#define TX_BUFFER_SIZE 50

#define LED_NUMBER_RANGE "LED number is out of range!"
#define	MESSAGE_BEGIN  "message begin is not 'AT+LED'"
#define	MESSAGE_END "message end is not 'ein' or 'aus'"
#define MESSAGE_DUMMY "AT+LEDx ein"
#define GET_TEMP_COMMAND "AT+GETTEMP"
#define SWITCH_LED_COMMAND "AT+LED"
#define GETFREQU "AT+GETFREQU"


void clear_RX_buffer(uint8_t *p_rx_buffer);
void switch_UART_LED();
void show_Temp_deg_on_call(float Temp_deg);
void show_Freq_on_call(float freq);

#endif /* INC_MY_UART_H_ */
