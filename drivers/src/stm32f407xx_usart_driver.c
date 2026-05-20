#include "stm32f407xx_usart_driver.h"
#include "stm32f407xx_usart_driver.h"

/**
 * @brief  Enables or Disables the peripheral clock gate for a given USART/UART instance.
 * @param  pUSARTx : Base address of the USART peripheral.
 * @param  EnorDi  : ENABLE or DISABLE macro definitions.
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(pUSARTx == USART1)      USART1_PCLK_EN();  /* Calls macro for APB2 Bit 4 */
        else if(pUSARTx == USART2) USART2_PCLK_EN();  /* Calls macro for APB1 Bit 17 */
        else if(pUSARTx == USART3) USART3_PCLK_EN();  /* Calls macro for APB1 Bit 18 */
        else if(pUSARTx == UART4)  UART4_PCLK_EN();   /* Calls macro for APB1 Bit 19 */
        else if(pUSARTx == UART5)  UART5_PCLK_EN();   /* Calls macro for APB1 Bit 20 */
        else if(pUSARTx == USART6) USART6_PCLK_EN();  /* Calls macro for APB2 Bit 5 */
    }
    else
    {
        if(pUSARTx == USART1)      USART1_PCLK_DI();
        else if(pUSARTx == USART2) USART2_PCLK_DI();
        else if(pUSARTx == USART3) USART3_PCLK_DI();
        else if(pUSARTx == UART4)  UART4_PCLK_DI();
        else if(pUSARTx == UART5)  UART5_PCLK_DI();
        else if(pUSARTx == USART6) USART6_PCLK_DI();
    }
}



uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx , uint32_t FlagName)
{
    if(pUSARTx->SR & FlagName)
    {
        return FLAG_SET;
    }
    return FLAG_RESET;
}








void USART_Init(USART_Handle_t *pUSARTHandle)
{
    // Temporary variable to hold register bit field manipulations
    uint32_t tempreg = 0;

/******************************** Configuration of CR1 ******************************************/

    // 1. Implement the code to enable the Clock for given USART peripheral
    USART_PeriClockControl(pUSARTHandle->pUSARTx, ENABLE);

    // 2. Enable USART Tx and Rx engines according to the USART_Mode configuration item
    if ( pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_RX)
    {
        // Implement the code to enable the Receiver bit field
        tempreg |= (1 << USART_CR1_RE);
    }
    else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_TX)
    {
        // Implement the code to enable the Transmitter bit field
        tempreg |= ( 1 << USART_CR1_TE );
    }
    else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TXRX)
    {
        // Implement the code to enable both Transmitter and Receiver bit fields
        tempreg |= ( ( 1 << USART_CR1_RE) | ( 1 << USART_CR1_TE) );
    }

    // 3. Implement the code to configure the Word length configuration item
    tempreg |= (pUSARTHandle->USART_Config.USART_WordLength << USART_CR1_M);

    // 4. Configuration of parity control bit fields
    if ( pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
    {
        // Implement the code to enable the parity control (PCE = Parity Control Enable)
        tempreg |= ( 1 << USART_CR1_PCE);

        // Implement the code to enable EVEN parity
        // Not required because by default EVEN parity will be selected once you enable the parity control (PS = 0)
    }
    else if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD )
    {
        // Implement the code to enable the parity control
        tempreg |= ( 1 << USART_CR1_PCE);

        // Implement the code to enable ODD parity (PS = Parity Selection bit set to 1)
        tempreg |= ( 1 << USART_CR1_PS);
    }

    // 5. Program the CR1 register
    pUSARTHandle->pUSARTx->CR1 = tempreg;

/******************************** Configuration of CR2 ******************************************/

    tempreg = 0;

    // 1. Implement the code to configure the number of stop bits inserted during USART frame transmission
    tempreg |= (pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP);

    // 2. Program the CR2 register
    pUSARTHandle->pUSARTx->CR2 = tempreg;

/******************************** Configuration of CR3 ******************************************/

    tempreg = 0;

    // 1. Configuration of USART hardware flow control
    // Change from USART_HW_FLOW_CTS to:
    if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTS)
    {
        // Implement the code to enable CTS flow control
        tempreg |= ( 1 << USART_CR3_CTSE);
    }
    else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_RTS)
    {
        // Implement the code to enable RTS flow control
        tempreg |= ( 1 << USART_CR3_RTSE);
    }
    else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTS_RTS)
    {
        // Implement the code to enable both CTS and RTS Flow control
        tempreg |= ( 1 << USART_CR3_CTSE);
        tempreg |= ( 1 << USART_CR3_RTSE);
    }

    // 2. Program the CR3 register
    pUSARTHandle->pUSARTx->CR3 = tempreg;
}



void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
    //Variable to hold the APB clock
    uint32_t PCLKx;

    uint32_t usartdiv;

    //variables to hold Mantissa and Fraction values
    uint32_t M_part, F_part;

    uint32_t tempreg = 0;

    //Get the value of APB bus clock into the variable PCLKx
    if(pUSARTx == USART1 || pUSARTx == USART6)
    {
        //USART1 and USART6 are hanging on APB2 bus
        PCLKx = RCC_GetPCLK2Value();
    }
    else
    {
        //USART2, USART3, UART4, UART5 hang on APB1 bus
       PCLKx = RCC_GetPCLK1Value();
    }

    //Check for OVER8 configuration bit (Bit position 15 in CR1)
    if(pUSARTx->CR1 & (1 << USART_CR1_OVER8))
    {
        //OVER8 = 1 , over sampling by 8
        usartdiv = ((25 * PCLKx) / (2 * BaudRate));
    }
    else
    {
        //OVER8 = 0 , over sampling by 16
        usartdiv = ((25 * PCLKx) / (4 * BaudRate));
    }

    //Calculate the Mantissa part
    M_part = usartdiv / 100;

    //Place the Mantissa part in appropriate bit position . refer USART_BRR (Bits 4 to 15)
    tempreg |= M_part << 4;

    //Extract the fraction remainder part
    F_part = (usartdiv - (M_part * 100));

    //Calculate the final fractional binary value
    if(pUSARTx->CR1 & ( 1 << USART_CR1_OVER8))
    {
        //OVER8 = 1 , over sampling by 8: multiply remainder by 8
        //+50 is added for rounding off to the nearest integer cleanly
        F_part = ((( F_part * 8) + 50) / 100) & ((uint8_t)0x07); // 3-bit fraction mask
    }
    else
    {
        //OVER8 = 0 , over sampling by 16: multiply remainder by 16
        F_part = ((( F_part * 16) + 50) / 100) & ((uint8_t)0x0F); // 4-bit fraction mask
    }

    //Place the fractional part in appropriate bit position . refer USART_BRR (Bits 0 to 3)
    tempreg |= F_part;

    //copy the value of tempreg into BRR register
    pUSARTx->BRR = tempreg;
}

// Prescaler lookup arrays to save memory footprint and map register bits cleanly
uint16_t AHB_PreScaler[8]  = {2, 4, 8, 16, 64, 128, 256, 512};
uint8_t  APB1_PreScaler[4] = {2, 4, 8, 16};
uint8_t  APB2_PreScaler[4] = {2, 4, 8, 16};

/**
 * @brief  Calculates the current clock frequency of the APB1 Peripheral Bus (PCLK1).
 * @return Frequency in Hz
 */
uint32_t RCC_GetPCLK1Value(void)
{
    uint32_t pclk1, SystemClk;
    uint8_t clksrc, temp, ahbp, apb1p;

    //------------------------------------------------------------------
    // STAGE 1: Determine the main System Clock (SystemClk) Source
    //------------------------------------------------------------------
    // Isolate bits 2 and 3 (SWS: System clock switch status)
    clksrc = ((RCC->CFGR >> 2) & 0x3); /*extracting bits*/

    if (clksrc == 0)
    {
        // HSI internal oscillator is selected (16MHz)
        SystemClk = 16000000;
    }
    else if (clksrc == 1)
    {
        // HSE external crystal oscillator is selected (Typically 8MHz)
        SystemClk = 8000000;
    }
    else if (clksrc == 2)
    {
        // PLL is selected as system clock source
       // SystemClk = RCC_GetPLLOutputClock();
    }

    //------------------------------------------------------------------
    // STAGE 2: Calculate the AHB Bus Prescaler Division Factor (ahbp)
    //------------------------------------------------------------------
    // Isolate bits 4 to 7 (HPRE: AHB prescaler)
    temp = ((RCC->CFGR >> 4) & 0xF);

    if (temp < 8)
    {
        // Values 0xxx mean system clock is not divided (Prescaler = 1)
        ahbp = 1;
    }
    else
    {
        // Values 1000 to 1111 correspond to divisions 2 to 512
        // Subtracting 8 maps values 8-15 perfectly to array indices 0-7
        ahbp = AHB_PreScaler[temp - 8];
    }

    //------------------------------------------------------------------
    // STAGE 3: Calculate the APB1 Bus Prescaler Division Factor (apb1p)
    //------------------------------------------------------------------
    // Isolate bits 10 to 12 (PPRE1: APB low-speed prescaler)
    temp = ((RCC->CFGR >> 10) & 0x7);

    if (temp < 4)
    {
        // Values 0xx mean AHB clock is not divided (Prescaler = 1)
        apb1p = 1;
    }
    else
    {
        // Values 100 to 111 correspond to divisions 2 to 16
        // Subtracting 4 maps values 4-7 perfectly to array indices 0-3
        apb1p = APB1_PreScaler[temp - 4];
    }

    //------------------------------------------------------------------
    // STAGE 4: Run the division tree pipeline calculation
    //------------------------------------------------------------------
    pclk1 = (SystemClk / ahbp) / apb1p;

    return pclk1;
}

/**
 * @brief  Calculates the current clock frequency of the APB2 Peripheral Bus (PCLK2).
 * @return Frequency in Hz
 */
uint32_t RCC_GetPCLK2Value(void)
{
    uint32_t pclk2, SystemClk;
    uint8_t clksrc, temp, ahbp, apb2p;

    //------------------------------------------------------------------
    // STAGE 1: Determine the main System Clock (SystemClk) Source
    //------------------------------------------------------------------
    // Isolate bits 2 and 3 (SWS: System clock switch status)
    clksrc = ((RCC->CFGR >> 2) & 0x3);

    if (clksrc == 0)
    {
        SystemClk = 16000000;
    }
    else if (clksrc == 1)
    {
        SystemClk = 8000000;
    }
    else if (clksrc == 2)
    {
       // SystemClk = RCC_GetPLLOutputClock();
    }

    //------------------------------------------------------------------
    // STAGE 2: Calculate the AHB Bus Prescaler Division Factor (ahbp)
    //------------------------------------------------------------------
    // Isolate bits 4 to 7 (HPRE: AHB prescaler)
    temp = ((RCC->CFGR >> 4) & 0xF);

    if (temp < 8)
    {
        ahbp = 1;
    }
    else
    {
        ahbp = AHB_PreScaler[temp - 8];
    }

    //------------------------------------------------------------------
    // STAGE 3: Calculate the APB2 Bus Prescaler Division Factor (apb2p)
    //------------------------------------------------------------------
    // Isolate bits 13 to 15 (PPRE2: APB high-speed prescaler)
    temp = ((RCC->CFGR >> 13) & 0x7);

    if (temp < 4)
    {
        // Values 0xx mean AHB clock is not divided (Prescaler = 1)
        apb2p = 1;
    }
    else
    {
        // Values 100 to 111 correspond to divisions 2 to 16
        // Subtracting 4 maps values 4-7 perfectly to array indices 0-3
        apb2p = APB2_PreScaler[temp - 4];
    }

    //------------------------------------------------------------------
    // STAGE 4: Run the division tree pipeline calculation
    //------------------------------------------------------------------
    pclk2 = (SystemClk / ahbp) / apb2p;

    return pclk2;
}

void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
{
    uint16_t *pdata;

    // Loop over until "Len" number of bytes are transferred
    for(uint32_t i = 0 ; i < Len; i++)
    {
        // Implement the code to wait until TXE flag is set in the SR
        while(! USART_GetFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_TXE));

        // Check the USART_WordLength item for 9BIT or 8BIT in a frame
        if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
        {
            // if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits
            pdata = (uint16_t*) pTxBuffer;
            pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t)0x01FF);

            // check for USART_ParityControl
            if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
            {
                // No parity is used in this transfer. so, 9bits of user data will be sent
                // Implement the code to increment pTxBuffer twice
                pTxBuffer++;
                pTxBuffer++;
            }
            else
            {
                // Parity bit is used in this transfer . so , 8bits of user data will be sent
                // The 9th bit will be replaced by parity bit by the hardware
                pTxBuffer++;
            }
        }
        else
        {
            // This is 8bit data transfer
            pUSARTHandle->pUSARTx->DR = (*pTxBuffer & (uint8_t)0xFF);

            // Implement the code to increment the buffer address
            pTxBuffer++;
        }
    }

    // Implement the code to wait till TC flag is set in the SR
    while( ! USART_GetFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_TC));
}

void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
    // Loop over until "Len" number of bytes are transferred
    for(uint32_t i = 0 ; i < Len; i++)
    {
        // Implement the code to wait until RXNE flag is set in the SR
        while(! USART_GetFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_RXNE));

        // Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
        if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
        {
            // We are going to receive 9bit data in a frame

            // check are we using USART_ParityControl control or not
            if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
            {
                // No parity is used. so, all 9bits will be of user data

                // read only first 9 bits. so, mask the DR with 0x01FF
                *((uint16_t*) pRxBuffer) = (pUSARTHandle->pUSARTx->DR & (uint16_t)0x01FF);

                // Now increment the pRxBuffer two times
                pRxBuffer++;
                pRxBuffer++;
            }
            else
            {
                // Parity is used, so, 8bits will be of user data and 1 bit is parity
                *pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t)0xFF);

                // Increment the pRxBuffer
                pRxBuffer++;
            }
        }
        else
        {
            // We are going to receive 8bit data in a frame

            // check are we using USART_ParityControl control or not
            if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
            {
                // No parity is used , so all 8bits will be of user data

                // read 8 bits from DR
                *pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t)0xFF);
            }
            else
            {
                // Parity is used, so , 7 bits will be of user data and 1 bit is parity

                // read only 7 bits , hence mask the DR with 0X7F
                *pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t)0x7F);
            }

            // increment the pRxBuffer
            pRxBuffer++;
        }
    }
}

/*Steps to do Data Transmission
Program the M bit in USART_CR1 to define the word length

Program the number of stop bits in USART_CR2 register.

Select the desired baud rate using the USART_BRR register

Set the TE bit in USART_CR1 to enable the transmit block..

Enable the USART by writing the UE bit in USART_CR1

Now if txe flag is set , then Write the data byte to send , in the USART_DR register .

After writing the last data into the USART_DR register, wait until TC=1

Steps to do Data Reception
Program the M bit in USART_CR1 to define the word length

Program the number of stop bits in USART_CR2 register.

Select the desired baud rate using the USART_BRR register

Enable the USART by writing the UE bit in USART_CR1

Set the RE bit in the USART_CR1 register , which enables the receiver block of the usart peripheral

When a character is received, wait till The RXNE bit is set and read the data byte from the data register*/






uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
{
    uint8_t txstate = pUSARTHandle->TxBusyState;

    if(txstate != USART_BUSY_IN_TX)
    {
        pUSARTHandle->TxLen = Len;
        pUSARTHandle->pTxBuffer = pTxBuffer;
        pUSARTHandle->TxBusyState = USART_BUSY_IN_TX;

        // Implement the code to enable interrupt for TXE (Transmit Data Register Empty)
        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TXEIE);

        // Implement the code to enable interrupt for TC (Transmission Complete)
        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TCIE);
    }

    return txstate;
}

uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
    uint8_t rxstate = pUSARTHandle->RxBusyState;

    if(rxstate != USART_BUSY_IN_RX)
    {
        pUSARTHandle->RxLen = Len;
        pUSARTHandle->pRxBuffer = pRxBuffer;
        pUSARTHandle->RxBusyState = USART_BUSY_IN_RX;

        // Implement the code to enable interrupt for RXNE (Receive Data Register Not Empty)
        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_RXNEIE);
    }

    return rxstate;
}
/**
 * @brief  Enables or Disables a specific USART interrupt line inside the ARM Cortex NVIC.
 * @param  IRQNumber : The unique position index of the peripheral interrupt vector.
 * @param  EnorDi    : ENABLE or DISABLE.
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(IRQNumber <= 31)
        {
            // Program ISER0 register (IRQs 0 to 31)
            *NVIC_ISER0 |= (1 << IRQNumber);
        }
        else if(IRQNumber > 31 && IRQNumber < 64)
        {
            // Program ISER1 register (IRQs 32 to 63)
            *NVIC_ISER1 |= (1 << (IRQNumber % 32));
        }
        else if(IRQNumber >= 64 && IRQNumber < 96)
        {
            // Program ISER2 register (IRQs 64 to 95)
            *NVIC_ISER2 |= (1 << (IRQNumber % 32));
        }
    }
    else
    {
        if(IRQNumber <= 31)
        {
            // Program ICER0 register (IRQs 0 to 31)
            *NVIC_ICER0 |= (1 << IRQNumber);
        }
        else if(IRQNumber > 31 && IRQNumber < 64)
        {
            // Program ICER1 register (IRQs 32 to 63)
            *NVIC_ICER1 |= (1 << (IRQNumber % 32));
        }
        else if(IRQNumber >= 64 && IRQNumber < 96)
        {
            // Program ICER2 register (IRQs 64 to 95)
            *NVIC_ICER2 |= (1 << (IRQNumber % 32));
        }
    }
}

/**
 * @brief  Configures the priority layer value for a specific USART IRQ vector block.
 * @param  IRQNumber   : The target interrupt vector index position.
 * @param  IRQPriority : Priority level value (typically 0 to 15 for STM32F4).
 */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    // 1. Find the correct IPR register section out of the blocks available
    uint8_t iprx = IRQNumber / 4;

    // 2. Locate the specific 8-bit section slot inside that 32-bit register width
    uint8_t iprx_section = IRQNumber % 4;

    // 3. Shift the priority value to match the upper 4 bits implemented by ST silicon
    //    Each section width is 8 bits, so we shift by: (iprx_section * 8) + 4
    uint8_t shift_amount = (iprx_section * 8) + (8 - NO_PR_BITS_IMPLEMENTED); // STM32F4 implements 4 bits

    // Calculate memory target address offset directly from the IPR base pointer array
    uint32_t *pNVIC_IPR = (uint32_t*)(NVIC_PR_BASE_ADDR + (iprx * 4));

    // Clear the old 8-bit priority value field first to avoid bit bleeding, then inject new value
    *pNVIC_IPR &= ~(0xFF << (iprx_section * 8));
    *pNVIC_IPR |= (IRQPriority << shift_amount);
}





/*********************************************************************
 * @fn                - USART_IRQHandler
 *
 * @brief             - Centralized Interrupt Handling Engine for USART Events and Errors.
 *
 * @param[in]         - Pointer to the handle structure configuration tracking active states.
 *
 * @return            - none
 */
void USART_IRQHandling(USART_Handle_t *pUSARTHandle)
{
    uint32_t temp1, temp2, temp3;
    uint16_t *pdata;

/*************************Check for TC flag ********************************************/

    // 1. Check the state of the TC (Transmission Complete) bit in the SR
    temp1 = pUSARTHandle->pUSARTx->SR & (1 << USART_SR_TC);

    // 2. Check the state of TCIE (Transmission Complete Interrupt Enable) bit in CR1
    temp2 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_TCIE);

    if(temp1 && temp2)
    {
        // This interrupt was triggered because of a Transmission Complete (TC) event
        if (pUSARTHandle->TxBusyState == USART_BUSY_IN_TX)
        {
            // Check the TxLen. If it is zero, then close the data transmission loop
            if(pUSARTHandle->TxLen == 0)
            {
                // Clear the TC status flag inside the SR register
                pUSARTHandle->pUSARTx->SR &= ~(1 << USART_SR_TC);

                // Clear the TCIE control bit inside CR1 to prevent re-triggering interrupts
                pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TCIE);

                // Reset the active application state memory
                pUSARTHandle->TxBusyState = USART_READY;

                // Reset Buffer tracking pointer destination address back to NULL
                pUSARTHandle->pTxBuffer = NULL;

                // Reset the tracking array stream length to zero
                pUSARTHandle->TxLen = 0;

                // Invoke application callback with event token USART_EVENT_TX_CMPLT
                USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_TX_CMPLT);
            }
        }
    }

/*************************Check for TXE flag ********************************************/

    // 1. Check the state of TXE (Transmit Data Register Empty) bit in the SR
    temp1 = pUSARTHandle->pUSARTx->SR & (1 << USART_SR_TXE);

    // 2. Check the state of TXEIE (TX Data Register Empty Interrupt Enable) bit in CR1
    temp2 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_TXEIE);

    if(temp1 && temp2)
    {
        // This interrupt was triggered because the Transmit Data Register is Empty (TXE)
        if(pUSARTHandle->TxBusyState == USART_BUSY_IN_TX)
        {
            // Keep pumping data bytes out to DR until our counter drops to zero
            if(pUSARTHandle->TxLen > 0)
            {
                // Check the configured frame size length parameters (8-bit vs 9-bit payload configurations)
                if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
                {
                    // If 9-BIT payload frame layout, typecast and point down into raw data structure
                    pdata = (uint16_t*) pUSARTHandle->pTxBuffer;

                    // Inject lower 9 bits down to DR register, masking off higher junk memory signatures
                    pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t)0x01FF);

                    // Check if Parity control routines are running
                    if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
                    {
                        // No parity is active, meaning all 9 bits contain pure user payload coordinates
                        // Increment pointer address by two bytes to jump to the next 16-bit word slot
                        pUSARTHandle->pTxBuffer++;
                        pUSARTHandle->pTxBuffer++;

                        // Decrement the active tracking size index length counter
                        pUSARTHandle->TxLen--;
                    }
                    else
                    {
                        // Parity is active, meaning the hardware overrides the 9th bit with a parity signature
                        // Only 8 bits are user data, so we only shift the pointer forward by one byte
                        pUSARTHandle->pTxBuffer++;

                        // Decrement the active tracking size index length counter
                        pUSARTHandle->TxLen--;
                    }
                }
                else
                {
                    // This is standard 8-bit data character transmission formatting
                    pUSARTHandle->pUSARTx->DR = (*pUSARTHandle->pTxBuffer & (uint8_t)0xFF);

                    // Advance the current buffer reference pointer index structure position by 1 byte
                    pUSARTHandle->pTxBuffer++;

                    // Decrement the active tracking size index length counter
                    pUSARTHandle->TxLen--;
                }
            }

            if (pUSARTHandle->TxLen == 0)
            {
                // Our length counter reached zero! Strip the TXEIE interrupt gate to stop calls
                pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TXEIE);
            }
        }
    }

/*************************Check for RXNE flag ********************************************/

    temp1 = pUSARTHandle->pUSARTx->SR & (1 << USART_SR_RXNE);
    temp2 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_RXNEIE);

    if(temp1 && temp2)
    {
        // This interrupt was triggered because the Receive Data Register is Not Empty (RXNE)
        if(pUSARTHandle->RxBusyState == USART_BUSY_IN_RX)
        {
            if(pUSARTHandle->RxLen > 0)
            {
                // Check if we are decoding a 9-bit or an 8-bit streaming hardware format
                if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
                {
                    if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
                    {
                        // No parity active, read full 16-bit structure mask mapping out upper 9 bits
                        *((uint16_t*) pUSARTHandle->pRxBuffer) = (pUSARTHandle->pUSARTx->DR & (uint16_t)0x01FF);

                        // Double increment byte pointer tracking variable to step forward a 16-bit block
                        pUSARTHandle->pRxBuffer++;
                        pUSARTHandle->pRxBuffer++;

                        // Decrement the tracking payload array size index length counter
                        pUSARTHandle->RxLen--;
                    }
                    else
                    {
                        // Parity bit is active, rendering the 9th bit useless for user string mapping
                        *pUSARTHandle->pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t)0xFF);

                        // Advance character buffer alignment reference pointer by 1 single byte
                        pUSARTHandle->pRxBuffer++;

                        // Decrement the tracking payload array size index length counter
                        pUSARTHandle->RxLen--;
                    }
                }
                else
                {
                    // 8-bit standard character string streaming mode execution configuration paths
                    if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
                    {
                        // Clean 8-bit transaction collection routing
                        *pUSARTHandle->pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->DR & (uint8_t)0xFF);
                    }
                    else
                    {
                        // Parity active on 8-bit frame, leaving only 7 bits of usable data block
                        *pUSARTHandle->pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->DR & (uint8_t)0x7F);
                    }

                    // Advance the buffer storage destination array location pointer alignment
                    pUSARTHandle->pRxBuffer++;

                    // Decrement the tracking payload array size index length counter
                    pUSARTHandle->RxLen--;
                }
            }

            if(!pUSARTHandle->RxLen)
            {
                // All data bytes collected successfully! Close interrupt gates to safe resources
                pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_RXNEIE);
                pUSARTHandle->RxBusyState = USART_READY;

                // Wake up high-level application thread via event callback notifier token
                USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_RX_CMPLT);
            }
        }
    }

/*************************Check for CTS flag ********************************************/
// Note: CTS feature is not applicable for UART4 and UART5

    // 1. Check the status of the CTS flag bit in the Status Register (SR)
    temp1 = pUSARTHandle->pUSARTx->SR & (1 << USART_SR_CTS);

    // 2. Check the state of the CTSE (CTS Enable) configuration tracking bit in CR3
    temp2 = pUSARTHandle->pUSARTx->CR3 & (1 << USART_CR3_CTSE);

    // 3. Check the state of CTSIE (CTS Interrupt Enable) bit in CR3
    temp3 = pUSARTHandle->pUSARTx->CR3 & (1 << USART_CR3_CTSIE);

    if(temp1 && temp2 && temp3)
    {
        // Catastrophic status shift on Clear-To-Send lines detected. Clear flag by flipping bit to 0.
        pUSARTHandle->pUSARTx->SR &= ~(1 << USART_SR_CTS);

        // Alert application logic to hold transmission frames instantly
        USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_CTS);
    }

/*************************Check for IDLE detection flag ********************************************/

    // 1. Check the status of the IDLE line detection flag bit in the SR
    temp1 = pUSARTHandle->pUSARTx->SR & (1 << USART_SR_IDLE);

    // 2. Check the state of the IDLEIE (IDLE Line Interrupt Enable) bit in CR1
    temp2 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_IDLEIE);

    if(temp1 && temp2)
    {
        // Clear the IDLE flag. Software reference manual sequence: Read SR followed by a read to DR.
        volatile uint32_t dummyReadSR = pUSARTHandle->pUSARTx->SR;
        volatile uint32_t dummyReadDR = pUSARTHandle->pUSARTx->DR;
        (void)dummyReadSR;
        (void)dummyReadDR;

        // Notify application that bus silence/idle frame space has landed
        USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_IDLE);
    }

/*************************Check for Overrun detection flag ********************************************/

    temp1 = pUSARTHandle->pUSARTx->SR & USART_SR_ORE;
    temp2 = pUSARTHandle->pUSARTx->CR1 & USART_CR1_RXNEIE;

    if(temp1 && temp2)
    {
        // ORE flag clearing is left to application level APIs via manual status overrides
        USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_ORE);
    }

/*************************Check for Error Flag ********************************************/

    temp2 = pUSARTHandle->pUSARTx->CR3 & (1 << USART_CR3_EIE);

    if(temp2)
    {
        temp1 = pUSARTHandle->pUSARTx->SR;
        if(temp1 & (1 << USART_SR_FE))
        {
            /*
                This bit is set by hardware when a de-synchronization, excessive noise or a break character
                is detected. It is cleared by a software sequence (a read to the USART_SR register
                followed by a read to the USART_DR register).
            */
            USART_ApplicationEventCallback(pUSARTHandle, USART_ERREVENT_FE);
        }

        if(temp1 & (1 << USART_SR_NE))
        {
            /*
                This bit is set by hardware when noise is detected on a received frame. It is cleared by a
                software sequence (a read to the USART_SR register followed by a read to the
                USART_DR register).
            */
            USART_ApplicationEventCallback(pUSARTHandle, USART_ERREVENT_NE);
        }

        if(temp1 & (1 << USART_SR_ORE))
        {
            USART_ApplicationEventCallback(pUSARTHandle, USART_ERREVENT_ORE);
        }
    }
}
