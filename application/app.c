/*
 * app.c
 *
 *  Created on: Nov 12, 2025
 *      Author: pablo
 */

/*
 * Includes
 */

#include "app.h"

/*
 * Macros
 */

#define APP_MESSAGES_MAX_QUEUE_LEN			10

/*
 * Callbacks
 */


/*
 * Privates
 */


void _app_task(void *pvParams){
	app_interface_data_t InterfaceData;
	app_t *App = (app_t*)pvParams;

	board_led_rgb(0, 50, 0);

	App->u32nextPacketID = 0;
	board_get_unique_ID(App->u32UniqueID);
	// Initialize Radio
	radio_init(&App->Radio);

	while(1){
		if (xQueueReceive(App->Queue, &InterfaceData, portMAX_DELAY) == pdPASS){
//			_app_btns_transmit(App, &InterfaceData, App->u32nextPacketID);
//			App->u32nextPacketID++;
		}
	}
}


/*
 * Publics
 */

void app_init(app_t *App){
	board_init();

	// Create the Queue will receive the buttons update
	App->Queue = xQueueCreate(APP_MESSAGES_MAX_QUEUE_LEN, sizeof(app_interface_data_t));

	xTaskCreate(_app_task, "Application", 128, (void*)App, BOARD_TASK_PRIO_LOWEST, &App->task);

	board_os_start();
}
