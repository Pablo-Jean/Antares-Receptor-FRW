/*
 * radio.h
 *
 *  Created on: Nov 16, 2025
 *      Author: pablo
 */

#ifndef RADIO_H_
#define RADIO_H_

/*
 * Includes
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include <FreeRTOS.h>
#include <semphr.h>
#include <task.h>
#include <queue.h>

#include "board.h"

#include "cc1101.h"
#include "interface.h"

/*
 * macros
 */


/*
 * Enumerates
 */

typedef enum{
		RADIO_NONE,
		RADIO_IDLE,
		RADIO_SENDING,
		RADIO_RECEIVING
}radio_state_e;

/*
 * Structs
 */

typedef struct{
	uint8_t *buffer;
	uint32_t size;
}radio_packet_t;

typedef struct{
	TaskHandle_t Task;
	QueueHandle_t Queue;

	cc1101_t cc1101;
	radio_state_e e;
}radio_t;

/*
 * Publics
 */

void radio_init(radio_t *Radio);

void radio_send(radio_t *Radio, uint8_t *data, uint32_t len);

// Callback

void radio_received(radio_t *Radio, uint8_t *data, uint32_t len);

#endif /* RADIO_H_ */
