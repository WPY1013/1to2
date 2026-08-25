#include "mcp2515t.h"
#include "myspi.h"
#include "cc15000.h"

#define MCP2515_TXREQ     0x08U
#define MCP2515_RX0IF     0x01U
#define MCP2515_RX1IF     0x02U
#define MCP2515_IDE       0x08U


// 新增：保存上一次CANINTF接收中断标志，用于对比变化
static uint8_t g_CAN5_LastIntf = 0;  // SPI2/CAN5
static uint8_t g_CAN4_LastIntf = 0;  // SPI3/CAN4


volatile uint8_t CAN4_Rx_Flag = 0U;
volatile uint8_t CAN5_Rx_Flag = 0U;
volatile uint8_t inte1;
volatile uint8_t inte2;
/*******************************************************************************
* 函数名  : MCP2515_Spi2_WriteByte
* 描述    : 通过SPI向MCP2515指定地址寄存器写1个字节数据
* 输入    : addr:MCP2515寄存器地址,dat:待写入的数据
* 输出    : 无
* 返回值  : 无
* 说明    : 无
*******************************************************************************/
void MCP2515_Spi2_WriteByte(unsigned char addr,unsigned char dat)
{
	Myspi2_Start();				//置MCP2515的CS为低电平
	Myspi2_SwapByte(CAN_WRITE);	//发送写命令
	Myspi2_SwapByte(addr);			//发送地址
	Myspi2_SwapByte(dat);			//写入数据
	Myspi2_End();				//置MCP2515的CS为高电平 
}
/*******************************************************************************
* 函数名  : MCP2515_Spi2_ReadByte
* 描述    : 通过SPI从MCP2515指定地址寄器读1个字节数据
* 输入    : addr:MCP2515寄存器地址
* 输出    : 无
* 返回值  : rByte:读取到寄存器的1个字节数据
* 说明    : 无
*******************************************************************************/
unsigned char MCP2515_Spi2_ReadByte(unsigned char addr)
{
	unsigned char rByte;
	
	Myspi2_Start();				//置MCP2515的CS为低电平
	Myspi2_SwapByte(CAN_READ);		//发送读命令
	Myspi2_SwapByte(addr);			//发送地址
	rByte=Myspi2_SwapByte(0xFF);		//读取数据
	Myspi2_End();				//置MCP2515的CS为高电平
	return rByte;				//返回读到的一个字节数据
}
void MCP2515_Spi3_WriteByte(unsigned char addr,unsigned char dat)
{
	Myspi3_Start();				//置MCP2515的CS为低电平
	Myspi3_SwapByte(CAN_WRITE);	//发送写命令
	Myspi3_SwapByte(addr);			//发送地址
	Myspi3_SwapByte(dat);			//写入数据
	Myspi3_End();				//置MCP2515的CS为高电平 
}
unsigned char MCP2515_Spi3_ReadByte(unsigned char addr)
{
	unsigned char rByte;
	
	Myspi3_Start();				//置MCP2515的CS为低电平
	Myspi3_SwapByte(CAN_READ);		//发送读命令
	Myspi3_SwapByte(addr);			//发送地址
	rByte=Myspi3_SwapByte(0xFF);		//读取数据
	Myspi3_End();				//置MCP2515的CS为高电平
	return rByte;				//返回读到的一个字节数据
}
void MCP2515T1_Init(void)
{
		Myspi2_Init();
		//进入配置模式
		Myspi2_Start();
		Myspi2_SwapByte(CAN_RESET);
		Myspi2_End();
		//延时
		HAL_Delay(2);

		//设置波特率为250Kbps
		/* 8 MHz / [2 * (BRP + 1) * 16 TQ] = 250 kbit/s */
		MCP2515_Spi2_WriteByte(CNF1, 0x00);  // SJW=1TQ, BRP=0
		MCP2515_Spi2_WriteByte(CNF2, 0xBC);  // BTLMODE=1, SAM=0, PHSEG1=8TQ, PRSEG=5TQ
		MCP2515_Spi2_WriteByte(CNF3, 0x01);  // PHSEG2=2TQ
		
		/* 两组验收掩码全部清零 */
		MCP2515_Spi2_WriteByte(RXM0SIDH, 0x00);
		MCP2515_Spi2_WriteByte(RXM0SIDL, 0x00);
		MCP2515_Spi2_WriteByte(RXM0EID8, 0x00);
		MCP2515_Spi2_WriteByte(RXM0EID0, 0x00);

		MCP2515_Spi2_WriteByte(RXM1SIDH, 0x00);
		MCP2515_Spi2_WriteByte(RXM1SIDL, 0x00);
		MCP2515_Spi2_WriteByte(RXM1EID8, 0x00);
		MCP2515_Spi2_WriteByte(RXM1EID0, 0x00);

		/* 接收所有标准帧和扩展帧，RXB0允许溢出到RXB1 */
		MCP2515_Spi2_WriteByte(RXB0CTRL, 0x64);
		MCP2515_Spi2_WriteByte(RXB1CTRL, 0x60);

		/* 清除中断标志，启用RXB0和RXB1接收中断 */
		MCP2515_Spi2_WriteByte(CANINTF, 0x00);
		MCP2515_Spi2_WriteByte(CANINTE, 0x03);

		/* 进入正常工作模式 */
		MCP2515_Spi2_WriteByte(CANCTRL, REQOP_NORMAL | CLKOUT_DISABLED);
		inte1 = MCP2515_Spi2_ReadByte(CANINTE);
		g_CAN5_LastIntf = MCP2515_Spi2_ReadByte(CANINTF);
}
void MCP2515T2_Init(void)
{
		Myspi3_Init();
		//进入配置模式
		Myspi3_Start();
		Myspi3_SwapByte(CAN_RESET);
		Myspi3_End();
		//延时
		HAL_Delay(2);
		
		//设置波特率为250Kbps
		MCP2515_Spi3_WriteByte(CNF1, 0x00);
		MCP2515_Spi3_WriteByte(CNF2, 0xBC);
		MCP2515_Spi3_WriteByte(CNF3, 0x01);
		
		/* 两组验收掩码全部清零 */
		MCP2515_Spi3_WriteByte(RXM0SIDH, 0x00);
		MCP2515_Spi3_WriteByte(RXM0SIDL, 0x00);
		MCP2515_Spi3_WriteByte(RXM0EID8, 0x00);
		MCP2515_Spi3_WriteByte(RXM0EID0, 0x00);

		MCP2515_Spi3_WriteByte(RXM1SIDH, 0x00);
		MCP2515_Spi3_WriteByte(RXM1SIDL, 0x00);
		MCP2515_Spi3_WriteByte(RXM1EID8, 0x00);
		MCP2515_Spi3_WriteByte(RXM1EID0, 0x00);

		/* 接收所有标准帧和扩展帧，RXB0允许溢出到RXB1 */
		MCP2515_Spi3_WriteByte(RXB0CTRL, 0x64);
		MCP2515_Spi3_WriteByte(RXB1CTRL, 0x60);

		/* 清除中断标志，启用RXB0和RXB1接收中断 */
		MCP2515_Spi3_WriteByte(CANINTF, 0x00);
		MCP2515_Spi3_WriteByte(CANINTE, 0x03);

		/* 进入正常工作模式 */
		MCP2515_Spi3_WriteByte(CANCTRL, REQOP_NORMAL | CLKOUT_DISABLED);
		inte2 = MCP2515_Spi3_ReadByte(CANINTE);
		g_CAN4_LastIntf = MCP2515_Spi3_ReadByte(CANINTF);
}

static void MCP2515_Spi2_BitModify(uint8_t addr,uint8_t mask,uint8_t data)
{
    Myspi2_Start();
    Myspi2_SwapByte(CAN_BIT_MODIFY);
    Myspi2_SwapByte(addr);
    Myspi2_SwapByte(mask);
    Myspi2_SwapByte(data);
    Myspi2_End();
}

bool CAN5_SendExtFrame(uint32_t id,const uint8_t *data,uint8_t dlc)
{
    uint32_t start;
    uint16_t sid;
    uint8_t sidl;
    uint8_t i;

    if ((id > 0x1FFFFFFFU) ||(dlc > 8U) ||((dlc > 0U) && (data == NULL))){return false;}

    /* 等待TXB0空闲，超时100 ms */
    start = HAL_GetTick();

    while ((MCP2515_Spi2_ReadByte(TXB0CTRL) &MCP2515_TXREQ) != 0U)
    {
        if ((HAL_GetTick() - start) >= 100U)
        {
            return false;
        }
    }

    /*
     * 29位扩展ID排列：
     * SID[10:0] = ID[28:18]
     * EID[17:0] = ID[17:0]
     */
    sid = (uint16_t)(id >> 18);

    sidl = (uint8_t)(((sid & 0x07U) << 5) |MCP2515_IDE |((id >> 16) & 0x03U));

    MCP2515_Spi2_WriteByte(TXB0SIDH,(uint8_t)(sid >> 3));

    MCP2515_Spi2_WriteByte(TXB0SIDL, sidl);

    MCP2515_Spi2_WriteByte(TXB0EID8,(uint8_t)(id >> 8));

    MCP2515_Spi2_WriteByte(TXB0EID0,(uint8_t)id);

    /* 普通数据帧，RTR=0 */
    MCP2515_Spi2_WriteByte(TXB0DLC, dlc & 0x0FU);

    for (i = 0U; i < dlc; ++i)
    {
        MCP2515_Spi2_WriteByte((uint8_t)(TXB0D0 + i),data[i]);
    }

    /* 请求发送，只修改TXREQ位 */
    MCP2515_Spi2_BitModify(TXB0CTRL,MCP2515_TXREQ,MCP2515_TXREQ);

    return true;
}

bool CAN5_ReceiveExtFrame(uint32_t *id,uint8_t *data,uint8_t *dlc)
{
    uint8_t intf;
    uint8_t flag;
    uint8_t base;
    uint8_t sidh;
    uint8_t sidl;
    uint8_t eid8;
    uint8_t eid0;
    uint8_t length;
    uint8_t i;

    if ((id == NULL) || (data == NULL) || (dlc == NULL))
    {
        return false;
    }

    intf = MCP2515_Spi2_ReadByte(CANINTF);

    if ((intf & MCP2515_RX0IF) != 0U)
    {
        flag = MCP2515_RX0IF;
        base = RXB0SIDH;
    }
    else if ((intf & MCP2515_RX1IF) != 0U)
    {
        flag = MCP2515_RX1IF;
        base = RXB1SIDH;
    }
    else
    {
        return false;
    }

    sidh = MCP2515_Spi2_ReadByte(base);
    sidl = MCP2515_Spi2_ReadByte((uint8_t)(base + 1U));

    eid8 = MCP2515_Spi2_ReadByte((uint8_t)(base + 2U));

    eid0 = MCP2515_Spi2_ReadByte((uint8_t)(base + 3U));

    length = MCP2515_Spi2_ReadByte((uint8_t)(base + 4U)) & 0x0FU;

    if (length > 8U)
    {
        length = 8U;
    }

    /*
     * RXBnSIDL bit3为IDE：
     * 1 = 扩展帧
     * 0 = 标准帧
     */
    if ((sidl & MCP2515_IDE) == 0U)
    {
        /* 当前函数只接收扩展帧 */
        MCP2515_Spi2_BitModify(CANINTF,flag,0x00U);
        return false;
    }

    *id = ((uint32_t)sidh << 21) |
          ((uint32_t)(sidl & 0xE0U) << 13) |
          ((uint32_t)(sidl & 0x03U) << 16) |
          ((uint32_t)eid8 << 8) |
          (uint32_t)eid0;

    *dlc = length;

    for (i = 0U; i < length; ++i)
    {
        data[i] = MCP2515_Spi2_ReadByte((uint8_t)(base + 5U + i));
    }

    /* 只清除已经读取的接收缓冲区标志 */
    MCP2515_Spi2_BitModify(CANINTF,flag,0x00U);

    return true;
}
uint8_t CAN5_SendFrame3_Fixed(void)
{
    uint8_t tx_buf[8] = {0xE3,0x02,0xDF,0x00,0xFF,0xFF,0xFF,0xFF};
    if(CAN5_SendExtFrame(0x18FE57F4, tx_buf, 8) == true)
    {
        return true;
    }
    return false;
}

uint8_t CAN5_SendFrame4_UnDischarge(void)
{
    uint8_t tx_buf[8] = {0x86,0x96,0xA0,0x0F,0x00,0x00,0xF0,0xF1};
    if(CAN5_SendExtFrame(0x18FF57F4, tx_buf, 8) == true)
    {
        return true;
    }
    return false;
}
uint8_t CAN5_SendFrame5_Discharging(void)
{
    uint8_t tx_buf[8] = {0x85,0xB6,0x07,0x12,0x3B,0x2D,0xF7,0xF0};
    if(CAN5_SendExtFrame(0x18FF57F4, tx_buf, 8) == true)
    {
        return true;
    }
    return false;
}
static void MCP2515_Spi3_BitModify(uint8_t addr,uint8_t mask,uint8_t data)
{
    Myspi3_Start();
    Myspi3_SwapByte(CAN_BIT_MODIFY);
    Myspi3_SwapByte(addr);
    Myspi3_SwapByte(mask);
    Myspi3_SwapByte(data);
    Myspi3_End();
}

bool CAN4_SendExtFrame(uint32_t id,const uint8_t *data,uint8_t dlc)
{
    uint32_t start;
    uint16_t sid;
    uint8_t sidl;
    uint8_t i;

    if ((id > 0x1FFFFFFFU) ||(dlc > 8U) ||((dlc > 0U) && (data == NULL))){return false;}

    /* 等待TXB0空闲，超时100 ms */
    start = HAL_GetTick();

    while ((MCP2515_Spi3_ReadByte(TXB0CTRL) &MCP2515_TXREQ) != 0U)
    {
        if ((HAL_GetTick() - start) >= 100U)
        {
            return false;
        }
    }

    /*
     * 29位扩展ID排列：
     * SID[10:0] = ID[28:18]
     * EID[17:0] = ID[17:0]
     */
    sid = (uint16_t)(id >> 18);

    sidl = (uint8_t)(((sid & 0x07U) << 5) |MCP2515_IDE |((id >> 16) & 0x03U));

    MCP2515_Spi3_WriteByte(TXB0SIDH,(uint8_t)(sid >> 3));

    MCP2515_Spi3_WriteByte(TXB0SIDL, sidl);

    MCP2515_Spi3_WriteByte(TXB0EID8,(uint8_t)(id >> 8));

    MCP2515_Spi3_WriteByte(TXB0EID0,(uint8_t)id);

    /* 普通数据帧，RTR=0 */
    MCP2515_Spi3_WriteByte(TXB0DLC, dlc & 0x0FU);

    for (i = 0U; i < dlc; ++i)
    {
        MCP2515_Spi3_WriteByte((uint8_t)(TXB0D0 + i),data[i]);
    }

    /* 请求发送，只修改TXREQ位 */
    MCP2515_Spi3_BitModify(TXB0CTRL,MCP2515_TXREQ,MCP2515_TXREQ);

    return true;
}

bool CAN4_ReceiveExtFrame(uint32_t *id,uint8_t *data,uint8_t *dlc)
{
    uint8_t intf;
    uint8_t flag;
    uint8_t base;
    uint8_t sidh;
    uint8_t sidl;
    uint8_t eid8;
    uint8_t eid0;
    uint8_t length;
    uint8_t i;

    if ((id == NULL) || (data == NULL) || (dlc == NULL))
    {
        return false;
    }

    intf = MCP2515_Spi3_ReadByte(CANINTF);

    if ((intf & MCP2515_RX0IF) != 0U)
    {
        flag = MCP2515_RX0IF;
        base = RXB0SIDH;
    }
    else if ((intf & MCP2515_RX1IF) != 0U)
    {
        flag = MCP2515_RX1IF;
        base = RXB1SIDH;
    }
    else
    {
        return false;
    }

    sidh = MCP2515_Spi3_ReadByte(base);
    sidl = MCP2515_Spi3_ReadByte((uint8_t)(base + 1U));

    eid8 = MCP2515_Spi3_ReadByte((uint8_t)(base + 2U));

    eid0 = MCP2515_Spi3_ReadByte((uint8_t)(base + 3U));

    length = MCP2515_Spi3_ReadByte((uint8_t)(base + 4U)) & 0x0FU;

    if (length > 8U)
    {
        length = 8U;
    }

    /*
     * RXBnSIDL bit3为IDE：
     * 1 = 扩展帧
     * 0 = 标准帧
     */
    if ((sidl & MCP2515_IDE) == 0U)
    {
        /* 当前函数只接收扩展帧 */
        MCP2515_Spi3_BitModify(CANINTF,flag,0x00U);
        return false;
    }

    *id = ((uint32_t)sidh << 21) |
          ((uint32_t)(sidl & 0xE0U) << 13) |
          ((uint32_t)(sidl & 0x03U) << 16) |
          ((uint32_t)eid8 << 8) |
          (uint32_t)eid0;

    *dlc = length;

    for (i = 0U; i < length; ++i)
    {
        data[i] = MCP2515_Spi3_ReadByte((uint8_t)(base + 5U + i));
    }

    /* 只清除已经读取的接收缓冲区标志 */
    MCP2515_Spi3_BitModify(CANINTF,flag,0x00U);

    return true;
}
uint8_t CAN4_SendFrame3_Fixed(void)
{
    uint8_t tx_buf[8] = {0xE3,0x02,0xDF,0x00,0xFF,0xFF,0xFF,0xFF};
    if(CAN4_SendExtFrame(0x18FE57F4, tx_buf, 8) == true)
    {
        return true;
    }
    return false;
}
uint8_t CAN4_SendFrame4_UnDischarge(void)
{
    uint8_t tx_buf[8] = {0x86,0x96,0xA0,0x0F,0x00,0x00,0xF0,0xF1};
    if(CAN4_SendExtFrame(0x18FF57F4, tx_buf, 8) == true)
    {
        return true;
    }
    return false;
}
uint8_t CAN4_SendFrame5_Discharging(void)
{
    uint8_t tx_buf[8] = {0x85,0xB6,0x07,0x12,0x3B,0x2D,0xF7,0xF0};
    if(CAN4_SendExtFrame(0x18FF57F4, tx_buf, 8) == true)
    {
        return true;
    }
    return false;
}

//检测两片 MCP2515是否存在未读取的接收报文
bool CAN4_HasPendingRx(void)
{
    /* CAN4对应SPI3 */
    return (MCP2515_Spi3_ReadByte(CANINTF) & (MCP2515_RX0IF | MCP2515_RX1IF)) != 0U;
}

bool CAN5_HasPendingRx(void)
{
    /* CAN5对应SPI2 */
    return (MCP2515_Spi2_ReadByte(CANINTF) & (MCP2515_RX0IF | MCP2515_RX1IF)) != 0U;
}
//批量接收处理函数
void CAN4_ProcessRx(void)
{
    uint32_t id;
    uint8_t data[8];
    uint8_t dlc;
    uint8_t processed = 0U;

		CAN4_Rx_Flag = 0U;
		
    while (CAN4_HasPendingRx() && (processed < MCP2515_MAX_RX_PER_CALL))
    {
        /*
         * ReceiveExtFrame每次读取RXB0或RXB1中的一帧，
         * 并只清除对应的RXnIF。
         */
        if (CAN4_ReceiveExtFrame(&id, data, &dlc))
        {
            Seat3_CC15000_CAN_Receive(id, data, dlc);
        }

        processed++;
    }
		if (CAN4_HasPendingRx())
    {
        CAN4_Rx_Flag = 1U;
    }
}
void CAN5_ProcessRx(void)
{
    uint32_t id;
    uint8_t data[8];
    uint8_t dlc;
    uint8_t processed = 0U;
		CAN5_Rx_Flag = 0U;
    while (CAN5_HasPendingRx() && (processed < MCP2515_MAX_RX_PER_CALL))
    {
        if (CAN5_ReceiveExtFrame(&id, data, &dlc))
        {
            Seat4_CC15000_CAN_Receive(id, data, dlc);
        }

        processed++;
    }
		if (CAN5_HasPendingRx())
    {
        CAN5_Rx_Flag = 1U;
    }
}


void MCP2515_INT_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOD_CLK_ENABLE();

    
    GPIO_InitStruct.Pin = CAN4_INT_PIN | CAN5_INT_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    __HAL_GPIO_EXTI_CLEAR_IT(CAN5_INT_PIN);
    __HAL_GPIO_EXTI_CLEAR_IT(CAN4_INT_PIN);
		
		HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_2);
		
    HAL_NVIC_SetPriority(EXTI2_IRQn, 6U, 0U);
    HAL_NVIC_EnableIRQ(EXTI2_IRQn);

    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 6U, 0U);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
		
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == CAN5_INT_PIN)
    {
        CAN5_Rx_Flag = 1U;
    }

    if (GPIO_Pin == CAN4_INT_PIN)
    {
        CAN4_Rx_Flag = 1U;
    }
}

/**
 * @brief 检测CAN5(MCP2515_Spi2) RX0IF/RX1IF标志是否发生变化
 * @param rx0_change: 输出true=RX0IF电平发生跳变
 * @param rx1_change: 输出true=RX1IF电平发生跳变
 * @retval 当前CANINTF寄存器接收标志值(RX0IF|RX1IF)
 */
uint8_t MCP2515_CAN5_CheckIntFlagChange(bool *rx0_change, bool *rx1_change)
{
    uint8_t curr_intf = MCP2515_Spi2_ReadByte(CANINTF);
    uint8_t curr_rx_flag = curr_intf & (MCP2515_RX0IF | MCP2515_RX1IF);
    uint8_t last_rx_flag = g_CAN5_LastIntf & (MCP2515_RX0IF | MCP2515_RX1IF);

    // 判断RX0IF是否变化
    *rx0_change = ((curr_rx_flag & MCP2515_RX0IF) != (last_rx_flag & MCP2515_RX0IF));
    // 判断RX1IF是否变化
    *rx1_change = ((curr_rx_flag & MCP2515_RX1IF) != (last_rx_flag & MCP2515_RX1IF));

    // 更新缓存为当前值
    g_CAN5_LastIntf = curr_intf;
    return curr_rx_flag;
}
/**
 * @brief 检测CAN4(MCP2515_Spi3) RX0IF/RX1IF标志是否发生变化
 * @param rx0_change: 输出true=RX0IF电平发生跳变
 * @param rx1_change: 输出true=RX1IF电平发生跳变
 * @retval 当前CANINTF寄存器接收标志值(RX0IF|RX1IF)
 */
uint8_t MCP2515_CAN4_CheckIntFlagChange(bool *rx0_change, bool *rx1_change)
{
    uint8_t curr_intf = MCP2515_Spi3_ReadByte(CANINTF);
    uint8_t curr_rx_flag = curr_intf & (MCP2515_RX0IF | MCP2515_RX1IF);
    uint8_t last_rx_flag = g_CAN4_LastIntf & (MCP2515_RX0IF | MCP2515_RX1IF);

    *rx0_change = ((curr_rx_flag & MCP2515_RX0IF) != (last_rx_flag & MCP2515_RX0IF));
    *rx1_change = ((curr_rx_flag & MCP2515_RX1IF) != (last_rx_flag & MCP2515_RX1IF));

    g_CAN4_LastIntf = curr_intf;
    return curr_rx_flag;
}
