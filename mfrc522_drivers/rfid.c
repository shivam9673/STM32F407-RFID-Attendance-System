/*
 * rfid.c
 *
 * MFRC522 RFID Driver
 */

#include "../mfrc522_drivers/rfid.h"

#define MFRC522_SPI_PORT    SPI2
#define RFID_CS_PORT        GPIOB
#define RFID_CS_PIN         GPIO_PIN_NO_12

/************************************************************
                    LOCAL FUNCTIONS
************************************************************/

static void CS_Enable(void)
{
    GPIO_WriteToOutputPin(RFID_CS_PORT, RFID_CS_PIN, RESET);
}

static void CS_Disable(void)
{
    GPIO_WriteToOutputPin(RFID_CS_PORT, RFID_CS_PIN, SET);
}

/************************************************************
                    REGISTER ACCESS
************************************************************/

void MFRC522_WriteReg(uint8_t reg, uint8_t value)
{
    uint8_t addr = (reg << 1) & 0x7E;

    SPI_PeripheralControl(SPI2, ENABLE);

    CS_Enable();

    SPI_TransferByte(SPI2, addr);
    SPI_TransferByte(SPI2, value);

    CS_Disable();

    SPI_PeripheralControl(SPI2, DISABLE);
}


uint8_t MFRC522_ReadReg(uint8_t reg)
{
    uint8_t addr = ((reg << 1) & 0x7E) | 0x80;
    uint8_t value;

    SPI_PeripheralControl(SPI2, ENABLE);

    CS_Enable();

    SPI_TransferByte(SPI2, addr);

    value = SPI_TransferByte(SPI2, 0x00);

    CS_Disable();

    SPI_PeripheralControl(SPI2, DISABLE);

    return value;
}
/************************************************************
                    BIT FUNCTIONS
************************************************************/

void MFRC522_SetBitMask(uint8_t reg,uint8_t mask)
{
    uint8_t temp;

    temp=MFRC522_ReadReg(reg);
    MFRC522_WriteReg(reg,temp|mask);
}

void MFRC522_ClearBitMask(uint8_t reg,uint8_t mask)
{
    uint8_t temp;

    temp=MFRC522_ReadReg(reg);
    MFRC522_WriteReg(reg,temp&(~mask));
}

/************************************************************
                    RESET
************************************************************/

void MFRC522_Reset(void)
{
    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_SOFTRESET);

    for(volatile uint32_t i=0;i<60000;i++);
}

/************************************************************
                    ANTENNA
************************************************************/

void MFRC522_AntennaOn(void)
{
    uint8_t temp;

    temp=MFRC522_ReadReg(MFRC522_REG_TX_CONTROL);

    if((temp&0x03)!=0x03)
    {
        MFRC522_WriteReg(MFRC522_REG_TX_CONTROL,temp|0x03);
    }
}

void MFRC522_AntennaOff(void)
{
    MFRC522_ClearBitMask(MFRC522_REG_TX_CONTROL,0x03);
}

/************************************************************
                    INIT
************************************************************/

void MFRC522_Init(void)
{
    MFRC522_Reset();

    MFRC522_WriteReg(MFRC522_REG_T_MODE,0x8D);
    MFRC522_WriteReg(MFRC522_REG_T_PRESCALER,0x3E);

    MFRC522_WriteReg(MFRC522_REG_T_RELOAD_L,30);
    MFRC522_WriteReg(MFRC522_REG_T_RELOAD_H,0);

    MFRC522_WriteReg(MFRC522_REG_TX_ASK,0x40);
    MFRC522_WriteReg(MFRC522_REG_MODE,0x3D);

    MFRC522_AntennaOn();
}

/************************************************************
                    VERSION
************************************************************/

uint8_t MFRC522_ReadVersion(void)
{
    return MFRC522_ReadReg(MFRC522_REG_VERSION);
}

/************************************************************
                    CRC
************************************************************/

void MFRC522_CalculateCRC(uint8_t *data,
                          uint8_t length,
                          uint8_t *result)
{
    uint8_t i;

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_IDLE);

    MFRC522_WriteReg(MFRC522_REG_DIV_IRQ,0x04);

    MFRC522_WriteReg(MFRC522_REG_FIFO_LEVEL,0x80);

    for(i=0;i<length;i++)
    {
        MFRC522_WriteReg(MFRC522_REG_FIFO_DATA,data[i]);
    }

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_CALC_CRC);

    i=0xFF;

    do
    {
        uint8_t n=MFRC522_ReadReg(MFRC522_REG_DIV_IRQ);
        i--;

        if(n&0x04)
            break;

    }while(i);

    result[0]=MFRC522_ReadReg(MFRC522_REG_CRC_RESULT_L);
    result[1]=MFRC522_ReadReg(MFRC522_REG_CRC_RESULT_H);
}

/************************************************************
                    REQUEST CARD
************************************************************/

uint8_t MFRC522_RequestCard(void)
{
    uint8_t irq;
    uint8_t error;

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_IDLE);

    MFRC522_WriteReg(MFRC522_REG_COM_IRQ,0x7F);

    MFRC522_WriteReg(MFRC522_REG_FIFO_LEVEL,0x80);

    MFRC522_WriteReg(MFRC522_REG_BIT_FRAMING,0x07);

    MFRC522_WriteReg(MFRC522_REG_FIFO_DATA,PICC_CMD_REQA);

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_TRANSCEIVE);

    MFRC522_SetBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    uint32_t timeout=500000;

    while(timeout--)
    {
        irq=MFRC522_ReadReg(MFRC522_REG_COM_IRQ);

        if(irq&0x20)
            break;

        if(irq&0x01)
            break;
    }

    MFRC522_ClearBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    error=MFRC522_ReadReg(MFRC522_REG_ERROR);

    if(error&0x1B)
        return MFRC522_STATUS_ERROR;

    if(MFRC522_ReadReg(MFRC522_REG_FIFO_LEVEL)>=2)
        return MFRC522_STATUS_OK;

    return MFRC522_STATUS_ERROR;
}

/************************************************************
                    ANTICOLLISION
************************************************************/

uint8_t MFRC522_Anticollision(uint8_t *uid)
{
    uint8_t irq;
    uint8_t error;
    uint8_t len;
    uint8_t bcc;

    MFRC522_WriteReg(MFRC522_REG_COMMAND, PCD_IDLE);

    MFRC522_WriteReg(MFRC522_REG_COM_IRQ, 0x7F);

    MFRC522_WriteReg(MFRC522_REG_FIFO_LEVEL, 0x80);

    MFRC522_WriteReg(MFRC522_REG_BIT_FRAMING, 0x00);

    MFRC522_WriteReg(MFRC522_REG_FIFO_DATA, PICC_CMD_SEL_CL1);
    MFRC522_WriteReg(MFRC522_REG_FIFO_DATA, 0x20);

    MFRC522_WriteReg(MFRC522_REG_COMMAND, PCD_TRANSCEIVE);

    MFRC522_SetBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    uint32_t timeout = 500000;

    while(timeout--)
    {
        irq = MFRC522_ReadReg(MFRC522_REG_COM_IRQ);

        if(irq & 0x20)
            break;

        if(irq & 0x01)
            break;
    }

    MFRC522_ClearBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    error = MFRC522_ReadReg(MFRC522_REG_ERROR);

    if(error & 0x1B)
        return MFRC522_STATUS_ERROR;

    len = MFRC522_ReadReg(MFRC522_REG_FIFO_LEVEL);

    if(len != 5)
        return MFRC522_STATUS_ERROR;

    for(uint8_t i=0;i<5;i++)
    {
        uid[i] = MFRC522_ReadReg(MFRC522_REG_FIFO_DATA);
    }

    bcc = uid[0] ^ uid[1] ^ uid[2] ^ uid[3];

    if(bcc != uid[4])
        return MFRC522_STATUS_ERROR;

    return MFRC522_STATUS_OK;
}

/************************************************************
                    SELECT TAG
************************************************************/

uint8_t MFRC522_SelectTag(uint8_t *uid)
{
    uint8_t buffer[9];
    uint8_t crc[2];
    uint8_t irq;
    uint8_t error;

    buffer[0] = PICC_CMD_SEL_CL1;
    buffer[1] = 0x70;

    buffer[2] = uid[0];
    buffer[3] = uid[1];
    buffer[4] = uid[2];
    buffer[5] = uid[3];
    buffer[6] = uid[4];

    MFRC522_CalculateCRC(buffer,7,crc);

    buffer[7] = crc[0];
    buffer[8] = crc[1];

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_IDLE);

    MFRC522_WriteReg(MFRC522_REG_COM_IRQ,0x7F);

    MFRC522_WriteReg(MFRC522_REG_FIFO_LEVEL,0x80);

    for(uint8_t i=0;i<9;i++)
    {
        MFRC522_WriteReg(MFRC522_REG_FIFO_DATA,buffer[i]);
    }

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_TRANSCEIVE);

    MFRC522_SetBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    uint32_t timeout=500000;

    while(timeout--)
    {
        irq = MFRC522_ReadReg(MFRC522_REG_COM_IRQ);

        if(irq&0x20)
            break;

        if(irq&0x01)
            break;
    }

    MFRC522_ClearBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    error = MFRC522_ReadReg(MFRC522_REG_ERROR);

    if(error & 0x1B)
        return MFRC522_STATUS_ERROR;

    return MFRC522_STATUS_OK;
}

/************************************************************
                    HALT CARD
************************************************************/

void MFRC522_Halt(void)
{
    uint8_t buffer[4];
    uint8_t crc[2];

    buffer[0] = PICC_CMD_HLTA;
    buffer[1] = 0x00;

    MFRC522_CalculateCRC(buffer,2,crc);

    buffer[2] = crc[0];
    buffer[3] = crc[1];

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_IDLE);

    MFRC522_WriteReg(MFRC522_REG_COM_IRQ,0x7F);

    MFRC522_WriteReg(MFRC522_REG_FIFO_LEVEL,0x80);

    for(uint8_t i=0;i<4;i++)
    {
        MFRC522_WriteReg(MFRC522_REG_FIFO_DATA,buffer[i]);
    }

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_TRANSCEIVE);

    MFRC522_SetBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    for(volatile uint32_t i=0;i<50000;i++);

    MFRC522_ClearBitMask(MFRC522_REG_BIT_FRAMING,0x80);

    MFRC522_WriteReg(MFRC522_REG_COMMAND,PCD_IDLE);
}
