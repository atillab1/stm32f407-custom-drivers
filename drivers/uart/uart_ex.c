/*
 * uart_ex.c
 *
 *  Created on: Sep 29, 2026
 *      Author: atill
 */

#include"uart_ex.h"



void UARTx_Initilalization(UART_Ex_t *uart,UART_HandleTypeDef *huart,Circular_Buffer_t *cbIn,Circular_Buffer_t *cbOut)
{
	uart->huart = huart;
	uart->cbIn = cbIn;
	uart->cbOut = cbOut;

	Circular_Buffer_Init(cbIn);
	Circular_Buffer_Init(cbOut);

	__HAL_UART_ENABLE_IT(uart->huart ,UART_IT_RXNE); //RX Interrupt enabled ...
	// TX kesmesi burada acilmaz: gonderilecek veri yokken TXE hep 1 oldugundan ISR
	// bosuna calisir. UARTx_Write() veri gelince acar, ISR buffer bosalinca kapatir.

}

uint8_t UARTx_Get_Char(UART_Ex_t *uart, uint8_t *data)
{
	if(Circular_Buffer_Is_Empty(uart->cbIn))
		return 0;


	return Circular_Buffer_Dequeue(uart->cbIn, data)== 1;

}

void UARTx_Write(UART_Ex_t *uart , char ch)
{
	if(Circular_Buffer_Enqueue(uart->cbOut, ch)){
		if(!(uart->huart->Instance->CR1 & USART_CR1_TXEIE)) // bit bit karsilastirma icin "&"
		{
			uint8_t next;
			if(Circular_Buffer_Dequeue(uart->cbOut, &next))
			{
				uart->huart->Instance->DR = next;
				__HAL_UART_ENABLE_IT(uart->huart,UART_IT_TXE);
			}
		}
	}
}
void UARTx_Put_String(UART_Ex_t *uart,char *str){

	while(*str)
	{
		UARTx_Write(uart, *str);
		str++;
	}


}


int UARTx_Printf(UART_Ex_t *uart ,const char *format, ...)
{
 char tx_buffer[256];
 va_list args; // degisken yapidaki veri boyutlarini tutan yapi

 va_start(args,format);
int length = vsnprintf(tx_buffer,sizeof(tx_buffer),format,args);
 va_end(args);
 __HAL_UART_ENABLE_IT(uart->huart ,UART_IT_RXNE);
 UARTx_Put_String(uart, tx_buffer);

 return length;
}


bool UARTx_ReadLine(UART_Ex_t *uart, char *lineBuffer, uint16_t maxLen)
{
	static uint16_t index = 0;
	static bool messageReady = false;
	static bool lastCr = false;
	uint8_t ch = 0;


	if(messageReady)
	{
		lineBuffer[index] = '\0';
		index 			  = 0;
		messageReady 	  = false;

		return true;
	}
	while(Circular_Buffer_Dequeue(uart->cbIn, &ch))
	{
		if(lastCr && ch == '\n')
		{
			messageReady = true;
			lastCr 		= false;
			break;
		}

		if(ch == '\r')
		{
			lastCr = true;
		}
		else
		{
			if(lastCr)
			{
				if(index < maxLen-1)
				{
					lineBuffer[index++] ='\r';

					lastCr = false;
				}
			}
			if(index < maxLen-1)
			{
				lineBuffer[index++] = ch;
			}
		}


	}
	return false;
}
