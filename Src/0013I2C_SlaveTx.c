/*
 * 0013I2C_SlaveTx.c
 *
 *  Created on: Jun 16, 2026
 *      Author: shiva
 */



#include "stm32f407xx.h"
#include <string.h>
#include <stdio.h>


#define Slave_ADDR	0x68  // 68
#define MY_ADDR 	Slave_ADDR

uint8_t tx_buff[32] = "STM32 Slave mode testing..";

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000 ; i ++);
}

I2C_Handle_t I2C1Handle ;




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



void LED_TGL(void)
{
	GPIO_ToggleOutputPin(GPIOD,12);
	delay();
	GPIO_ToggleOutputPin(GPIOD,12);
	delay();

}


void Led_on(void)
{
	GPIO_Handle_t GpioLed;

	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GpioLed) ;
}



// PB 6 -> SCL
// PB 7 -> SDA


void I2C1_Inits(void)
{
	//
	I2C1Handle.pI2Cx = I2C1 ;
	I2C1Handle.I2C_Config.I2CACKControl = I2C_ACK_ENABLE ;
	I2C1Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR ;
	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2 ;
	I2C1Handle.I2C_Config.I2C_SCLSPEED = I2C_SCL_SPEED_SM ;

	I2C_Init(&I2C1Handle) ;


}

void I2C_GPiOInits(void)
{
	GPIO_Handle_t I2CPins;

	I2CPins.pGPIOx = GPIOB;
	I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN ;
	I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4 ;
	I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD ;
	I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU ;
	I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST ;

	// SCl
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&I2CPins);

	// SDA
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7 ;
	GPIO_Init(&I2CPins);

}

int main(void)
{


	// Button Configure
	GPIO_ButtonInit() ;


	// Led Configure
	Led_on() ;

	// I2C pins inits
	I2C_GPiOInits() ;


	// I2C pins configuration
	I2C1_Inits() ;


	//I2C IRQ configuration
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

	I2C_SlaveEnableDisableCallbackEvents( I2C1, ENABLE ) ;

	//Enable the i2c peripheral
	I2C_PeripheralControl( I2C1, ENABLE ) ;


	I2C_ManageAcking(I2C1, ENABLE );

	// wait for button press
	while(1)

;
}




void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1Handle);

}




void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1Handle);
}


void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv )
{
	static uint8_t commandcode = 0 ;
	static uint8_t Cnt = 0 ;

	if( AppEv == I2C_EV_DATA_REQ)
	{
		// master wants some data . slave has to send it
		if ( commandcode == 0x51)
		{
			//Send the length information to the master
			I2C_SlaveSendData(pI2CHandle->pI2Cx, strlen((char*)tx_buff));

		}else if ( commandcode == 0x52 )
		{
			// Send the content of tx_buff
			I2C_SlaveSendData(pI2CHandle->pI2Cx, tx_buff[Cnt ++]) ;
		}


	}else if ( AppEv == I2C_EV_DATA_RCV )
	{
		// data is waiting for the slave to read . slave has to read it
		commandcode = I2C_SlaveReceiveData(pI2CHandle->pI2Cx) ;

	}else if (AppEv == I2C_ERROR_AF )
	{
		// This happen only slave txing
		// master has sent the NACK . so slave should understand that master doesn't need
		commandcode = 0xFF ;
		Cnt = 0 ;


	}else if (AppEv == I2C_EV_STOP )
	{
		// This happen only during Slave reception.
		// master has ended the communication with the slave


	}

}


