#include "stm32f407xx.h"

I2C_Handle_t I2C1Handle;
uint8_t tx_counter = 0;
uint8_t rx_buffer[100];
uint32_t rx_index = 0;

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv)
{
    if(AppEv == I2C_EV_SLAVE_REQ_DATA)
    {
        // Master wants a byte! Directly use your single-byte register write API
        // We can send a sequence or fixed telemetry data
        I2C_SlaveSendData(pI2CHandle->pI2Cx, tx_counter++);
    }
    else if(AppEv == I2C_EV_SLAVE_RCV_DATA)
    {
        // Master sent us a byte! Read it instantly out of DR before it gets overwritten
        rx_buffer[rx_index++] = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);
    }
    else if(AppEv == I2C_EV_SLAVE_STOP)
    {
        // Master stopped talking. Reset index tracking markers safely.
        rx_index = 0;
        tx_counter = 0;
    }
}

