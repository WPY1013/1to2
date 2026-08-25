/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.h
  * @brief   This file contains all the function prototypes for
  *          the adc.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "temp_detec.h"
// 导出ADC2采集缓存
extern volatile uint16_t adc_cc_buf1[2];
extern volatile uint16_t adc_cc_buf2[2];
extern volatile uint16_t adc_cc_buf3[2];
extern volatile uint16_t adc_cc_buf4[2];
extern volatile uint16_t adc_cc_buf5[2];
// 导出ADC2分时扫描模式
extern uint8_t adc2_scan_mode;
// ADC句柄导出
extern ADC_HandleTypeDef hadc2;
/* USER CODE END Includes */

extern ADC_HandleTypeDef hadc1;

extern ADC_HandleTypeDef hadc2;

extern ADC_HandleTypeDef hadc3;

/* USER CODE BEGIN Private defines */
void MX_ADC1_ChangeChannel(uint8_t mode);
void MX_ADC2_ChangeChannel(uint8_t mode);
void MX_ADC3_ChangeChannel(uint8_t mode);
/* USER CODE END Private defines */

void MX_ADC1_Init(void);
void MX_ADC2_Init(void);
void MX_ADC3_Init(void);

/* USER CODE BEGIN Prototypes */
void HAL_ADC_ENABLE(void);
void HAL_CC_ADC_ENABLE(void);
/* USER CODE END Prototypes */



extern  uint8_t ADC1_flag;
extern  uint8_t ADC2_flag;
extern  uint8_t ADC3_flag;

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

