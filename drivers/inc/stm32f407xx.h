/*
 * stm32f407xx.h
 *
 *  Created on: May 15, 2026
 *      Author: KIIT
 */

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_
#include <stdint.h>
#include <stddef.h>

#define __vo  volatile


/*
 * ARM Cortex Mx Processor NVIC ISERx register Addresses
 */
#define NVIC_ISER0          ( (__vo uint32_t*)0xE000E100 )
#define NVIC_ISER1          ( (__vo uint32_t*)0xE000E104 )
#define NVIC_ISER2          ( (__vo uint32_t*)0xE000E108 )
#define NVIC_ISER3          ( (__vo uint32_t*)0xE000E10C )


/*
 * ARM Cortex Mx Processor NVIC ICERx register Addresses
 */
#define NVIC_ICER0          ( (__vo uint32_t*)0xE000E180 )
#define NVIC_ICER1          ( (__vo uint32_t*)0xE000E184 )
#define NVIC_ICER2          ( (__vo uint32_t*)0xE000E188 )
#define NVIC_ICER3          ( (__vo uint32_t*)0xE000E18C )









/*
 * ARM Cortex Mx Processor Priority Register Address Calculation
 */
#define NVIC_PR_BASE_ADDR        ((__vo uint32_t*)0xE000E400)



#define NO_PR_BITS_IMPLEMENTED          4

/* * Base addresses of Flash and SRAM memories
 */
#define FLASH_BASEADDR       0x08000000U    /* Starting address of Main Flash memory (where code lives) */
#define SRAM1_BASEADDR       0x20000000U    /* Starting address of first RAM block (for variables/stack) */
#define SRAM2_BASEADDR       0x2001C000U    /* Starting address of second RAM block (extra storage) */
#define ROM_BASEADDR         0x1FFF0000U    /* Starting address of System Memory (Manufacturer Bootloader) */
#define SRAM                 SRAM1_BASEADDR /* Default alias for main system RAM */

/* * AHBx and APBx Bus Peripheral base addresses
 */
/*
 * AHBx and APBx Bus Peripheral base addresses
 */
#define PERIPH_BASE             0x40000000U          /* Base address of all peripherals */
#define APB1PERIPH_BASEADDR     PERIPH_BASE          /* Base address of APB1 Bus */
#define APB2PERIPH_BASEADDR     0x40010000U          /* Base address of APB2 Bus */
#define AHB1PERIPH_BASEADDR     0x40020000U          /* Base address of AHB1 Bus */
#define AHB2PERIPH_BASEADDR     0x50000000U          /* Base address of AHB2 Bus */





/*
 * Peripheral base addresses for GPIOs
 */
#define GPIOA_BASEADDR        (AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR        (AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR        (AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR        (AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR        (AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOF_BASEADDR        (AHB1PERIPH_BASEADDR + 0x1400)
#define GPIOG_BASEADDR        (AHB1PERIPH_BASEADDR + 0x1800)
#define GPIOH_BASEADDR        (AHB1PERIPH_BASEADDR + 0x1C00)
#define GPIOI_BASEADDR        (AHB1PERIPH_BASEADDR + 0x2000)
#define RCC_BASEADDR          (AHB1PERIPH_BASEADDR + 0x3800)
/*
 * Base addresses of peripherals which are hanging on APB1 bus
 */
#define I2C1_BASEADDR         (APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR         (APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR         (APB1PERIPH_BASEADDR + 0x5C00)

#define SPI2_BASEADDR         (APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR         (APB1PERIPH_BASEADDR + 0x3C00)

#define USART2_BASEADDR       (APB1PERIPH_BASEADDR + 0x4400)
#define USART3_BASEADDR       (APB1PERIPH_BASEADDR + 0x4800)
#define UART4_BASEADDR        (APB1PERIPH_BASEADDR + 0x4C00)
#define UART5_BASEADDR        (APB1PERIPH_BASEADDR + 0x5000)

/*
 * Base addresses of peripherals which are hanging on APB2 bus
 */
#define EXTI_BASEADDR         (APB2PERIPH_BASEADDR + 0x3C00)
#define SPI1_BASEADDR         (APB2PERIPH_BASEADDR + 0x3000)
#define SYSCFG_BASEADDR       (APB2PERIPH_BASEADDR + 0x3800)
#define USART1_BASEADDR       (APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR       (APB2PERIPH_BASEADDR + 0x1400)



/**
 * Peripheral Register Definition Structure for GPIO
 */
typedef struct
{
    __vo uint32_t MODER;       /* GPIO port mode register                          Address offset: 0x00 */
    __vo uint32_t OTYPER;      /* GPIO port output type register                   Address offset: 0x04 */
    __vo uint32_t OSPEEDR;     /* GPIO port output speed register                  Address offset: 0x08 */
    __vo uint32_t PUPDR;       /* GPIO port pull-up/pull-down register             Address offset: 0x0C */
    __vo uint32_t IDR;         /* GPIO port input data register                    Address offset: 0x10 */
    __vo uint32_t ODR;         /* GPIO port output data register                   Address offset: 0x14 */
    __vo uint32_t BSRR;        /* GPIO port bit set/reset register                 Address offset: 0x18 */
    __vo uint32_t LCKR;        /* GPIO port configuration lock register            Address offset: 0x1C */
    __vo uint32_t AFR[2];      /* GPIO alternate function registers (Low & High)   Address offset: 0x20-0x24 */
} GPIO_RegDef_t;

typedef struct
{
    __vo uint32_t SR;         /* USART Status register                        Address offset: 0x00 */
    __vo uint32_t DR;         /* USART Data register                          Address offset: 0x04 */
    __vo uint32_t BRR;        /* USART Baud rate register                     Address offset: 0x08 */
    __vo uint32_t CR1;        /* USART Control register 1                     Address offset: 0x0C */
    __vo uint32_t CR2;        /* USART Control register 2                     Address offset: 0x10 */
    __vo uint32_t CR3;        /* USART Control register 3                     Address offset: 0x14 */
    __vo uint32_t GTPR;       /* USART Guard time and prescaler register      Address offset: 0x18 */
} USART_RegDef_t;

/*
 * Peripheral Register Definition structure for SPI
 */
typedef struct
{
  __vo uint32_t CR1;        /* SPI control register 1,       Address offset: 0x00 */
  __vo uint32_t CR2;        /* SPI control register 2,       Address offset: 0x04 */
  __vo uint32_t SR;         /* SPI status register,          Address offset: 0x08 */
  __vo uint32_t DR;         /* SPI data register,            Address offset: 0x0C */
  __vo uint32_t CRCPR;      /* SPI CRC polynomial register,  Address offset: 0x10 */
  __vo uint32_t RXCRCR;     /* SPI Rx CRC register,          Address offset: 0x14 */
  __vo uint32_t TXCRCR;     /* SPI Tx CRC register,          Address offset: 0x18 */
  __vo uint32_t I2SCFGR;    /* SPI_I2S configuration reg,    Address offset: 0x1C */
  __vo uint32_t I2SPR;      /* SPI_I2S prescaler register,   Address offset: 0x20 */
} SPI_RegDef_t;




/**
 * Peripheral Register Definition Structure for RCC (Reset and Clock Control)
 */
typedef struct
{
    __vo uint32_t CR;            /* Offset: 0x00 */
    __vo uint32_t PLLCFGR;       /* Offset: 0x04 */
    __vo uint32_t CFGR;          /* Offset: 0x08 */
    __vo uint32_t CIR;           /* Offset: 0x0C */
    __vo uint32_t AHB1RSTR;      /* Offset: 0x10 */
    __vo uint32_t AHB2RSTR;      /* Offset: 0x14 */
    __vo uint32_t AHB3RSTR;      /* Offset: 0x18 */
    uint32_t      RESERVED0;     /* Offset: 0x1C (Reserved gap) */
    __vo uint32_t APB1RSTR;      /* Offset: 0x20 */
    __vo uint32_t APB2RSTR;      /* Offset: 0x24 */
    uint32_t      RESERVED1[2];  /* Offset: 0x28 - 0x2C (Reserved gap) */
    __vo uint32_t AHB1ENR;       /* Offset: 0x30 */
    __vo uint32_t AHB2ENR;       /* Offset: 0x34 */
    __vo uint32_t AHB3ENR;       /* Offset: 0x38 */
    uint32_t      RESERVED2;     /* Offset: 0x3C (Reserved gap) */
    __vo uint32_t APB1ENR;       /* Offset: 0x40 */
    __vo uint32_t APB2ENR;       /* Offset: 0x44 */
    uint32_t      RESERVED3[2];  /* Offset: 0x48 - 0x4C (Reserved gap) */
    __vo uint32_t AHB1LPENR;     /* Offset: 0x50 */
    __vo uint32_t AHB2LPENR;     /* Offset: 0x54 */
    __vo uint32_t AHB3LPENR;     /* Offset: 0x58 */
    uint32_t      RESERVED4;     /* Offset: 0x5C (Reserved gap) */
    __vo uint32_t APB1LPENR;     /* Offset: 0x60 */
    __vo uint32_t APB2LPENR;     /* Offset: 0x64 */
    uint32_t      RESERVED5[2];  /* Offset: 0x68 - 0x6C (Reserved gap) */
    __vo uint32_t BDCR;          /* Offset: 0x70 */
    __vo uint32_t CSR;           /* Offset: 0x74 */
    uint32_t      RESERVED6[2];  /* Offset: 0x78 - 0x7C (Reserved gap) */
    __vo uint32_t SSCGR;         /* Offset: 0x80 */
    __vo uint32_t PLLI2SCFGR;    /* Offset: 0x84 */
    __vo uint32_t PLLSAICFGR;    /* Offset: 0x88 */
    __vo uint32_t DCKCFGR;       /* Offset: 0x8C */
    __vo uint32_t CKGATENR;      /* Offset: 0x90 */
    __vo uint32_t DCKCFGR2;      /* Offset: 0x94 */
} RCC_RegDef_t;

/*
 * Peripheral register definition structure for EXTI
 */
typedef struct
{
	__vo uint32_t IMR;          /* Interrupt mask register                     Address offset: 0x00 */
	__vo uint32_t EMR;          /* Event mask register                         Address offset: 0x04 */
	__vo uint32_t RTSR;         /* Rising trigger selection register           Address offset: 0x08 */
	__vo uint32_t FTSR;         /* Falling trigger selection register          Address offset: 0x0C */
	__vo uint32_t SWIER;        /* Software interrupt event register           Address offset: 0x10 */
	__vo uint32_t PR;           /* Pending register                            Address offset: 0x14 */

}EXTI_RegDef_t;


/*
 * peripheral register definition structure for SYSCFG
 */
typedef struct
{
	__vo uint32_t MEMRMP;       /* Memory remap register                      Address offset: 0x00 */
	__vo uint32_t PMC;          /* Peripheral mode configuration register     Address offset: 0x04 */
	__vo uint32_t EXTICR[4];    /* External interrupt configuration registers Address offset: 0x08-0x14 */
	uint32_t      RESERVED1[2]; /* Reserved                                   Address offset: 0x18-0x1C */
	__vo uint32_t CMPCR;        /* Compensation cell control register         Address offset: 0x20 */
	uint32_t      RESERVED2[2]; /* Reserved                                   Address offset: 0x24-0x28 */
	__vo uint32_t CFGR;         /* Configuration register                     Address offset: 0x2C */
} SYSCFG_RegDef_t;




typedef struct
{
    __vo uint32_t CR1;        /* I2C Control register 1,      Address offset: 0x00 */
    __vo uint32_t CR2;        /* I2C Control register 2,      Address offset: 0x04 */
    __vo uint32_t OAR1;       /* I2C Own address register 1,  Address offset: 0x08 */
    __vo uint32_t OAR2;       /* I2C Own address register 2,  Address offset: 0x0C */
    __vo uint32_t DR;         /* I2C Data register,           Address offset: 0x10 */
    __vo uint32_t SR1;        /* I2C Status register 1,       Address offset: 0x14 */
    __vo uint32_t SR2;        /* I2C Status register 2,       Address offset: 0x18 */
    __vo uint32_t CCR;        /* I2C Clock control register,  Address offset: 0x1C */
    __vo uint32_t TRISE;      /* I2C TRISE register,          Address offset: 0x20 */
    __vo uint32_t FLTR;       /* I2C FLTR register,           Address offset: 0x24 */
} I2C_RegDef_t;




 /* Peripheral Definitions (Peripheral base addresses cast to GPIO_RegDef_t)
 */
#define GPIOA    ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB    ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC    ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD    ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE    ((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF    ((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG    ((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH    ((GPIO_RegDef_t*)GPIOH_BASEADDR)
#define GPIOI    ((GPIO_RegDef_t*)GPIOI_BASEADDR)

#define RCC      ((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI     ((EXTI_RegDef_t*)EXTI_BASEADDR)

#define SYSCFG   ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

/*
 * Peripheral definitions (Peripheral base addresses typecasted to SPI_RegDef_t)
 */
#define SPI1               ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2               ((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3               ((SPI_RegDef_t*)SPI3_BASEADDR)


#define I2C1                 ((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2                 ((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3                 ((I2C_RegDef_t*)I2C3_BASEADDR)

#define USART1    ((USART_RegDef_t*)USART1_BASEADDR)
#define USART2    ((USART_RegDef_t*)USART2_BASEADDR)
#define USART3    ((USART_RegDef_t*)USART3_BASEADDR)
#define UART4                 ((USART_RegDef_t*)UART4_BASEADDR)
#define UART5                 ((USART_RegDef_t*)UART4_BASEADDR)
#define USART6                ((USART_RegDef_t*)USART6_BASEADDR)


/*
 * Clock Enable Macros for GPIOx peripherals
 */
#define GPIOA_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 0 ) )
#define GPIOB_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 1 ) )
#define GPIOC_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 2 ) )
#define GPIOD_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 3 ) )
#define GPIOE_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 4 ) )
#define GPIOF_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 5 ) )
#define GPIOG_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 6 ) )
#define GPIOH_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 7 ) )
#define GPIOI_PCLK_EN()    ( RCC->AHB1ENR |= ( 1 << 8 ) )
/*
 * Clock Enable Macros for I2Cx peripherals
 */
#define I2C1_PCLK_EN()     ( RCC->APB1ENR |= ( 1 << 21 ) )
#define I2C2_PCLK_EN()     ( RCC->APB1ENR |= ( 1 << 22 ) )
#define I2C3_PCLK_EN()     ( RCC->APB1ENR |= ( 1 << 23 ) )

/*
 * Clock Enable Macros for SPIx peripherals
 */
#define SPI1_PCLK_EN()     ( RCC->APB2ENR |= ( 1 << 12 ) )
#define SPI2_PCLK_EN()     ( RCC->APB1ENR |= ( 1 << 14 ) )
#define SPI3_PCLK_EN()     ( RCC->APB1ENR |= ( 1 << 15 ) )

/*
/*
 * Clock Enable Macros for USARTx peripherals
 */
#define USART1_PCLK_EN()   ( RCC->APB2ENR |= ( 1 << 4 ) )
#define USART2_PCLK_EN()   ( RCC->APB1ENR |= ( 1 << 17 ) )
#define USART3_PCLK_EN()   ( RCC->APB1ENR |= ( 1 << 18 ) )
#define UART4_PCLK_EN()    ( RCC->APB1ENR |= ( 1 << 19 ) )
#define UART5_PCLK_EN()    ( RCC->APB1ENR |= ( 1 << 20 ) )
#define USART6_PCLK_EN()   ( RCC->APB2ENR |= ( 1 << 5 ) )



/*
 * Clock Enable Macro for SYSCFG peripheral
 */
#define SYSCFG_PCLK_EN()   ( RCC->APB2ENR |= ( 1 << 14 ) )

//-------------------------------------------------------------------

/*
 * Peripheral Clock Disable Macros
 */
#define GPIOA_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 7))
#define GPIOI_PCLK_DI()    (RCC->AHB1ENR &= ~(1 << 8))


 /* Clock Disable Macros for I2Cx peripherals
 */
#define I2C1_PCLK_DI()     ( RCC->APB1ENR &= ~( 1 << 21 ) )
#define I2C2_PCLK_DI()     ( RCC->APB1ENR &= ~( 1 << 22 ) )
#define I2C3_PCLK_DI()     ( RCC->APB1ENR &= ~( 1 << 23 ) )

/*
 * Clock Disable Macros for SPIx peripherals
 */
#define SPI1_PCLK_DI()     ( RCC->APB2ENR &= ~( 1 << 12 ) )
#define SPI2_PCLK_DI()     ( RCC->APB1ENR &= ~( 1 << 14 ) )
#define SPI3_PCLK_DI()     ( RCC->APB1ENR &= ~( 1 << 15 ) )

/*
 * Clock Disable Macros for USARTx peripherals
 */
#define USART1_PCLK_DI()   ( RCC->APB2ENR &= ~( 1 << 4 ) )
#define USART2_PCLK_DI()   ( RCC->APB1ENR &= ~( 1 << 17 ) )
#define USART3_PCLK_DI()   ( RCC->APB1ENR &= ~( 1 << 18 ) )
#define UART4_PCLK_DI()    ( RCC->APB1ENR &= ~( 1 << 19 ) )
#define UART5_PCLK_DI()    ( RCC->APB1ENR &= ~( 1 << 20 ) )
#define USART6_PCLK_DI()   ( RCC->APB2ENR &= ~( 1 << 5 ) )

/*
 * Macros to reset GPIOx peripherals
 */
#define GPIOA_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0)); }while(0)
#define GPIOB_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1)); }while(0)
#define GPIOC_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2)); }while(0)
#define GPIOD_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3)); }while(0)
#define GPIOE_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4)); }while(0)
#define GPIOF_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 5)); (RCC->AHB1RSTR &= ~(1 << 5)); }while(0)
#define GPIOG_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 6)); (RCC->AHB1RSTR &= ~(1 << 6)); }while(0)
#define GPIOH_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 7)); (RCC->AHB1RSTR &= ~(1 << 7)); }while(0)
#define GPIOI_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 8)); (RCC->AHB1RSTR &= ~(1 << 8)); }while(0)


/*
 * Bit position definitions for SPI Status Register (SR)
 */

#define SPI_RXNE_FLAG        (1 << 0)   // Bit 0: Receive buffer not empty
#define SPI_TXE_FLAG         (1 << 1)   // Bit 1: Transmit buffer empty
#define SPI_BSY_FLAG         (1 << 7)   // Bit 7: Busy flag


/**
 * @brief SPI Status Register (SPI_SR) Flag Functions
 * * Bit 0 - RXNE  : Receive Buffer Not Empty
 * 0: Empty. No data arrived.
 * 1: Not Empty. Data ready to read in SPI_DR.
 * * Bit 1 - TXE   : Transmit Buffer Empty
 * 0: Full. Hardware is busy. Do not write to SPI_DR.
 * 1: Empty. Safe to write next byte/half-word to SPI_DR.
 * * Bit 2 - CHSIDE: Channel Side (I2S Mode)
 * 0: Left channel audio.  | 1: Right channel audio.
 * * Bit 3 - UDR   : Underrun Flag (I2S Slave Mode)
 * 1: CPU failed to send audio data to SPI_DR fast enough.
 * * Bit 4 - CRCERR: CRC Error Flag
 * 1: Data corrupted over physical wire (Checksum mismatch).
 * * Bit 5 - MODF  : Mode Fault Error
 * 1: Multi-master conflict (NSS pin forced LOW in Master Mode).
 * * Bit 6 - OVR   : Overrun Error
 * 1: New byte arrived before old byte was read from SPI_DR.
 * * Bit 7 - BSY   : Busy Flag
 * 0: Peripheral Idle.     | 1: Hardware communication active.
 */



















/*
 * General status macros
 */
#define FLAG_SET        1
#define FLAG_RESET      0






/*
 * Macro to convert GPIO base address to a numerical port code
 */
#define GPIO_BASEADDR_TO_CODE(x)      ( (x == GPIOA)?0:\
                                        (x == GPIOB)?1:\
                                        (x == GPIOC)?2:\
                                        (x == GPIOD)?3:\
                                        (x == GPIOE)?4:\
                                        (x == GPIOF)?5:\
                                        (x == GPIOG)?6:\
                                        (x == GPIOH)?7:\
                                        (x == GPIOI)?8:0 )

/*
 * Macros to reset SPI peripherals (using RCC APB1RSTR and APB2RSTR registers)
 */
#define SPI1_REG_RESET()        do{ RCC->APB2RSTR |= (1 << 12); RCC->APB2RSTR &= ~(1 << 12); }while(0)
#define SPI2_REG_RESET()        do{ RCC->APB1RSTR |= (1 << 14); RCC->APB1RSTR &= ~(1 << 14); }while(0)
#define SPI3_REG_RESET()        do{ RCC->APB1RSTR |= (1 << 15); RCC->APB1RSTR &= ~(1 << 15); }while(0)

/*
 * Reset macros for I2C peripherals (Using the APB1RSTR Register)
 */
#define I2C1_REG_RESET()    do { RCC->APB1RSTR |= (1 << 21); RCC->APB1RSTR &= ~(1 << 21); } while(0)
#define I2C2_REG_RESET()    do { RCC->APB1RSTR |= (1 << 22); RCC->APB1RSTR &= ~(1 << 22); } while(0)
#define I2C3_REG_RESET()    do { RCC->APB1RSTR |= (1 << 23); RCC->APB1RSTR &= ~(1 << 23); } while(0)


/*
 * IRQ (Interrupt Request) Numbers of STM32F407 MCU
 * NOTE: These are taken from the MCU specific datasheet
 */

#define IRQ_NO_EXTI0       6
#define IRQ_NO_EXTI1       7
#define IRQ_NO_EXTI2       8
#define IRQ_NO_EXTI3       9
#define IRQ_NO_EXTI4       10
#define IRQ_NO_EXTI9_5     23
#define IRQ_NO_EXTI15_10   40


#define IRQ_NO_SPI1           35
#define IRQ_NO_SPI2           36
#define IRQ_NO_SPI3           51





// Vector Positions for USART Devices
#define IRQ_NO_USART1     37
#define IRQ_NO_USART2     38
#define IRQ_NO_USART3     39
#define IRQ_NO_UART4      52
#define IRQ_NO_UART5      53
#define IRQ_NO_USART6     71


/* * Some generic macros
 */
#define ENABLE            1
#define DISABLE           0
#define SET               ENABLE
#define RESET             DISABLE
#define GPIO_PIN_SET      SET
#define GPIO_PIN_RESET    RESET

#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_I2C_driver.h"
#include "stm32f407xx_usart_driver.h"

#endif /* INC_STM32F407XX_H_ */
