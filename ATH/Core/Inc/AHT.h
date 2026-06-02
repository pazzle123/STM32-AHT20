/*
 * AHT.h
 *
 *  Created on: Jun 1, 2026
 *      Author: yaros
 */

#ifndef INC_AHT_H_
#define INC_AHT_H_

#include <stdint.h>

typedef struct{
	float him;  //влажность
	float t;	//тумпература
} AHT_Handle;

void AH_Init();
void AHT_CMD_Transmit();
void AHT_Data_print(uint8_t* data);
void AHT_Read_V(uint8_t* data, float* v_tog);
void AHT_Read_T(uint8_t* data,float* t_itog);

#endif /* INC_AHT_H_ */
