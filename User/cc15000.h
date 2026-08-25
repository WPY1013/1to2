#ifndef __CC15000_H__
#define __CC15000_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fdcan.h"
#include <stdio.h>
#include <stdbool.h>

void CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len);

#ifdef __cplusplus
}
#endif
#endif

