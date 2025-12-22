/*
 * board_g070kb.c
 *
 *  Created on: Nov 13, 2025
 *      Author: pablo
 */


/*
 * Includes
 */

#include "board.h"

#include <stm32g0xx.h>

#include "gpio.h"
#include "tim.h"
#include "spi.h"
#include "usart.h"
#include "crc.h"

#include <FreeRTOS.h>
#include <timers.h>
#include <task.h>
#include <semphr.h>
#include <queue.h>

/*
 * Macros
 */

#define _ADC_AVERAGE_SAMPLES		32
#define _ADC_BTN_IDX				0
#define _ADC_WHAM_IDX				1

#define _TIM_RED_CHANNEL			TIM_CHANNEL_1
#define _TIM_BLUE_CHANNEL			TIM_CHANNEL_3
#define _TIM_GREEN_CHANNEL			TIM_CHANNEL_4

/*
 * Private Structs
 */

typedef struct{
	//Freertos elements
	SemaphoreHandle_t fr_sem_spi2;

	uint8_t LedR;
	uint8_t LedG;
	uint8_t LedB;
}_board_t;

_board_t Board;

/*
 * Privates
 */

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin){
//	if (GPIO_Pin == CC_GDO0_Pin){
//		board_cc_gdo0_int();
//	}
//	if (GPIO_Pin == CC_GDO2_Pin){
//		board_cc_gdo2_int();
//	}
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin){
	if (GPIO_Pin == CC_GDO0_Pin){
		board_cc_gdo0_int();
	}
	if (GPIO_Pin == CC_GDO2_Pin){
		board_cc_gdo2_int();
	}
}

/*
 * Publics
 */

void board_init(){
	// Initialize hardware
	// no need, performed on main.c by STM32CubeMX

	// Create FreeRTOS objects
	Board.fr_sem_spi2 = xSemaphoreCreateMutex();
}

void board_get_unique_ID(uint32_t *ID){
	ID[0] = HAL_GetUIDw0();
	ID[1] = HAL_GetUIDw1();
	ID[2] = HAL_GetUIDw2();
}

void board_nop(){
	__NOP();
}

void board_delay_us(uint32_t us){
	uint32_t a;

	while (us > 0){
		if (us > 60000){
			a = 60000;
		}
		else{
			a = us;
		}
		__HAL_TIM_SET_COUNTER(&htim6, 0);
		HAL_TIM_Base_Start(&htim6);
		while (__HAL_TIM_GET_COUNTER(&htim6) < a);
		us -= a;
	}
}

void board_led_rgb(uint8_t R, uint8_t G, uint8_t B){
	uint32_t compareVal, ARR;

	if (R > 100){
		R = 100;
	}
	if (B > 100){
		B = 100;
	}
	if (G > 100){
		G = 100;
	}
	ARR = __HAL_TIM_GET_AUTORELOAD(&htim3);

	compareVal = R*ARR/100;
	__HAL_TIM_SET_COMPARE(&htim3, _TIM_RED_CHANNEL, compareVal);
	compareVal = G*ARR/100;
	__HAL_TIM_SET_COMPARE(&htim3, _TIM_GREEN_CHANNEL, compareVal);
	compareVal = B*ARR/100;
	__HAL_TIM_SET_COMPARE(&htim3, _TIM_BLUE_CHANNEL, compareVal);


	HAL_TIM_PWM_Start(&htim3, _TIM_RED_CHANNEL);
	HAL_TIM_PWM_Start(&htim3, _TIM_BLUE_CHANNEL);
	HAL_TIM_PWM_Start(&htim3, _TIM_GREEN_CHANNEL);

	Board.LedB = B;
	Board.LedG = G;
	Board.LedR = R;
}

void board_os_start(){
	// Start FreeRTOS
	vTaskStartScheduler();
}

void board_cc1101_ncs_write(bool value){
	if (value == false){
		xSemaphoreTake(Board.fr_sem_spi2, portMAX_DELAY);
	}
	HAL_GPIO_WritePin(CC_nCS_GPIO_Port, CC_nCS_Pin, value);
	if (value == true){
		xSemaphoreGive(Board.fr_sem_spi2);
	}
}

void board_spi_hc165_read(uint8_t *data, uint32_t len){
	HAL_SPI_Receive(&hspi2, data, len, 100);
}

void board_spi_cc1101_read(uint8_t *data, uint32_t len){
	HAL_SPI_Receive(&hspi2, data, len, 100);
}

void board_spi_cc1101_write(uint8_t *data, uint32_t len){
	HAL_SPI_Transmit(&hspi2, data, len, 100);
}

void board_spi_cc1101_write_read(uint8_t *send, uint8_t *receive, uint32_t len){
	HAL_SPI_TransmitReceive(&hspi2, send, receive, len, 100);
}

uint32_t board_crc32_calculate(uint8_t *data, uint32_t len){
	return HAL_CRC_Calculate(&hcrc, (uint32_t*)data, len);
}


// Callback
void __attribute__((weak)) board_cc_gdo0_int(){

}

void __attribute__((weak)) board_cc_gdo2_int(){

}
