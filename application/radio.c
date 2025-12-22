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
static cc1101_t *cc1101_global = NULL;

// This interruptions must be call when a CRC_OK frame is received
void board_cc_gdo2_int(){
	if (_gdo2_semaphore != NULL){
		xSemaphoreGiveFromISR(_gdo2_semaphore, NULL);
	}
}

// This interruption behavior depends on the current state of the radio
void board_cc_gdo0_int(){
	if (cc1101_global != NULL){
		cc1101_gdo0_interrupt(cc1101_global);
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

	cc1101_frame_data_t frameData;
	uint8_t frameBuffer[64];
void _radio_task(void *pvParams){
	radio_t *Radio = (radio_t*)pvParams;
	radio_packet_t packet;
	cc1101_params_t Params = {0};
	cc1101_frame_status_e frameE;

	// Initialize the CC1101 Front-end
	Params.eIsmBand = ISMBAND_MHz915;
	Params.eModulation = MOD_GFSK_38_4_kb;
	Params.u32XtalFreqMhz = 27;
	Params.fxCsGpio = __cc1101_cs_control;
	Params.fxDelayUs = board_delay_us;
	Params.fxSpiRead = __cc1101_spi_read;
	Params.fxSpiWrite = __cc1101_spi_write;
	cc1101_init(&Radio->cc1101, &Params);

	_gdo2_semaphore = xSemaphoreCreateBinary();
	cc1101_global = &Radio->cc1101;

	// Ok we don't high power, let's reduce for a reasonable value
	cc1101_set_output_power_level(&Radio->cc1101, 0);
	// Disable WOR
	cc1101_wor_disable(&Radio->cc1101);

	// TODO: set a different channel based on unique ID of microcontroller
	cc1101_set_channel_spacing(&Radio->cc1101, 400);
	cc1101_sidle(&Radio->cc1101);

	Radio->e = RADIO_RECEIVING;

	frameData.frame_buffer = frameBuffer;
	frameData.len = 0;
	frameData.data_len_size = 25;
	frameData.data_len_loc = 0;

	cc1101_receive(&Radio->cc1101);

	while(1){
//		if (xQueueReceive(Radio->Queue, &packet, portMAX_DELAY) == pdPASS){
//			Radio->e = RADIO_SENDING;
//			cc1101_send_frame(&Radio->cc1101, packet.buffer, packet.size);
//			Radio->e = RADIO_IDLE;
//			// free memory after send, waits for new packet
//			vPortFree(packet.buffer);
//		}
		if (xSemaphoreTake(_gdo2_semaphore, portMAX_DELAY) == pdPASS){
			Radio->e = RADIO_IDLE;

			frameE = cc1101_receive_frame(&Radio->cc1101, &frameData);
			if (frameE != FRAME_OK){
				// do something
			}

			cc1101_receive(&Radio->cc1101);
			Radio->e = RADIO_RECEIVING;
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
