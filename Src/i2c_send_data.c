#include <string.h>
#include "stm32f407xx.h" // Your main MCU device header

// Define Slave Address (Matches the address configured in the Arduino sketch)
#define SLAVE_ADDR          0x68

// Global handle structures
I2C_Handle_t I2C1Handle;

// Data message to send to Arduino
char msg[] = "Hello Arduino! I2C Driver Works!\n";

void I2C1_GPIOInits(void)
{
    GPIO_Handle_t I2CPins;

    I2CPins.pGPIOx = GPIOB;
    I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD; // I2C requires Open-Drain!

    // Check note: Use internal pull-ups if external 3.3k resistors are missing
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
    I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
    I2C1Handle.I2C_Config.I2C_DeviceAddress = 0x61; // Arbitrary master address
    I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM; // Standard Mode: 100kHz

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
                // Send the data string length first as a single byte configuration tracking rule
                uint8_t dataLen = strlen(msg);
                I2C_MasterSendData(&I2C1Handle, &dataLen, 1, SLAVE_ADDR,I2C_DISABLE_SR);

                // Transmit the actual text message data payload
                I2C_MasterSendData(&I2C1Handle, (uint8_t*)msg, dataLen, SLAVE_ADDR,I2C_DISABLE_SR);
            }
        }
    }
    return 0;
}




/* ============================================================================
 * DESIGN RULE: Protocol Packaging Strategy (Variable vs. Fixed Length Data)
 * * Question: "Does the receiving device know EXACTLY how many bytes I am about
 * to send right now?"
 * * CASE 1: YES (Fixed-size data / Standard sensor hardware registers)
 * -> Action: Skip Line 1 (Length byte).
 * -> Strategy: Send or receive the payload directly since the data
 * boundaries are hardwired or predefined in the datasheet.
 * * CASE 2: NO (Variable strings / Dynamic text packets / Arbitrary arrays)
 * -> Action: Use Line 1 and Line 2 (Length + Payload pattern).
 * -> Strategy: Phase 1: Transmit 1 byte containing the payload length.
 * Phase 2: Stream the actual payload data bytes.
 * This acts as a software counter so the receiver's state
 * machine can allocate memory and catch data safely.
 * ============================================================================
 */





