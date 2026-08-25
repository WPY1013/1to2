#include "spi_can.h"

#define MCP2515_MODE_TIMEOUT_MS 100U
#define MCP2515_MAX_DLC         8U

volatile bool MCP2515_RxPending = false;
//初始化两个控制引脚 Int、Reset
static void MCP2515_GPIO_EXTI_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOD_CLK_ENABLE();

    /* Set RESET high before changing PD3 to output mode. */
  	HAL_GPIO_WritePin(MCP2515_RST_PORT, MCP2515_RST_PIN, GPIO_PIN_SET);
		/*Configure GPIO pins : PD3 */
		GPIO_InitStruct.Pin = MCP2515_RST_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(MCP2515_RST_PORT, &GPIO_InitStruct);

    /* INT is active-low and already has an external 10K pull-up. */
    GPIO_InitStruct.Pin = MCP2515_INT_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(MCP2515_INT_PORT, &GPIO_InitStruct);

    __HAL_GPIO_EXTI_CLEAR_IT(MCP2515_INT_PIN);
}
//将 PD3 拉低 1 ms，然后恢复高电平：
void MCP2515_HardReset(void)
{
    HAL_GPIO_WritePin(MCP2515_RST_PORT, MCP2515_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(MCP2515_RST_PORT, MCP2515_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(1);
}
//通过 SPI READ 指令读取一个 MCP2515 寄存器
uint8_t MCP2515_ReadReg(uint8_t addr)
{
    uint8_t tx[3] = {MCP2515_CMD_READ, addr, 0x00};
    uint8_t rx[3] = {0};

    SPI3_CS_Low();
    SPI3_ReadWriteBuf(tx, rx, sizeof(tx));
    SPI3_CS_High();
    return rx[2];
}
//向一个寄存器写入完整的 8 位数据
void MCP2515_WriteReg(uint8_t addr, uint8_t val)
{
    uint8_t tx[3] = {MCP2515_CMD_WRITE, addr, val};

    SPI3_CS_Low();
    SPI3_WriteBuf(tx, sizeof(tx));
    SPI3_CS_High();
}
//执行 MCP2515 的 BIT MODIFY 指令，只修改掩码指定的位
void MCP2515_BitMod(uint8_t addr, uint8_t mask, uint8_t data)
{
    uint8_t tx[4] = {MCP2515_CMD_BITMOD, addr, mask, data};

    SPI3_CS_Low();
    SPI3_WriteBuf(tx, sizeof(tx));
    SPI3_CS_High();
}
//读取 CANSTAT.OPMODE，返回当前模式：
//0 = Normal
//1 = Sleep
//2 = Loopback
//3 = Listen-only
//4 = Configuration
uint8_t MCP2515_GetMode(void)
{
    return (MCP2515_ReadReg(MCP2515_CANSTAT) >> 5) & 0x07U;
}
//等待指定工作模式，最长等待 100 ms。
static bool MCP2515_WaitMode(uint8_t mode)
{
    uint32_t start = HAL_GetTick();

    while (MCP2515_GetMode() != mode)
    {
        if ((HAL_GetTick() - start) >= MCP2515_MODE_TIMEOUT_MS)
        {
            return false;
        }
    }
    return true;
}

bool MCP2515_Init(void)
{
    MCP2515_GPIO_EXTI_Init();
    MCP2515_HardReset();

    if (!MCP2515_WaitMode(4U))
    {
        return false;
    }

    MCP2515_WriteReg(MCP2515_CNF1, CNF1_250K_8M);
    MCP2515_WriteReg(MCP2515_CNF2, CNF2_250K_8M);
    MCP2515_WriteReg(MCP2515_CNF3, CNF3_250K_8M);

    /* Accept all valid standard and extended frames; enable RXB0 rollover. */
    MCP2515_BitMod(MCP2515_RXB0CTRL, 0x64U, 0x04U);
    MCP2515_BitMod(MCP2515_RXB1CTRL, 0x60U, 0x00U);

    MCP2515_WriteReg(MCP2515_TXRTSCTRL, 0x00U);
    MCP2515_WriteReg(MCP2515_BFPCTRL, 0x00U);

    /* Clear stale flags and enable RX interrupts only. */
    MCP2515_WriteReg(MCP2515_CANINTF, 0x00U);
    MCP2515_WriteReg(MCP2515_CANINTE,
                     MCP2515_CANINTF_RX0IF | MCP2515_CANINTF_RX1IF);

    MCP2515_BitMod(MCP2515_CANCTRL, 0xE0U, 0x00U);
    if (!MCP2515_WaitMode(0U))
    {
        return false;
    }

    MCP2515_RxPending = false;
    __HAL_GPIO_EXTI_CLEAR_IT(MCP2515_INT_PIN);
    HAL_NVIC_SetPriority(EXTI2_IRQn, 6U, 0U);
    HAL_NVIC_EnableIRQ(EXTI2_IRQn);
    return true;
}
//将一帧报文写入 TXB0，并设置 TXREQ
bool MCP2515_SendFrame(const CAN_Frame_t *frame)
{
    uint32_t id;
    uint16_t sid;
    uint8_t sidl;
    uint8_t dlc;
    uint8_t i;

    if ((frame == NULL) || (frame->dlc > MCP2515_MAX_DLC))
    {
        return false;
    }
    if ((!frame->is_ext && frame->id > 0x7FFU) ||
        (frame->is_ext && frame->id > 0x1FFFFFFFU))
    {
        return false;
    }
    if ((MCP2515_ReadReg(MCP2515_TXB0CTRL) & MCP2515_TXREQ) != 0U)
    {
        return false;
    }

    id = frame->id;
    if (frame->is_ext)
    {
        sid = (uint16_t)(id >> 18);
        sidl = (uint8_t)(((sid & 0x07U) << 5) |
                         0x08U |
                         ((id >> 16) & 0x03U));
        MCP2515_WriteReg(MCP2515_TXB0SIDH, (uint8_t)(sid >> 3));
        MCP2515_WriteReg(MCP2515_TXB0SIDL, sidl);
        MCP2515_WriteReg(MCP2515_TXB0EID8, (uint8_t)(id >> 8));
        MCP2515_WriteReg(MCP2515_TXB0EID0, (uint8_t)id);
    }
    else
    {
        sid = (uint16_t)id;
        MCP2515_WriteReg(MCP2515_TXB0SIDH, (uint8_t)(sid >> 3));
        MCP2515_WriteReg(MCP2515_TXB0SIDL, (uint8_t)((sid & 0x07U) << 5));
        MCP2515_WriteReg(MCP2515_TXB0EID8, 0x00U);
        MCP2515_WriteReg(MCP2515_TXB0EID0, 0x00U);
    }

    dlc = frame->dlc;
    if (frame->is_remote)
    {
        dlc |= 0x40U;
    }
    MCP2515_WriteReg(MCP2515_TXB0DLC, dlc);

    if (!frame->is_remote)
    {
        for (i = 0U; i < frame->dlc; ++i)
        {
            MCP2515_WriteReg((uint8_t)(MCP2515_TXB0D0 + i), frame->data[i]);
        }
    }

    MCP2515_BitMod(MCP2515_TXB0CTRL, MCP2515_TXREQ, MCP2515_TXREQ);
    return true;
}
//检查 RX0IF/RX1IF，选择 RXB0 或 RXB1，并读取一帧
bool MCP2515_ReadFrame(CAN_Frame_t *frame)
{
    uint8_t intf;
    uint8_t flag;
    uint8_t base;
    uint8_t sidh;
    uint8_t sidl;
    uint8_t eid8;
    uint8_t eid0;
    uint8_t dlc_reg;
    uint8_t i;

    if (frame == NULL)
    {
        return false;
    }

    intf = MCP2515_ReadReg(MCP2515_CANINTF);
    if ((intf & MCP2515_CANINTF_RX0IF) != 0U)
    {
        flag = MCP2515_CANINTF_RX0IF;
        base = MCP2515_RXB0SIDH;
    }
    else if ((intf & MCP2515_CANINTF_RX1IF) != 0U)
    {
        flag = MCP2515_CANINTF_RX1IF;
        base = MCP2515_RXB1SIDH;
    }
    else
    {
        return false;
    }

    sidh = MCP2515_ReadReg(base);
    sidl = MCP2515_ReadReg((uint8_t)(base + 1U));
    eid8 = MCP2515_ReadReg((uint8_t)(base + 2U));
    eid0 = MCP2515_ReadReg((uint8_t)(base + 3U));
    dlc_reg = MCP2515_ReadReg((uint8_t)(base + 4U));

    frame->is_ext = (sidl & 0x08U) != 0U;
    if (frame->is_ext)
    {
        frame->id = ((uint32_t)sidh << 21) |
                    ((uint32_t)(sidl & 0xE0U) << 13) |
                    ((uint32_t)(sidl & 0x03U) << 16) |
                    ((uint32_t)eid8 << 8) |
                    eid0;
        frame->is_remote = (dlc_reg & 0x40U) != 0U;
    }
    else
    {
        frame->id = ((uint32_t)sidh << 3) | (sidl >> 5);
        frame->is_remote = (sidl & 0x10U) != 0U;
    }

    frame->dlc = dlc_reg & 0x0FU;
    if (frame->dlc > MCP2515_MAX_DLC)
    {
        frame->dlc = MCP2515_MAX_DLC;
    }

    if (!frame->is_remote)
    {
        for (i = 0U; i < frame->dlc; ++i)
        {
            frame->data[i] = MCP2515_ReadReg((uint8_t)(base + 5U + i));
        }
    }

    MCP2515_BitMod(MCP2515_CANINTF, flag, 0x00U);
    return true;
}
//通过 SPI 读取 CANINTF，判断是否存在待接收报文
bool MCP2515_IsRxInt(void)
{
    return (MCP2515_ReadReg(MCP2515_CANINTF) &
            (MCP2515_CANINTF_RX0IF | MCP2515_CANINTF_RX1IF)) != 0U;
}

bool MCP2515_HasPendingRx(void)
{
    return MCP2515_RxPending ||
           (HAL_GPIO_ReadPin(MCP2515_INT_PORT, MCP2515_INT_PIN) == GPIO_PIN_RESET);
}

void EXTI2_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(MCP2515_INT_PIN);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == MCP2515_INT_PIN)
    {
        MCP2515_RxPending = true;
    }
}


