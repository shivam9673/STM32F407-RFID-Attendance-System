/*
 * main.c
 *
 * STM32F407 Discovery + MFRC522 RFID
 * Bare Metal Driver
 */


#include "../mfrc522_drivers/rfid.h"


/************************************************************
                    Delay Function
************************************************************/

void delay_ms(uint32_t ms)
{
    for(volatile uint32_t i=0;i<(ms*4000);i++);
}

/************************************************************
                RED LED (PD13)
************************************************************/

void RedLed_Init(void)
{
    GPIO_Handle_t GPIOBtn,GpioLed,GpioLed1,GpioLed2,GpioLed3;


	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


    GpioLed.pGPIOx = GPIOD;
    GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;			// Orange
    GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GpioLed1.pGPIOx = GPIOD;
    GpioLed1.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;          //Green
    GpioLed1.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GpioLed1.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GpioLed1.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GpioLed1.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GpioLed2.pGPIOx = GPIOD;
	GpioLed2.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;         //Red
	GpioLed2.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed2.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed2.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed2.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GpioLed3.pGPIOx = GPIOD;
	GpioLed3.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GpioLed3.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed3.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed3.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	GpioLed3.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&GPIOBtn);
    GPIO_Init(&GpioLed);
    GPIO_Init(&GpioLed1);
    GPIO_Init(&GpioLed2);
    GPIO_Init(&GpioLed3);

}

/************************************************************
                RFID RESET PIN (PA3)
************************************************************/

void RFID_ResetPin_Init(void)
{
    GPIO_Handle_t GPIOReset;

    GPIOReset.pGPIOx = GPIOA;

    GPIOReset.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
    GPIOReset.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GPIOReset.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIOReset.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIOReset.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    GPIO_Init(&GPIOReset);
}

/************************************************************
            SPI2 GPIO (PB13 PB14 PB15)
************************************************************/

void SPI2_GPIOInit(void)
{
    GPIO_Handle_t SPIPins;

    SPIPins.pGPIOx = GPIOB;

    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;

    SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;

    SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GPIO_Init(&SPIPins);

    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
    GPIO_Init(&SPIPins);

    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
    GPIO_Init(&SPIPins);
}

/************************************************************
                SPI2 CS (PB12)
************************************************************/

void SPI2_CS_Init(void)
{
    GPIO_Handle_t CSPin;

    CSPin.pGPIOx = GPIOB;

    CSPin.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    CSPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    CSPin.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    CSPin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    CSPin.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    GPIO_Init(&CSPin);

    GPIO_WriteToOutputPin(GPIOB,GPIO_PIN_NO_12,SET);
}

/************************************************************
                SPI2 INIT
************************************************************/

void SPI2_Init(void)
{
    SPI_Handle_t SPI2Handle;

    SPI2Handle.pSPIx = SPI2;

    SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPI2Handle.SPIConfig.SPI_BusConfig  = SPI_BUS_CONFIG_FD;
    SPI2Handle.SPIConfig.SPI_SclkSpeed  = SPI_SCLK_SPEED_DIV256;
    SPI2Handle.SPIConfig.SPI_DFF        = SPI_DFF_8BITS;
    SPI2Handle.SPIConfig.SPI_CPOL       = SPI_CPOL_LOW;
    SPI2Handle.SPIConfig.SPI_CPHA       = SPI_CPHA_LOW;
    SPI2Handle.SPIConfig.SPI_SSM        = SPI_SSM_EN;

    SPI_Init(&SPI2Handle);

    SPI_SSIConfig(SPI2, ENABLE);
}

/************************************************************
                RFID RESET
************************************************************/

void RFID_Reset(void)
{
    GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_3, RESET);
    delay_ms(20);

    GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_3, SET);
    delay_ms(50);
}

/************************************************************
                    MAIN
************************************************************/

int main(void)
{
    uint8_t uid[5];
    uint8_t last_uid[5] = {0};

    uint8_t student1[4] = {0x81, 0x07, 0xC2, 0x5D};

    uint8_t same_card;
    uint8_t version;

    /* Hardware Init */

    RedLed_Init();

    RFID_ResetPin_Init();

    SPI2_GPIOInit();

    SPI2_CS_Init();

    SPI2_Init();

	while ( ! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0) );

	delay_ms(100);

    RFID_Reset();

    MFRC522_Init();

    version = MFRC522_ReadVersion();

    if( version == 0xB2 )
    {
        /* Module Found */

        GPIO_WriteToOutputPin(GPIOD,GPIO_PIN_NO_13,SET);

        delay_ms(500);

        GPIO_WriteToOutputPin(GPIOD,GPIO_PIN_NO_13,RESET);
    }

    while(1)
    {
        if(MFRC522_RequestCard() == MFRC522_STATUS_OK)
        {
            if(MFRC522_Anticollision(uid) == MFRC522_STATUS_OK)
            {
                same_card = 1;

                for(uint8_t i=0;i<5;i++)
                {
                    if(uid[i] != last_uid[i])
                    {
                        same_card = 0;
                        break;
                    }
                }

                if(same_card == 0)
                {
                    for(uint8_t i=0;i<5;i++)
                    {
                        last_uid[i] = uid[i];
                    }

                    if(MFRC522_SelectTag(uid) == MFRC522_STATUS_OK)
                    {
                        GPIO_WriteToOutputPin(GPIOD,GPIO_PIN_NO_12,SET);

                        delay_ms(100);

                        GPIO_WriteToOutputPin(GPIOD,GPIO_PIN_NO_12,RESET);


                        if(uid[0] == student1[0] &&
                           uid[1] == student1[1] &&
                           uid[2] == student1[2] &&
                           uid[3] == student1[3])
                        {
                            // Valid card
                            GPIO_WriteToOutputPin(GPIOD, GPIO_PIN_NO_15, SET); //
                            delay_ms(500);
                            GPIO_WriteToOutputPin(GPIOD,GPIO_PIN_NO_15,RESET);

                        }
                        else
                        {
                            GPIO_WriteToOutputPin(GPIOD, GPIO_PIN_NO_14, SET); // Red
                            delay_ms(500);
                            GPIO_WriteToOutputPin(GPIOD,GPIO_PIN_NO_14,RESET);

                        }

                        MFRC522_Halt();
                    }
                }
            }
        }
        else
        {
            last_uid[0]=0;
            last_uid[1]=0;
            last_uid[2]=0;
            last_uid[3]=0;
            last_uid[4]=0;
        }

        delay_ms(100);
    }
}
