/*
 * my_SPI.c
 *
 *  Created on: May 10, 2023
 *      Author: Basti
 */

#include "main.h"
#include "my_SPI.h"
#include "my_UART.h"
#include <string.h>
#include <stdio.h>
#include "arm_math.h"
#include "arm_const_structs.h"
#include "cmsis_os.h"
#include "my_i2c.h"

extern UART_HandleTypeDef huart2;
extern SPI_HandleTypeDef hspi1;
extern arm_rfft_fast_instance_f32 fft_Handler;


/**
  * @brief Sends a SPI message with a register address and receives a response
  * This function sends a SPI message with the specified register address and receives
  * a response. The function sets the chip select (CS) pin low.
  * @param register_address The register address to send over SPI
  * @return The response received over SPI
  */
uint8_t send_and_receive_SPI(uint8_t register_adress){
	uint8_t spi_data;

	register_adress = register_adress | (1<<7);

	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, &register_adress, SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	HAL_SPI_Receive(&hspi1, &spi_data, SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_SET);
	return spi_data;
}

/*
 * read temperature register values and calculate temperature in degC
 * @return temperature in degC
 */
float SPI_get_Temp_deg(){
	static uint8_t temp_deg_H;
	static uint8_t temp_deg_L;
	uint16_t temp;
	float temp_deg;

	temp_deg_H = send_and_receive_SPI(TEMP_OUT_H);
	temp_deg_L = send_and_receive_SPI(TEMP_OUT_L);

	temp = (temp_deg_H << 8) | temp_deg_L;
	temp_deg = ((temp - ROOM_TEMP_OFFSET) / TEMP_SENSETIVITY) + ROOM_TEMP_OFFSET;

	return temp_deg;
}

/*
 * MPU9250 accelerometer ini
 * +- 8g, low pass filter 20Hz bandwidth
 * @return 1 - ini ok; 0 - ini failed
 */
void INI_SPI_MPU9250A_Accelerometer(){
	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_RESET);
	uint8_t register_adress = ACCEL_CONFIG & ~(1<<7);
	HAL_SPI_Transmit(&hspi1, &register_adress, SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	register_adress = ACC_CONFIG_8G;
	HAL_SPI_Transmit(&hspi1, &register_adress , SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	register_adress = ACC_CONFIG_BW_20HZ;
	HAL_SPI_Transmit(&hspi1, &register_adress, SPI_SIZE_BYTE, SPI_TIMEOUT_MS);
	HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_SET);
}

/*
 * read accelerometer value from selected axis
 * @param axis X , Y , Z
 * @return accelerometer value
 */
int16_t SPI_get_Accel(char axis){
	static int8_t accel_H;
	static int8_t accel_L;
	int16_t accel;

	if(axis == 'X'){
		accel_H = send_and_receive_SPI(ACCEL_XOUT_H);
		accel_L = send_and_receive_SPI(ACCEL_XOUT_L);

	}
	else if(axis == 'Y'){
		accel_H = send_and_receive_SPI(ACCEL_YOUT_H);
		accel_L = send_and_receive_SPI(ACCEL_YOUT_L);
	}
	else if(axis == 'Z'){
		accel_H = send_and_receive_SPI(ACCEL_ZOUT_H);
		accel_L = send_and_receive_SPI(ACCEL_ZOUT_L);
	}
	accel = (accel_H << 8) | accel_L;
	return accel;
}

/*
 * calculate dominant frequency
 * read X, Y, Z accelerometer values 512 times
 * calculate average of the 3 axis
 * do FFT (real, float32)
 * search for most significant frequency component
 * @return dominant frequency in Hz
 */
float SPI_get_Freq(){
	TickType_t xLastWakeTime;
	const TickType_t xFrequency = pdMS_TO_TICKS(SAMPLETIME_MS);
	long Acc_x[NUMBOFSAMPLES];
	long Acc_y[NUMBOFSAMPLES];
	long Acc_z[NUMBOFSAMPLES];
	float32_t Acc_in[NUMBOFSAMPLES];
	float32_t Acc_out[NUMBOFSAMPLES];

	xLastWakeTime = xTaskGetTickCount();

	  for(int i = 0; i < NUMBOFSAMPLES; i++){
		  Acc_x[i] = SPI_get_Accel('X');
		  Acc_y[i] = SPI_get_Accel('Y');
		  Acc_z[i] = SPI_get_Accel('Z');
		  Acc_in[i] = (Acc_x[i]+Acc_y[i]+Acc_z[i])/3;
		  vTaskDelayUntil(&xLastWakeTime, xFrequency);
	  }

	  arm_rfft_fast_f32(&fft_Handler, Acc_in, Acc_out, 0);

	  float peakVal = 0;
	  float peakFreqHz;
	  uint16_t freqIndex = 0;

	  for(int i = 0; i < NUMBOFSAMPLES; i += 2){
		  float curVal = sqrtf(Acc_out[i]*Acc_out[i] + Acc_out[i+1]*Acc_out[i+1]);
		  if (curVal > peakVal && i != 0){
			  peakVal = curVal;
			  peakFreqHz = (freqIndex * (1000/SAMPLETIME_MS)/((float) NUMBOFSAMPLES));
		  }
		  freqIndex++;
	  }
	  return peakFreqHz;
}

