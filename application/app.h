/*
 * app.h
 *
 *  Created on: Nov 13, 2025
 *      Author: pablo
 */

#ifndef APP_H_
#define APP_H_

/*
 * Includes
 */


#include "board.h"

#include "interface.h"
#include "radio.h"


/*
 * Enumerates
 */


/*
 * Structs
 */

typedef struct{
	interface_btns_t Btns;
	uint8_t u8WhamBar;
}app_interface_data_t;

typedef struct{
	uint32_t Address[3];
	uint32_t u32PacketID;
	interface_btns_t BtnData;
	uint8_t wham;
	uint32_t crc32;
}app_data_packet_t;

typedef struct{
	TaskHandle_t task;
	QueueHandle_t Queue;

	radio_t Radio;
	uint32_t u32UniqueID[3];
	uint32_t u32nextPacketID;
}app_t;


/*
 * Publics
 */

void app_init(app_t *App);

#endif /* APP_H_ */
