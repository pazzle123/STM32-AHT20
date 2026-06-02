/*
 * AHT.c
 *
 *  Created on: Jun 1, 2026
 *      Author: yaros
 */
#include "AHT.h"
#include <string.h>
#include <stdint.h>
#include "main.h"

extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart1;

#define addres 0x38


void AH_Init(){

	uint8_t status;
	HAL_I2C_Master_Transmit(&hi2c1, addres << 1 , 0, 0, 100);
	HAL_I2C_Master_Receive(&hi2c1, addres << 1 | 1, &status, 1, 100);

	if( (status & 0x18) != 0x18){
	  HAL_UART_Transmit(&huart1, (uint8_t*)("Done\n\r"), 6, 100);
	 }

	HAL_Delay(10);
}

//отправка команды начала измерений
void AHT_CMD_Transmit(){
	  uint8_t cmd[3] = {0xAC, 0x33, 0x00};
	  HAL_I2C_Master_Transmit(&hi2c1, addres << 1, cmd, 3, 100);
	  HAL_Delay(80);
	  uint8_t status;
	  status = 0xFF;

	  while((status & (1<<7))!=0){
		  HAL_UART_Transmit(&huart1, (uint8_t*)("Wait\n\r"), 6, 100);
		  HAL_I2C_Master_Receive(&hi2c1, addres << 1 | 1, &status, 1, 100);
		  HAL_Delay(80);
	  }

	  HAL_Delay(10);
}

void AHT_Data_print(uint8_t* data){
	 HAL_I2C_Master_Receive(&hi2c1, addres << 1 | 1, data, 6, 100);
	 HAL_Delay(10);
	 char buffer[100];
	 sprintf(buffer, "0x%02X 0x%02X  0x%02X 0x%02X 0x%02X 0x%02X\r\n", data[0],data[1], data[2],data[3], data[4],data[5]);
	 HAL_UART_Transmit(&huart1, buffer, strlen(buffer), 100);
}
void AHT_Read_V(uint8_t* data, float* v_itog){
	uint32_t v = (data[1]<<12)|(data[2]<<4)|(data[3]>>4);
	*v_itog = (v/1048576.0f)*100.0;
	char hum_buffer[50];
	sprintf(hum_buffer, "Humidity: %.1f %%\r\n", *v_itog);
	HAL_UART_Transmit(&huart1, hum_buffer, strlen(hum_buffer), 100);
}
void AHT_Read_T(uint8_t* data,float* t_itog){
	uint32_t t = ((data[3] & 0x0F)<< 16)|(data[4]<<8)|(data[5]);
	*t_itog = (t/1048576.0f)*200-50;
	char t_buffer[50];
	sprintf(t_buffer, "Tempurate: %.1f *C\r\n", *t_itog);
	HAL_UART_Transmit(&huart1, t_buffer, strlen(t_buffer), 100);
}

