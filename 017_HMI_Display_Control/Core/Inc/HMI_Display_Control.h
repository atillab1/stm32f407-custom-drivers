/*
 * HMI_Display_Control.h
 *
 *  Created on: Dec 7, 2026
 *      Author: atill
 */

#ifndef INC_HMI_DISPLAY_CONTROL_H_
#define INC_HMI_DISPLAY_CONTROL_H_



#include "uart_ex.h"
#include "stdint.h"
#include"stdbool.h"

#define NEXT_RX_BUF_SIZE      64

typedef struct {
	uint8_t eventCode;
	uint8_t pageID;
	uint8_t componentID;
	uint8_t eventType;
	bool 	newData;
}Nextion_Touch_Event_t;

typedef struct {

	UART_Ex_t 			  *nextionUart;

	Nextion_Touch_Event_t touchEvent;

	uint8_t 			  nextionRxBuffer[NEXT_RX_BUF_SIZE];
	uint8_t 			  rxBufferIndex;

	bool 				  newData;
}Nextion_t;

void Nextion_Init 	 (Nextion_t *nextion,UART_Ex_t *uart);
void Nextion_Process (Nextion_t *nextion);


void Nextion_Send_Value(Nextion_t*nextion,const char *component,int value);
void Nextion_Send_Text(Nextion_t*nextion,const char *component,const char *txt);
void Nextion_Send_Command(Nextion_t*nextion,const char *command);


#endif /* INC_HMI_DISPLAY_CONTROL_H_ */
