/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: May 15, 2026
 *      Author: KIIT
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"

/*
 * This is a Configuration structure for a GPIO pin
 */
typedef struct
{
	uint8_t GPIO_PinNumber;            /* Possible values from @GPIO_PIN_NUMBERS */
	uint8_t GPIO_PinMode;              /* Possible values from @GPIO_PIN_MODES */
	uint8_t GPIO_PinSpeed;             /* Possible values from @GPIO_PIN_SPEED */
	uint8_t GPIO_PinPuPdControl;       /* Possible values from @GPIO_PULL_UP_DOWN */
	uint8_t GPIO_PinOPType;            /* Possible values from @GPIO_OUTPUT_TYPE */
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;


/*
 * This is a Handle structure for a GPIO pin
 */
typedef struct
{
	GPIO_RegDef_t *pGPIOx;       /* This holds the base address of the GPIO port to which the pin belongs */
	GPIO_PinConfig_t GPIO_PinConfig;   /* This holds GPIO pin configuration settings */

}GPIO_Handle_t;



/*
 * @GPIO_PIN_NUMBERS
 * GPIO pin numbers
 */
#define GPIO_PIN_NO_0      0
#define GPIO_PIN_NO_1      1
#define GPIO_PIN_NO_2      2
#define GPIO_PIN_NO_3      3
#define GPIO_PIN_NO_4      4
#define GPIO_PIN_NO_5      5
#define GPIO_PIN_NO_6      6
#define GPIO_PIN_NO_7      7
#define GPIO_PIN_NO_8      8
#define GPIO_PIN_NO_9      9
#define GPIO_PIN_NO_10     10
#define GPIO_PIN_NO_11     11
#define GPIO_PIN_NO_12     12
#define GPIO_PIN_NO_13     13
#define GPIO_PIN_NO_14     14
#define GPIO_PIN_NO_15     15


/* Decimal 0 = Binary 00

   Decimal 1 = Binary 01

   Decimal 2 = Binary 10

   cDecimal 3 = Binary 11 */



 /* GPIO pin possible modes
 */
#define GPIO_MODE_IN      	0
#define GPIO_MODE_OUT     	1
#define GPIO_MODE_ALTFN   	2
#define GPIO_MODE_ANALOG  	3
#define GPIO_MODE_IT_FT     4   /* Interrupt Falling Edge trigger */
#define GPIO_MODE_IT_RT     5   /* Interrupt Rising Edge trigger */
#define GPIO_MODE_IT_RFT    6 /* Interrupt Rising/Falling Edge trigger */
/*
 * GPIO pin possible output types
 */
#define GPIO_OP_TYPE_PP   0    /* Push-Pull */
#define GPIO_OP_TYPE_OD   1    /* Open Drain */

/*
 * GPIO pin possible output speeds
 */
#define GPIO_SPEED_LOW    0
#define GPIO_SPEED_MEDIUM 1
#define GPIO_SPEED_FAST   2
#define GPIO_SPEED_HIGH   3

/*
 * GPIO pin pull up AND pull down configuration macros
 */
#define GPIO_NO_PUPD      0
#define GPIO_PIN_PU       1    /* Pull-up */
#define GPIO_PIN_PD       2    /* Pull-down */


/*
 * @GPIO_PIN_ALT_FUN_MODES
 * Alternate function mappings for STM32F407xx Microcontroller
 */
#define GPIO_AF0        0   /* System / MCO / JTAG / SWD / RTC_50Hz                        */
#define GPIO_AF1        1   /* TIM1 (Timer 1) & TIM2 (Timer 2)                             */
#define GPIO_AF2        2   /* TIM3 (Timer 3) to TIM5 (Timer 5)                             */
#define GPIO_AF3        3   /* TIM8 (Timer 8) to TIM11 (Timer 11)                           */
#define GPIO_AF4        4   /* I2C1, I2C2, I2C3 (Inter-Integrated Circuit)                 */
#define GPIO_AF5        5   /* SPI1, SPI2, SPI3, SPI4 (Serial Peripheral Interface)        */
#define GPIO_AF6        6   /* SPI3 / I2S3ext (Integrated Interchip Sound)                 */
#define GPIO_AF7        7   /* USART1, USART2, USART3, UART5 (Universal Serial Async RX/TX)*/
#define GPIO_AF8        8   /* UART4, UART5, USART6                                        */
#define GPIO_AF9        9   /* CAN1, CAN2 (Controller Area Network) / TIM12 to TIM14       */
#define GPIO_AF10       10  /* OTG_FS (USB On-The-Go Full Speed) / OTG_HS (High Speed)     */
#define GPIO_AF11       11  /* ETH (Ethernet MAC)                                          */
#define GPIO_AF12       12  /* FSMC (Flexible Static Memory Controller) / SDIO / OTG_HS    */
#define GPIO_AF13       13  /* DCMI (Digital Camera Interface)                             */
#define GPIO_AF14       14  /* LTDC (LCD-TFT Display Controller - *Available on F429/439)  */
#define GPIO_AF15       15  /* EVENTOUT (Event Output System Wakeup)                       */


/******************************************************************************************
 *								APIs supported by this driver
 *		 For more information about the APIs check the function definitions
 ******************************************************************************************/

/*
 * Peripheral Clock setup
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/*
 * Data read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

/*
 * IRQ Configuration and ISR handling
 */
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);
























#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */
