/*
 * my_i2c.h
 *
 *  Created on: Jun 12, 2023
 *      Author: Basti
 */

#ifndef INC_MY_I2C_H_
#define INC_MY_I2C_H_

#include <stdint.h>
#define MPU9250A_ADRESS  0b1101000
#define I2C_TIMEOUT_MS 100
#define I2C_DATASIZE_BYTE 1


uint8_t send_and_receive_I2C(uint16_t, uint8_t);
float I2C_get_Temp_deg();

#endif /* INC_MY_I2C_H_ */
