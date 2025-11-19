/*
 * radio.c
 *
 *  Created on: Nov 16, 2025
 *      Author: pablo
 */

/*
 * Includes
 */
#include "radio.h"

/*
 * Macros
 */

#define RADIO_MAX_QUEUE_MESSAGES			10

/*
 * Callbacks
 */

SemaphoreHandle_t _gdo2_semaphore = NULL;

void board_cc_gdo2_int(){
	BaseType_t pxHigherPriorityTaskWoken;

	if (_gdo2_semaphore != NULL){
		xSemaphoreGiveFromISR(_gdo2_semaphore, &pxHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
	}
}

/*
 * Privates
 */

void __cc1101_cs_control(bool state){
	board_cc1101_ncs_write(state);
}

int8_t __cc1101_spi_write(uint8_t *data, uint32_t len){
	board_spi_cc1101_write(data, len);

	return 0;
}

int8_t __cc1101_spi_read(uint8_t *data, uint32_t len){
	board_spi_cc1101_read(data, len);

	return 0;
}

/*
 * Task
 */

void _radio_task(void *pvParams){
	radio_t *Radio = (radio_t*)pvParams;
	radio_packet_t packet;
	cc1101_params_t Params = {0};

	_gdo2_semaphore = xSemaphoreCreateBinary();

	// Initialize the CC1101 Front-end
	Params.eIsmBand = ISMBAND_MHz915;
	Params.eModulation = MOD_OOK_4_8_kb;
	Params.u32XtalFreqMhz = 27;
	Params.fxCsGpio = __cc1101_cs_control;
	Params.fxDelayUs = board_delay_us;
	Params.fxSpiRead = __cc1101_spi_read;
	Params.fxSpiWrite = __cc1101_spi_write;
	cc1101_init(&Radio->cc1101, &Params);
	// Ok we don't high power, let's reduce for a reasonable value
	cc1101_set_output_power_level(&Radio->cc1101, 0);

	// TODO: set a different channel based on unique ID of microcontroller
	cc1101_set_channel_spacing(&Radio->cc1101, 400);
	cc1101_sidle(&Radio->cc1101);

	Radio->e = RADIO_IDLE;

	while(1){
//		if (xQueueReceive(Radio->Queue, &packet, portMAX_DELAY) == pdPASS){
//			Radio->e = RADIO_SENDING;
//			cc1101_send_frame(&Radio->cc1101, packet.buffer, packet.size);
//			Radio->e = RADIO_IDLE;
//			// free memory after send, waits for new packet
//			vPortFree(packet.buffer);
//		}
		if (xSemaphoreTake(_gdo2_semaphore, portMAX_DELAY) == pdPASS){
			cc1101_gdo0_interrupt(&Radio->cc1101);
		}
	}
}

/*
 * Publics
 */

void radio_init(radio_t *Radio){
	assert(Radio != NULL);

	Radio->Queue = xQueueCreate(RADIO_MAX_QUEUE_MESSAGES, sizeof(radio_packet_t));
	xTaskCreate(_radio_task, "Radio", 128, (void*)Radio, BOARD_TASK_PRIO_LOW, &Radio->Task);
}

void radio_send(radio_t *Radio, uint8_t *data, uint32_t len){
	radio_packet_t packet;

	assert(Radio != NULL);
	assert(data != NULL);

	packet.buffer = pvPortMalloc(len);
	packet.size = len;
	memcpy(packet.buffer, data, len);

	// if queue is full, wait for 100 milliseconds
	xQueueSend(Radio->Queue, &packet, pdMS_TO_TICKS(100));
}
