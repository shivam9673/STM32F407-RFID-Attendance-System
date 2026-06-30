/*
 * stm32f407xx_spi_driver.h
 *
 *  Created on: Jun 1, 2026
 *      Author: shiva
 */

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include "stm32f407xx.h"




/*
 *  Configuration Structure For SPIx Peripherals
 */

typedef struct
{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;


}SPI_Config_t;


/*
 *  Handle strcuture for SPIx Peripherals
 *
 */


typedef struct
{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
	uint8_t *pTxBuffer ;
	uint8_t *pRxBuffer ;
	uint32_t TxLen ;
	uint32_t RxLen ;
	uint8_t TxState ;
	uint8_t RxState ;

}SPI_Handle_t;


/*
 * SPI Application States
 */

#define SPI_READY				0
#define SPI_BUSY_IN_RX			1
#define SPI_BUSY_IN_TX			2

/*
 * Possible SPI Application Events
 */

#define SPI_EVENT_TX_CMPLT		1
#define SPI_EVENT_RX_CMPLT		2
#define SPI_EVENT_OVR_ERR		3
#define SPI_EVENT_CRC_ERR		4






/*
 * @SPI_DeviceMode
 */

#define SPI_DEVICE_MODE_MASTER		1
#define SPI_DEVICE_MODE_SLAVE		0


/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD					1
#define SPI_BUS_CONFIG_HD					2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY		3


/*
 * @SPI_SclkSpeed
 */
#define SPI_SCLK_SPEED_DIV2			0
#define SPI_SCLK_SPEED_DIV4			1
#define SPI_SCLK_SPEED_DIV8			2
#define SPI_SCLK_SPEED_DIV16		3
#define SPI_SCLK_SPEED_DIV32		4
#define SPI_SCLK_SPEED_DIV64		5
#define SPI_SCLK_SPEED_DIV128		6
#define SPI_SCLK_SPEED_DIV256		7


/*
 * @SPI_DFF
 */

#define SPI_DFF_8BITS		0
#define SPI_DFF_16BITS		1


/*
 * @CPOL
 */


#define SPI_CPOL_HIGH		1
#define SPI_CPOL_LOW		0


/*
 * @CPHA
 */

#define SPI_CPHA_HIGH		1
#define SPI_CPHA_LOW		0


/*
 * @SSM
 */
#define SPI_SSM_EN		1
#define SPI_SSM_DI		0


/*
 * SPI related status flags definitions
 */

#define SPI_TXE_FLAG		( 1 << SPI_SR_TXE )
#define SPI_RXNE_FLAG		( 1 << SPI_SR_RXNE )
#define SPI_BUSY_FLAG		( 1 << SPI_SR_BSY )

/********************************************************************************************************
 *                            APIs supported by this driver
 *            For more information about the APIs  check the function definition
 ********************************************************************************************************/

/*Peripheral clock control*/

void SPI_PeriCLKControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi);



/*
 *   I-nit and De-Init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 *  Data Send and Receive
 */

void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer , uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer , uint32_t Len);

//  API to Send and Receive Data with Interrupt Mode


uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer , uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pRxBuffer , uint32_t Len);


/*
 *  IRQ Configuration and ISR Handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber ,uint8_t EnorDi);
void SPI_IRQPriorityConfig( uint8_t IRQNumber , uint32_t IRQPriority );
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);

// Other Peripherals Control APis

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx , uint32_t FlagName );

void SPI_PeripheralControl( SPI_RegDef_t *pSPIx , uint8_t EnorDi );

void SPI_SSIConfig( SPI_RegDef_t *pSPIx , uint8_t EnorDi );

void SPI_SSOEConfig( SPI_RegDef_t *pSPIx , uint8_t EnorDi );


void SPI_ClearOVRFlag( SPI_RegDef_t *pSPIx );
void SPI_CloseTransmission( SPI_Handle_t *pSPIHandle );
void SPI_CloseReception( SPI_Handle_t *pSPIHandle );


// application callback

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv ) ;

// extra by chat gpt

uint8_t SPI_TransferByte(SPI_RegDef_t *pSPIx, uint8_t data);


#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
