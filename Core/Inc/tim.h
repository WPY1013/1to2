#ifndef __TIM_H
#define __TIM_H

#include "main.h"
// 关键：引入STM32G4 TIM HAL头，TIM_HandleTypeDef、TIM_XXX宏全部在此定义
#include "stm32g4xx_hal_tim.h"

// 定时器句柄全局声明
extern TIM_HandleTypeDef htim2;

// 定时器初始化函数声明
void MX_TIM2_Init(void);

// ADC分时轮询步进（供外部读取当前切换步数）
extern uint8_t adc1_switch_step;
extern uint8_t adc2_switch_step;
extern uint8_t adc3_switch_step;
// 跨文件访问ADC扫描模式
extern uint8_t adc1_scan_mode;
extern uint8_t adc2_scan_mode;
extern uint8_t adc3_scan_mode;

#endif
