#ifndef __MYSPI_H
#define __MYSPI_H

#include "stm32g4xx_hal.h"


#define SPI2_SCK_PORT     GPIOF
#define SPI2_SCK_PIN      GPIO_PIN_9
#define SPI2_CS2_PORT     GPIOF
#define SPI2_CS2_PIN      GPIO_PIN_10
#define SPI2_MOSI_PORT    GPIOB
#define SPI2_MOSI_PIN     GPIO_PIN_14
#define SPI2_MISO_PORT    GPIOB
#define SPI2_MISO_PIN     GPIO_PIN_15

void Myspi2_Init(void);

void Myspi2_Start(void);
void Myspi2_End(void);
uint8_t Myspi2_SwapByte(uint8_t Byte);

#define SPI3_SCK_PORT     GPIOC
#define SPI3_SCK_PIN      GPIO_PIN_10
#define SPI3_MOSI_PORT    GPIOC
#define SPI3_MOSI_PIN     GPIO_PIN_11
#define SPI3_MISO_PORT    GPIOC
#define SPI3_MISO_PIN     GPIO_PIN_12
#define SPI3_CS3_PORT     GPIOA
#define SPI3_CS3_PIN      GPIO_PIN_15

void Myspi3_Init(void);

void Myspi3_Start(void);
void Myspi3_End(void);
uint8_t Myspi3_SwapByte(uint8_t Byte);

#endif
