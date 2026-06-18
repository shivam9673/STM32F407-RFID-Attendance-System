
/*
 * PB14   SPI2 MIso
 * PB15   SPI2 MOsi
 * PB13  SCLK
 * PB12  NSS
 * ALT FN Mode : 5
 */
#include "stm32f407xx.h"
#include <string.h>
#include <stdio.h>



void delay(void)
{
	for (__vo uint32_t i = 0 ; i<500000 ; i++ ){}
}


void Led_on(void)
{
	GPIO_Handle_t GpioLed,GpioLed1,GpioLed2,GpioLed3;

	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GpioLed1.pGPIOx = GPIOD;
	GpioLed1.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GpioLed1.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed1.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed1.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed1.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GpioLed2.pGPIOx = GPIOD;
	GpioLed2.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GpioLed2.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed2.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed2.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed2.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GpioLed3.pGPIOx = GPIOD;
	GpioLed3.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GpioLed3.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed3.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed3.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed3.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GpioLed);
	GPIO_Init(&GpioLed1);
	GPIO_Init(&GpioLed2);
	GPIO_Init(&GpioLed3);

}


void LED_TGL(void)
{
	delay();
	GPIO_ToggleOutputPin(GPIOD,12);
	delay();
	GPIO_ToggleOutputPin(GPIOD,13);
	delay();
	GPIO_ToggleOutputPin(GPIOD,14);
	delay();
	GPIO_ToggleOutputPin(GPIOD,15);
	delay();

}









void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;
// this is button GPIO configuration

	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);


}

void	SPI2_GPiOInits(void)
{
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// SClk
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	// MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//MISO
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	//GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);

}

void SPI2_Inits(void)
{

	SPI_Handle_t SPI2handle;

	SPI2handle.pSPIx = SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV32;
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_DI;  // Hardware slave management

	SPI_Init(&SPI2handle);

}




int main(void)
{

	char user_Data[] = "Hello_World";


	Led_on();
	GPIO_ButtonInit();
	 // this Function is used to initialize the GPIO Pins to behave as SPI2 Pins

	SPI2_GPiOInits();

	// this function is used to initialize the SPI2 peripherals parameters

	SPI2_Inits();

	/*
	 *  making SSOE 1 does NSS output mode enable .
	 *  The NSS pin is automatically managed by the hardware
	 *  i.e when SPE = 1 , NSS will be pulled to low
	 *  and NSS pin will be high when SPE = 0
	 */

	SPI_SSOEConfig( SPI2 , ENABLE );

	while(1)
	{

		while ( ! GPIO_ReadFromInputPin( GPIOA , GPIO_PIN_NO_0 ));
		delay();
		// enable the SPI2 peripheral

		SPI_PeripheralControl( SPI2 , ENABLE );


		// First send length or byte information

		uint8_t datalen = strlen(user_Data );
		SPI_SendData( SPI2 , &datalen , 1 );

		// Small Delay

		for(int i=0; i<5000;i++){}

		// To Send Data
		SPI_SendData(SPI2,(uint8_t *)user_Data,strlen(user_Data));


		// lets confirm SPI is not busy

		while ( SPI_GetFlagStatus( SPI2 , SPI_BUSY_FLAG ) );

		// DIsable the SPI2 Peripheral

		SPI_PeripheralControl( SPI2 , DISABLE );

		LED_TGL();


	}


	return 0;
}

