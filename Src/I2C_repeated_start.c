/**
 * ============================================================================
 * FILE        : main_repeated_start.c
 * EXERCISE    : I2C Master Register Read using a Repeated Start (Sr) Condition
 * DESCRIPTION : On button press, Master writes an internal target register
 * address (0x4F) to the Slave, executes a Repeated Start (Sr)
 * to maintain bus ownership, switches to Read mode, and pulls
 * the stored byte out of the Slave's memory register.
 * ============================================================================
 */

#include <string.h>
#include "stm32f407xx.h" // Your main MCU device header

// Configuration Macros
#define SLAVE_ADDR          0x68    // Target I2C Slave Address (e.g., a sensor or Arduino)
#define TARGET_REG          0x4F    // The specific internal register byte location we want to read

#define I2C_ENABLE_SR       1       // Macro value to keep the bus active (Enable Repeated Start)
#define I2C_DISABLE_SR      0       // Macro value to close the bus frame (Disable Repeated Start)

// Global handle structures
I2C_Handle_t I2C1Handle;
uint8_t read_byte = 0;             // Variable to hold our final captured register data

void I2C1_GPIOInits(void)
{
    GPIO_Handle_t I2CPins;

    I2CPins.pGPIOx = GPIOB;
    I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;      // I2C requires Open-Drain lines!
    I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;     // Utilizing internal hardware pull-up resistors
    I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;                // AF4 maps to I2C1 on STM32F407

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
    I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;        // Master ACKs incoming read bytes
    I2C1Handle.I2C_Config.I2C_DeviceAddress = 0x61;               // Arbitrary master address assignment
    I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;        // Configured to 100kHz Standard Mode Speed

    I2C_Init(&I2C1Handle);
}

void Button_Init(void)
{
    GPIO_Handle_t UserButton;

    // Onboard Blue User Button is mapped to Pin PA0
    UserButton.pGPIOx = GPIOA;
    UserButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
    UserButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    UserButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    UserButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD; // External physical pull-down present on board

    GPIO_Init(&UserButton);
}

void delay(void)
{
    // Software timing loop utility used for button debouncing and slave tracking stability
    for(uint32_t i = 0 ; i < 500000/2 ; i++);
}

int main(void)
{
    uint8_t targetRegisterAddress = TARGET_REG;

    // 1. Initialize Peripheral Setup Structures
    Button_Init();
    I2C1_GPIOInits();
    I2C1_Inits();

    // 2. Turn on the Clock and Block Control Registers for the I2C Block
    I2C_PeripheralControl(I2C1, ENABLE);

    while(1)
    {
        // Poll input state: PA0 pin transitions HIGH when user depresses button
        if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
        {
            delay(); // Filter out transient mechanical switch noise

            // Re-confirm stable high state reading match
            if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
            {
                // Clear out data byte buffer from past button cycles
                read_byte = 0;

                /*
                 * ====================================================================
                 * PHASE 1: Write the internal target pointer address register byte
                 * ====================================================================
                 * We invoke I2C_MasterSendData and pass 'I2C_ENABLE_SR' as the final parameter.
                 * Under the hood, this tells the driver loop:
                 * "Transmit the address 0x4F, wait until transmission finishes, but
                 * DO NOT clear lines or assert a STOP bit condition."
                 * The master holds the SDA/SCL lines hostage, keeping the bus active.
                 */
                I2C_MasterSendData(&I2C1Handle, &targetRegisterAddress, 1, SLAVE_ADDR, I2C_ENABLE_SR);

                /*
                 * ====================================================================
                 * PHASE 2: Execute Repeated Start and Read data from that register location
                 * ====================================================================
                 * We immediately invoke I2C_MasterReceiveData. Because the bus lines
                 * were left locked from Phase 1, generating a START condition here
                 * forces the Master hardware block to automatically execute a
                 * REPEATED START (Sr) pulse instead of a standard Start.
                 * * It automatically modifies the internal payload address byte to Read mode (0x68 << 1 | 1).
                 * We pass 'I2C_DISABLE_SR' (0) because this is the absolute end of our
                 * transaction sequence, telling the driver to finalize with a STOP pulse.
                 */
                I2C_MasterReceiveData(&I2C1Handle, &read_byte, 1, SLAVE_ADDR, I2C_DISABLE_SR);

                // At this exact point, 'read_byte' safely contains the character/number
                // fetched straight out of the internal register 0x4F database shelf!

                // Software Hold Loop: Wait right here until the user lifts their finger off the switch
                while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1);
            }
        }
    }
    return 0;
}
