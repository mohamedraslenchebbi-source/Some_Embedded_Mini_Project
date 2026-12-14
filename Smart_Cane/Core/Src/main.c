/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "string.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim9;

UART_HandleTypeDef huart5;

osThreadId LCUBHandle;
osThreadId LCUGHandle;
osThreadId UrHandle;
osThreadId VBHandle;
osThreadId HVHHandle;
/* USER CODE BEGIN PV */
QueueHandle_t Qd_Bas, QFinVib_Bas, Qd_Haut, QFinVib_Haut, QU_Bas, QU_Haut;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_UART5_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM9_Init(void);
void LectCapt_US_Bas(void const * argument);
void LectCapt_US(void const * argument);
void Urgence(void const * argument);
void Vibration_Bas(void const * argument);
void Vibration_Haut(void const * argument);

/* USER CODE BEGIN PFP */
void delay (uint16_t time, TIM_HandleTypeDef* htim);
HAL_StatusTypeDef HAL_UART_TestConnection(UART_HandleTypeDef *huart, uint32_t Timeout);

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
  MX_UART5_Init();
  MX_TIM1_Init();
  MX_TIM9_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start(&htim1);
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
    Qd_Bas=xQueueCreate(1, sizeof(float));
  	QFinVib_Bas=xQueueCreate(1, sizeof(int));
  	Qd_Haut=xQueueCreate(1, sizeof(float));
  	QFinVib_Haut=xQueueCreate(1, sizeof(int));
  	QU_Bas=xQueueCreate(1, sizeof(int));
  	QU_Haut=xQueueCreate(1, sizeof(int));

  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of LCUB */
  osThreadDef(LCUB, LectCapt_US_Bas, osPriorityNormal, 0, 128);
  LCUBHandle = osThreadCreate(osThread(LCUB), NULL);

  /* definition and creation of LCUG */
  osThreadDef(LCUG, LectCapt_US, osPriorityNormal, 0, 128);
  LCUGHandle = osThreadCreate(osThread(LCUG), NULL);

  /* definition and creation of Ur */
  osThreadDef(Ur, Urgence, osPriorityNormal, 0, 128);
  UrHandle = osThreadCreate(osThread(Ur), NULL);

  /* definition and creation of VB */
  osThreadDef(VB, Vibration_Bas, osPriorityNormal, 0, 128);
  VBHandle = osThreadCreate(osThread(VB), NULL);

  /* definition and creation of HVH */
  osThreadDef(HVH, Vibration_Haut, osPriorityNormal, 0, 128);
  HVHHandle = osThreadCreate(osThread(HVH), NULL);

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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 64;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV8;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV16;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM9 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM9_Init(void)
{

  /* USER CODE BEGIN TIM9_Init 0 */

  /* USER CODE END TIM9_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};

  /* USER CODE BEGIN TIM9_Init 1 */

  /* USER CODE END TIM9_Init 1 */
  htim9.Instance = TIM9;
  htim9.Init.Prescaler = 0;
  htim9.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim9.Init.Period = 65535;
  htim9.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim9.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim9) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim9, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM9_Init 2 */

  /* USER CODE END TIM9_Init 2 */

}

/**
  * @brief UART5 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART5_Init(void)
{

  /* USER CODE BEGIN UART5_Init 0 */

  /* USER CODE END UART5_Init 0 */

  /* USER CODE BEGIN UART5_Init 1 */

  /* USER CODE END UART5_Init 1 */
  huart5.Instance = UART5;
  huart5.Init.BaudRate = 115000;
  huart5.Init.WordLength = UART_WORDLENGTH_8B;
  huart5.Init.StopBits = UART_STOPBITS_1;
  huart5.Init.Parity = UART_PARITY_NONE;
  huart5.Init.Mode = UART_MODE_TX_RX;
  huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart5.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART5_Init 2 */

  /* USER CODE END UART5_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

  /*Configure GPIO pins : PC0 PC1 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA1 */
  GPIO_InitStruct.Pin = GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PB0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB1 */
  GPIO_InitStruct.Pin = GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PD0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void delay (uint16_t time, TIM_HandleTypeDef * htim)
{
	__HAL_TIM_SET_COUNTER(&htim, 0);
	while (__HAL_TIM_GET_COUNTER (&htim) < time);
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_LectCapt_US_Bas */
/**
  * @brief  Function implementing the LCUB thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_LectCapt_US_Bas */
void LectCapt_US_Bas(void const * argument)
{
  /* USER CODE BEGIN 5 */
	uint32_t Duree_Imp, FV;
	float d;
  /* Infinite loop */
  for(;;)
  {HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);  // pull the TRIG pin HIGH
	delay(10, &htim1);  // wait for 10 us
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);  // pull the TRIG pin low

	while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1)==0);
	__HAL_TIM_SET_COUNTER(&htim1, 0);
	while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1)==1);
	Duree_Imp= __HAL_TIM_GET_COUNTER(&htim1);
	d=((float)Duree_Imp)/58;

	xQueueSend(Qd_Bas, &d, portMAX_DELAY);
	xQueueReceive(QFinVib_Bas, &FV,portMAX_DELAY);

  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_LectCapt_US */
/**
* @brief Function implementing the LCUG thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LectCapt_US */
void LectCapt_US(void const * argument)
{
  /* USER CODE BEGIN LectCapt_US */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END LectCapt_US */
}

/* USER CODE BEGIN Header_Urgence */
/**
* @brief Function implementing the Ur thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Urgence */
void Urgence(void const * argument)
{
  /* USER CODE BEGIN Urgence */
	char msg[]= "Aveugle en urgence";
	int vb=1;
  /* Infinite loop */
  for(;;)
  {if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_0)!=0)//test bouton urgence appuié
	{ if (HAL_UART_TestConnection(&huart5, 10)==HAL_OK  ) //test de la connection établie
		{HAL_UART_Transmit(&huart5, msg , strlen(msg), 1000); //Envoie du SMS
		xQueueSend(QU_Bas , &vb, portMAX_DELAY); //Envoie ds la queue d'une commande de vibration : messange envoyé
		}else xQueueSend(QU_Haut , &vb, portMAX_DELAY);//Envoie ds la queue QU_Haut : probleme d'envoie de message
	}
    osDelay(100); //delais de blocage < duree d'un appui
  }
  /* USER CODE END Urgence */
}

/* USER CODE BEGIN Header_Vibration_Bas */
/**
* @brief Function implementing the VB thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Vibration_Bas */
void Vibration_Bas(void const * argument)
{
  /* USER CODE BEGIN Vibration_Bas */
	float d;
		int FV, vb;
  /* Infinite loop */
  for(;;)
  {xQueueReceive(Qd_Bas, &d, portMAX_DELAY);
	if (d>150)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0,0);
	else {
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0,1);
		vTaskDelay(1000);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0,0);
		xQueueSend(QFinVib_Bas, &FV,portMAX_DELAY);
	}
	vb=0;
	xQueueReceive(QU_Bas, &vb, 0);
	if (vb==1)//La queue n'est pas vide
		{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0,1);
		vTaskDelay(500);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0,0);
	}
  }
  /* USER CODE END Vibration_Bas */
}

/* USER CODE BEGIN Header_Vibration_Haut */
/**
* @brief Function implementing the HVH thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Vibration_Haut */
void Vibration_Haut(void const * argument)
{
  /* USER CODE BEGIN Vibration_Haut */
	float d;
			int FV, vb;
  /* Infinite loop */
  for(;;)
  {xQueueReceive(Qd_Haut, &d, portMAX_DELAY);
	if (d>150)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1,0);
	else {
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1,1);
		vTaskDelay(1000);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1,0);
		xQueueSend(QFinVib_Haut, &FV,portMAX_DELAY);
	}
	vb=0;
	xQueueReceive(QU_Haut, &vb, 0);
	if (vb==1)//La queue n'est pas vide
		{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1,1);
		vTaskDelay(500);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1,0);
	}

  }
  /* USER CODE END Vibration_Haut */
}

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
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
