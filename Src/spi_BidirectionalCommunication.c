#include <string.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"

//=============================================================================
// MACROS FROM COURSE EXERCISE IMAGES
//=============================================================================
// command codes
#define COMMAND_LED_CTRL       0x50
#define COMMAND_SENSOR_READ    0x51
#define COMMAND_LED_READ       0x52
#define COMMAND_PRINT          0x53
#define COMMAND_ID_READ        0x54

#define LED_ON                 1
#define LED_OFF                0

// From Image 2: Arduino Target Pin
#define LED_PIN                9

// arduino analog pins
#define ANALOG_PIN0            0
#define ANALOG_PIN1            1
#define ANALOG_PIN2            2
#define ANALOG_PIN3            3
#define ANALOG_PIN4            4

// Helper function to handle debouncing and spacing out execution blocks
void delay(void)
{
	for(uint32_t i = 0; i < 300000; i++);
}

// Helper function to wait for the user button to be pressed and released cleanly
void wait_for_button_press(void)
{
	while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == GPIO_PIN_RESET);
	delay();
	while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == GPIO_PIN_SET);
}

// From Image 3: Verification Helper Function
uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if(ackbyte == 0xF5)
	{
		// ack
		return 1;
	}
	return 0;
}

void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;
	GPIOB_PCLK_EN();

	memset(&SPIPins, 0, sizeof(SPIPins));
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// SCLK Pin (PB13)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	// MOSI Pin (PB15)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	// MISO Pin (PB14)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	// Hardware NSS Pin (PB12)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}

void Button_GPIOInit(void)
{
	GPIO_Handle_t MasterButton;
	GPIOA_PCLK_EN();

	memset(&MasterButton, 0, sizeof(MasterButton));
	MasterButton.pGPIOx = GPIOA;
	MasterButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	MasterButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	MasterButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	MasterButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_Init(&MasterButton);
}

void SPI2_Inits(void)
{
	SPI_Handle_t SPI2Handle;
	memset(&SPI2Handle, 0, sizeof(SPI2Handle));

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;
	SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_DI;

	SPI_Init(&SPI2Handle);
}

int main(void)
{
	Button_GPIOInit();
	SPI2_GPIOInits();
	SPI2_Inits();

	SPI_SSOEConfig(SPI2, ENABLE);

	uint8_t dummy_byte = 0xFF;

	while(1)
	{
		//-------------------------------------------------------------------------
		// EXECUTING STEP 4: COMMAND_LED_CTRL
		//-------------------------------------------------------------------------
		wait_for_button_press();

		SPI_PeripheralControl(SPI2, ENABLE);

		// From Image 1: Command Phase Code Flow
		uint8_t commndcode = COMMAND_LED_CTRL;
		uint8_t ackbyte;

		SPI_SendData(SPI2, &commndcode, 1);

		// Send some dummy bits (1byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_byte, 1);

		// Read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		// From Image 4: Argument Phase Code Flow
		if ( SPI_VerifyResponse(ackbyte) )
		{
			// send arguments
			uint8_t args[2];
			args[0] = LED_PIN;
			args[1] = LED_ON;

			// Send the argument parameters array over MOSI
			SPI_SendData(SPI2, args, 2);
		}

		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG) == FLAG_SET);
		SPI_PeripheralControl(SPI2, Mackay_DISABLE);


		//-------------------------------------------------------------------------
		// EXECUTING STEP 6: COMMAND_SENSOR_READ
		//-------------------------------------------------------------------------
		wait_for_button_press();

		SPI_PeripheralControl(SPI2, ENABLE);

		commndcode = COMMAND_SENSOR_READ;
		SPI_SendData(SPI2, &commndcode, 1);
		SPI_SendData(SPI2, &dummy_byte, 1);
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if ( SPI_VerifyResponse(ackbyte) )
		{
			uint8_t analog_pin = ANALOG_PIN0;
			SPI_SendData(SPI2, &analog_pin, 1);

			delay();

			uint8_t sensor_val = 0;
			SPI_ReceiveData(SPI2, &sensor_val, 1);
		}

		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG) == FLAG_SET);
		SPI_PeripheralControl(SPI2, DISABLE);


		//-------------------------------------------------------------------------
		// EXECUTING STEP 8: COMMAND_LED_READ
		//-------------------------------------------------------------------------
		wait_for_button_press();

		SPI_PeripheralControl(SPI2, ENABLE);

		commndcode = COMMAND_LED_READ;
		SPI_SendData(SPI2, &commndcode, 1);
		SPI_SendData(SPI2, &dummy_byte, 1);
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if ( SPI_VerifyResponse(ackbyte) )
		{
			uint8_t pin_to_check = LED_PIN;
			SPI_SendData(SPI2, &pin_to_check, 1);

			uint8_t led_status = 0;
			SPI_ReceiveData(SPI2, &led_status, 1);
		}

		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG) == FLAG_SET);
		SPI_PeripheralControl(SPI2, DISABLE);
	}

	return 0;
}
