/*
 * board.h
 *
 *  Created on: Nov 13, 2025
 *      Author: pablo
 */


/*
 * Includes
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Macros
 */

#define GREEN1_IDX			1
#define GREEN1_POS			0
#define RED1_IDX			1
#define RED1_POS			1
#define YELLOW1_IDX			1
#define YELLOW1_POS			2
#define BLUE1_IDX			1
#define BLUE1_POS			3
#define ORANGE1_IDX			1
#define ORANGE1_POS			4

#define GREEN2_IDX			1
#define GREEN2_POS			5
#define RED2_IDX			1
#define RED2_POS			6
#define YELLOW2_IDX			1
#define YELLOW2_POS			7
#define BLUE2_IDX			0
#define BLUE2_POS			0
#define ORANGE2_IDX			0
#define ORANGE2_POS			1

#define BT_UP				0
#define BT_DOWN				1
#define BT_RIGHT			2
#define BT_LEFT				3
#define BT_MODE				4
#define BT_START			5
#define BT_SELECT			6
#define BT_QTD				7

#define BOARD_TASK_PRIO_LOWEST		1
#define BOARD_TASK_PRIO_LOWER		2
#define BOARD_TASK_PRIO_LOW			3
#define BOARD_TASK_PRIO_MID			4
#define BOARD_TASK_PRIO_HIGH		5
#define BOARD_TASK_PRIO_HIGHER		6
#define BOARD_TASK_PRIO_HIGHEST		7

/*
 * Enumerates
 */

/*
 * Publics
 */

void board_init();

void board_get_unique_ID(uint32_t *ID);

void board_nop();

void board_delay_us(uint32_t us);

void board_led_wrk(bool value);

void board_os_start();

bool board_strum_up_read();

bool board_strum_down_read();

void board_hc165_ld_write(bool value);

void board_hc165_ncs_write(bool value);

void board_cc1101_ncs_write(bool value);

void board_spi_hc165_read(uint8_t *data, uint32_t len);

void board_spi_cc1101_read(uint8_t *data, uint32_t len);

void board_spi_cc1101_write(uint8_t *data, uint32_t len);

void board_spi_cc1101_write_read(uint8_t *send, uint8_t *receive, uint32_t len);

uint32_t board_adc_wham_read();

uint16_t board_adc_btn_read();

void board_lis3_i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t len);

void board_lis3_i2c_write(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t len);

uint32_t board_crc32_calculate(uint8_t *data, uint32_t len);
