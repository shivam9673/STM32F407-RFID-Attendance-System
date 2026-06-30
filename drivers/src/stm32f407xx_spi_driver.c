/*
 * stm32f407xx_spi_driver.c
 *
 *  Created on: Jun 1, 2026
 *      Author: shiva
 */


#include "stm32f407xx_spi_driver.h"




static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);




/*
 * Peripheral clock control
 */

/*********************************************************************************************
 * @fn							-  SPi_PeriCLKControl
 *
 * @brief						- This Function enables or disable peripheral clock for the given SPI port
 *
 * @param[in]					- base address of the SPI peripheral
 * @param[in]					- Enable or Disable macros
 * @param[in]					-
 *
 * @return						- none
 *
 * @Note						- none
 */

void SPI_PeriCLKControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_DI();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_DI();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_DI();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PCLK_DI();
		}
	}

}



/*********************************************************************************************
 * @fn							-  SPI_Init
 *
 *
 * @brief						- This Function enables or disable peripheral clock for the given SPI port
 *
 * @param[in]					- \
 * @param[in]					- Enable or Disable macros
 * @param[in]					-
 *
 * @return						- none
 *
 * @Note						- none
 */

void SPI_Init(SPI_Handle_t *pSPIHandle)
{



	//first lets configure the SPI_CR1 register

	uint32_t tempreg = 0;

	// enable the peripheral clock

	SPI_PeriCLKControl(pSPIHandle->pSPIx , ENABLE);


	// 1. Configure the Device Mode
	tempreg |= pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR ;


	// 2. Configure the Bus config
	if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD )
	{
		// BiDi mode should be clear
		tempreg &= ~( 1 << SPI_CR1_BIDIMODE );

	}else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD )
	{
		// bidi mode should be set
		tempreg |= ( 1 << SPI_CR1_BIDIMODE );

	}else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY )
	{
		//Bidi mode should be cleared
		tempreg &= ~( 1 << SPI_CR1_BIDIMODE );
		// RX only bit must be set
		tempreg |= ( 1 << SPI_CR1_RXONLY );

	}

	// 3. Configure the SPI Serial CLock Speed ( baud rate )
	tempreg |= pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR ;

	// 4. Configure the DFF
	tempreg |= pSPIHandle->SPIConfig.SPI_DFF << SPI_CR1_DFF ;

	// 5. Configure the CPOL
	tempreg |= pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL ;

	// 6. Configure the CPHA
	tempreg |= pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA ;

	// 7. configure the SSM
    tempreg |= pSPIHandle->SPIConfig.SPI_SSM << SPI_CR1_SSM ;

	pSPIHandle->pSPIx->CR1 = tempreg ;



}


/*********************************************************************
 * @fn      		  - SPI_DeInit
 *
 * @brief             - This function resets all the registers of a specific GPIO port back to their default post-reset state.
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral (e.g., GPIOA, GPIOB, etc.)
 *
 * @return            - none
 *
 * @Note              - Uses the RCC peripheral reset registers under the hood.
 */

void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
		if(pSPIx == SPI1)
		{
			SPI1_REG_RESET();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_REG_RESET();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_REG_RESET();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_REG_RESET();
		}
}



uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx , uint32_t FlagName )
{
	if( pSPIx->SR & FlagName )
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}



/*********************************************************************
 * @fn      		  - SPI_SendData
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            - none
 *
 * @Note              - .
 */



void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer , uint32_t Len)
{
	while( Len > 0 )
	{

		// 1. wait until TXE is set
		while ( SPI_GetFlagStatus(pSPIx , SPI_TXE_FLAG ) == FLAG_RESET );

		// 2. Check the DFF bit in CR1
		if( (pSPIx->CR1 & ( 1 << SPI_CR1_DFF ) ) )
		{
				// 16 bit DFF
			pSPIx->DR = *((uint16_t*)pTxBuffer);
			Len-=2;
			pTxBuffer += 2;

		}else
		{
			// 8bit DFF
			pSPIx->DR = *pTxBuffer;
			Len--;
			pTxBuffer++;
		}


	}
	while(SPI_GetFlagStatus(pSPIx, SPI_BUSY_FLAG) == FLAG_SET);

}




/*********************************************************************
 * @fn      		  - SPI_RecieveData
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            - none
 *
 * @Note              - .
 */

void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer , uint32_t Len)
{
	while( Len > 0 )
	{

		// 1. wait until RXNE is set
		while ( SPI_GetFlagStatus(pSPIx , SPI_RXNE_FLAG ) == FLAG_RESET );

		// 2. Check the DFF bit in CR1
		if( (pSPIx->CR1 & ( 1 << SPI_CR1_DFF ) ) )
		{
				// 16 bit DFF
			// Load the Data from DR to RXbuffer address
			*((uint16_t*)pRxBuffer) = pSPIx->DR ;
			Len-=2;
			pRxBuffer += 2 ;

		}else
		{
			// 8bit DFF
			*pRxBuffer = pSPIx->DR ;
			Len--;
			pRxBuffer++;
		}
	}
}


/*********************************************************************
 * @fn      		  - SPI_PeripheralControl
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            - none
 *
 * @Note              - .
 */


void SPI_PeripheralControl( SPI_RegDef_t *pSPIx , uint8_t EnorDi )
{

	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= ( 1 << SPI_CR1_SPE );

	}else
	{
		pSPIx->CR1 &= ~( 1 << SPI_CR1_SPE );
	}
}



/*********************************************************************
 * @fn      		  - SPI_SSIConfig
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            - none
 *
 * @Note              - .
 */


void SPI_SSIConfig( SPI_RegDef_t *pSPIx , uint8_t EnorDi )
{

	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= ( 1 << SPI_CR1_SSI );

	}else
	{
		pSPIx->CR1 &= ~( 1 << SPI_CR1_SSI );
	}
}








/*********************************************************************
 * @fn      		  - SPI_SSIConfig
 *
 * @brief             -
 *
 * @param[in]         -
 *
 * @return            - none
 *
 * @Note              - .
 */


void SPI_SSOEConfig( SPI_RegDef_t *pSPIx , uint8_t EnorDi )
{

	if(EnorDi == ENABLE)
	{
		pSPIx->CR2 |= ( 1 << SPI_CR2_SSOE );

	}else
	{
		pSPIx->CR2 &= ~( 1 << SPI_CR2_SSOE );}


}



/*********************************************************************************************
 * @fn							-  SPI_IRQInterruptConfig
 *
 * @brief						- This Function
 *
 * @param[in]					-
 *
 * @return						- none
 *
 * @Note						- none
 */





/*
 * IRQ Configuration and ISR Handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi)
{

	if ( EnorDi == ENABLE )
	{
		if ( IRQNumber <= 31 )
		{

			// program ISER0 register
			*NVIC_ISER0 |= ( 1 << IRQNumber );

		}else if ( ( IRQNumber >31 ) && ( IRQNumber < 64 ) ) // 32-63
		{

			// program ISER1 register
			*NVIC_ISER1 |= ( 1 << ( IRQNumber % 32 ) );

		}else if ( IRQNumber >= 64 && IRQNumber <96 )
		{

			//program ISER2 register
			*NVIC_ISER2 |= ( 1 << ( IRQNumber % 64 ) );
		}
	}else
	{
		if ( IRQNumber <= 31 )
		{

			// program ISER0 register
			*NVIC_ICER0 |= ( 1 << IRQNumber );

		}else if ( IRQNumber >31 && IRQNumber < 64 ) // 32-63
		{

			// program ISER1 register
			*NVIC_ICER1 |= ( 1 << IRQNumber % 32 );

		}else if ( IRQNumber >= 64 && IRQNumber <96 )
		{
			//program ISER2 register
			*NVIC_ICER2 |= ( 1 << IRQNumber % 64 );
		}
	}
}




/*********************************************************************************************
 * @fn							-  SPI_IRQPriorityConfig
 *
 * @brief						- This Function
 *
 * @param[in]					-
 *
 * @return						- none
 *
 * @Note						- none
 */



void SPI_IRQPriorityConfig( uint8_t IRQNumber , uint32_t IRQPriority )
{
	// 1. First lets find out the IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	uint8_t shift_amount = ( 8 * iprx_section ) + ( 8 - NO_PR_BITS_IMPLEMENTED ) ;
	*(NVIC_PR_BASE_ADDR + iprx) &= ~( 0xF << shift_amount );
	*(NVIC_PR_BASE_ADDR + iprx ) |= ( IRQPriority << ( shift_amount ) ) ;

}


//  API to Send Data with Interrupt Mode


uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer , uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;


	if (state != SPI_BUSY_IN_TX )
	{
		// 1. Save the TX buffer address and Len information in global variable
		pSPIHandle->pTxBuffer = pTxBuffer ;
		pSPIHandle->TxLen = Len ;

		// 2. Mark the SPI state as busy in transmission so that
		// no other code can take over same SPI peripheral until transmission is over
		pSPIHandle->TxState = SPI_BUSY_IN_TX ;

		// 3. Enable TXEIE control bit to get interrupt whenever TXE Flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_TXEIE ) ;

	}

	return state ;
}



//  API to Receive Data with Interrupt Mode



uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pRxBuffer , uint32_t Len)
{

	uint8_t state = pSPIHandle->RxState;


	if (state != SPI_BUSY_IN_RX )
	{
		// 1. Save the RX buffer address and Len information in global variable
		pSPIHandle->pRxBuffer = pRxBuffer ;
		pSPIHandle->RxLen = Len ;

		// 2. Mark the SPI state as busy in transmission so that
		// no other code can take over same SPI peripheral until transmission is over
		pSPIHandle->RxState = SPI_BUSY_IN_RX ;

		// 3. Enable RXNEIE control bit to get interrupt whenever RXE Flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE ) ;

	}
	return state ;
}


void SPI_IRQHandling(SPI_Handle_t *pHandle)
{

	uint8_t temp1 , temp2 ;
	// First check for TXE
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_TXE ) ;
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_TXEIE ) ;

	if ( temp1 && temp2 )
	{

		// HAndle TXE
		spi_txe_interrupt_handle(pHandle);

	}

	// check for RXNE
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_RXNE ) ;
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_RXNEIE ) ;

	if ( temp1 && temp2 )
	{

		// HAndle RXNE
		spi_rxne_interrupt_handle(pHandle);

	}

	// check for OVR Flag
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_OVR ) ;
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_ERRIE ) ;

	if ( temp1 && temp2 )
	{

		// HAndle RXNE
		spi_ovr_interrupt_handle(pHandle);

	}

}


// Some Helper functions implementations

static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{

	// 1. Check the DFF bit in CR1
	if( (pSPIHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF ) ) )
	{
			// 16 bit DFF

		//1. load the data in to the DR
		*((uint16_t*)pSPIHandle->pRxBuffer) = ( uint16_t ) pSPIHandle->pSPIx->DR ;
		pSPIHandle->RxLen -= 2;
		pSPIHandle->pRxBuffer += 2 ;

	}else
	{
		// 8bit DFF
		*(pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR ;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer++;
	}

	if( ! pSPIHandle->RxLen )
	{
		// reception is complete
		// lets turn off the RXNEIE interrupt
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT) ;

	}


}




static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{

	// 2. Check the DFF bit in CR1
	if( (pSPIHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF ) ) )
	{
			// 16 bit DFF

		//1. load the data in to the DR
		pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer += 2 ;

	}else
	{
		// 8bit DFF
		pSPIHandle->pSPIx->DR = *(pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer++;
	}

	if( ! pSPIHandle->TxLen )
	{
		// TxLen is Zero , so close SPI transmission and inform the application that
		// TX is over

		// This prevents interrupt from setting up of TXE flag
		SPI_CloseTransmission(pSPIHandle);
		SPI_ApplicationEventCallback( pSPIHandle,SPI_EVENT_TX_CMPLT ) ;

	}


}



static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	uint8_t temp ;

	// 1. Clear the OVR Flag
	if (pSPIHandle->TxState != SPI_BUSY_IN_TX )
	{
		temp = pSPIHandle->pSPIx->DR ;
		temp = pSPIHandle->pSPIx->SR ;

	}

	(void)temp;
	// 2. Inform the Application
	SPI_ApplicationEventCallback( pSPIHandle,SPI_EVENT_OVR_ERR ) ;


}


void SPI_CloseTransmission( SPI_Handle_t *pSPIHandle )
{
	pSPIHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_TXEIE ) ;
	pSPIHandle->pTxBuffer = NULL ;
	pSPIHandle->TxLen = 0 ;
	pSPIHandle->TxState = SPI_READY ;

}
void SPI_CloseReception( SPI_Handle_t *pSPIHandle )
{
	pSPIHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_RXNEIE ) ;
	pSPIHandle->pRxBuffer = NULL ;
	pSPIHandle->RxLen = 0 ;
	pSPIHandle->RxState = SPI_READY ;

}

void SPI_ClearOVRFlag( SPI_RegDef_t *pSPIx )
{

	uint8_t temp ;
	temp = pSPIx->DR ;
	temp = pSPIx->SR ;
	(void)temp;
}


__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv )
{
	 // This is a weak implementation . this application may override this function

}


// extra function by chat gpt
/*********************************************************************
 * @fn      		  - SPI_TransferByte
 *
 * @brief             - Send one byte and receive one byte simultaneously
 *
 * @param[in]         - pSPIx : SPI peripheral
 * @param[in]         - data  : Byte to transmit
 *
 * @return            - Received byte
 *
 *********************************************************************/

uint8_t SPI_TransferByte(SPI_RegDef_t *pSPIx, uint8_t data)
{
    /* Wait until TX buffer empty */
    while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);

    *((volatile uint8_t *)&pSPIx->DR) = data;

    /* Wait until receive buffer not empty */
    while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

    return *((volatile uint8_t *)&pSPIx->DR);
}
