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
#define TEMP_SENSETIVITY 333.87
#define ROOM_TEMP_OFFSET 21

uint8_t send_and_receive_SPI(uint8_t register_adress);
float SPI_get_Temp_deg();
int16_t SPI_get_Accel(char axis);
float SPI_get_Freq();
void INI_SPI_MPU9250A_Accelerometer();
#endif /* INC_MY_SPI_H_ */
