/*
 * my_i2c.c
 *
 *  Created on: Jun 12, 2023
 *      Author: Basti
 */
#include "my_i2c.h"
#include "my_SPI.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c2;

/*
 * receive data via I2C
 * send device adress and register adress --> receive register data
 *
 * @param device adress
 * @param register adress
 * @return register data
 */

uint8_t send_and_receive_I2C(uint16_t device_adress, uint8_t register_adress){
	uint8_t i2c_data;
	device_adress = device_adress << 1;

	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_RESET);
	uint8_t HAL_status = HAL_I2C_Master_Transmit(&hi2c2, device_adress, &register_adress, I2C_DATASIZE_BYTE, I2C_TIMEOUT_MS);
	if(HAL_status == HAL_OK){
		if(HAL_I2C_Master_Receive(&hi2c2, device_adress, &i2c_data, I2C_DATASIZE_BYTE , I2C_TIMEOUT_MS) == HAL_OK){
			return i2c_data;
		}
		return HAL_ERROR;
	}
	return HAL_ERROR;
}

uint8_t write_register_I2C(uint16_t device_adress, uint8_t register_adress, uint8_t setting){
	uint8_t i2c_data;
	device_adress = device_adress << 1;

	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_RESET);
	uint8_t HAL_status = HAL_I2C_Master_Transmit(&hi2c2, device_adress, &register_adress, I2C_DATASIZE_BYTE, I2C_TIMEOUT_MS);
	if(HAL_status == HAL_OK){
		if(HAL_I2C_Mem_Write(&hi2c2, device_adress, register_adress, I2C_REGISTERSIZE_BYTE, &setting, I2C_DATASIZE_BYTE, I2C_TIMEOUT_MS) == HAL_OK){
			if(HAL_I2C_Mem_Read(&hi2c2, device_adress, register_adress, I2C_REGISTERSIZE_BYTE, &i2c_data, I2C_DATASIZE_BYTE, I2C_TIMEOUT_MS) == HAL_OK){
				if(i2c_data == setting){
					return HAL_OK;
				}
			}
		}
	}
	return HAL_ERROR;
}

uint8_t INI_MPU9250A_Accelerometer(){
	if(write_register_I2C(MPU9250A_ADRESS, ACCEL_CONFIG, ACC_CONFIG_8G) == 0){
		if(write_register_I2C(MPU9250A_ADRESS, ACCEL_CONFIG, ACC_CONFIG_BW_20HZ) == 0){
			return 1;
		}
	}
	return 0;
}


uint16_t I2C_get_Accel(char axis){
	static uint8_t accel_H;
	static uint8_t accel_L;
	uint16_t accel;

	if(axis == 'X'){
		accel_H = send_and_receive_I2C(MPU9250A_ADRESS,ACCEL_XOUT_H);
		accel_L = send_and_receive_I2C(MPU9250A_ADRESS,ACCEL_XOUT_L);

	}
	else if(axis == 'Y'){
		accel_H = send_and_receive_I2C(MPU9250A_ADRESS,ACCEL_YOUT_H);
		accel_L = send_and_receive_I2C(MPU9250A_ADRESS,ACCEL_YOUT_L);
	}
	else if(axis == 'Z'){
		accel_H = send_and_receive_I2C(MPU9250A_ADRESS,ACCEL_ZOUT_H);
		accel_L = send_and_receive_I2C(MPU9250A_ADRESS,ACCEL_ZOUT_L);
	}
	accel = (accel_H << 8) | accel_L;
	return accel;
}

void I2C_get_Frequenz(){



}


float I2C_get_Temp_deg(){
	static uint8_t temp_deg_H;
	static uint8_t temp_deg_L;
	uint16_t temp;
	float temp_deg;

	temp_deg_H = send_and_receive_I2C(MPU9250A_ADRESS,TEMP_OUT_H);
	temp_deg_L = send_and_receive_I2C(MPU9250A_ADRESS,TEMP_OUT_L);

	temp = (temp_deg_H << 8) | temp_deg_L;
	temp_deg = ((temp - ROOM_TEMP_OFFSET) / TEMP_SENSETIVITY) + ROOM_TEMP_OFFSET;

	return temp_deg;
}

