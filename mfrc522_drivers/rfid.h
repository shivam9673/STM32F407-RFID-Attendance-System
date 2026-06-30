/*
 * rfid.h
 *
 * MFRC522 RFID Driver for STM32F407
 * Author : Shivam
 */

#ifndef RFID_H_
#define RFID_H_

#include "stm32f407xx.h"

/*****************************************************************
                    MFRC522 Registers
******************************************************************/

#define MFRC522_REG_COMMAND             0x01
#define MFRC522_REG_COM_IEN             0x02
#define MFRC522_REG_DIV_IEN             0x03
#define MFRC522_REG_COM_IRQ             0x04
#define MFRC522_REG_DIV_IRQ             0x05
#define MFRC522_REG_ERROR               0x06
#define MFRC522_REG_STATUS1             0x07
#define MFRC522_REG_STATUS2             0x08
#define MFRC522_REG_FIFO_DATA           0x09
#define MFRC522_REG_FIFO_LEVEL          0x0A
#define MFRC522_REG_WATER_LEVEL         0x0B
#define MFRC522_REG_CONTROL             0x0C
#define MFRC522_REG_BIT_FRAMING         0x0D
#define MFRC522_REG_COLL                0x0E

#define MFRC522_REG_MODE                0x11
#define MFRC522_REG_TX_MODE             0x12
#define MFRC522_REG_RX_MODE             0x13
#define MFRC522_REG_TX_CONTROL          0x14
#define MFRC522_REG_TX_ASK              0x15
#define MFRC522_REG_TX_SEL              0x16
#define MFRC522_REG_RX_SEL              0x17
#define MFRC522_REG_RX_THRESHOLD        0x18
#define MFRC522_REG_DEMOD               0x19

#define MFRC522_REG_CRC_RESULT_H        0x21
#define MFRC522_REG_CRC_RESULT_L        0x22

#define MFRC522_REG_MOD_WIDTH           0x24
#define MFRC522_REG_RF_CFG              0x26
#define MFRC522_REG_GS_N                0x27
#define MFRC522_REG_CW_GS_P             0x28
#define MFRC522_REG_MOD_GS_P            0x29

#define MFRC522_REG_T_MODE              0x2A
#define MFRC522_REG_T_PRESCALER         0x2B
#define MFRC522_REG_T_RELOAD_H          0x2C
#define MFRC522_REG_T_RELOAD_L          0x2D

#define MFRC522_REG_VERSION             0x37

/*****************************************************************
                    MFRC522 Commands
******************************************************************/

#define PCD_IDLE                        0x00
#define PCD_MEM                         0x01
#define PCD_GENERATE_RANDOM_ID          0x02
#define PCD_CALC_CRC                    0x03
#define PCD_TRANSMIT                    0x04
#define PCD_NO_CMD_CHANGE               0x07
#define PCD_RECEIVE                     0x08
#define PCD_TRANSCEIVE                  0x0C
#define PCD_MFAUTHENT                   0x0E
#define PCD_SOFTRESET                   0x0F

/*****************************************************************
                    PICC Commands
******************************************************************/

#define PICC_CMD_REQA                   0x26
#define PICC_CMD_WUPA                   0x52
#define PICC_CMD_CT                     0x88

#define PICC_CMD_SEL_CL1                0x93
#define PICC_CMD_SEL_CL2                0x95
#define PICC_CMD_SEL_CL3                0x97

#define PICC_CMD_HLTA                   0x50

/*****************************************************************
                    Status
******************************************************************/

#define MFRC522_STATUS_OK               1
#define MFRC522_STATUS_ERROR            0

/*****************************************************************
                    Function Prototypes
******************************************************************/

/* Low Level */
void MFRC522_WriteReg(uint8_t addr, uint8_t data);
uint8_t MFRC522_ReadReg(uint8_t addr);

void MFRC522_SetBitMask(uint8_t reg, uint8_t mask);
void MFRC522_ClearBitMask(uint8_t reg, uint8_t mask);

/* Driver */
void MFRC522_Reset(void);
void MFRC522_AntennaOn(void);
void MFRC522_AntennaOff(void);
void MFRC522_Init(void);

/* Communication */
uint8_t MFRC522_RequestCard(void);
uint8_t MFRC522_Anticollision(uint8_t *uid);
uint8_t MFRC522_SelectTag(uint8_t *uid);
void MFRC522_Halt(void);

/* Utility */
uint8_t MFRC522_ReadVersion(void);
void MFRC522_CalculateCRC(uint8_t *data,
                          uint8_t length,
                          uint8_t *result);

#endif
