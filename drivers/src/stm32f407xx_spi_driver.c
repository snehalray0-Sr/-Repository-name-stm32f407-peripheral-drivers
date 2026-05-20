#include "stm32f407xx_spi_driver.h"
/* Private helper function prototypes */
static void spi_txe_interrupt_handle(SPI_Handle_t *pHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pHandle);
/*********************************************************************
 * @fn      		  - SPI_PeriClockControl
 * @brief             - Enables or disables peripheral clock for the given SPI port
 * @param[in]         - Base address of the SPI peripheral
 * @param[in]         - ENABLE or DISABLE macro
 * @return            - None
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_EN();
		}else if (pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}else if (pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_DI();
		}else if (pSPIx == SPI2)
		{
			SPI2_PCLK_DI();
		}else if (pSPIx == SPI3)
		{
			SPI3_PCLK_DI();
		}
	}
}

/*********************************************************************
 * @fn      		  - SPI_Init
 * @brief             - Initializes the SPI peripheral registers based on user configs
 * @param[in]         - Pointer to the SPI_Handle_t structure
 * @return            - None
 */
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	// Peripheral Clock Control must be enabled before configuring registers
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	// First configure the SPI_CR1 register
	uint32_t tempreg = 0;

	// 1. Configure the device mode (Master/Slave)
	tempreg |= (pSPIHandle->SPIConfig.SPI_DeviceMode << 2);

	// 2. Configure the bus configuration
	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		// BIDI MODE should be cleared
		tempreg &= ~(1 << 15);
	}else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		// BIDI MODE should be set
		tempreg |= (1 << 15);
	}else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		// BIDI MODE should be cleared
		tempreg &= ~(1 << 15);
		// RXONLY bit must be set
		tempreg |= (1 << 10);
	}

	// 3. Configure the SPI clock speed (Baud rate prescaler)
	tempreg |= (pSPIHandle->SPIConfig.SPI_SclkSpeed << 3);

	// 4. Configure the DFF (Data Frame Format)
	tempreg |= (pSPIHandle->SPIConfig.SPI_DFF << 11);

	// 5. Configure the CPOL
	tempreg |= (pSPIHandle->SPIConfig.SPI_CPOL << 1);

	// 6. Configure the CPHA
	tempreg |= (pSPIHandle->SPIConfig.SPI_CPHA << 0);

	// 7. Configure the SSM (Software Slave Management)
	tempreg |= (pSPIHandle->SPIConfig.SPI_SSM << 9);

	pSPIHandle->pSPIx->CR1 = tempreg;
}

/*********************************************************************
 * @fn      		  - SPI_DeInit
 * @brief             - Resets the registers of the specific SPI peripheral using RCC reset bits
 * @param[in]         - Base address of the SPI peripheral
 * @return            - None
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
	if(pSPIx == SPI1)
	{
		SPI1_REG_RESET();
	}else if (pSPIx == SPI2)
	{
		SPI2_REG_RESET();
	}else if (pSPIx == SPI3)
	{
		SPI3_REG_RESET();
	}
}

/*********************************************************************
 * @fn      		  - SPI_GetFlagStatus
 * @brief             - Helper function to check the status of specific flags in Status Register (SR)
 * @param[in]         - Base address of the SPI peripheral
 * @param[in]         - Flag name macro (e.g., SPI_TXE_FLAG)
 * @return            - Flag Status (SET or RESET)
 */
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/*********************************************************************
 * @fn      		  - SPI_SendData
 * @brief             - Transmits data over SPI (Blocking/Polling mode)
 * @param[in]         - Base address of the SPI peripheral
 * @param[in]         - Pointer to the transmission buffer
 * @param[in]         - Length of data in bytes
 * @return            - None
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	while(Len > 0)
	{
		// 1. Wait until TXE (Transmit buffer empty) flag is SET
		while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);

		// 2. Check the DFF bit in CR1 to find if it is 8-bit or 16-bit transmission
		if( (pSPIx->CR1 & (1 << 11) ) )
		{
			// 16-bit DFF: Load 2 bytes of data into the Data Register (DR)
			pSPIx->DR = *((uint16_t*)pTxBuffer);
			Len--;
			Len--;
			(uint16_t*)pTxBuffer++; // Increment pointer to next 16-bit block
		}
		else
		{
			// 8-bit DFF: Load 1 byte of data into DR
			pSPIx->DR = *pTxBuffer;
			Len--;
			pTxBuffer++; // Increment pointer to next byte
		}
	}
}

/*********************************************************************
 * @fn      		  - SPI_ReceiveData
 * @brief             - Receives data over SPI (Blocking/Polling mode)
 * @param[in]         - Base address of the SPI peripheral
 * @param[in]         - Pointer to the reception buffer
 * @param[in]         - Length of data in bytes
 * @return            - None
 */
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	while(Len > 0)
	{
		// 1. Wait until RXNE (Receive buffer not empty) flag is SET
		while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

		// 2. Check the DFF bit in CR1
		if( (pSPIx->CR1 & (1 << 11) ) )
		{
			// 16-bit DFF: Read 2 bytes from DR to data buffer
			*((uint16_t*)pRxBuffer) = pSPIx->DR;
			Len--;
			Len--;
			(uint16_t*)pRxBuffer++;
		}
		else
		{
			// 8-bit DFF: Read 1 byte from DR
			*pRxBuffer = pSPIx->DR;
			Len--;
			pRxBuffer++;
		}
	}
}

/*********************************************************************
 * @fn      		  - SPI_PeripheralControl
 * @brief             - Toggles the SPE (SPI Enable) bit in CR1 to turn the peripheral on/off
 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= (1 << 6); // Set SPE bit
	}else
	{
		pSPIx->CR1 &= ~(1 << 6); // Clear SPE bit
	}
}

/*********************************************************************
 * @fn      		  - SPI_SSIConfig
 * @brief             - Sets or clears SSI bit to simulate hardware slave select signal
 */
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= (1 << 8); // Set SSI bit
	}else
	{
		pSPIx->CR1 &= ~(1 << 8); // Clear SSI bit
	}
}

/*********************************************************************
 * @fn      		  - SPI_SSOEConfig
 * @brief             - Sets or clears SSOE bit to configure SS pin output behavior
 */
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR2 |= (1 << 2); // Set SSOE bit
	}else
	{
		pSPIx->CR2 &= ~(1 << 2); // Clear SSOE bit
	}
}

/*********************************************************************
 * @fn      		  - SPI_IRQConfig
 * @brief             - Configures processor-side interrupt lines in the ARM Cortex NVIC
 */
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	// Same implementation strategy as your GPIO NVIC configuration code
	if(EnorDi == ENABLE)
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ISER0 |= (1 << IRQNumber);
		}else if(IRQNumber > 31 && IRQNumber < 64)
		{
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			*NVIC_ISER2 |= (1 << (IRQNumber % 32));
		}
	}
	else
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ICER0 |= (1 << IRQNumber);
		}else if(IRQNumber > 31 && IRQNumber < 64)
		{
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			*NVIC_ICER2 |= (1 << (IRQNumber % 32));
		}
	}
}

/*********************************************************************
 * @fn      		  - SPI_IRQPriorityConfig
 * @brief             - Set the priority value of a given SPI IRQ line
 */
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority)
{
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (iprx_section * 8) + (8 - NO_PR_BITS_IMPLEMENTED);

	*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);

}


uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;

	if(state != SPI_BUSY_IN_TX) // Note: Make sure this checks SPI_BUSY_IN_TX to match the state lock
	{
		// 1 . Save the Tx buffer address and Len information in some global variables
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen = Len;

		// 2.  Mark the SPI state as busy in transmission so that
		//     no other code can take over same SPI peripheral until transmission is over
		pSPIHandle->TxState = SPI_BUSY_IN_TX;

		// 3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_TXEIE );
	}

 return state ;
}


uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t state = pSPIHandle->RxState;

	if(state != SPI_BUSY_IN_RX)
	{
		// 1 . Save the Rx buffer address and Len information in your handle variables
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;

		// 2.  Mark the SPI state as busy in reception so that
		//     no other code can take over same SPI peripheral until reception is over
		pSPIHandle->RxState = SPI_BUSY_IN_RX;

		// 3. Enable the RXNEIE control bit to get an interrupt whenever the RXNE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE );
	}

	// 4. Data Reception will be handled by the ISR code
	return state;
}


















/*********************************************************************
 * @fn      		  - SPI_IRQHandling
 * @brief             - Unimplemented stub for this exercises block (for handling non-blocking / IT mode)
 */
void SPI_IRQHandling(SPI_Handle_t *pHandle)// This function should be inside spi2_IRQhadler which called during and interrupt
{
	uint8_t temp1, temp2;

	//=========================================================================
	// 1. Check for TXE (Transmit Buffer Empty) Event
	//=========================================================================
	// Check if the physical TXE flag is set in the Status Register
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_TXE );
	// Check if the TXEIE interrupt enable switch is turned ON in CR2
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_TXEIE );

	if( temp1 && temp2 )
	{
		// Handle TXE event by moving the next data byte to the DR register
		spi_txe_interrupt_handle(pHandle);
	}

	//=========================================================================
	// 2. Check for RXNE (Receive Buffer Not Empty) Event
	//=========================================================================
	// Check if the physical RXNE flag is set in the Status Register
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_RXNE );
	// Check if the RXNEIE interrupt enable switch is turned ON in CR2
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_RXNEIE );

	if( temp1 && temp2 )
	{
		// Handle RXNE event by pulling the arrived byte out of the DR register
		spi_rxne_interrupt_handle(pHandle);
	}

	//=========================================================================
	// 3. Check for OVR (Overrun Error) Event
	//=========================================================================
	// Check if an overrun error flag is latched in the Status Register
	temp1 = pHandle->pSPIx->SR & ( 1 << SPI_SR_OVR );
	// Overrun interrupts are tied to the RXNEIE master control bit switch
	temp2 = pHandle->pSPIx->CR2 & ( 1 << SPI_CR2_RXNEIE );

	if( temp1 && temp2 )
	{
		// Handle the overrun error to clean and reset the reception path
		spi_ovr_err_interrupt_handle(pHandle);
	}
}












/*********************************************************************
 * @fn      		  - spi_txe_interrupt_handle
 * @brief             - Private helper to handle Transmit Buffer Empty interrupts
 * @param[in]         - Pointer to the SPI configurations handle structure
 */
static void spi_txe_interrupt_handle(SPI_Handle_t *pHandle)
{
	// 1. Check the DFF (Data Frame Format) bit in the CR1 register
	if ( (pHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF )) )
	{
		// 16-Bit Data Frame Format: Load 2 bytes of data into the Data Register
		pHandle->pSPIx->DR = *((uint16_t*)pHandle->pTxBuffer);
		pHandle->TxLen -= 2;          // Decrement length by 2 bytes
		pHandle->pTxBuffer += 2;      // Move buffer pointer forward twice
	}
	else
	{
		// 8-Bit Data Frame Format: Load a single byte of data into the Data Register
		pHandle->pSPIx->DR = *pHandle->pTxBuffer;
		pHandle->TxLen--;             // Decrement length by 1 byte
		pHandle->pTxBuffer++;         // Move buffer pointer forward once
	}

	// 2. Check if the transmission packet is completely finished
	if (!pHandle->TxLen)
	{
		// TxLen is 0! Prevent the interrupt from firing endlessly by disabling TXEIE
		pHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_TXEIE );

		// Clear out application variables to completely reset the TX channel state
		pHandle->pTxBuffer = NULL;
		pHandle->TxState = SPI_READY;

		// Notify the application layer that transmission is 100% complete
		SPI_ApplicationEventCallback(pHandle, SPI_EVENT_TX_CMPLT);
	}
}


/*********************************************************************
 * @fn      		  - spi_rxne_interrupt_handle
 * @brief             - Private helper to handle Receive Buffer Not Empty interrupts
 * @param[in]         - Pointer to the SPI configurations handle structure
 */
static void spi_rxne_interrupt_handle(SPI_Handle_t *pHandle)
{
	// 1. Check the DFF (Data Frame Format) bit in the CR1 register
	if ( (pHandle->pSPIx->CR1 & ( 1 << SPI_CR1_DFF )) )
	{
		// 16-Bit Data Frame Format: Read 2 bytes out of the Data Register
		*((uint16_t*)pHandle->pRxBuffer) = (uint16_t)pHandle->pSPIx->DR;
		pHandle->RxLen -= 2;          // Decrement expected length by 2 bytes
		pHandle->pRxBuffer += 2;      // Move destination pointer forward twice
	}
	else
	{
		// 8-Bit Data Frame Format: Read 1 byte out of the Data Register
		*pHandle->pRxBuffer = (uint8_t)pHandle->pSPIx->DR;
		pHandle->RxLen--;             // Decrement expected length by 1 byte
		pHandle->pRxBuffer++;         // Move destination pointer forward once
	}

	// 2. Check if the expected reception packet is completely collected
	if (!pHandle->RxLen)
	{
		// Shut down reception interrupts by clearing the RXNEIE bit
		pHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_RXNEIE );

		// Clear out application variables to reset the RX channel state
		pHandle->pRxBuffer = NULL;
		pHandle->RxState = SPI_READY;

		// Notify the application layer that fresh data is waiting in the array
		SPI_ApplicationEventCallback(pHandle, SPI_EVENT_RX_CMPLT);
	}
}



/*********************************************************************
 * @fn      		  - spi_ovr_err_interrupt_handle
 * @brief             - Private helper to handle Overrun Data Error interrupts
 * @param[in]         - Pointer to the SPI configurations handle structure
 */
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pHandle)
{
	uint8_t temp;

	// 1. Clear the OVR flag using the hardware-defined sequence:
	//    Step A: Read from the Data Register (DR)
	//    Step B: Read from the Status Register (SR)
	if (pHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pHandle->pSPIx->DR;
		temp = pHandle->pSPIx->SR;
	}
	(void)temp; // Prevent unused variable compiler warnings

	// 2. Clear out application state variables to free up the peripheral channel
	pHandle->pRxBuffer = NULL;
	pHandle->RxLen = 0;
	pHandle->RxState = SPI_READY;

	// 3. Inform the main application that an overrun event corrupted data
	SPI_ApplicationEventCallback(pHandle, SPI_EVENT_OVR_ERR);
}












//SPI_Handle_t mySPI2Handle;          // The actual structure variable
//SPI_Handle_t *pHandle = &mySPI2Handle; // A pointer variable holding its address



__attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv)
{
	// This is a weak implementation . the application may override this function.
}
