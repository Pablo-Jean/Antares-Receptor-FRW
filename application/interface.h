/*
 * interface.h
 *
 *  Created on: Nov 12, 2025
 *      Author: pablo
 */

#ifndef INTERFACE_H_
#define INTERFACE_H_

/*
 * Includes
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <FreeRTOS.h>
#include <task.h>
#include <semphr.h>
#include <timers.h>

#include "board.h"

/*
 * Macros
 */


/*
 * Enumerates
 */


/*
 * Structs
 */

typedef union{
	struct{
		bool start		:1;
		bool select		:1;
		bool up			:1;
		bool down		:1;
		bool left		:1;
		bool right		:1;
		bool green		:1;
		bool red		:1;
		bool yellow		:1;
		bool blue		:1;
		bool orange		:1;
	};
	uint16_t _raw;
}interface_btns_t;

typedef struct{
	TaskHandle_t task;
	TimerHandle_t tim_Btns;
	TimerHandle_t tim_Accel;
	SemaphoreHandle_t sem_changed;

	interface_btns_t new;
	interface_btns_t actual;
	bool bSelectFromBTN;
	bool bSelectFromAccel;
	bool bDownFromAxis;
	bool bDownFromStrum;
	bool bUpFromAxis;
	bool bUpFromStrum;

	uint16_t u16wham;
	uint16_t u16btns;

	void *callbackHandle;
}interface_t;

/*
 * Publics
 */

void interface_init(interface_t *interface, void *callbackHandle);

void interface_refresh_callback(void *callbackHandle, interface_t *interface, interface_btns_t *btns, uint16_t whammy);

#endif /* INTERFACE_H_ */
