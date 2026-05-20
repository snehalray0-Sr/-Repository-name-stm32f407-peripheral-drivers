#include "stm32f407xx.h"

#ifndef STM32F407XX_SPI_DRIVER_H_
#define STM32F407XX_SPI_DRIVER_H_
/*
 * Configuration structure for SPIx peripheral
 */
typedef struct
{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;
}SPI_Config_t;



typedef struct
{
	SPI_RegDef_t 	*pSPIx;       /*!< This holds the base address of SPIx(x:0,1,2) peripheral >*/
	SPI_Config_t 	SPIConfig;    /*!< This holds the SPI configuration settings               >*/
	uint8_t 		*pTxBuffer;   /*!< To store the app. Tx buffer address                     >*/
	uint8_t 		*pRxBuffer;   /*!< To store the app. Rx buffer address                     >*/
	uint32_t 		TxLen;        /*!< To store Tx len                                         >*/
	uint32_t 		RxLen;        /*!< To store Rx len                                         >*/
	uint8_t 		TxState;      /*!< To store Tx state                                       >*/
	uint8_t 		RxState;      /*!< To store Rx state                                       >*/
} SPI_Handle_t;



 /* Peripheral Clock setup
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 * Data Send and Receive
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
 * Other Peripheral Control APIs
 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);



uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);




/*
 * Application Event Callback Application Prototype
 */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv);

// Predefined Event Macros
#define SPI_EVENT_TX_CMPLT    1
#define SPI_EVENT_RX_CMPLT    2
#define SPI_EVENT_OVR_ERR     3


/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_SLAVE			0
#define SPI_DEVICE_MODE_MASTER			1

/*
 * @SPI_BusConfig
 */
/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD                1   /* Full Duplex */
#define SPI_BUS_CONFIG_HD                2   /* Half Duplex */
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY    3   /* Simplex Receive Only */

/*
 * @SPI_SclkSpeed
 * SPI clock speed can be configured from fPCLK divided by 2 up to 256
 */
#define SPI_SCLK_SPEED_DIV2             0
#define SPI_SCLK_SPEED_DIV4             1
#define SPI_SCLK_SPEED_DIV8             2
#define SPI_SCLK_SPEED_DIV16            3
#define SPI_SCLK_SPEED_DIV32            4
#define SPI_SCLK_SPEED_DIV64            5
#define SPI_SCLK_SPEED_DIV128           6
#define SPI_SCLK_SPEED_DIV256           7

/*
 * @SPI_DFF (Data Frame Format)
 */
#define SPI_DFF_8BITS					0
#define SPI_DFF_16BITS					1

/*
 * @SPI_CPOL (Clock Polarity)
 */
#define SPI_CPOL_LOW					0
#define SPI_CPOL_HIGH					1

/*
 * @SPI_CPHA (Clock Phase)
 */
#define SPI_CPHA_LOW					0
#define SPI_CPHA_HIGH					1

/*
 * @SPI_SSM (Software Slave Management)
 */
#define SPI_SSM_DI						0   /* Hardware management (SSI disabled) */
#define SPI_SSM_EN						1   /* Software management (SSI enabled) */

#define SPI_READY           0
#define SPI_BUSY_IN_RX      1
#define SPI_BUSY_IN_TX      2



/*
 * Bit position definitions SPI_CR2
 */
#define SPI_CR2_RXDMAEN       0
#define SPI_CR2_TXDMAEN       1
#define SPI_CR2_SSOE          2
#define SPI_CR2_FRF           4
#define SPI_CR2_ERRIE         5
#define SPI_CR2_RXNEIE        6
#define SPI_CR2_TXEIE         7

/*
 * Bit position definitions SPI_SR
 */
#define SPI_SR_RXNE           0
#define SPI_SR_TXE            1
#define SPI_SR_CHSIDE         2
#define SPI_SR_UDR            3
#define SPI_SR_CRCERR         4
#define SPI_SR_MODF           5
#define SPI_SR_OVR            6
#define SPI_SR_BSY            7
#define SPI_SR_FRE            8
/*
 * Bit position definitions for SPI Control Register 1 (SPI_CR1)
 */
#define SPI_CR1_DFF          11   // Bit 11: Data frame format



#endif

