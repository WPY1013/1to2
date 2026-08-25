#ifndef __SPI_H
#define __SPI_H

#include "stm32g4xx_hal.h"

/**
 * @file spi.h
 * @brief 两路 GPIO 软件模拟 SPI 的引脚定义和接口声明。
 *
 * 两路总线均采用 SPI Mode 0、MSB First：
 * - SCK 空闲为低电平；
 * - 主机在 SCK 为低时更新 MOSI；
 * - 从机在 SCK 上升沿附近输出有效数据，主机在高电平期间采样 MISO；
 * - SCK 下降沿结束当前数据位。
 *
 * 注意：字节和缓冲区读写函数不会自动控制片选。调用者必须在一次完整
 * SPI 事务开始前拉低相应 CS，并在命令、地址和数据全部传输完成后拉高 CS。
 */

/**
 * @name 软件 SPI2 引脚
 * @brief 保留原 SCK/CS，引脚方向按硬件接线交换。
 *
 * PF9  = SCK 输出
 * PF10 = CS 输出，低有效
 * PB14 = MOSI 输出，主机发送到从机
 * PB15 = MISO 输入，从机发送到主机
 * @{ */
#define SPI2_SCK_PORT     GPIOF
#define SPI2_SCK_PIN      GPIO_PIN_9
#define SPI2_CS2_PORT     GPIOF
#define SPI2_CS2_PIN      GPIO_PIN_10
#define SPI2_MOSI_PORT    GPIOB
#define SPI2_MOSI_PIN     GPIO_PIN_14
#define SPI2_MISO_PORT    GPIOB
#define SPI2_MISO_PIN     GPIO_PIN_15
/** @} */

/**
 * @brief 初始化软件 SPI2 使用的 GPIO。
 *
 * 初始化后 SCK=0、MOSI=0、CS=1，不选中任何从设备。
 */
void MX_SPI2_Init(void);

/** @brief 拉低 SPI2 片选，开始一次 SPI2 事务。 */
void SPI2_CS_Low(void);

/** @brief 拉高 SPI2 片选，结束一次 SPI2 事务。 */
void SPI2_CS_High(void);

/**
 * @brief 在 SPI2 上全双工传输一个字节。
 * @param tx 要发送的字节，按 bit7 到 bit0 的顺序发送。
 * @return 在产生同一组 8 个时钟期间从 MISO 采样到的字节。
 * @note 本函数不控制 CS，调用前应先调用 SPI2_CS_Low()。
 */
uint8_t SPI2_WriteReadByte(uint8_t tx);

/**
 * @brief 在 SPI2 上连续发送一组字节，并丢弃同时收到的数据。
 * @param tx_buf 发送缓冲区首地址；为 NULL 时函数直接返回。
 * @param len 要发送的字节数；为 0 时不产生时钟。
 * @note 本函数不控制 CS。
 */
void SPI2_WriteBuf(uint8_t *tx_buf, uint16_t len);

/**
 * @brief 在 SPI2 上连续进行全双工收发。
 * @param tx 发送缓冲区首地址；每发送一个字节就产生 8 个 SCK。
 * @param rx 接收缓冲区首地址，长度必须至少为 len 字节。
 * @param len 要交换的字节数。
 * @note tx 或 rx 为 NULL 时函数直接返回；本函数不控制 CS。
 */
void SPI2_ReadWriteBuf(uint8_t *tx, uint8_t *rx, uint16_t len);

/**
 * @name 软件 SPI3 引脚
 * @brief 保留原 SCK/CS，引脚方向按 MCP2515 原理图接线交换。
 *
 * PC10 = SCK 输出
 * PA15 = CS 输出，低有效
 * PC11 = MOSI 输出，连接 MCP2515 SI
 * PC12 = MISO 输入，连接 MCP2515 SO
 * @{ */
#define SPI3_SCK_PORT     GPIOC
#define SPI3_SCK_PIN      GPIO_PIN_10
#define SPI3_MOSI_PORT    GPIOC
#define SPI3_MOSI_PIN     GPIO_PIN_11
#define SPI3_MISO_PORT    GPIOC
#define SPI3_MISO_PIN     GPIO_PIN_12
#define SPI3_CS3_PORT     GPIOA
#define SPI3_CS3_PIN      GPIO_PIN_15
/** @} */

/**
 * @brief 初始化软件 SPI3 使用的 GPIO。
 *
 * 初始化后 SCK=0、MOSI=0、CS=1，满足 MCP2515 的 Mode 0 空闲状态。
 */
void MX_SPI3_Init(void);

/** @brief 拉低 SPI3 片选，开始一次 MCP2515 SPI 指令。 */
void SPI3_CS_Low(void);

/** @brief 拉高 SPI3 片选，结束指令并释放 MCP2515。 */
void SPI3_CS_High(void);

/**
 * @brief 在 SPI3 上全双工传输一个字节。
 * @param tx 要发送的字节，按 bit7 到 bit0 的顺序发送。
 * @return 同时从 MCP2515 SO 引脚读取到的字节。
 * @note 本函数不控制 CS。
 */
uint8_t SPI3_WriteReadByte(uint8_t tx);

/**
 * @brief 在 SPI3 上连续发送一组字节。
 * @param tx_buf 发送缓冲区首地址；为 NULL 时函数直接返回。
 * @param len 要发送的字节数。
 * @note 接收数据会被丢弃，本函数不控制 CS。
 */
void SPI3_WriteBuf(uint8_t *tx_buf, uint16_t len);

/**
 * @brief 在 SPI3 上连续进行全双工收发。
 * @param tx 发送缓冲区首地址。
 * @param rx 接收缓冲区首地址，长度必须至少为 len 字节。
 * @param len 要交换的字节数。
 * @note tx 或 rx 为 NULL 时函数直接返回；本函数不控制 CS。
 */
void SPI3_ReadWriteBuf(uint8_t *tx, uint8_t *rx, uint16_t len);

#endif
