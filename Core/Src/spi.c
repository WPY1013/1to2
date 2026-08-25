#include "spi.h"


/**
 * @brief 每个信号阶段插入的空循环次数。
 *
 * 一个数据位包含 MOSI 建立、SCK 高电平和 SCK 低电平三个延时阶段。
 * 增大该值会降低 SCK 频率并增加时序裕量；减小会提高速度。实际频率还受
 * CPU 主频、编译优化等级和函数调用开销影响，应以逻辑分析仪实测为准。
 */
#define SOFT_SPI_DELAY_CYCLES 8U

/**
 * @brief 产生软件 SPI 的短延时。
 * @note 使用 volatile 循环防止编译器完全删除延时。
 */
static void SoftSPI_Delay(void)
{
  volatile uint32_t i;

  for (i = 0U; i < SOFT_SPI_DELAY_CYCLES; ++i)
  {
    __NOP();
  }
}

/**
 * @brief 原子地将指定 GPIO 输出置为高电平。
 * @param port GPIO 端口，例如 GPIOC。
 * @param pin GPIO_PIN_x 位掩码。
 */
static void GPIO_Set(GPIO_TypeDef *port, uint16_t pin)
{
  port->BSRR = pin;
}

/**
 * @brief 原子地将指定 GPIO 输出置为低电平。
 * @param port GPIO 端口。
 * @param pin GPIO_PIN_x 位掩码。
 */
static void GPIO_Clear(GPIO_TypeDef *port, uint16_t pin)
{
  port->BSRR = (uint32_t)pin << 16U;
}

/**
 * @brief 读取指定 GPIO 的当前输入电平。
 * @param port GPIO 端口。
 * @param pin GPIO_PIN_x 位掩码。
 * @return 高电平返回 1，低电平返回 0。
 */
static uint8_t GPIO_Read(GPIO_TypeDef *port, uint16_t pin)
{
  return ((port->IDR & pin) != 0U) ? 1U : 0U;
}

/**
 * @brief 使用任意一组 GPIO 按 SPI Mode 0 交换一个字节。
 *
 * 每一位的执行顺序：先设置 MOSI，等待建立时间；拉高 SCK；等待后读取
 * MISO；最后拉低 SCK。循环从 0x80 开始，因此为 MSB First。
 *
 * @param sck_port SCK 输出端口。
 * @param sck_pin SCK 引脚掩码。
 * @param mosi_port MOSI 输出端口。
 * @param mosi_pin MOSI 引脚掩码。
 * @param miso_port MISO 输入端口。
 * @param miso_pin MISO 引脚掩码。
 * @param tx 要发送的字节。
 * @return 在 8 个时钟周期内采样组成的接收字节。
 * @note 函数不处理 CS，调用者负责保持整个事务期间 CS 为低。
 */
static uint8_t SoftSPI_TransferByte(GPIO_TypeDef *sck_port,
                                    uint16_t sck_pin,
                                    GPIO_TypeDef *mosi_port,
                                    uint16_t mosi_pin,
                                    GPIO_TypeDef *miso_port,
                                    uint16_t miso_pin,
                                    uint8_t tx)
{
  uint8_t rx = 0U;
  uint8_t mask;

  for (mask = 0x80U; mask != 0U; mask >>= 1U)
  {
    if ((tx & mask) != 0U)
    {
      GPIO_Set(mosi_port, mosi_pin);
    }
    else
    {
      GPIO_Clear(mosi_port, mosi_pin);
    }

    SoftSPI_Delay();
    GPIO_Set(sck_port, sck_pin);
    SoftSPI_Delay();

    if (GPIO_Read(miso_port, miso_pin) != 0U)
    {
      rx |= mask;
    }

    GPIO_Clear(sck_port, sck_pin);
    SoftSPI_Delay();
  }

  return rx;
}

/**
 * @brief 初始化软件 SPI2 GPIO。
 *
 * PF9/PF10 配置为 SCK/CS 输出，PB14 配置为 MOSI 输出，PB15 配置为
 * MISO 输入。写输出数据寄存器后再切换 GPIO 模式，避免初始化瞬间误选从机。
 */
void MX_SPI2_Init(void)
{
  GPIO_InitTypeDef gpio = {0};

  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();

  GPIO_Clear(SPI2_SCK_PORT, SPI2_SCK_PIN);
  GPIO_Clear(SPI2_MOSI_PORT, SPI2_MOSI_PIN);
  GPIO_Set(SPI2_CS2_PORT, SPI2_CS2_PIN);

  gpio.Pin = SPI2_SCK_PIN | SPI2_CS2_PIN;
  gpio.Mode = GPIO_MODE_OUTPUT_PP;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOF, &gpio);

  gpio.Pin = SPI2_MOSI_PIN;
  gpio.Mode = GPIO_MODE_OUTPUT_PP;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SPI2_MOSI_PORT, &gpio);

  gpio.Pin = SPI2_MISO_PIN;
  gpio.Mode = GPIO_MODE_INPUT;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SPI2_MISO_PORT, &gpio);
}

/** @brief 将 PF10 拉低，选中 SPI2 从设备。 */
void SPI2_CS_Low(void)
{
  GPIO_Clear(SPI2_CS2_PORT, SPI2_CS2_PIN);
}

/** @brief 将 PF10 拉高，结束 SPI2 事务。 */
void SPI2_CS_High(void)
{
  GPIO_Set(SPI2_CS2_PORT, SPI2_CS2_PIN);
}

/**
 * @brief 在软件 SPI2 上收发一个字节。
 * @param tx 要发送的字节。
 * @return PB15 上读取到的字节。
 */
uint8_t SPI2_WriteReadByte(uint8_t tx)
{
  return SoftSPI_TransferByte(SPI2_SCK_PORT, SPI2_SCK_PIN,
                              SPI2_MOSI_PORT, SPI2_MOSI_PIN,
                              SPI2_MISO_PORT, SPI2_MISO_PIN, tx);
}

/**
 * @brief 在软件 SPI2 上连续发送 len 个字节。
 * @param tx_buf 发送缓冲区；为 NULL 时不执行任何操作。
 * @param len 发送长度，单位为字节。
 */
void SPI2_WriteBuf(uint8_t *tx_buf, uint16_t len)
{
  uint16_t i;

  if (tx_buf == NULL)
  {
    return;
  }

  for (i = 0U; i < len; ++i)
  {
    (void)SPI2_WriteReadByte(tx_buf[i]);
  }
}

/**
 * @brief 在软件 SPI2 上连续交换 len 个字节。
 * @param tx 发送缓冲区。
 * @param rx 接收缓冲区。
 * @param len 收发长度，单位为字节。
 */
void SPI2_ReadWriteBuf(uint8_t *tx, uint8_t *rx, uint16_t len)
{
  uint16_t i;

  if ((tx == NULL) || (rx == NULL))
  {
    return;
  }

  for (i = 0U; i < len; ++i)
  {
    rx[i] = SPI2_WriteReadByte(tx[i]);
  }
}

/**
 * @brief 初始化软件 SPI3 GPIO。
 *
 * PC10 配置为 SCK 输出，PC11 配置为 MOSI 输出，PC12 配置为 MISO 输入，
 * PA15 配置为 CS 输出。初始化完成后满足 MCP2515 的 Mode 0 空闲电平。
 */
void MX_SPI3_Init(void)
{
  GPIO_InitTypeDef gpio = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  GPIO_Clear(SPI3_SCK_PORT, SPI3_SCK_PIN);
  GPIO_Clear(SPI3_MOSI_PORT, SPI3_MOSI_PIN);
  GPIO_Set(SPI3_CS3_PORT, SPI3_CS3_PIN);

  gpio.Pin = SPI3_SCK_PIN | SPI3_MOSI_PIN;
  gpio.Mode = GPIO_MODE_OUTPUT_PP;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOC, &gpio);

  gpio.Pin = SPI3_MISO_PIN;
  gpio.Mode = GPIO_MODE_INPUT;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SPI3_MISO_PORT, &gpio);

  gpio.Pin = SPI3_CS3_PIN;
  gpio.Mode = GPIO_MODE_OUTPUT_PP;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SPI3_CS3_PORT, &gpio);
}

/** @brief 将 PA15 拉低，选中 MCP2515。 */
void SPI3_CS_Low(void)
{
  GPIO_Clear(SPI3_CS3_PORT, SPI3_CS3_PIN);
}

/** @brief 将 PA15 拉高，结束当前 MCP2515 SPI 指令。 */
void SPI3_CS_High(void)
{
  GPIO_Set(SPI3_CS3_PORT, SPI3_CS3_PIN);
}

/**
 * @brief 在软件 SPI3 上收发一个字节。
 * @param tx 通过 PC11/MCP2515 SI 发送的字节。
 * @return 通过 PC12/MCP2515 SO 读取到的字节。
 */
uint8_t SPI3_WriteReadByte(uint8_t tx)
{
  return SoftSPI_TransferByte(SPI3_SCK_PORT, SPI3_SCK_PIN,
                              SPI3_MOSI_PORT, SPI3_MOSI_PIN,
                              SPI3_MISO_PORT, SPI3_MISO_PIN, tx);
}

/**
 * @brief 在软件 SPI3 上连续发送 len 个字节。
 * @param tx_buf 发送缓冲区；为 NULL 时不执行任何操作。
 * @param len 发送长度，单位为字节。
 */
void SPI3_WriteBuf(uint8_t *tx_buf, uint16_t len)
{
  uint16_t i;

  if (tx_buf == NULL)
  {
    return;
  }

  for (i = 0U; i < len; ++i)
  {
    (void)SPI3_WriteReadByte(tx_buf[i]);
  }
}

/**
 * @brief 在软件 SPI3 上连续交换 len 个字节。
 * @param tx 发送缓冲区。
 * @param rx 接收缓冲区。
 * @param len 收发长度，单位为字节。
 *
 * MCP2515_ReadReg() 使用该函数发送 READ 指令和地址，同时接收返回数据。
 */
void SPI3_ReadWriteBuf(uint8_t *tx, uint8_t *rx, uint16_t len)
{
  uint16_t i;

  if ((tx == NULL) || (rx == NULL))
  {
    return;
  }

  for (i = 0U; i < len; ++i)
  {
    rx[i] = SPI3_WriteReadByte(tx[i]);
  }
}
