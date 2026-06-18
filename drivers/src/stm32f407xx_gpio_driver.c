 /*
 * stm32f407xx_gpio_driver.c
 *
 *  Created on: May 21, 2026
 *      Author: Shivam
 */

#include "stm32f407xx_gpio_driver.h"


/*
 * Peripheral clock control
 */

/*********************************************************************************************
 * @fn							-  GPIO_PeriCLKControl
 *
 * @brief						- This Function enables or disable peripheral clock for the given GPIO port
 *
 * @param[in]					- base address of the GPIO peripheral
 * @param[in]					- Enable or Disable macros
 * @param[in]					-
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_PeriCLKControl(GPIO_RegDef_t *pGPIOx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == GPIOF)
		{
			GPIOF_PCLK_EN();
		}
		else if(pGPIOx == GPIOG)
		{
			GPIOG_PCLK_EN();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
		else if(pGPIOx == GPIOI)
		{
			GPIOI_PCLK_EN();
		}


	}
	else
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx == GPIOF)
		{
			GPIOF_PCLK_DI();
		}
		else if(pGPIOx == GPIOG)
		{
			GPIOG_PCLK_DI();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DI();
		}
		else if(pGPIOx == GPIOI)
		{
			GPIOI_PCLK_DI();
		}


	}



}





/*
 *   I-nit and De-Init
 */


/*********************************************************************************************
 * @fn							-  GPIO_Init
 *
 *
 * @brief						- This Function enables or disable peripheral clock for the given GPIO port
 *
 * @param[in]					- base address of the GPIO peripheral
 * @param[in]					- Enable or Disable macros
 * @param[in]					-
 *
 * @return						- none
 *
 * @Note						- none
 */

void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint32_t temp = 0;  // temp. register

	// enable peripheral clock

	GPIO_PeriCLKControl(pGPIOHandle->pGPIOx , ENABLE );


	// 1. CONFIGURE the mode of GPIO pin

	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
	{		// The non-intrupt mode
		temp = ( pGPIOHandle->GPIO_PinConfig.GPIO_PinMode  << (2 *pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)  );
		pGPIOHandle->pGPIOx->MODER &= ~( 0x3 << (2* pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) ); //CLEARING
		pGPIOHandle->pGPIOx->MODER |= temp ; // setting

	}else
	{
		if( pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
		{
			// 1. CONFIGURE FTSR
			EXTI->FTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );
			// Clear the corresponding RTSR bit
			EXTI->RTSR &= ~( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );




		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT )
		{
			// 1. configure the RTSR
			EXTI->RTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );
			// Clear the corresponding FTSR bit
			EXTI->FTSR &= ~( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );



		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT )
		{
			EXTI->RTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );

			EXTI->FTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );
			// 1. configure both FTSR and RTSR

		}

		//  2. Configure the GPIO port selection in SYSCFG_EXTICR

		uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4 ;
		uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4 ;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE (pGPIOHandle->pGPIOx) ;
		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] = portcode << ( temp2 * 4 ) ;


		//  3. Enable the EXTI interrupt delivery using IMR

		EXTI->IMR |= 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber ;



	}

	temp = 0;

	// 2. configure the speed

	temp = ( pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed   << (2 *pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)  );
	pGPIOHandle->pGPIOx->OSPEEDR &= ~( 0x3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) );  // clearing
	pGPIOHandle->pGPIOx->OSPEEDR |= temp ;

	temp = 0;

	// 3. configure the PU PD setting

	temp = ( pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl   << (2 *pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)  );
	pGPIOHandle->pGPIOx->PUPDR &= ~( 0x3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) ); // clearing
	pGPIOHandle->pGPIOx->PUPDR |= temp ;

	temp = 0;

	// 4. configure the output type

	temp = ( pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~( 0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber );  //CLEARING
	pGPIOHandle->pGPIOx->OTYPER |= temp ;

	temp = 0;

	// 5. configure the alt functionality

	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
	{

		//configure alt function registers

		uint8_t temp1,temp2;

		temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/8;
		temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%8;
		pGPIOHandle->pGPIOx->AFR[temp1] &= ~( 0xF << ( 4 * temp2 ) );  //CLEARING
		pGPIOHandle->pGPIOx->AFR[temp1] |= ( pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << ( 4 * temp2 ) );
	}

}


/*********************************************************************
 * @fn      		  - GPIO_DeInit
 *
 * @brief             - This function resets all the registers of a specific GPIO port back to their default post-reset state.
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral (e.g., GPIOA, GPIOB, etc.)
 *
 * @return            - none
 *
 * @Note              - Uses the RCC peripheral reset registers under the hood.
 */

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
		if(pGPIOx == GPIOA)
		{
			GPIOA_REG_RESET();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_REG_RESET();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_REG_RESET();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_REG_RESET();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_REG_RESET();
		}
		else if(pGPIOx == GPIOF)
		{
			GPIOF_REG_RESET();
		}
		else if(pGPIOx == GPIOG)
		{
			GPIOG_REG_RESET();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_REG_RESET();
		}
		else if(pGPIOx == GPIOI)
		{
			GPIOI_REG_RESET();
		}

}


/*********************************************************************
 * @fn      		  - GPIO_ReadFromInputPin
 *
 * @brief             - This function reads the digital state of a specific GPIO pin.
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - PinNumber: The specific pin number to read (0 to 15)
 *
 * @return            - 0 or 1 (The digital state of the specified pin)
 *
 * @Note              - none
 */


/*
 * DATA Read and Write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{
	uint8_t value ;

	value = ( ( uint8_t )(pGPIOx->IDR >> PinNumber) & 0x00000001 );

	return value ;
}


/*********************************************************************
 * @fn      		  - GPIO_ReadFromInputPort
 *
 * @brief             - This function reads the state of the entire 16-bit input data register (IDR) of a GPIO port.
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral (e.g., GPIOA, GPIOB, etc.)
 *
 * @return            - The 16-bit digital status of all pins on the specified port.
 *
 * @Note              - none
 */
uint16_t GPIO_ReadFromInputport(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value ;

	value = ( uint16_t )pGPIOx->IDR;

	return value ;



}


/*********************************************************************
 * @fn      		  - GPIO_WriteToOutputPin
 *
 * @brief             - This function writes a value (HIGH or LOW) to a specific GPIO pin.
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - PinNumber: The specific pin number to write to (0 to 15)
 * @param[in]         - Value: Macros for pin state (GPIO_PIN_SET or GPIO_PIN_RESET)
 *
 * @return            - none
 *
 * @Note              - safely manipulates a single bit without affecting other pins.
 */

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t Value)
{
	if (Value == GPIO_PIN_SET )
	{
		// Write 1 to the output data register at the bit field corresponding to the pin
		pGPIOx->ODR |= (1<< PinNumber);
	}else
	{
		// Write 0
		pGPIOx->ODR &= ~(1<< PinNumber);

	}


}



/*********************************************************************************************
 * @fn							-  GPIO_WriteTOOutputPort
 *
 * @brief						- This Function writes a 16 bit value directly to the entire GPIO Output data register ( ODR )
 *
 * @param[in]					- base address of the GPIO peripheral
 * @param[in]					- Value : The 16-bit value to be written to the output port
 * @return						- none
 *
 * @Note						- This will overwrite the state of all 16 pins od the specified gpio port
 */




void GPIO_WriteTOOutputPort(GPIO_RegDef_t *pGPIOx,uint16_t Value)
{
		pGPIOx->ODR = Value ;


}



/*********************************************************************
 * @fn      		  - GPIO_ToggleOutputPin
 *
 * @brief             - This function toggles (inverts) the state of a specific GPIO pin.
 *
 * @param[in]         - pGPIOx: Base address of the GPIO peripheral
 * @param[in]         - PinNumber: The specific pin number to toggle (0 to 15)
 *
 * @return            - none
 *
 * @Note              - none
 */




void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{

	pGPIOx->ODR ^= (1 << PinNumber );  //  ^ this is XOR operator : when input a and b are same then output is 0  when differnt output is 1

}

/*********************************************************************************************
 * @fn							-  GPIO_IRQInterruptConfig
 *
 * @brief						- This Function
 *
 * @param[in]					- base address of the GPIO peripheral
 *
 * @return						- none
 *
 * @Note						- none
 */





/*
 * IRQ Configuration and ISR Handling
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi)
{

	if ( EnorDi == ENABLE )
	{
		if ( IRQNumber <= 31 )
		{

			// program ISER0 register
			*NVIC_ISER0 |= ( 1 << IRQNumber );

		}else if ( IRQNumber >31 && IRQNumber < 64 ) // 32-63
		{

			// program ISER1 register
			*NVIC_ISER1 |= ( 1 << IRQNumber % 32 );

		}else if ( IRQNumber >= 64 && IRQNumber <96 )
		{

			//program ISER2 register
			*NVIC_ISER2 |= ( 1 << IRQNumber % 64 );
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
 * @fn							-  GPIO_IRQHandling
 *
 * @brief						- This Function
 *
 * @param[in]					- base address of the GPIO peripheral
 *
 * @return						- none
 *
 * @Note						- none
 */



void GPIO_IRQPriorityConfig( uint8_t IRQNumber , uint32_t IRQPriority )
{
	// 1. First lets find out the IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	uint8_t shift_amount = ( 8 * iprx_section ) + ( 8 - NO_PR_BITS_IMPLEMENTED ) ;
	*(NVIC_PR_BASE_ADDR + iprx ) |= ( IRQPriority << ( shift_amount ) ) ;

}


/*********************************************************************************************
 * @fn							-  GPIO_IRQHandling
 *
 * @brief						- This Function
 *
 * @param[in]					- base address of the GPIO peripheral
 *
 * @return						- none
 *
 * @Note						- none
 */


void GPIO_IRQHandling(uint8_t PinNumber)
{
	// clear the EXTI PR register corresponding to the pin number

	if ( EXTI->PR & ( 1 << PinNumber ))
	{
		// clear
		EXTI->PR |= ( 1 << PinNumber ) ;
	}
}







