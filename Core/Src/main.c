#include "main.h"
#include "adc.h"
#include "dma.h"
#include "fdcan.h"
#include "gpio.h"
#include "temp_detec.h"
#include "cc_detec.h"
#include "bms.h"
#include <stdint.h>
#include <stdbool.h>
#include "tim.h"

void SystemClock_Config(void);
extern uint8_t CHARGEING;
extern uint8_t CC1_flag;
extern uint8_t Seat_CC2_flag;
// 状态枚举
typedef enum {
    STATE_IDLE,
    STATE_PRE_CHECK,
    STATE_CHARGING,
		STATE_DEfAULT
} State;

// 状态机结构体
typedef struct {
    State currentState;
    // 其他需要的变量
} StateMachine;

uint8_t Gun_lock_flag = 0;
uint16_t adc1_buffer[ADC1_BUFFER_SIZE];
uint16_t adc2_buffer[ADC2_BUFFER_SIZE];
uint16_t adc3_buffer[ADC3_BUFFER_SIZE];
int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
	Led_ON;
  MX_DMA_Init();
  MX_FDCAN1_Init();
  MX_FDCAN2_Init();
  MX_FDCAN3_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_ADC3_Init();
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc1_buffer, 4);
	HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc2_buffer, 7);
	HAL_ADC_Start_DMA(&hadc3, (uint32_t*)adc3_buffer, 4);
	MX_TIM2_Init();
  // 启动TIM2周期中断
  HAL_TIM_Base_Start_IT(&htim2);
	// 启动FDCAN外设
  HAL_FDCAN_Start(&hfdcan1);
  // 使能FIFO0接收中断
  HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
  HAL_FDCAN_Start(&hfdcan2);
  HAL_FDCAN_ActivateNotification(&hfdcan2, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
  HAL_FDCAN_Start(&hfdcan3);
  HAL_FDCAN_ActivateNotification(&hfdcan3, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
  
	BCU_Data_Init();
  StateMachine sm;
	sm.currentState = STATE_IDLE;
	uint32_t state_tick = 0;
	 while(1)
	{
			Temp_ADC1();
			Temp_ADC2();
			Temp_ADC3();
		switch (sm.currentState) {
            case STATE_IDLE:
                if(CC1_flag){sm.currentState = STATE_PRE_CHECK;state_tick = HAL_GetTick(); }
                break;
            case STATE_PRE_CHECK:
                if(Gun_lock_flag == 0){
									Gun_lock_flag = 1;
									Enable_Gun_lock();
									HAL_Delay(120);
									Stop_Gun_lock();
								}
								if(!Seat_CC2_flag){
									if(HAL_GetTick() - state_tick >= 120)
									{
											Gun_lock_flag = 0;
											Disable_Gun_lock();
											HAL_Delay(180);
											Stop_Gun_lock();
											sm.currentState = STATE_IDLE;break;
									}
								}
								if(CHARGEING)sm.currentState = STATE_CHARGING;
								break;
								
            case STATE_CHARGING:
                if(!CHARGEING){
									Gun_lock_flag = 0;
									Disable_Gun_lock();
									HAL_Delay(180);
									Stop_Gun_lock();
								}
								if(!CC1_flag && !Seat_CC2_flag){
									if(!CHARGEING){sm.currentState = STATE_IDLE;}
									sm.currentState = STATE_DEfAULT;
								}
                break;
						case STATE_DEfAULT:
								sm.currentState = STATE_IDLE;
								Led_ON;
								break;
					}
	}
  
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 80;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
