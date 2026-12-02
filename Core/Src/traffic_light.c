/*
 * traffic_light.c
 *
 *  Created on: Nov 7, 2026
 *      Author: Hoang
 */

#include "traffic_light.h"

void traffic_set(int lane, int color){
	switch (lane) {
		case 1:
	    	HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, (color >> 1) & 1);
		    HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, color & 1);
			break;

		case 2:
	    	HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, (color >> 1) & 1);
		    HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, color & 1);
			break;

		default:
			break;
	}
}

