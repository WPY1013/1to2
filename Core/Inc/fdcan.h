#ifndef __FDCAN_H__
#define __FDCAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "bms.h"
#include "cc15000.h"
/* USER CODE END Includes */

extern FDCAN_HandleTypeDef hfdcan1;

extern FDCAN_HandleTypeDef hfdcan2;

extern FDCAN_HandleTypeDef hfdcan3;

/* USER CODE BEGIN Private defines */
extern FDCAN_TxHeaderTypeDef TxHeader;
extern uint8_t TxData1[8];
extern uint8_t TxData2[8];
extern uint8_t TxData3[8];
extern uint32_t TxMailbox;
extern FDCAN_RxHeaderTypeDef RxHeader1, RxHeader2, RxHeader3;
extern uint8_t RxData1[64], RxData2[64], RxData3[64];
/* USER CODE END Private defines */

void MX_FDCAN1_Init(void);
void MX_FDCAN2_Init(void);
void MX_FDCAN3_Init(void);
void FDCAN1_SendTestMsg(void);
uint8_t FDCAN1_SendStdCanMsg(uint16_t std_id, const uint8_t* data, uint8_t len);
uint8_t FDCAN1_SendExtCanMsg(uint32_t ext_id, const uint8_t* data, uint8_t len);
void FDCAN2_SendTestMsg(void);
uint8_t FDCAN2_SendStdCanMsg(uint16_t std_id, const uint8_t* data, uint8_t len);
uint8_t FDCAN2_SendExtCanMsg(uint32_t ext_id, const uint8_t* data, uint8_t len);
void FDCAN3_SendTestMsg(void);
uint8_t FDCAN3_SendStdCanMsg(uint16_t std_id, const uint8_t* data, uint8_t len);
uint8_t FDCAN3_SendExtCanMsg(uint32_t ext_id, const uint8_t* data, uint8_t len);
void HAL_FDCAN_ENABLE(void);
void HAL_FDCAN_DISENABLE(void);
//uint8_t CAN_SendFrame2_Up(void);
//uint8_t CAN_SendFrame2_On(void);
//uint8_t CAN_SendFrame2_Off(void);
uint8_t CAN_SendFrame3_Fixed(void);
uint8_t CAN_SendFrame4_UnDischarge(void);
uint8_t CAN_SendFrame5_Discharging(void);
uint8_t CAN_SendBCU_DisCharge(uint8_t High_voltage_power_onorOFF);
/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __FDCAN_H__ */

