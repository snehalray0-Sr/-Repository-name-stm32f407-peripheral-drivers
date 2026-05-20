#include <string.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"

void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;

	// Clear all members of the structure to 0 before setting configs
	memset(&SPIPins, 0, sizeof(SPIPins));

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5; // AF5 is SPI2 for Port B
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// 1. Configure SCLK Pin (PB13)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	// 2. Configure MOSI Pin (PB15)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits(void)
{
	SPI_Handle_t SPI2Handle;

	// Clear all members of the structure to 0 before setting configs
	memset(&SPI2Handle, 0, sizeof(SPI2Handle));

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;

	// Requirement 2: Max possible speed (fPCLK / 2)
	SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;

	// Requirement 3: Change this to SPI_DFF_16BITS to test 16-bit mode!
	SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;

	SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_EN;

	SPI_Init(&SPI2Handle);
}

int main(void)
{
	char user_data[] = "Hello world";

	// Initialize the GPIO pins to behave as SPI2 lines
	SPI2_GPIOInits();

	// Initialize the SPI2 peripheral parameters
	SPI2_Inits();

	// Pull SSI high to avoid a master Mode Fault error
	SPI_SSIConfig(SPI2, ENABLE);

	// Enable the SPI2 peripheral circuit (Set SPE bit in CR1)
	SPI_PeripheralControl(SPI2, ENABLE);

	// Send the data string (Length calculated automatically via strlen)
	SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));

	// Disable SPI2 after sending data safely
	SPI_PeripheralControl(SPI2, DISABLE);

	while(1);

	return 0;
}
