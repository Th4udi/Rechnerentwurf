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
#define I2C_REGISTERSIZE_BYTE 1
#define ACC_CONFIG_8G 0b00010000 //??? +-8g scale select
#define ACC_CONFIG_BW_20HZ 0b00000100 //??? 21.2 Hz BW DLPF


uint8_t send_and_receive_I2C(uint16_t, uint8_t);
uint8_t write_register_I2C(uint16_t device_adress, uint8_t register_adress, uint8_t setting);
float I2C_get_Temp_deg();
uint16_t I2C_get_Accel(char axis);
uint8_t INI_MPU9250A_Accelerometer();
void I2C_get_Frequenz();

#endif /* INC_MY_I2C_H_ */
