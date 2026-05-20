


#include "stm32f407xx.h"

// Software delay function
void delay(void)
{
    for(uint32_t i = 0 ; i < 500000 ; i++);
}

int main(void)
{
    GPIO_Handle_t GpioLed;

    // 1. Configure the GPIO Port
    GpioLed.pGPIOx = GPIOD;

    // 2. Configure the Pin Settings
    GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    // 3. Enable the Peripheral Clock
    GPIO_PeriClockControl(GPIOD, ENABLE);

    // 4. Initialize the GPIO Peripheral
    GPIO_Init(&GpioLed);

    while(1)
    {
        // Toggle the LED pin
        GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_12);

        // Wait for a bit
        delay();
    }

    return 0;
}

