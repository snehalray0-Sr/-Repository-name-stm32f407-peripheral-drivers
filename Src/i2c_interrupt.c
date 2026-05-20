/**
 * ============================================================================
 * FILE        : main.c
 * EXERCISE    : Asynchronous I2C Master Receive (STM32) from I2C Slave (Arduino)
 * REQUIREMENTS : 1. I2C SCL = 100kHz (Standard Mode)
 * 2. Use internal pull-up resistors for SDA and SCL lines
 * 3. Read length first, then read subsequent data string using Interrupts
 * ============================================================================
 */

#include <string.h>
#include "stm32f407xx.h" // Your main MCU device header

// Define Slave Address (Matches the address configured in the Arduino sketch)
#define SLAVE_ADDR          0x68

// Application Protocol States
#define STATE_IDLE             0
#define STATE_READ_LEN_DONE    1
#define STATE_READ_DATA_DONE   2

// Global handle and state structures
I2C_Handle_t I2C1Handle;
volatile uint8_t appState = STATE_IDLE;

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
    // Master must ACK received bytes to request sequential streaming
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
    // Software delay loop for button debouncing
    for(uint32_t i = 0 ; i < 500000/2 ; i++);
}

int main(void)
{
    // 1. Initialize Peripherals
    Button_Init();
    I2C1_GPIOInits();
    I2C1_Inits();

    // 2. Configure and Enable I2C Interrupt Lines on ARM Cortex NVIC
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

    // 3. Enable the I2C Peripheral clock and control block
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
                // Clear buffers from older button transaction loops
                dynamic_length = 0;
                memset(rxBuffer, 0, sizeof(rxBuffer));

                // Establish current sequence tracking phase
                appState = STATE_IDLE;

                /*
                 * PHASE 1: Initiate background collection of the data length.
                 * This function turns on interrupts, sets up pointers, issues START, and exits immediately.
                 */
                while(I2C_MasterReceiveDataIT(&I2C1Handle, &dynamic_length, 1, SLAVE_ADDR, I2C_DISABLE_SR) != I2C_READY);

                // Wait until the complete two-phase background transmission wraps up completely
                while(appState != STATE_READ_DATA_DONE);

                // Print or handle your finished string data safely here!
                // rxBuffer is now safely populated without stalling the core during transmission.

                // Software Hold: Don't repeat until user physically lifts their finger off the button
                while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1);
            }
        }
    }
    return 0;
}

/**
 * @brief  Overridden Application Event Callback function.
 * This is invoked asynchronously by the I2C ISR engine whenever a transaction completes.
 */
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv)
{
    if(AppEv == I2C_EV_RX_CMPLT)
    {
        if(appState == STATE_IDLE)
        {
            // Just finished reading the single byte length!
            appState = STATE_READ_LEN_DONE;

            // Verify that the received length fits inside our allocated destination array bounds
            if (dynamic_length > 0 && dynamic_length < 50)
            {
                /*
                 * PHASE 2: Trigger the subsequent string read operation using the discovered length.
                 * This starts the next transaction automatically right out of the interrupt context!
                 */
                I2C_MasterReceiveDataIT(pI2CHandle, (uint8_t*)rxBuffer, dynamic_length, SLAVE_ADDR, I2C_DISABLE_SR);
            }
            else
            {
                // Length is corrupted or out of bounds. Force stop state machine tracking.
                appState = STATE_READ_DATA_DONE;
            }
        }
        else if(appState == STATE_READ_LEN_DONE)
        {
            // Just finished reading the actual string array payload!
            rxBuffer[dynamic_length] = '\0'; // Append safe null terminator string token
            appState = STATE_READ_DATA_DONE;  // Wakes up main context loop execution
        }
    }
    else if(AppEv == I2C_ERROR_AF)
    {
        // Enforce basic protocol fallback handling if the slave disconnects mid-flight
        appState = STATE_READ_DATA_DONE;
    }
}

/**
 * @brief  Overridden system exception handles mapping hardware vectors down to our driver engine.
 */
void I2C1_EV_IRQHandler(void)
{
    I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void)
{
    I2C_ER_IRQHandling(&I2C1Handle);
}
