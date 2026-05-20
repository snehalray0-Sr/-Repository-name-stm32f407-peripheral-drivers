#include <string.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"

// Helper function to create a small debouncing delay for the button press
void delay(void)
{
	for(uint32_t i = 0; i < 200000; i++);
}

void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;

	// Enable the peripheral clock for GPIOB
	GPIOB_PCLK_EN();

	memset(&SPIPins, 0, sizeof(SPIPins));
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5; // AF5 routes pins to SPI2
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// 1. Configure SCLK Pin (PB13)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	// 2. Configure MOSI Pin (PB15)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	// 3. Configure Hardware NSS Pin (PB12)
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}

void Button_GPIOInit(void)
{
	GPIO_Handle_t MasterButton;

	// Enable the peripheral clock for GPIOA (User button lives on PA0)
	GPIOA_PCLK_EN();

	memset(&MasterButton, 0, sizeof(MasterButton));
	MasterButton.pGPIOx = GPIOA;
	MasterButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	MasterButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	MasterButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	MasterButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD; // Onboard button has an external pull-down

	GPIO_Init(&MasterButton);
}

void SPI2_Inits(void)
{
	SPI_Handle_t SPI2Handle;

	memset(&SPI2Handle, 0, sizeof(SPI2Handle));

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;       // Req 1: Full Duplex
	SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER; // Req 2: Master Mode
	SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;                 // Req 3: DFF = 0 (8-bit)
	SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_DI;                    // Req 4: Hardware Slave Management (SSM = 0)
	SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;     // Req 5: 16MHz / 8 = 2MHz SCLK

	SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;                 // Default Mode 0
	SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;

	SPI_Init(&SPI2Handle);
}

int main(void)
{
	char user_data[] = "Hello world";

	// Initialize all GPIO Pins and the SPI2 peripheral
	Button_GPIOInit();
	SPI2_GPIOInits();
	SPI2_Inits();

	/*
	 * Since SSM = 0 (Hardware Mode), we MUST enable SSOE.
	 * This makes the physical PB12 (NSS) pin behave as an automatic output.
	 * When SPE = 1, NSS goes LOW. When SPE = 0, NSS goes HIGH.
	 */
	SPI_SSOEConfig(SPI2, ENABLE);

	while(1)
	{
		// Wait until the onboard button on PA0 is pressed (Active High)
		if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == GPIO_PIN_SET)
		{
			// Debounce button press
			delay();

			// Enable the SPI2 peripheral circuit (This pulls physical PB12 NSS line LOW)
			SPI_PeripheralControl(SPI2, ENABLE);

			// Note Requirement: Slave needs to know the payload length first!
			// Send 1 byte containing the total length of the upcoming string
			uint8_t dataLen = strlen(user_data);
			SPI_SendData(SPI2, &dataLen, 1);

			// Now send the actual string data
			SPI_SendData(SPI2, (uint8_t*)user_data, dataLen);

			// HARDWARE GUARD: Confirm data completely left the physical Shift Register wires
			while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG) == FLAG_SET);

			// Disable SPI2 (This automatically releases physical PB12 NSS line back to HIGH)
			SPI_PeripheralControl(SPI2, DISABLE);
		}
	}

	return 0;
}


























/* ==================================================================================
 * STM32 SPI NSS CONFIGURATION CHEAT SHEET
 * ==================================================================================
 * Use this matrix to configure Master/Slave Select pins based on your bus topology.
 * * Legend:
 * - SSM  : Software Slave Management (1 = Disconnect physical pin, 0 = Use physical pin)
 * - SSI  : Internal Slave Select (1 = Virtual 3.3V, 0 = Virtual Ground) [Valid when SSM=1]
 * - SSOE : Slave Select Output Enable (1 = Auto hardware output, 0 = Input) [Valid when SSM=0]
 * * ----------------------------------------------------------------------------------
 * APPLICATION SCENARIO         | SSM | SSI | SSOE | PHYSICAL PIN BEHAVIOR
 * ----------------------------------------------------------------------------------
 * 1. Master + 1 Slave           |  0  |  X  |  1   | Dedicated physical hardware NSS pin
 * (Automatic Hardware Mode)  |     |     |      | automatically drops to 0V when SPE=1
 * |     |     |      | and snaps back to 3.3V when SPE=0.
 * ----------------------------------------------------------------------------------
 * 2. Master + Multiple Slaves   |  1  |  1  |  X   | Dedicated NSS pin is freed for normal
 * (Manual GPIO Mode)         |     |     |      | use. Master keeps virtual 3.3V via SSI
 * |     |     |      | to prevent MODF crash. You use standard
 * |     |     |      | GPIO pins to manually ground slaves.
 * ----------------------------------------------------------------------------------
 * 3. Isolated Master Test       |  1  |  1  |  X   | Virtual high state inside CR1 register
 * (No Slave Attached Bench)  |     |     |      | keeps internal Master active and safe
 * |     |     |      | from triggering a Mode Fault error.
 * ----------------------------------------------------------------------------------
 * 4. STM32 Acting as a Slave    |  1  |  0  |  X   | Virtual internal ground tells the SPI
 * (Always Listening Mode)    |     |     |      | engine it is permanently selected,
 * |     |     |      | bypassing the physical hardware pin.
 * ==================================================================================
 */
