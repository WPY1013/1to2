#ifndef __SPI_CAN_H
#define __SPI_CAN_H

#include "main.h"
#include "spi.h"
#include <stdbool.h>
#include <stdint.h>

/* MCP2515 control pins. */
#define MCP2515_RST_PORT GPIOD
#define MCP2515_RST_PIN  GPIO_PIN_3
#define MCP2515_INT_PORT GPIOD
#define MCP2515_INT_PIN  GPIO_PIN_2

/* MCP2515 registers. */
#define MCP2515_BFPCTRL    0x0C
#define MCP2515_TXRTSCTRL  0x0D
#define MCP2515_CANSTAT    0x0E
#define MCP2515_CANCTRL    0x0F
#define MCP2515_CNF3       0x28
#define MCP2515_CNF2       0x29
#define MCP2515_CNF1       0x2A
#define MCP2515_CANINTE    0x2B
#define MCP2515_CANINTF    0x2C
#define MCP2515_TXB0CTRL   0x30
#define MCP2515_TXB0SIDH   0x31
#define MCP2515_TXB0SIDL   0x32
#define MCP2515_TXB0EID8   0x33
#define MCP2515_TXB0EID0   0x34
#define MCP2515_TXB0DLC    0x35
#define MCP2515_TXB0D0     0x36
#define MCP2515_RXB0CTRL   0x60
#define MCP2515_RXB0SIDH   0x61
#define MCP2515_RXB1CTRL   0x70
#define MCP2515_RXB1SIDH   0x71

/* MCP2515 SPI instructions. */
#define MCP2515_CMD_RESET  0xC0
#define MCP2515_CMD_READ   0x03
#define MCP2515_CMD_WRITE  0x02
#define MCP2515_CMD_BITMOD 0x05

#define MCP2515_CANINTF_RX0IF 0x01
#define MCP2515_CANINTF_RX1IF 0x02
#define MCP2515_TXREQ          0x08

/* 8 MHz oscillator, 250 kbps, 8 TQ, 75 percent sample point. */
#define CNF1_250K_8M 0x01
#define CNF2_250K_8M 0x98
#define CNF3_250K_8M 0x01

typedef struct
{
    uint32_t id;
    bool is_ext;
    bool is_remote;
    uint8_t dlc;
    uint8_t data[8];
} CAN_Frame_t;

extern volatile bool MCP2515_RxPending;

void MCP2515_HardReset(void);
uint8_t MCP2515_ReadReg(uint8_t addr);
void MCP2515_WriteReg(uint8_t addr, uint8_t val);
void MCP2515_BitMod(uint8_t addr, uint8_t mask, uint8_t data);
uint8_t MCP2515_GetMode(void);
bool MCP2515_Init(void);
bool MCP2515_SendFrame(const CAN_Frame_t *frame);
bool MCP2515_ReadFrame(CAN_Frame_t *frame);
bool MCP2515_IsRxInt(void);
bool MCP2515_HasPendingRx(void);

#endif
