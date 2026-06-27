/*
 * 016usart_case.c
 *
 * Created on: Jun 22, 2026
 * Author: shiva
 */

#include <stdio.h>
#include <string.h>
#include "stm32f407xx.h"

// We have 3 different messages that we transmit to Arduino
char *msg[4] = {"hihihihihihi123", "Hello How are you ?", "Today is Monday !","I'm good "};

USART_Handle_t usart2_handle;

// FIX: Added 'volatile' to prevent compiler optimization infinite loops
volatile uint8_t rxCmplt = RESET;



void USART2_Init(void)
{
	usart2_handle.pUSARTx = USART2;
	usart2_handle.USART_Config.USART_Baud = USART_STD_BAUD_9600;
	usart2_handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	usart2_handle.USART_Config.USART_Mode = USART_MODE_TXRX;
	usart2_handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	usart2_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	usart2_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	USART_Init(&usart2_handle);
}

void USART2_GPIOInit(void)
{
	GPIO_Handle_t usart_gpios;

	usart_gpios.pGPIOx = GPIOA;
	usart_gpios.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	usart_gpios.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	usart_gpios.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	usart_gpios.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	usart_gpios.GPIO_PinConfig.GPIO_PinAltFunMode = 7;

	// USART2 TX
	usart_gpios.GPIO_PinConfig.GPIO_PinNumber  = GPIO_PIN_NO_2;
	GPIO_Init(&usart_gpios);

	// USART2 RX
	usart_gpios.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
	GPIO_Init(&usart_gpios);
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn, GpioLed;

	// This is btn gpio configuration (User Button on PA0)
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);

	// This is led gpio configuration (Green LED on PD12)
	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// FIX: Changed to Push-Pull (PP) so the LED can turn on properly
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GpioLed);
}

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2 ; i++);
}

int main(void)
{

	uint8_t g_data = 0;
	// Reply from Arduino will be stored here
	char rx_buf[1024];

	uint32_t cnt = 0;

	// FIX: Call the Button and LED initialization
	GPIO_ButtonInit();

	USART2_GPIOInit();
	USART2_Init();

	// Enable IRQ and Peripheral
	USART_IRQInterruptConfig(IRQ_NO_USART2, ENABLE);
	USART_PeripheralControl(USART2, ENABLE);

	// Do forever
	while(1)
	{
		// Wait till button is pressed
		while( ! GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );

		// To avoid button de-bouncing related issues 200ms of delay
		delay();

		// Next message index; make sure that cnt value doesn't cross 2
		cnt = cnt % 5;

		// First lets enable the reception in interrupt mode
		while ( USART_ReceiveDataIT(&usart2_handle, (uint8_t*)rx_buf, strlen(msg[cnt])) != USART_READY );

		// Send the msg indexed by cnt in blocking mode
		USART_SendData(&usart2_handle, (uint8_t*)msg[cnt], strlen(msg[cnt]));

		// Now lets wait until all the bytes are received from the arduino.
		// When all the bytes are received rxCmplt will be SET in application callback
		while(rxCmplt != SET);

		// FIX: Correct null termination index
		rx_buf[strlen(msg[cnt])] = '\0';

		// Invalidate the flag for the next cycle
		rxCmplt = RESET;

		// Move on to next message indexed in msg[]
		if ( cnt < 3)
		cnt++;
		else
			cnt = 0 ;
	}

	return 0;
}

void USART2_IRQHandler(void)
{
	USART_IRQHandling(&usart2_handle);
}

void USART_ApplicationEventCallback( USART_Handle_t *pUSARTHandle, uint8_t ApEv)
{
   if(ApEv == USART_EVENT_RX_CMPLT)
   {
		rxCmplt = SET;

		// FIX: Toggle the Green LED on PD12 to visually confirm data reception
		GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_12);
   }
   else if (ApEv == USART_EVENT_TX_CMPLT)
   {
	   ;
   }
}
