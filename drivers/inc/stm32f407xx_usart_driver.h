
 #include "stm32f407xx.h"

#ifndef INC_STM32F407XX_USART_DRIVER_H_
#define INC_STM32F407XX_USART_DRIVER_H_



/*
 * Configuration structure for USARTx peripheral
 */
typedef struct
{
	uint8_t USART_Mode;
	uint32_t USART_Baud;
	uint8_t USART_NoOfStopBits;
	uint8_t USART_WordLength;
	uint8_t USART_ParityControl;
	uint8_t USART_HWFlowControl;
}USART_Config_t;


/*
 * Handle structure for USARTx peripheral
 */
typedef struct
{
	USART_RegDef_t *pUSARTx;
	USART_Config_t   USART_Config;
	uint8_t   *pTxBuffer;
	    uint8_t   *pRxBuffer;
	    uint32_t   TxLen;
	    uint32_t   RxLen;
	    uint8_t    TxBusyState;
	    uint8_t    RxBusyState;
}USART_Handle_t;



/*
 *@USART_Mode
 *Possible options for USART_Mode
 */
#define USART_MODE_ONLY_TX 0
#define USART_MODE_ONLY_RX 1
#define USART_MODE_TXRX  2

/*
 *@USART_Baud
 *Possible options for USART_Baud
 */
#define USART_STD_BAUD_1200					1200
#define USART_STD_BAUD_2400					400
#define USART_STD_BAUD_9600					9600
#define USART_STD_BAUD_19200 				19200
#define USART_STD_BAUD_38400 				38400
#define USART_STD_BAUD_57600 				57600
#define USART_STD_BAUD_115200 				115200
#define USART_STD_BAUD_230400 				230400
#define USART_STD_BAUD_460800 				460800
#define USART_STD_BAUD_921600 				921600
#define USART_STD_BAUD_2M 					2000000
#define USART_STD_BAUD_3M 					3000000


/*
 *@USART_ParityControl
 *Possible options for USART_ParityControl
 */
#define USART_PARITY_EN_ODD   2
#define USART_PARITY_EN_EVEN  1
#define USART_PARITY_DISABLE   0

/*
 *@USART_WordLength
 *Possible options for USART_WordLength
 */
#define USART_WORDLEN_8BITS  0
#define USART_WORDLEN_9BITS  1

/*
 *@USART_NoOfStopBits
 *Possible options for USART_NoOfStopBits
 */
#define USART_STOPBITS_1     0
#define USART_STOPBITS_0_5   1
#define USART_STOPBITS_2     2
#define USART_STOPBITS_1_5   3



/* Status Register (SR) Bit Positions */
#define USART_SR_PE             0   /* Parity Error */
#define USART_SR_FE             1   /* Framing Error */
#define USART_SR_NE             2   /* Noise Error Flag */
#define USART_SR_ORE            3   /* Overrun Error */
#define USART_SR_IDLE           4   /* IDLE Line Detected */
#define USART_SR_RXNE           5   /* Read Data Register Not Empty */
#define USART_SR_TC             6   /* Transmission Complete */
#define USART_SR_TXE            7   /* Transmit Data Register Empty */
#define USART_SR_LBD            8   /* LIN Break Detection Flag */
#define USART_SR_CTS            9   /* CTS Change Flag */

/* Control Register 1 (CR1) Bit Positions */
#define USART_CR1_SBK           0   /* Send Break */
#define USART_CR1_RWU           1   /* Receiver Wakeup */
#define USART_CR1_RE            2   /* Receiver Enable */
#define USART_CR1_TE            3   /* Transmitter Enable */
#define USART_CR1_IDLEIE        4   /* IDLE Interrupt Enable */
#define USART_CR1_RXNEIE        5
#define USART_CR1_TCIE          6
#define USART_CR1_TXEIE         7
#define USART_CR1_PEIE          8   /* PE Interrupt Enable */
#define USART_CR1_PS            9   /* Parity Selection */
#define USART_CR1_PCE           10  /* Parity Control Enable */
#define USART_CR1_WAKE          11  /* Wakeup Method */
#define USART_CR1_M             12  /* Word Length Selection */
#define USART_CR1_UE            13  /* USART Enable */
#define USART_CR1_OVER8         15

/* Control Register 3 (CR3) Bit Positions */
#define USART_CR3_EIE           0   /* Error Interrupt Enable */
#define USART_CR3_IREN          1   /* IrDA Mode Enable */
#define USART_CR3_IRLP          2   /* IrDA Low-Power */
#define USART_CR3_HDSEL         3   /* Half-Duplex Selection */
#define USART_CR3_NACK          4   /* Smartcard NACK Enable */
#define USART_CR3_SCEN          5   /* Smartcard Mode Enable */
#define USART_CR3_DMAR          6   /* DMA Enable Receiver */
#define USART_CR3_DMAT          7   /* DMA Enable Transmitter */
#define USART_CR3_RTSE          8   /* Request To Send Enable */
#define USART_CR3_CTSE          9   /* Clear To Send Enable */
#define USART_CR3_CTSIE         10  /* CTS Interrupt Enable */
#define USART_CR3_ONEBIT        11  /* One sample bit method enable */





/* * USART Application Event Callback Event ID Tokens
 */
#define USART_EVENT_TX_CMPLT      0
#define USART_EVENT_RX_CMPLT      1
#define USART_EVENT_IDLE          2
#define USART_EVENT_CTS           3
#define USART_EVENT_ORE           4
#define USART_ERREVENT_FE         5
#define USART_ERREVENT_NE         6
#define USART_ERREVENT_ORE        7

#define USART_CR2_STOP            12

#define USART_EVENT_CTS           3

/*
 *@USART_HWFlowControl
 *Possible options for USART_HWFlowControl
 */
#define USART_HW_FLOW_NONE    	0
#define USART_HW_FLOW_CTS    	1
#define USART_HW_FLOW_RTS    	2
#define USART_HW_FLOW_CTS_RTS	3

/* Flag Status Names based on Status Register (SR) bits */
#define USART_FLAG_TXE          (1 << 7)
#define USART_FLAG_RXNE         (1 << 5)
#define USART_FLAG_TC           (1 << 6)

/* Transmission/Reception Application Execution States */
#define USART_BUSY_IN_TX        1
#define USART_BUSY_IN_RX        2
#define USART_READY             0

/* Control Register Interrupt Enable Shifts */
#define USART_CR1_TXEIE         7
#define USART_CR1_TCIE          6
#define USART_CR1_RXNEIE        5
#define USART_CR1_OVER8         15  /* Oversampling by 8 selection bit position */

/******************************************************************************************
 *								APIs supported by this driver
 *		 For more information about the APIs check the function definitions
 ******************************************************************************************/
/*
 * Peripheral Clock setup
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_RegDef_t *pUSARTx);


/*
 * Data Send and Receive
 */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void USART_IRQHandling(USART_Handle_t *pHandle);

/*
 * Other Peripheral Control APIs
 */
void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi);
uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx , uint32_t FlagName);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate);
uint32_t RCC_GetPCLK2Value(void);
uint32_t RCC_GetPCLK1Value(void);
/*
 * Application callback
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEv);

#endif /* INC_STM32F407XX_USART_DRIVER_H_ */
