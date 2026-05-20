#include "stm32f407xx_spi_driver.h"


#include <stdint.h>

// Global lookup tables matching the STM32 Reference Manual configurations
uint16_t AHB_PreScaler[8]   = {2, 4, 8, 16, 64, 128, 256, 512};

uint8_t  APB1_PreScaler[4]  = {2, 4, 8, 16};






/*********************************************************************
 * @fn      		  - I2C_PeripheralControl
 * @brief             - Enables or disables the physical I2C peripheral via PE bit
 * @param[in]         - Base address of the I2C peripheral
 * @param[in]         - ENABLE or DISABLE macro
 * @return            - None
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
    if (EnOrDi == ENABLE)
    {
        pI2Cx->CR1 |= (1 << I2C_CR1_PE);
    }
    else
    {
        pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
    }
}



/*********************************************************************
 * @fn      		  - RCC_GetPCLK1Value
 * @brief             - Calculates and returns the physical clock frequency of the APB1 bus
 * @return            - 32-bit unsigned frequency value in Hz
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
    // STAGE 4: Final Bus Clock Calculation
    //------------------------------------------------------------------
    // First divide System Clock by the AHB divider, then by the APB1 divider
    pclk1 = (SystemClk / ahbp) / apb1p;

    return pclk1;
}



void I2C_Init(I2C_Handle_t *pI2CHandle)
{
    uint32_t tempreg = 0;

    // 1. Configure the ACK control bit in CR1
    tempreg |= (pI2CHandle->I2C_Config.I2C_ACKControl << 10);
    pI2CHandle->pI2Cx->CR1 = tempreg;

    // 2. Configure the FREQ field of CR2
    tempreg = 0; // Clear tempreg to reuse it

    // Get the APB1 clock value, convert Hz to MHz (e.g., 16000000 -> 16)
    tempreg = RCC_GetPCLK1Value() / 1000000U;

    // Mask the value to ensure it fits perfectly into the 6-bit wide FREQ slot (Bits 0-5)
    pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);
   /*Is same as
     2. Take your multi-bit value, shift it left by 4, and set it
   pI2CHandle->pI2Cx->CR2 |= ((tempreg & 0x3F) << 0);(the 0cross3F is used just for safety) */


// 3. Program the device own address safely
    tempreg = pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;

    // Explicitly force Bit 14 to 1 as required by the STM32 reference manual
    tempreg |= (1 << 14);
    //we use tempreg= when we assign a new value and we use tempreg|= when we have to blend new values)

    // Write the complete, safe configuration package into the register
    pI2CHandle->pI2Cx->OAR1 = tempreg;

    //--- CCR calculations ---
        uint16_t ccr_value = 0;
        tempreg = 0;

        if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
        {
            //---------------------------------------------------------
            // MODE IS STANDARD MODE (SM)
            //---------------------------------------------------------
            // Formula: CCR = F_pclk1 / (2 * F_scl)
            ccr_value = (RCC_GetPCLK1Value() / (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
            tempreg |= (ccr_value & 0xFFF); // Mask to 12 bits (Bits 0-11)
        }
        else
        {
            //---------------------------------------------------------
            // MODE IS FAST MODE (FM)
            //---------------------------------------------------------
            // 1. Force Bit 15 (FS) to 1 to tell the hardware to run in Fast Mode
            tempreg |= (1 << 15);

            // 2. Configure the Duty Cycle bit (Bit 14 - DUTY)
            tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);

            // 3. Calculate the CCR value based on the chosen Duty Cycle ratio
            if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
            {
                // Ratio T_low : T_high = 2  ->  Total period = 3 * T_ccr
                // Formula: CCR = F_pclk1 / (3 * F_scl)
                ccr_value = (RCC_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
            }
            else
            {
                // Ratio T_low : T_high = 16/9  ->  Total period = 25 * T_ccr
                // Formula: CCR = F_pclk1 / (25 * F_scl)
                ccr_value = (RCC_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
            }

            // 4. Mask to 12 bits and combine into tempreg
            tempreg |= (ccr_value & 0xFFF);
        }

        // Write the compiled configurations into the Clock Control Register
        pI2CHandle->pI2Cx->CCR = tempreg;



        //--- TRISE Configuration ---
            if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
                 {
                     // Mode is standard mode (Maximum allowed rise time = 1000ns)
                     tempreg = (RCC_GetPCLK1Value() / 1000000U) + 1;
                 }
                 else
                 {
                     // Mode is fast mode (Maximum allowed rise time = 300ns)
                     tempreg = ( (RCC_GetPCLK1Value() * 300) / 1000000000U ) + 1;
                 }

                 // Write to the Maximum Rise Time Register (Masked to 6 bits)
                 pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);



}

        /*********************************************************************
         * @fn      		  - I2C_DeInit
         * @brief             - Resets all the registers of the specified I2C peripheral back to default
         * @param[in]         - Base address of the I2C peripheral (I2C1, I2C2, or I2C3)
         * @return            - None
         */
        void I2C_DeInit(I2C_RegDef_t *pI2Cx)
        {
            if (pI2Cx == I2C1)
            {
                I2C1_REG_RESET();
            }
            else if (pI2Cx == I2C2)
            {
                I2C2_REG_RESET();
            }
            else if (pI2Cx == I2C3)
            {
                I2C3_REG_RESET();
            }
        }



        uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
        {
            if(pI2Cx->SR1 & FlagName)
            {
                return FLAG_SET;
            }
            return FLAG_RESET;
        }

        /*********************************************************************
         * @fn      		  - I2C_MasterSendData
         * @brief             - Transmits a data buffer to a specific I2C slave peripheral
         * @param[in]         - Handle structure containing the I2C peripheral configuration
         * @param[in]         - Pointer to the user transmit data buffer
         * @param[in]         - Length of the data buffer in bytes
         * @param[in]         - 7-bit unique address of the target slave chip
         * @return            - None
         */
        void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr)
        {
            // 1. Generate the START condition (Triggers EV5)
            pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

            // 2. Confirm that the START phase is complete by polling the SB flag
            while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB) );

            // 3. Prepare and transmit the Slave Address + Write Bit (0)
            SlaveAddr = (SlaveAddr << 1);
            SlaveAddr &= ~(1 << 0); // Force bit 0 to 0 for Write Mode
            pI2CHandle->pI2Cx->DR = SlaveAddr;

            // 4. Wait until the Address Phase is acknowledged by the slave (Triggers EV6)
            while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR) );

            // 5. Clear the ADDR flag to unstretch the SCL clock line
            // (Done by reading SR1 followed by reading SR2)
            uint32_t dummyRead = pI2CHandle->pI2Cx->SR1;
            dummyRead = pI2CHandle->pI2Cx->SR2;
            (void)dummyRead; // Silences compiler warnings

            // 6. Transmit the data bytes sequentially (Manages EV8 / EV8_1 timelines)
            while(Len > 0)
            {
                // Wait until the Transmit Data Register is empty (TXE == 1)
            	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE) );

                // Load the data byte into the data register
                pI2CHandle->pI2Cx->DR = *pTxBuffer;

                // Advance the buffer pointers
                pTxBuffer++;
                Len--;
            }

            // 7. Data stream is finished. Wait for TXE and BTF to turn HIGH.
            // This guarantees that the final byte completely cleared the physical shift registers.
            while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE) );
            while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF) );

            // 8. Generate the STOP condition to release the bus back to its idle state (Triggers EV2)




            if (Sr == I2C_DISABLE_SR)
            		{
            	pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
            		}


        }

        // 1. Generate START (Sets SB=1)
        // 2. Wait for SB=1 (EV5 complete)
        // 3. Send Slave Addr + Write bit (0)
        // 4. Wait for ADDR=1 (Slave ACKed address; SCL stretched LOW)
        // 5. Clear ADDR by reading SR1 then SR2 (Unstretches SCL; triggers EV6)
        // 6. Wait for TXE=1, write data byte to DR (EV8 loop until Len=0)(TXE becomes 0 when data is filled in DR)
        // 7. Wait for TXE=1 and BTF=1 (Guarantees last byte fully left the chip)
        // 8. Generate STOP (Releases bus lines; resets TXE and BTF hardware flags


//   READ FROM ANY RANDOM INTERNAL REGISTER


//READ FOR SINGLE BYTE
       /* [ START ]
                   │
                   ▼
           Generate START Bit
             (Wait for SB=1)
                   │
                   ▼
         Send Slave Address + READ (1)
                   │
                   ▼
            Wait for ADDR==1
         (SCL line stretches LOW)
                   │
                   ▼
         ┌──────────────────────────┐
         │ 1. Disable ACK (ACK=0)   │  <-- CRITICAL STEP
         │ 2. Set STOP bit (STOP=1) │      Done before clearing ADDR
         └──────────────────────────┘
                   │
                   ▼
           Clear ADDR Flag
         (Read SR1 then Read SR2)
                   │
                   ▼
            Wait for RXNE==1
         (Byte finishes shifting in)
                   │
                   ▼
          Read Data from DR
        (Clears RXNE automatically)
                   │
                   ▼
               [ STOP ]*/


// READ FOR MULTIPLE BYTES
 /*       [ START ]
                   │
                   ▼
           Generate START Bit
             (Wait for SB=1)
                   │
                   ▼
         Send Slave Address + READ (1)
                   │
                   ▼
            Wait for ADDR==1
                   │
                   ▼
           Clear ADDR Flag
         (Read SR1 then Read SR2)
                   │
                   ▼
         ┌───> Loop: While Len > 0
         │         │
         │         ├───[ Len > 3 ]──────► Wait for RXNE==1 ──► Read DR ──► Dec Len & Adv Buf ──┐
         │         │                                                                           │
         │         ├───[ Len == 3 ]─────► Wait for BTF==1 (Both DR and Shift Reg are Full)     │
         │         │                            │                                              │
         │         │                            ▼                                              │
         │         │                      Disable ACK (ACK=0) <-- NACKs the absolute last byte │
         │         │                            │                                              │
         │         │                            ▼                                              │
         │         │                      Read Data from DR   <-- Reads Byte (N-2)             │
         │         │                            │                                              │
         │         │                            ▼                                              │
         │         │                      Decrement Len       <-- Len drops to 2               │
         │         │                                                                           │
         │         └───[ Len == 2 ]─────► Wait for BTF==1 (Both final bytes safely locked)     │
         │                                      │                                              │
         │                                      ▼                                              │
         │                                Set STOP bit (STOP=1)                                │
         │                                      │                                              │
         │                                      ▼                                              │
         │                                Read Data from DR   <-- Reads Byte (N-1)             │
         │                                      │                                              │
         │                                      ▼                                              │
         │                                Read Data from DR   <-- Reads final Byte (N)         │
         │                                      │                                              │
         │                                      ▼                                              │
         │                                Clear Len to 0      <-- Breaks loop safely           │
         │                                                                                     │
         └─────────────────────────────────────────────────────────────────────────────────────┘*/

        /*********************************************************************
         * @fn      		  - I2C_MasterReceiveData
         * @brief             - Receives a data block from a specific I2C slave peripheral
         * @param[in]         - Handle structure containing the I2C peripheral configuration
         * @param[out]        - Pointer to the user buffer where received data will be stored
         * @param[in]         - Length of the data buffer in bytes
         * @param[in]         - 7-bit unique address of the target slave chip
         * @return            - None
         */
        void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
        {
            // 1. Generate the START condition (Triggers EV5)
            pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

            // 2. Confirm that the START phase is complete by polling the SB flag
            while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB) );

            // 3. Prepare and transmit the Slave Address + Read Bit (1)
            SlaveAddr = (SlaveAddr << 1);
            SlaveAddr |= (1 << 0); // Force bit 0 to 1 for Read Mode
            pI2CHandle->pI2Cx->DR = SlaveAddr;

            // 4. Wait until the Address Phase is acknowledged by the slave (Triggers EV6)
            while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR) );

            // 5. Branch out processing loops based on Data Buffer Length
            if(Len == 1)
            {
                // --- CASE 1: Single-Byte Reception Sequence ---

                // Disable ACKing inside control register 1 BEFORE clearing ADDR
                pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);

                // Check if a normal STOP condition is needed at the end of this frame
                if (Sr == I2C_DISABLE_SR)
                {
                    pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
                }

                // Clear the ADDR flag by reading SR1 then SR2 to release the clock stretch line
                uint32_t dummyRead = pI2CHandle->pI2Cx->SR1;
                dummyRead = pI2CHandle->pI2Cx->SR2;
                (void)dummyRead;

                // Wait until the data register reception flags turn HIGH (RXNE == 1)
                while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE) );

                // Read the lone data byte out of the DR register buffer
                *pRxBuffer = pI2CHandle->pI2Cx->DR;
            }
            else
            {
                // --- CASE 2: Multi-Byte Reception Sequence (Len > 1) ---

                // Clear the ADDR flag first to let the pipeline start streaming data bytes
                uint32_t dummyRead = pI2CHandle->pI2Cx->SR1;
                dummyRead = pI2CHandle->pI2Cx->SR2;
                (void)dummyRead;

                // Iterate through pulling values down from the bus lines
                while(Len > 0)
                {
                    if (Len > 3)
                    {
                        // Standard multi-byte data streaming handling (Len > 3)
                        while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE) );

                        // Collect byte from DR (automatically issues an ACK back to slave)
                        *pRxBuffer = pI2CHandle->pI2Cx->DR;
                        pRxBuffer++;
                        Len--;
                    }
                    else if (Len == 3)
                    {
                        // Wait for BTF=1 to ensure Byte N-2 is in DR and Byte N-1 is in the Shift Register
                        while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF) );

                        // Clear ACK so that the final upcoming byte (Byte N) triggers a NACK response
                        pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);

                        // Read Byte N-2 out of DR
                        *pRxBuffer = pI2CHandle->pI2Cx->DR;
                        pRxBuffer++;
                        Len--; // Decrement Len to 2
                    }
                    else if (Len == 2)
                    {
                        // Wait for BTF=1 to ensure Byte N-1 is in DR and final Byte N is in the Shift Register
                        while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF) );

                        // Program the STOP bit if a Repeated Start is not requested
                        if (Sr == I2C_DISABLE_SR)
                        {
                            pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
                        }

                        // Read the second-to-last data byte (Byte N-1) out of DR
                        *pRxBuffer = pI2CHandle->pI2Cx->DR;
                        pRxBuffer++;
                        Len--; // Decrement Len to 1

                        // Read the absolute final data byte (Byte N) out of DR
                        *pRxBuffer = pI2CHandle->pI2Cx->DR;
                        Len--; // Drops to 0 to exit the while loop cleanly
                    }
                }
            }

            // 6. Re-enable automatic ACKing baseline configurations for subsequent transaction routines
            if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
            {
                pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
            }
        }
        /**
         * ============================================================================
         * STM32 I2C PERIPHERAL INTERRUPT MAP
         * ============================================================================
         *
         * NOTE: The following IRQ numbers are specific to the STM32F4xx MCU family.
         * Always check your specific MCU's Reference Manual (RM) vector table!
         *
         * This diagram illustrates how the Event and Error lines for each I2C
         * peripheral (I2C1, I2C2, I2C3) route to specific interrupt vector indices
         * in the NVIC.
         *
         * ============================================================================
         */

        /*
         * I2C                   NVIC (Nested Vectored      Processor
         * Peripherals             Interrupt Controller)          Core
         * +----------------+
         * |      I2C1      |   Event     +-----+
         * |   (e.g., PB6/7)|----------->| 31  |
         * |                |   Error     +-----+          +-----------+
         * |                |----------->| 32  |          |           |
         * +----------------+             +-----+          | Processor |
         * |     | <------> |   Core    |
         * +----------------+             +-----+          |           |
         * |      I2C2      |   Event     | 33  |          +-----------+
         * |                |----------->|     |                ^
         * |                |   Error     +-----+                |
         * |                |----------->| 34  |                |
         * +----------------+             +-----+                |
         * |     |----------------+
         * +----------------+             +-----+
         * |      I2C3      |   Event     | 79  |
         * |                |----------->|     |
         * |                |   Error     +-----+
         * |                |----------->| 80  |
         * +----------------+             +-----+
         *
         */
        /**
         * @brief  Enables or Disables a specific IRQ line inside the ARM Cortex NVIC.
         * @param  IRQNumber : The unique interrupt vector index position (e.g., 31 for I2C1_EV).
         * @param  EnorDi    : ENABLE (1) or DISABLE (0).
         */
        void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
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
         * @brief  Configures the priority layer value for a specific IRQ vector block.
         * @param  IRQNumber   : The target interrupt vector index position.
         * @param  IRQPriority : Priority level value (typically 0 to 15 for STM32F4).
         */
        void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
        {
            // 1. Find the correct IPR register section out of the 60 blocks available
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







        uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
        {
            uint8_t busystate = pI2CHandle->TxRxState;

            if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX) )
            {
                // 1. Save state parameters into global handle variables for the ISR to access
                pI2CHandle->pTxBuffer = pTxBuffer;
                pI2CHandle->TxLen = Len;
                pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
                pI2CHandle->SlaveAddr = SlaveAddr;
                pI2CHandle->Sr = Sr;

                // 2. Generate the START condition pulse
                pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

                // 3. Enable Interrupt Control Bits in CR2 to alert NVIC on line transitions
                pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN); // Enable Event Interrupts
                pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN); // Enable Error Interrupts
                pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN); // Enable Buffer Interrupts (TXE/RXNE)
            }

            return busystate; // Returns I2C_READY if successfully initialized
        }


        uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
        {
            uint8_t busystate = pI2CHandle->TxRxState;

            if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX) )
            {
                // 1. Save state parameters into global handle variables for the ISR to access
                pI2CHandle->pRxBuffer = pRxBuffer;
                pI2CHandle->RxLen = Len;
                pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
                pI2CHandle->SlaveAddr = SlaveAddr;
                pI2CHandle->Sr = Sr;

                // 2. Generate the START condition pulse
                pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_START);

                // 3. Enable Interrupt Control Bits in CR2 to alert NVIC on line transitions
                pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN); // Enable Event Interrupts
                pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN); // Enable Error Interrupts
                pI2CHandle->pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN); // Enable Buffer Interrupts (TXE/RXNE)
            }

            return busystate; // Returns I2C_READY if successfully initialized
        }




        /**
         * @brief  Centralized Interrupt Service Routine (ISR) Engine for I2C Event Routing.
         * @param  pI2CHandle : Pointer to our global configuration structure tracking active state memory.
         * @note   This function decodes the active Event Interrupt Flags and drives the non-blocking state machine.
         */





     /*   [ START: I2C_EV_IRQHandling ]
                                          │
                                          ▼
                             Read Status Flags & Enables
                             (SR1, SR2, ITEVTEN, ITBUFEN)
                                          │
                                          ▼
             ┌─────────────────────────────────────────────────────────────┐
             │ 1. Start Bit Flag Set? (SB == 1 && ITEVTEN == 1)            │
             └────────────────────────────┬────────────────────────────────┘
                                          ▼
                                [YES] ──► TxRxState?
                                            ├───(BUSY_IN_TX) ──► DR = (Addr << 1) | 0  ──┐
                                            └───(BUSY_IN_RX) ──► DR = (Addr << 1) | 1  ──┤
                                                                                         │
                                          ┌──────────────────────────────────────────────┘
                                          ▼
             ┌─────────────────────────────────────────────────────────────┐
             │ 2. Address Sent Flag Set? (ADDR == 1 && ITEVTEN == 1)       │
             └────────────────────────────┬────────────────────────────────┘
                                          ▼
                                [YES] ──► Master Read & RxLen == 1?
                                            ├───[YES] ──► Clear ACK Bit (ACK = 0) ───────┤
                                            └───[NO]  ───────────────────────────────────┤
                                                                                         │
                                          ┌──────────────────────────────────────────────┘
                                          ▼
                                     Clear ADDR
                               (Read SR1 then Read SR2)
                                          │
                                          ▼
             ┌─────────────────────────────────────────────────────────────┐
             │ 3. Byte Transfer Finished? (BTF == 1 && ITEVTEN == 1)       │
             └────────────────────────────┬────────────────────────────────┘
                                          ▼
                                [YES] ──► TxRxState?
                                            │
                                            ├───(BUSY_IN_TX) ──► TxLen == 0? ──[YES]──► Set STOP (if Sr=0)
                                            │                                           Reset State Buffers
                                            │                                           Disable IT (CR2)
                                            │                                           Call Callback (TX_CMPLT)
                                            │
                                            └───(BUSY_IN_RX) ──► RxLen == 2? ──[YES]──► Set STOP (if Sr=0)
                                                                                        Read DR -> Buffer (Byte N-1)
                                                                                        Read DR -> Buffer (Byte N)
                                                                                        Reset State & Disable IT
                                                                                        Call Callback (RX_CMPLT)
                                                                                         │
                                          ┌──────────────────────────────────────────────┘
                                          ▼
             ┌─────────────────────────────────────────────────────────────┐
             │ 4. Tx Buffer Empty? (TXE == 1 && ITEVTEN == 1 && ITBUFEN == 1)│
             └────────────────────────────┬────────────────────────────────┘
                                          ▼
                                [YES] ──► Master Tx & TxLen > 0?
                                            └───[YES] ──► DR = *pTxBuffer
                                                          pTxBuffer++
                                                          TxLen--
                                                                                         │
                                          ┌──────────────────────────────────────────────┘
                                          ▼
             ┌─────────────────────────────────────────────────────────────┐
             │ 5. Rx Buffer Not Empty? (RXNE == 1 && ITEVTEN == 1 && ITBUFEN == 1)│
             └────────────────────────────┬────────────────────────────────┘
                                          ▼
                                [YES] ──► Master Rx ──► Check RxLen:
                                                            │
                                                            ├───(RxLen > 3)  ──► *pRxBuffer = DR
                                                            │                    pRxBuffer++, RxLen--
                                                            │
                                                            ├───(RxLen == 3) ──► Clear ACK Bit (ACK = 0)
                                                            │                    *pRxBuffer = DR
                                                            │                    pRxBuffer++, RxLen--
                                                            │                    (Hand-off to BTF loop)
                                                            │
                                                            └───(RxLen == 1) ──► *pRxBuffer = DR, RxLen--
                                                                                 Reset State & Disable IT
                                                                                 Call Callback (RX_CMPLT)
                                                                                         │
                                          ┌──────────────────────────────────────────────┘
                                          ▼
                                      [ END ]     */
        void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
         {
             // Local evaluation variables to capture control bit masking configurations
             uint32_t temp1 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVTEN);
             uint32_t temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);

             // Read Status Register 1 to verify which event pulled the hardware line
             uint32_t status_reg1 = pI2CHandle->pI2Cx->SR1;

             // Check the MSL (Master/Slave) bit in SR2 to isolate our operational state
             uint32_t is_master = pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL);

             if (!is_master)
             {
                 /*
                  * ====================================================================
                  * PART A: SLAVE MODE INTERRUPT HANDLING ENGINE
                  * ====================================================================
                  */

                 // 1. Handle ADDR Flag (External Master matched our assigned Slave Address)
                 if(temp1 && (status_reg1 & (1 << I2C_SR1_ADDR)))
                 {
                     // Clear ADDR flag by reading SR1 then SR2 to unstretch the clock line
                     volatile uint32_t dummy = pI2CHandle->pI2Cx->SR1;
                     dummy = pI2CHandle->pI2Cx->SR2;
                     (void)dummy;
                 }

                 // 2. Handle TXE Flag (External Master wants to READ data from us)
                 if(temp1 && temp2 && (status_reg1 & (1 << I2C_SR1_TXE)))
                 {
                     // Check Direction bit (TRA) in SR2 to confirm Slave is a Transmitter
                     if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
                     {
                         // Asynchronously pull a byte from the application layer via callback
                         I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_SLAVE_REQ_DATA);
                     }
                 }

                 // 3. Handle RXNE Flag (External Master is WRITING data to us)
                 if(temp1 && temp2 && (status_reg1 & (1 << I2C_SR1_RXNE)))
                 {
                     // Check Direction bit (TRA) in SR2 to confirm Slave is a Receiver
                     if(!(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)))
                     {
                         // Inform the application layer that a byte landed in DR
                         I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_SLAVE_RCV_DATA);
                     }
                 }

                 // 4. Handle STOPF Flag (External Master ended the transaction with a STOP condition)
                 if(temp1 && (status_reg1 & (1 << I2C_SR1_STOPF)))
                 {
                     // Clear STOPF by reading SR1 then writing to CR1
                     volatile uint32_t dummySR1 = pI2CHandle->pI2Cx->SR1;
                     (void)dummySR1;
                     pI2CHandle->pI2Cx->CR1 |= 0x0000;

                     // Notify application that the bus transaction frame is officially over
                     I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_SLAVE_STOP);
                 }
             }
             else
             {
                 /*
                  * ====================================================================
                  * PART B: MASTER MODE INTERRUPT HANDLING ENGINE
                  * ====================================================================
                  */

                 // 1. Handle SB (START BIT) Flag [EV5]
                 if(temp1 && (status_reg1 & (1 << I2C_SR1_SB)))
                 {
                     if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
                     {
                         pI2CHandle->pI2Cx->DR = (pI2CHandle->SlaveAddr << 1) | 0; // Master Write Mode Address
                     }
                     else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
                     {
                         pI2CHandle->pI2Cx->DR = (pI2CHandle->SlaveAddr << 1) | 1; // Master Read Mode Address
                     }
                 }

                 // 2. Handle ADDR Flag [EV6]
                 if(temp1 && (status_reg1 & (1 << I2C_SR1_ADDR)))
                 {
                     if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
                     {
                         if(pI2CHandle->RxLen == 1)
                         {
                             // Disable ACK immediately prior to dropping clock stretch
                             pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
                         }
                     }

                     // Clear the ADDR hardware flag by reading SR1 followed by reading SR2
                     volatile uint32_t dummyReadSR1 = pI2CHandle->pI2Cx->SR1;
                     volatile uint32_t dummyReadSR2 = pI2CHandle->pI2Cx->SR2;
                     (void)dummyReadSR1;
                     (void)dummyReadSR2;
                 }

                 // 3. Handle BTF (BYTE TRANSFER FINISHED) Flag [EV8_2]
                 if(temp1 && (status_reg1 & (1 << I2C_SR1_BTF)))
                 {
                     if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
                     {
                         if(status_reg1 & (1 << I2C_SR1_TXE))
                         {
                             if(pI2CHandle->TxLen == 0)
                             {
                                 if(pI2CHandle->Sr == I2C_DISABLE_SR)
                                 {
                                     pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
                                 }

                                 // Close Master TX transaction structures
                                 pI2CHandle->TxRxState = I2C_READY;
                                 pI2CHandle->pTxBuffer = NULL;
                                 pI2CHandle->TxLen = 0;

                                 pI2CHandle->pI2Cx->CR2 &= ~((1 << I2C_CR2_ITEVTEN) | (1 << I2C_CR2_ITBUFEN));
                                 I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_TX_CMPLT);
                             }
                         }
                     }
                     else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
                     {
                         if(pI2CHandle->RxLen == 2)
                         {
                             if(pI2CHandle->Sr == I2C_DISABLE_SR)
                             {
                                 pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
                             }

                             // Empty final 2 bytes from the double-buffered registers
                             *(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
                             pI2CHandle->pRxBuffer++;
                             pI2CHandle->RxLen--;

                             *(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
                             pI2CHandle->RxLen--;

                             // Close Master RX transaction structures
                             pI2CHandle->TxRxState = I2C_READY;
                             pI2CHandle->pI2Cx->CR2 &= ~((1 << I2C_CR2_ITEVTEN) | (1 << I2C_CR2_ITBUFEN));
                             I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
                         }
                     }
                 }

                 // 4. Handle TXE (TX BUFFER EMPTY) Flag [EV8]
                 if(temp1 && temp2 && (status_reg1 & (1 << I2C_SR1_TXE)))
                 {
                     if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
                     {
                         if(pI2CHandle->TxLen > 0)
                         {
                             pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);
                             pI2CHandle->pTxBuffer++;
                             pI2CHandle->TxLen--;
                         }
                     }
                 }

                 // 5. Handle RXNE (RX BUFFER NOT EMPTY) Flag [EV7]
                 if(temp1 && temp2 && (status_reg1 & (1 << I2C_SR1_RXNE)))
                 {
                     if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
                     {
                         if(pI2CHandle->RxLen > 3)
                         {
                             *(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
                             pI2CHandle->pRxBuffer++;
                             pI2CHandle->RxLen--;
                         }
                         else if(pI2CHandle->RxLen == 3)
                         {
                             pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK); // NACK final byte arrival
                             *(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
                             pI2CHandle->pRxBuffer++;
                             pI2CHandle->RxLen--; // Length reduces to 2, handing control to BTF block
                         }
                         else if(pI2CHandle->RxLen == 1)
                         {
                             *(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
                             pI2CHandle->RxLen--;

                             // Close single-byte Master reception
                             pI2CHandle->TxRxState = I2C_READY;
                             pI2CHandle->pI2Cx->CR2 &= ~((1 << I2C_CR2_ITEVTEN) | (1 << I2C_CR2_ITBUFEN));
                             I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
                         }
                     }
                 }
             }
         }
        /**
         * @brief  Centralized Interrupt Service Routine (ISR) Engine for I2C Error Routing.
         * @param  pI2CHandle : Pointer to our global configuration structure tracking active state memory.
         * @note   This function decodes bus failures (NACKs, Bus Errors, Arbitration Losses) and recovers the bus.
         */
        void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
        {
            // Local evaluation variables to capture control bit masking configurations
            uint32_t interrupt_enable_error = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITERREN);

            // Read Status Register 1 to verify which error pulled the hardware line
            uint32_t status_reg1 = pI2CHandle->pI2Cx->SR1;

            // Execute error parsing logic only if Error Interrupts are explicitly enabled
            if(interrupt_enable_error)
            {
                /*
                 * ====================================================================
                 * 1. HANDLE BUS ERROR (BERR)
                 * ====================================================================
                 * Note: Happens if an unexpected START or STOP condition is detected
                 * on the lines due to external electrical glitches/noise.
                 */
                if(status_reg1 & (1 << I2C_SR1_BERR))
                {
                    // Clear the BERR hardware flag by writing 0 to it
                    pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);

                    // Alert the main application layer of the error condition
                    I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
                }

                /*
                 * ====================================================================
                 * 2. HANDLE ARBITRATION LOST ERROR (ARLO)
                 * ====================================================================
                 * Note: Happens in multi-master environments if another device steals
                 * the bus ownership away from this master mid-transit.
                 */
                if(status_reg1 & (1 << I2C_SR1_ARLO))
                {
                    // Clear the ARLO hardware flag by writing 0 to it
                    pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);

                    // Alert the main application layer of the error condition
                    I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
                }

                /*
                 * ====================================================================
                 * 3. HANDLE ACKNOWLEDGE FAILURE / NACK ERROR (AF)
                 * ====================================================================
                 * Note: The most common failure. Happens if a slave unplugs, fails,
                 * or rejects a byte/address sent by the master.
                 */
                if(status_reg1 & (1 << I2C_SR1_AF))
                {
                    // Clear the AF hardware flag by writing 0 to it
                    pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);

                    // Generate a hardware STOP condition to release the SCL clock line cleanly
                    if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL)) // Only if we are currently a Master
                    {
                        pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
                    }

                    // Reset state machine parameters to ready so new commands can be processed
                    pI2CHandle->TxRxState = I2C_READY;
                    pI2CHandle->pTxBuffer = NULL;
                    pI2CHandle->pRxBuffer = NULL;
                    pI2CHandle->TxLen = 0;
                    pI2CHandle->RxLen = 0;

                    // Turn off event and buffer interrupts since transaction was aborted
                    pI2CHandle->pI2Cx->CR2 &= ~((1 << I2C_CR2_ITEVTEN) | (1 << I2C_CR2_ITBUFEN));

                    // Alert the main application layer of the error condition
                    I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
                }

                /*
                 * ====================================================================
                 * 4. HANDLE OVERRUN / UNDERRUN ERROR (OVR)
                 * ====================================================================
                 * Note: Happens if the CPU gets blocked by a higher priority interrupt
                 * and fails to read the DR register before a new incoming byte smashes it.
                 */
                if(status_reg1 & (1 << I2C_SR1_OVR))
                {
                    // Clear the OVR hardware flag by writing 0 to it
                    pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);

                    // Alert the main application layer of the error condition
                    I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
                }
            }
        }

        void I2C_SlaveSendData(I2C_RegDef_t *pI2C, uint8_t data)
        {
            // CRITICAL: Wait until the Transmit Data Register is empty (TXE == 1)
            // This ensures the previous byte has moved down into the shift register safely.
            while( ! (pI2C->SR1 & (1 << I2C_SR1_TXE)) );

            // Now it is safe to write the new byte to DR
            pI2C->DR = data;
        }

        uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C)
        {
            // CRITICAL: Wait until the Receive Data Register is full (RXNE == 1)
            // This blocks the CPU until the physical pins finish collecting all 8 bits from the Master.
            while( ! (pI2C->SR1 & (1 << I2C_SR1_RXNE)) );

            // Clear and return the newly landed data byte out of DR
            return (uint8_t)pI2C->DR;
        }

        /**
         * @brief  Enables or Disables interrupt-driven Slave event tracking.
         * @param  pI2Cx   : Base address of the I2C peripheral (e.g., I2C1).
         * @param  EnorDi  : ENABLE or DISABLE.
         */
        void I2C_SlaveConfigureInterrupts(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
        {
            if(EnorDi == ENABLE)
            {
                // Enable Event, Buffer, and Error Interrupts inside CR2
                pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);
                pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);
                pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
            }
            else
            {
                // Disable all interrupts
                pI2Cx->CR2 &= ~((1 << I2C_CR2_ITEVTEN) | (1 << I2C_CR2_ITBUFEN) | (1 << I2C_CR2_ITERREN));
            }
        }
