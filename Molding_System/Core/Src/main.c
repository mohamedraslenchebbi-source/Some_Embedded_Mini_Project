/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f4xx_hal.h"
#include "cmsis_os.h"
#include <stdio.h>
#include "STM_MY_LCD16X2.h"
/* USER CODE BEGIN Includes */
typedef enum{absent=0, present} EnewMoule ;
typedef enum{ongoing=0,finished} EfinMoulage;


#define Lx 100
#define Ly 200
#define Sfouille 5

typedef enum{AxeX, AxeY} PasAxe; // énumération pour le choix de l’axe d’avancement
void avanceTete(PasAxe pas) ; // permet d’avancer la tête de moulage d’un pas suivant l’axe X ou Y.
typedef enum {vide, remplie} etatRemplissage ;
typedef struct{
int x;
int y;
}coordonnee;

/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);

void tNewMoule(void *pvParameters);
void tIdentFouille(void *pvParameters);
void tRemplir(void *pvParameters);
void tAffichage(void *pvParameters);

//Q-I-1*************( pts)*******
//Les deux queues sont de profondeur 1
xQueueHandle QdebCycle,QfinCycle;
//Q-II-6-7*************( pts)*******
//La queueest de profondeur 1
xQueueHandle QfinRemp, Qcordonnee;
//Q-III-11*************( pts)*******
xQueueHandle QAfficher;

xSemaphoreHandle semIsrTMR =NULL;
//Q-III-2*************( pts)*******************************************
xSemaphoreHandle mutex;
//Q-II-4	***********( pts)********************


int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
	
	//Configuration LCD
	//LCD_begin4BIT(GPIOB,5,6,GPIOD,0,1,2,3);
	//LCD_setCursor(1, 1);
	
		//Q-I-2-3***************(  pts)**********************************************	
	//Queue de synchronisation
	QdebCycle=xQueueCreate( 1, sizeof( EnewMoule ) );
	QfinCycle=xQueueCreate( 1, sizeof( EfinMoulage ) );
	QfinRemp=xQueueCreate( 1, sizeof( etatRemplissage ) );
	//Queue de communication
	Qcordonnee=xQueueCreate( 3, sizeof(  coordonnee) );
	QAfficher=xQueueCreate( 3, sizeof( coordonnee ) );
	
	//Q-I-4***************(  pts)**********************************************	
	xTaskCreate( tNewMoule  , (const signed char*)"tNewMoule", 128, NULL, tskIDLE_PRIORITY+1, NULL );
//Q-II-9***************(  pts)**********************************************	
	xTaskCreate( tIdentFouille   , (const signed char*)"fouille", 128, NULL, tskIDLE_PRIORITY+1, NULL );
//Q-III-12***************(  pts)**********************************************	
	xTaskCreate( tRemplir   , (const signed char*)"fouille", 128, NULL, tskIDLE_PRIORITY+1, NULL );
//Q-IV-14***************(  pts)**********************************************	
	xTaskCreate( tAffichage
	, (const signed char*)"fouille", 128, NULL, tskIDLE_PRIORITY+1, NULL );

	while (HAL_ADC_Start(&hadc1)!=HAL_OK);//ADC en mode continue
  osKernelStart();
  

  }

//Q-I-5***************( 3 pts)**********************************************
void tNewMoule(void *pvParameters)
{EnewMoule x=present;
	EfinMoulage y;
	for(;;)
	{if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0)!=0)
		{
		xQueueSendToBack(QdebCycle,&x, portMAX_DELAY);//Queue de synchro
		xQueueReceive(QfinCycle, &y, portMAX_DELAY);
		}
		vTaskDelay(10000/portTICK_RATE_MS);
	}
}
//Q-II-10***************( 5 pts)**********************************************	
void tIdentFouille(void *pvParameters)
{EfinMoulage F=finished;
	etatRemplissage R;
	EnewMoule M;
	coordonnee C;
	uint32_t v;
	
for (;;)
	{
		xQueueReceive(QdebCycle, &M, portMAX_DELAY);
		C.x=0; C.y=0;
		
		while(C.x<Lx)
		{C.x++;
			avanceTete(AxeX);
			while(C.y<Ly)
				{
					avanceTete(AxeY);
					C.y++;
					while (HAL_ADC_PollForConversion(&hadc1,200 )!=HAL_OK);	
					v=HAL_ADC_GetValue(&hadc1);
					if (v>Sfouille)//J'ai trouve une fouille à remplir
					{xQueueSendToBack(Qcordonnee, &C, portMAX_DELAY);	
					xQueueReceive(QfinRemp, &R, portMAX_DELAY);
					}
						if ((C.x==Lx)&&(C.y==Ly))
						{xQueueSendToBack(QfinCycle, &F, portMAX_DELAY);
						}
					}}
					vTaskDelay(10000/portTICK_RATE_MS);					
	}
	
}
//Q-III-13***************( 4 pts)**********************************************	
void tRemplir(void *pvParameters)
{coordonnee C; etatRemplissage R=remplie;
	for (;;)
	{
		xQueueReceive(Qcordonnee, &C, portMAX_DELAY);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2,1);//activer electrovanne
		
		while (HAL_ADC_PollForConversion(&hadc1,200 )!=HAL_OK);	
		
		while (HAL_ADC_GetValue(&hadc1)>Sfouille)//2^10-1=1023 -->3.3v
		{vTaskDelay(100/portTICK_RATE_MS);
		}
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2,0);
		xQueueSendToBack(QAfficher, &C, portMAX_DELAY);	
		
		xQueueSendToBack(QfinRemp, &R, portMAX_DELAY);	
	}
}
//Q-IV-15***************( 2.5 pts)**********************************************	
void tAffichage(void *pvParameters)
{coordonnee C;
	char Mes[100]; // Nombre maximal de chiffres + 1
	for (;;)
	{xQueueReceive(Qcordonnee, &C, portMAX_DELAY);
    sprintf(Mes, "Fouille %d, %d est remplie", C.x, C.y); // Conversion de l'entier en chaine
		LCD_print(Mes) ;
	}
}
/** System Clock Configuration
*/
void SystemClock_Config(void)
{

  RCC_OscInitTypeDef RCC_OscInitStruct;
  RCC_ClkInitTypeDef RCC_ClkInitStruct;

    /**Configure the main internal regulator output voltage 
    */
  __HAL_RCC_PWR_CLK_ENABLE();

  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    /**Initializes the CPU, AHB and APB busses clocks 
    */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Initializes the CPU, AHB and APB busses clocks 
    */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Configure the Systick interrupt time 
    */
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

    /**Configure the Systick 
    */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 15, 0);
}

/* ADC1 init function */
static void MX_ADC1_Init(void)
{

  ADC_ChannelConfTypeDef sConfig;

    /**Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion) 
    */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_10B;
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
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time. 
    */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

}

/** Configure pins as 
        * Analog 
        * Input 
        * Output
        * EVENT_OUT
        * EXTI
*/
static void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct;

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3 
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PD0 PD1 PD2 PD3 
                           PD4 PD5 PD6 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3 
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* StartDefaultTask function */
void StartDefaultTask(void const * argument)
{

  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */ 
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void _Error_Handler(char * file, int line)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  while(1) 
  {
  }
  /* USER CODE END Error_Handler_Debug */ 
}

#ifdef USE_FULL_ASSERT

/**
   * @brief Reports the name of the source file and the source line number
   * where the assert_param error has occurred.
   * @param file: pointer to the source file name
   * @param line: assert_param error line source number
   * @retval None
   */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
    ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */

}

#endif

/**
  * @}
  */ 

/**
  * @}
*/ 

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
