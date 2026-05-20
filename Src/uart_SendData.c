/**
 * ============================================================================
 * FILE        : main.c
 * EXERCISE    : Asynchronous USART Data Transmission using Interrupts
 * REQUIREMENTS : 1. Baud Rate = 115200 bps
 * 2. Word Length = 8 Bits, 1 Stop Bit, Parity Disabled
 * 3. Non-blocking data transmission triggered by onboard Button
 * ============================================================================
 */

#include <string.h>
#include "stm32f407xx.h"
#include "stm32f407xx_usart_driver.h" // Your USART driver header

// Application Execution States
#define STATE_IDLE             0
#define STATE_TX_BUSY          1
#define STATE_TX_DONE          2

// Global handle and state structures
USART_Handle_t USART2Handle;
volatile uint8_t appState = STATE_IDLE;

// Global transmit message payload
char txData[] = "Hello from Bare-Metal STM32 Asynchronous USART! \r\n";

void USART2_GPIOInits(void)
{
    GPIO_Handle_t USARTPins;

    USARTPins.pGPIOx = GPIOA;
    USARTPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    USARTPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP; // Push-Pull for UART Tx
    USARTPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;   // Keep line pulled up high when idle
    USARTPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    USARTPins.GPIO_PinConfig.GPIO_PinAltFunMode = 7;           // AF7 maps to USART2 on STM32F407

    // Configure USART2 TX Pin (PA2)
    USARTPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
    GPIO_Init(&USARTPins);

    // Configure USART2 RX Pin (PA3)
    USARTPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
    GPIO_Init(&USARTPins);


    // ============================================================================
        // CONFIGURE USART2 CTS PIN (PA0) - Required if using Hardware Flow Control
        // ============================================================================
        USARTPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
        GPIO_Init(&USARTPins);

        // ============================================================================
        // CONFIGURE USART2 RTS PIN (PA1) - Required if using Hardware Flow Control
        // ============================================================================
        USARTPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_1;
        GPIO_Init(&USARTPins);


}

void USART2_Inits(void)
{
    USART2Handle.pUSARTx = USART2;
    USART2Handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;         // Operating mode
    USART2Handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;       // Requirement 1: 115200 bps
    USART2Handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;   // Requirement 2a: 1 Stop Bit
    USART2Handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;  // Requirement 2b: 8 Data Bits
    USART2Handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE; // Requirement 2c: No Parity
    USART2Handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;

    USART_Init(&USART2Handle);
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
    USART2_GPIOInits();
    USART2_Inits();

    // 2. Configure and Enable USART2 Interrupt Vector line on ARM Cortex NVIC
    USART_IRQInterruptConfig(IRQ_NO_USART2, ENABLE);

    // 3. Enable the USART2 Peripheral clock and control block
    USART_PeripheralControl(USART2, ENABLE);

    while(1)
    {
        // Onboard user button on PA0 goes HIGH when pressed
        if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
        {
            delay(); // Button debounce delay

            // Re-confirm press after debounce state
            if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
            {
                // Establish current sequence tracking state
                appState = STATE_TX_BUSY;

                /*
                 * PHASE 1: Initiate background collection string sending.
                 * This function turns on TXEIE interrupts, assigns buffer pointers, and exits immediately.
                 */
                while(USART_SendDataIT(&USART2Handle, (uint8_t*)txData, strlen(txData)) != USART_READY);

                // Wait until the background ISR engine finishes pumping out every byte and fires TC
                while(appState != STATE_TX_DONE);

                // Transmission completed successfully without freezing the CPU core!
                appState = STATE_IDLE;

                // Software Hold: Don't repeat until user physically lifts their finger off the button
                while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1);
            }
        }
    }
    return 0;
}

/**
 * @brief  Overridden Application Event Callback function.
 * This is invoked asynchronously by the USART ISR engine whenever a transaction finishes.
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t AppEv)
{
    if(AppEv == USART_EVENT_TX_CMPLT)
    {
        // The last byte passed through the Shift Register and cleared the TX pin wire completely!
        appState = STATE_TX_DONE; // Releases the main thread block safely
    }
}

/**
 * @brief  Overridden system exception handles mapping hardware vectors down to our driver engine.
 */
void USART2_IRQHandler(void)
{
    USART_IRQHandling(&USART2Handle);
}
