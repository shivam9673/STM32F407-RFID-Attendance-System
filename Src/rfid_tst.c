/*
 * rfid_tst.c
 *
 * Created on: Jun 16, 2026
 * Author: shiva
 */

#include "stm32f407xx.h"
#include <string.h>
#include <stdio.h>

// 🔴 DEBUGER KE LIYE GLOBAL VARIABLES
volatile uint32_t debug_timeout = 0;
volatile uint8_t debug_irq = 0;
volatile uint8_t debug_rx_len = 0;
volatile uint8_t debug_status = 0;

// 🔴 Wake-Up All command
#define PICC_WUPA 0x52

void delay(void)
{
	for (volatile uint32_t i = 0 ; i < 500000 ; i++ ){}
}

// --- PERFECT READ FUNCTION (With Micro-Delay) ---
uint8_t MFRC522_ReadReg(uint8_t addr)
{
    uint8_t read_addr = ((addr << 1) & 0x7E) | 0x80;
    uint8_t dummy = 0x00;
    uint8_t rx_data = 0, garbage = 0;

    SPI_PeripheralControl(SPI2, ENABLE);

    // Address bhejo, kachra receive karo
    SPI_SendData(SPI2, &read_addr, 1);
    SPI_ReceiveData(SPI2, &garbage, 1);

    // Dummy bhejo, asli data receive karo
    SPI_SendData(SPI2, &dummy, 1);
    SPI_ReceiveData(SPI2, &rx_data, 1);

    // 🔴 MICRO-DELAY: Aakhiri bit properly nikalne ka wait
    for(volatile uint8_t i = 0; i < 50; i++);

    SPI_PeripheralControl(SPI2, DISABLE);

    return rx_data;
}

// --- PERFECT WRITE FUNCTION (With Micro-Delay) ---
void MFRC522_WriteReg(uint8_t addr, uint8_t val)
{
    uint8_t write_addr = (addr << 1) & 0x7E;
    uint8_t garbage = 0;

    SPI_PeripheralControl(SPI2, ENABLE);

    // Address bhejo, wait ke liye receive karo
    SPI_SendData(SPI2, &write_addr, 1);
    SPI_ReceiveData(SPI2, &garbage, 1);

    // Value bhejo, wait ke liye receive karo
    SPI_SendData(SPI2, &val, 1);
    SPI_ReceiveData(SPI2, &garbage, 1);

    // 🔴 MICRO-DELAY: Aakhiri bit properly nikalne ka wait
    for(volatile uint8_t i = 0; i < 50; i++);

    SPI_PeripheralControl(SPI2, DISABLE);
}

void Led_on(void)
{
	GPIO_Handle_t GpioLed;

	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GpioLed) ;
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn ;

	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);
}

void rfid_rstbtn(void)
{
	GPIO_Handle_t GPIOBtn ;

	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIOBtn.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOBtn);
}

void SPI2_GPiOInits(void)
{
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// SClk
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	// MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits(void)
{
	SPI_Handle_t SPI2handle;

	SPI2handle.pSPIx = SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV32;
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_DI;  // Hardware slave management

	SPI_Init(&SPI2handle);
}

// --- UPDATED INIT FUNCTION ---
void MFRC522_Init(void)
{
    MFRC522_WriteReg(0x01, 0x0F); // Soft Reset

    // 🔴 BADA DELAY: Chip ko neend se uthne ka poora time do!
    delay();
    delay();
    delay();

    // Timers (Ab chip inhe theek se save karegi)
    MFRC522_WriteReg(0x2A, 0x8D);
    MFRC522_WriteReg(0x2B, 0x3E);
    MFRC522_WriteReg(0x2D, 30);
    MFRC522_WriteReg(0x2C, 0);

    // Modulation & Mode
    MFRC522_WriteReg(0x15, 0x40);
    MFRC522_WriteReg(0x11, 0x3D);

    // Antenna Gain (Kaan tez karo)
    MFRC522_WriteReg(0x26, 0x70);

    // Antenna ON
    uint8_t temp = MFRC522_ReadReg(0x14);
    if((temp & 0x03) != 0x03)
    {
        MFRC522_WriteReg(0x14, temp | 0x03);
    }
}

// --- UPDATED REQUEST CARD ---
uint8_t MFRC522_RequestCard(void)
{
    debug_status = 0;
    debug_irq = 0;
    debug_rx_len = 0;

    // 🔴 1. Purana koi bhi error ya command roko (Idle mode)
    MFRC522_WriteReg(0x01, 0x00);

    MFRC522_WriteReg(0x04, 0x7F); // Clear IRQ
    MFRC522_WriteReg(0x0A, 0x80); // Clear FIFO
    MFRC522_WriteReg(0x0D, 0x07); // 7-bit mode

    MFRC522_WriteReg(0x09, PICC_WUPA); // Mailbox mein WUPA dalo
    MFRC522_WriteReg(0x01, 0x0C);      // Transceive ON

    uint8_t framing = MFRC522_ReadReg(0x0D);
    MFRC522_WriteReg(0x0D, framing | 0x80); // StartSend = 1

    for(debug_timeout = 0; debug_timeout < 100000; debug_timeout++)
    {
        debug_irq = MFRC522_ReadReg(0x04);

        // 🔴 Success Check: RxIRq (Bit 5 = 0x20) - Data aa gaya!
        if(debug_irq & 0x20) {
            break;
        }
        // 🔴 Timeout Check: TimerIRq (Bit 0 = 0x01) - Time khatam!
        if(debug_irq & 0x01) {
            break;
        }
    }

    MFRC522_WriteReg(0x0D, framing & (~0x80)); // StartSend = 0
    MFRC522_WriteReg(0x01, 0x00);              // Back to Idle

    // Agar RxIRq trigger hua tha (0x20), toh matlab Card mil gaya!
    if(debug_irq & 0x20)
    {
        debug_rx_len = MFRC522_ReadReg(0x0A);
        if(debug_rx_len == 2) {
            debug_status = 1;
        }
    }

    return debug_status;
}

int main(void)
{
	volatile uint8_t version = 0;

	MFRC522_Init();

	while(1)
	{
	    version = MFRC522_ReadReg(0x37);

	    while(1);
	}
     return 0;
}
