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
#include "adc.h"
#include "i2c.h"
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

/*
 * Private Structs
 */

typedef struct{
	//Freertos elements
	SemaphoreHandle_t fr_sem_spi2;

	uint16_t u16_adc[_ADC_AVERAGE_SAMPLES][2];
	uint16_t u16_btn_ctrls;
	uint16_t u16_wham;
}_board_t;

_board_t Board;

/*
 * Privates
 */

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc){
	uint32_t i;
	uint32_t sum[2];

	sum[0] = 0;
	sum[1] = 0;
	for (i=0 ; i<_ADC_AVERAGE_SAMPLES ; i++){
		sum[0] += Board.u16_adc[i][0];
		sum[1] += Board.u16_adc[i][1];
	}
	Board.u16_btn_ctrls = sum[_ADC_BTN_IDX]/_ADC_AVERAGE_SAMPLES;
	Board.u16_wham = sum[_ADC_WHAM_IDX]/_ADC_AVERAGE_SAMPLES;
}


/*
 * Publics
 */

void board_init(){
	// Initialize hardware
	// no need, performed on main.c by STM32CubeMX

	// Create FreeRTOS objects
	Board.fr_sem_spi2 = xSemaphoreCreateMutex();

	// Start ADC
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)Board.u16_adc, _ADC_AVERAGE_SAMPLES*2);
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

void board_led_wrk(bool value){
	HAL_GPIO_WritePin(LED_WRK_GPIO_Port, LED_WRK_Pin, value);
}

void board_os_start(){
	// Start FreeRTOS
	vTaskStartScheduler();
}

bool board_strum_up_read(){
	return (bool)(HAL_GPIO_ReadPin(BTN_STRUM_UP_GPIO_Port, BTN_STRUM_UP_Pin) == GPIO_PIN_RESET);
}

bool board_strum_down_read(){
	return (bool)(HAL_GPIO_ReadPin(BTN_STRUM_DOWN_GPIO_Port, BTN_STRUM_DOWN_Pin) == GPIO_PIN_RESET);
}

void board_hc165_ld_write(bool value){
	HAL_GPIO_WritePin(HC_nLD_GPIO_Port, HC_nLD_Pin, value);
}

void board_hc165_ncs_write(bool value){
	if (value == false){
		xSemaphoreTake(Board.fr_sem_spi2, portMAX_DELAY);
	}
	HAL_GPIO_WritePin(HC_nCS_GPIO_Port, HC_nCS_Pin, value);
	if (value == true){
		xSemaphoreGive(Board.fr_sem_spi2);
	}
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

uint32_t board_adc_wham_read(){
	return (uint32_t)Board.u16_wham;
}

uint16_t board_adc_btn_read(){
	return Board.u16_btn_ctrls;
}

void board_lis3_i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t len){
	HAL_I2C_Mem_Read(&hi2c2, addr, reg, I2C_MEMADD_SIZE_8BIT, data, len, 100);
}

void board_lis3_i2c_write(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t len){
	HAL_I2C_Mem_Write(&hi2c2, addr, reg, I2C_MEMADD_SIZE_8BIT, data, len, 100);
}

uint32_t board_crc32_calculate(uint8_t *data, uint32_t len){
	return HAL_CRC_Calculate(&hcrc, (uint32_t*)data, len);
}
