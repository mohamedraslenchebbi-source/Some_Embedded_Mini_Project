/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define R1 3300
#define R2 1000
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;

osThreadId MotorisationHandle;
osThreadId DetectionObstacHandle;
osThreadId BatterieHandle;
osThreadId DetectionMeteauHandle;
/* USER CODE BEGIN PV */
QueueHandle_t Qdetect_metal, Qobstacle, Qbatterie;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_ADC2_Init(void);
void T_Motorisation(void const * argument);
void F_DetectionObstacle(void const * argument);
void F_Batterie(void const * argument);
void F_DetectionMeteaux(void const * argument);
void T_Motorisation1(void const * argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  /* USER CODE BEGIN 2 */
while( HAL_ADC_Start(&hadc2)!=HAL_OK);//ADC2 en mode continue
  /* USER CODE END 2 */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
	 
	Qdetect_metal= xQueueCreate(1, sizeof(uint8_t));
	Qobstacle= xQueueCreate(1, sizeof(uint8_t));
	Qbatterie= xQueueCreate(1, sizeof(uint8_t));
	
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of Motorisation */
  osThreadDef(Motorisation, T_Motorisation, osPriorityNormal, 0, 128);
  MotorisationHandle = osThreadCreate(osThread(Motorisation), NULL);

  /* definition and creation of DetectionObstac */
  osThreadDef(DetectionObstac, F_DetectionObstacle, osPriorityNormal, 0, 128);
  DetectionObstacHandle = osThreadCreate(osThread(DetectionObstac), NULL);

  /* definition and creation of Batterie */
  osThreadDef(Batterie, F_Batterie, osPriorityNormal, 0, 128);
  BatterieHandle = osThreadCreate(osThread(Batterie), NULL);

  /* definition and creation of DetectionMeteau */
  osThreadDef(DetectionMeteau, F_DetectionMeteaux, osPriorityNormal, 0, 128);
  DetectionMeteauHandle = osThreadCreate(osThread(DetectionMeteau), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */
  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_8B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_10;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */
  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc2.Init.Resolution = ADC_RESOLUTION_10B;
  hadc2.Init.ScanConvMode = DISABLE;
  hadc2.Init.ContinuousConvMode = ENABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 1;
  hadc2.Init.DMAContinuousRequests = DISABLE;
  hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1|GPIO_PIN_2, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1|GPIO_PIN_3, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PA1 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB1 PB3 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB2 */
  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */



/* USER CODE BEGIN Header_T_Motorisation */
/**
  * @brief  Function implementing the Motorisation thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_T_Motorisation */
void T_Motorisation(void const * argument)
{
  /* USER CODE BEGIN 5 */
	uint8_t alarme, Niv_Bas, Arret_Moteur;
  /* Infinite loop */
  for(;;)
  {alarme=0; Niv_Bas=0; Arret_Moteur=0;
		
		xQueueReceive (Qobstacle, &alarme, 0);
		xQueueReceive(Qbatterie, &Niv_Bas, 0);
		xQueueReceive(Qdetect_metal, &Arret_Moteur,0);
		
		if ((Niv_Bas==1)||(Arret_Moteur==1)) //? Queue :Qbatterie contient un element
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1|GPIO_PIN_2, 0);
		else if (alarme==1)
		{HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 0);
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, 1);
		}else HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1|GPIO_PIN_2, 1);
		
    osDelay(100);
  }
  /* USER CODE END 5 */
}

void T_Motorisation1(void const * argument)
{
  /* USER CODE BEGIN 5 */
	uint8_t alarme, Niv_Bas, Arret_Moteur;
	BaseType_t x, y, z;
  /* Infinite loop */
  for(;;)
  {
		x=xQueueReceive (Qobstacle, &alarme, 0);
		y=xQueueReceive(Qbatterie, &Niv_Bas, 0);
		z=xQueueReceive(Qdetect_metal, &Arret_Moteur,0);
		
		if ((y==pdTRUE )||(z== pdTRUE)) //? Queue :Qbatterie contient un element
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1|GPIO_PIN_2, 0);
		else if (x==pdTRUE)
		{HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 0);
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, 1);
		}else HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1|GPIO_PIN_2, 1);
		
    osDelay(100);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_F_DetectionObstacle */
/**
* @brief Function implementing the DetectionObstac thread.
* @param argument: Not used
* @retval None
*/


void F_DetectionObstacle(void const * argument)
{
  /* USER CODE BEGIN F_DetectionObstacle */
	/* USER CODE END Header_F_DetectionObstacle */
/*Vref+ - Vref-= 3V => 2^8 -1=255
Vout => ADC_OUT (Converted value : Sortie ADC)

Vout=ADC_OUT*3.0/255
Tq ADC_OUT appartient [0, 255] */
	uint32_t ADC_OUT;
	float Vout;
	uint8_t alarme=1;
  /* Infinite loop */
  for(;;)
  {while( HAL_ADC_Start(&hadc1)!=HAL_OK);
	 HAL_ADC_PollForConversion(&hadc1, 100);
		ADC_OUT= HAL_ADC_GetValue(&hadc1);
		while( HAL_ADC_Stop(&hadc1)!=HAL_OK);
		Vout= ADC_OUT*3.0 /255;
		if (Vout>0.6) //20cm
		{xQueueSendToBack(Qobstacle, &alarme, portMAX_DELAY);
		}
    osDelay(1000);
  }
  /* USER CODE END F_DetectionObstacle */
}

/* USER CODE BEGIN Header_F_Batterie */
/**
* @brief Function implementing the Batterie thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_F_Batterie */
void F_Batterie(void const * argument)
{
  /* USER CODE BEGIN F_Batterie */
	uint32_t ADC_OUT;
	float Vout, Vbat;
	uint8_t Niv_Bas=1;	
  /* Infinite loop */
  for(;;)
  {	ADC_OUT= HAL_ADC_GetValue(&hadc2);
		Vout= ADC_OUT*3.0 /1023; //resolution sur 10bits
		Vbat=Vout*(R1+R2)/R2;
		if (Vbat<6)
		{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1,1);
			xQueueSendToBack(Qbatterie, &Niv_Bas, portMAX_DELAY);
		}else HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1,0);
    osDelay(10000);
  }
  /* USER CODE END F_Batterie */
}

/* USER CODE BEGIN Header_F_DetectionMeteaux */
/**
* @brief Function implementing the DetectionMeteau thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_F_DetectionMeteaux */
void F_DetectionMeteaux(void const * argument)
{
  /* USER CODE BEGIN F_DetectionMeteaux */
	uint8_t Arret_Moteur=1;
  /* Infinite loop */
  for(;;)
  {if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2)==1)
		{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, 1);
		xQueueSendToBack(Qdetect_metal, &Arret_Moteur, portMAX_DELAY);//Queue de synchro
		}
    vTaskDelay(2000/portTICK_RATE_MS);
  }
  /* USER CODE END F_DetectionMeteaux */
}

 /**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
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
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****
