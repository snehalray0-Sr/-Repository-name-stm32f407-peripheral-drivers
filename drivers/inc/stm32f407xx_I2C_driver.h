#include "stm32f407xx.h"

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

/******************************************************************************/
/* 1. Configuration Structure for I2Cx Peripheral                             */
/******************************************************************************/
typedef struct
{
    uint32_t I2C_SCLSpeed;        /* Holds SCL clock speed (e.g., 100KHz for Standard Mode, 400KHz for Fast Mode) */
    uint8_t  I2C_DeviceAddress;   /* Holds the device address if the STM32 is configured as a Slave device */
    uint8_t  I2C_ACKControl;      /* Enables or disables ACK configuration (e.g., I2C_ACK_ENABLE / I2C_ACK_DISABLE) */
    uint16_t I2C_FMDutyCycle;     /* Holds the Fast Mode duty cycle configuration (e.g., 2:1 or 16:9) */
} I2C_Config_t;


typedef struct
{
    I2C_RegDef_t     *pI2Cx;         // Base address of I2C peripheral
    I2C_Config_t      I2C_Config;     // Configuration settings
    uint8_t          *pTxBuffer;      // To store application Tx buffer address
    uint8_t          *pRxBuffer;      // To store application Rx buffer address
    uint32_t          TxLen;          // Total bytes to transmit
    uint32_t          RxLen;          // Total bytes to receive
    uint8_t          TxRxState;       // Communication state (Ready, Busy in Tx, Busy in Rx)
    uint8_t          SlaveAddr;       // Target device address
    uint8_t          Sr;              // Repeated Start control (Enable/Disable)
} I2C_Handle_t;

/******************************************************************************************
 * APIs supported by this driver
 * For more information about the arguments, check the function definitions
 ******************************************************************************************/

/*
 * Peripheral Clock setup
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

/*
 * Data Send and Receive (Blocking / Polling based)
 */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr);
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);

uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);
/*
 * IRQ Configuration and ISR handling
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/*
 * Peripheral Control APIs (To enable/disable the I2C peripheral itself)
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi);
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);




void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv);


uint32_t RCC_GetPCLK1Value(void);


uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);


void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx, uint8_t data);
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx);
void I2C_SlaveConfigureInterrupts(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);


void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);






















// Communication Application States
#define I2C_READY             0
#define I2C_BUSY_IN_RX        1
#define I2C_BUSY_IN_TX        2


#define I2C_EV_SLAVE_REQ_DATA    3
#define I2C_EV_SLAVE_RCV_DATA    4
#define I2C_EV_SLAVE_STOP        5


/******************************************************************************/
/* 4. Bit Position Definitions                       */
/******************************************************************************/

/* Bit position definitions for I2C_CR1 */
#define I2C_CR1_PE           0
#define I2C_CR1_NOSTRETCH    7
#define I2C_CR1_START        8
#define I2C_CR1_STOP         9
#define I2C_CR1_ACK          10
#define I2C_CR1_SWRST        15

/* Bit position definitions for I2C_CR2 */
#define I2C_CR2_FREQ         0
#define I2C_CR2_ITERREN      8
#define I2C_CR2_ITEVTEN      9
#define I2C_CR2_ITBUFEN      10

/* Bit position definitions for I2C_OAR1 */
#define I2C_OAR1_ADD0        0
#define I2C_OAR1_ADD71       1
#define I2C_OAR1_ADD98       8
#define I2C_OAR1_ADDMODE     15

/* Bit position definitions for I2C_SR1 */
#define I2C_SR1_SB           0
#define I2C_SR1_ADDR         1
#define I2C_SR1_BTF          2
#define I2C_SR1_ADD10        3
#define I2C_SR1_STOPF        4
#define I2C_SR1_RXNE         6
#define I2C_SR1_TXE          7
#define I2C_SR1_BERR         8
#define I2C_SR1_ARLO         9
#define I2C_SR1_AF           10
#define I2C_SR1_OVR          11
#define I2C_SR1_TIMEOUT      14

/* Bit position definitions for I2C_SR2 */
#define I2C_SR2_MSL          0
#define I2C_SR2_BUSY         1
#define I2C_SR2_TRA          2
#define I2C_SR2_GENCALL      4
#define I2C_SR2_DUALF        7

/* Bit position definitions for I2C_CCR */
#define I2C_CCR_CCR          0
#define I2C_CCR_DUTY         14
#define I2C_CCR_FS           15

// STM32F407xx MCU specific Vector Table IRQ Position Numbers
#define IRQ_NO_I2C1_EV     31   // I2C1 Event Interrupt position vector
#define IRQ_NO_I2C1_ER     32   // I2C1 Error Interrupt position vector
/******************************************************************************/
/* I2C User Configuration Macros                                              */
/******************************************************************************/

/* @I2C_SCLSpeed Definitions */
#define I2C_SCL_SPEED_SM        100000     /* Standard Mode clock speed: 100KHz */
#define I2C_SCL_SPEED_FM4K      400000     /* Fast Mode clock speed: 400KHz     */
#define I2C_SCL_SPEED_FM2K      200000     /* Fast Mode clock speed: 200KHz     */

/* @I2C_AckControl Definitions */
#define I2C_ACK_ENABLE          1          /* Enable automatic ACKing of bytes  */
#define I2C_ACK_DISABLE         0          /* Disable automatic ACKing of bytes */

/* @I2C_FMDutyCycle Definitions */
#define I2C_FM_DUTY_2           0          /* Fast Mode Duty Cycle T_low : T_high = 2   */
#define I2C_FM_DUTY_16_9        1          /* Fast Mode Duty Cycle T_low : T_high = 16/9 */

#define I2C_EV_TX_CMPLT      0
#define I2C_EV_RX_CMPLT      1
#define I2C_ERROR_AF         2
#define I2C_ERROR_BERR       3
#define I2C_ERROR_ARLO       4
#define I2C_ERROR_OVR        5   // Missing flag mapping macro for Overrun/Underrun tracking
/*
 * I2C related status flags definitions
 */
#define I2C_FLAG_TXE         ( 1 << I2C_SR1_TXE)       /* Transmit data register empty          */
#define I2C_FLAG_RXNE        ( 1 << I2C_SR1_RXNE)      /* Receive data register not empty       */
#define I2C_FLAG_SB          ( 1 << I2C_SR1_SB)        /* Start bit (Master mode)               */
#define I2C_FLAG_OVR         ( 1 << I2C_SR1_OVR)       /* Overrun/Underrun error                */
#define I2C_FLAG_AF          ( 1 << I2C_SR1_AF)        /* Acknowledge failure                   */
#define I2C_FLAG_ARLO        ( 1 << I2C_SR1_ARLO)      /* Arbitration lost (Master mode)        */
#define I2C_FLAG_BERR        ( 1 << I2C_SR1_BERR)      /* Bus error                             */
#define I2C_FLAG_STOPF       ( 1 << I2C_SR1_STOPF)     /* Stop detection (Slave mode)           */
#define I2C_FLAG_ADD10       ( 1 << I2C_SR1_ADD10)     /* 10-bit header sent (Master mode)      */
#define I2C_FLAG_BTF         ( 1 << I2C_SR1_BTF)       /* Byte transfer finished                */
#define I2C_FLAG_ADDR        ( 1 << I2C_SR1_ADDR)      /* Address sent (Master) / matched (Slave)*/
#define I2C_FLAG_TIMEOUT     ( 1 << I2C_SR1_TIMEOUT)   /* Timeout or Tlow error                 */

#define I2C_ENABLE_SR    1
#define I2C_DISABLE_SR   0

#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
