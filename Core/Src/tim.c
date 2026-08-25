#include "tim.h"
// ADC句柄、缓存定义在adc.c，引入adc.h
#include "adc.h"

// TIM2全局句柄
TIM_HandleTypeDef htim2;

// ADC2分时切换步进计数器（仅在tim.c定义，其他文件extern）
uint8_t adc1_switch_step = 0;
uint8_t adc2_switch_step = 0;
uint8_t adc3_switch_step = 0;

/**
  * @brief TIM2初始化函数，10ms中断周期（系统时钟170MHz为例）
  * 预分频PSC=1699，重载ARR=999，170M/(1699+1)/(999+1)=100Hz=10ms
  */
void MX_TIM2_Init(void)
{
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 1699;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM基础初始化底层MSP配置（时钟、中断优先级）
  */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* htim_base)
{
  if(htim_base->Instance==TIM2)
  {
    __HAL_RCC_TIM2_CLK_ENABLE();

    // 配置TIM2中断优先级，低于ADC中断，避免采集冲突
    HAL_NVIC_SetPriority(TIM2_IRQn, 3, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* htim_base)
{
  if(htim_base->Instance==TIM2)
  {
    __HAL_RCC_TIM2_CLK_DISABLE();
    HAL_NVIC_DisableIRQ(TIM2_IRQn);
  }
}

/**
  * @brief 定时器周期溢出中断回调，核心：顺序切换 adc2_scan_mode
  */
//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
//  if(htim->Instance == TIM2)
//  {
//    // 1. 停止当前ADC2 DMA采集，防止切换通道时数据错乱
//		HAL_ADC_Stop_DMA(&hadc1);
//    HAL_ADC_Stop_DMA(&hadc2);
//		HAL_ADC_Stop_DMA(&hadc3);
//    // 2. 将步进赋值给adc2_scan_mode，完成通道切换
//		adc1_scan_mode = adc1_switch_step;
//    adc2_scan_mode = adc2_switch_step;
//		adc3_scan_mode = adc3_switch_step;
//    // ========== 此处按需扩展：切换ADC硬件通道配置 ==========
//    MX_ADC1_ChangeChannel(adc1_scan_mode);
//		MX_ADC2_ChangeChannel(adc2_scan_mode);
//		MX_ADC3_ChangeChannel(adc3_scan_mode);
//    // 3. 重启ADC2 DMA采集，等待转换完成触发ADC中断
//    HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_cc_buf2, 1);

//    // 4. 步进循环：0→1→2→3→4→0 完整覆盖adc2_scan_mode全部取值
//    adc1_switch_step++;
//    if(adc1_switch_step > 4U)
//    {
//        adc1_switch_step = 0U;
//    }
//		adc2_switch_step++;
//    if(adc2_switch_step > 7U)
//    {
//        adc2_switch_step = 0U;
//    }
//		adc3_switch_step++;
//    if(adc3_switch_step > 4U)
//    {
//        adc3_switch_step = 0U;
//    }
//  }
//}
