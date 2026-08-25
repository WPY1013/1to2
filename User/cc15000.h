#ifndef __CC15000_H__
#define __CC15000_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>


// 定义4路上电检测对应的位掩码（从低位到高位）
#define Upele1_MASK  (1 << 0) 
#define Upele2_MASK  (1 << 1) 
#define Upele3_MASK  (1 << 2) 
#define Upele4_MASK  (1 << 3) 

extern volatile uint8_t Upele_MASK;


void Seat1_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len);
void Seat2_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len);
void Seat3_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len);
void Seat4_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len);

#ifdef __cplusplus
}
#endif
#endif

