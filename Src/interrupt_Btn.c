#include <string.h>
#include "stm32f407xx.h"

void delay(void)
{
    for(uint32_t i = 0 ; i < 500000/2 ; i++);
}

int main(void)
{
    GPIO_Handle_t GpioLed, GpioBtn;

    // Zero out the memory to avoid random values in the structures
    memset(&GpioLed, 0, sizeof(GpioLed));
    memset(&GpioBtn, 0, sizeof(GpioBtn));

    // 1. LED Configuration (Output)
    GpioLed.pGPIOx = GPIOD;
    GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_PeriClockControl(GPIOD, ENABLE);
    GPIO_Init(&GpioLed);

    // 2. Button Configuration (Interrupt)
    GpioBtn.pGPIOx = GPIOA;
    GpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
    GpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT; // Falling Edge Trigger
    GpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU; // Internal Pull-up

    GPIO_PeriClockControl(GPIOA, ENABLE);
    GPIO_Init(&GpioBtn);

    // 3. IRQ Configuration (NVIC Side)
    GPIO_IRQPriorityConfig(IRQ_NO_EXTI0, 15); // Set priority
    GPIO_IRQConfig(IRQ_NO_EXTI0, ENABLE);     // Enable in NVIC

    while(1); // Do nothing, wait for interrupt
}

// 4. The Interrupt Service Routine (ISR)
// This name must match the one in your startup_stm32.s file exactly
void EXTI0_IRQHandler(void)
{
    delay(); // Primitive debouncing
    GPIO_IRQHandling(GPIO_PIN_NO_0); // Clear the pending bit
    GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_12); // Perform the action
}
