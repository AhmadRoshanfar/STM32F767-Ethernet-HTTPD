/*
 * app.c
 *
 *  Created on: Aug 16, 2025
 *      Author: bright
 */

#include "app.h"

typedef enum {
	RED, BLUE
} LED_TypeDef;

static void turnOnLED(LED_TypeDef led) {
	if (led == RED)
		HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET);
	else if (led == BLUE)
		HAL_GPIO_WritePin(LED_BLUE_GPIO_Port, LED_BLUE_Pin, GPIO_PIN_SET);
}

static void turnOffLED(LED_TypeDef led) {
	if (led == RED)
		HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);
	else if (led == BLUE)
		HAL_GPIO_WritePin(LED_BLUE_GPIO_Port, LED_BLUE_Pin, GPIO_PIN_RESET);
}

/* SSI */
char const *ssi_tags[] = { "TIME" };
char const **tags = ssi_tags;
#define NUM_TAGS  1

/* CGI */
#define NUM_CGI  1
const char* LedCGIHandler(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const tCGI LedCGI = { "/leds.cgi", LedCGIHandler };
tCGI CGI_array[NUM_CGI];

static uint16_t ssi_handler(int iIndex, char *pcInsert, int iInsertLen) {
	sprintf(pcInsert, "%d", (int) HAL_GetTick());
	return strlen(pcInsert);
}

const char* LedCGIHandler(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {

	uint32_t i = 0;

	if (iIndex == 0) {
		turnOffLED(RED);
		turnOffLED(BLUE);
	}

	for (i = 0; i < iNumParams; i++) {
		if (strcmp(pcParam[i], "led") == 0) {
			if (strcmp(pcValue[i], "1") == 0) {
				turnOnLED(RED);
			} else if (strcmp(pcValue[i], "2") == 0) {
				turnOnLED(BLUE);
			}
		}
	}
	return "/index.shtml";
}

void app_entry() {
	CGI_array[0] = LedCGI;
	http_set_cgi_handlers(CGI_array, 1);
	http_set_ssi_handler(ssi_handler, tags, NUM_TAGS);
}
