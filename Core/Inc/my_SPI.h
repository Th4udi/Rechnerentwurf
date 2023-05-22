/*
 * my_SPI.h
 *
 *  Created on: May 10, 2023
 *      Author: Basti
 */

#ifndef INC_MY_SPI_H_
#define INC_MY_SPI_H_

#define SPI_TIMEOUT_MS 1000
#define SPI_SIZE_BYTE 1
uint8_t send_and_receive_SPI(uint8_t register_adress);
#endif /* INC_MY_SPI_H_ */
