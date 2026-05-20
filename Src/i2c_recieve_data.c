/**
 * ============================================================================
 * FILE        : main.c
 * EXERCISE    : I2C Master Receive (STM32) from I2C Slave (Arduino)
 * REQUIREMENTS : 1. I2C SCL = 100kHz (Standard Mode)
 * 2. Use internal pull-up resistors for SDA and SCL lines
 * 3. Read length first, then read subsequent data string
 * ============================================================================
 */

#include <string.h>
#include "stm32f407xx.h" // Your main MCU device header

// Define Slave Address (Matches the address configured in the Arduino sketch)
#define SLAVE_ADDR          0x68

// Global handle structures
I2C_Handle_t I2C1Handle;

// Global buffers to handle dynamic reception data
uint8_t dynamic_length = 0;
char rxBuffer[50];

void I2C1_GPIOInits(void)
{
    GPIO_Handle_t I2CPins;

    I2CPins.pGPIOx = GPIOB;
    I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD; // I2C requires Open-Drain!

    // Requirement 2: Use internal pull-up resistors for SDA and SCL lines
    I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4; // AF4 maps to I2C1 on STM32F407

    // Configure SCL (PB6)
    I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
    GPIO_Init(&I2CPins);

    // Configure SDA (PB7)
    I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7;
    GPIO_Init(&I2CPins);
}

void I2C1_Inits(void)
{
    I2C1Handle.pI2Cx = I2C1;
    // Critical for reading: Master must ACK received bytes to request sequential streaming
    I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
    I2C1Handle.I2C_Config.I2C_DeviceAddress = 0x61;         // Arbitrary master address
    I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;  // Requirement 1: Standard Mode (100kHz)

    I2C_Init(&I2C1Handle);
}

void Button_Init(void)
{
    GPIO_Handle_t UserButton;

    // STM32 Discovery Board onboard Blue Button is mapped to PA0
    UserButton.pGPIOx = GPIOA;
    UserButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
    UserButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    UserButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    UserButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD; // External pull-down present on board

    GPIO_Init(&UserButton);
}

void delay(void)
{
    // Software delay loop for button debouncing and slave state reset
    for(uint32_t i = 0 ; i < 500000/2 ; i++);
}

int main(void)
{
    // 1. Initialize Peripherals
    Button_Init();
    I2C1_GPIOInits();
    I2C1_Inits();

    // 2. Enable the I2C Peripheral clock and block control bit
    I2C_PeripheralControl(I2C1, ENABLE);

    while(1)
    {
        // Onboard user button on PA0 goes HIGH when pressed
        if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
        {
            delay(); // Button debounce delay

            // Re-confirm press after debounce state
            if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
            {
                // Clear buffers from any older button transaction data loops
                dynamic_length = 0;
                memset(rxBuffer, 0, sizeof(rxBuffer));

                /* * PHASE 1: Get the length of the data from the slave.
                 * Read exactly 1 byte. Your API will handle the terminating NACK and STOP pulse.
                 */
                I2C_MasterReceiveData(&I2C1Handle, &dynamic_length, 1, SLAVE_ADDR,I2C_DISABLE_SR);

                // Give the Arduino a brief window to complete its internal ISR operations
                delay();

                // Verify that the received length fits inside our allocated destination array bounds
                if (dynamic_length > 0 && dynamic_length < 50)
                {
                    /* * PHASE 2: Read subsequent data from the slave using the discovered length.
                     * Your API handles ACKing intermediate bytes, NACKing the final byte, and generating STOP.
                     */
                    I2C_MasterReceiveData(&I2C1Handle, (uint8_t*)rxBuffer, dynamic_length, SLAVE_ADDR,I2C_DISABLE_SR);

                    // Force a null-terminator character at the end of the byte stream for safe handling
                    rxBuffer[dynamic_length] = '\0';
                }

                // Software Hold: Don't repeat until user physically lifts their finger off the button
                while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1);
            }
        }
    }
    return 0;
}
