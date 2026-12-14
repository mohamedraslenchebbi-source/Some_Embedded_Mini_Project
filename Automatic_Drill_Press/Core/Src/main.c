/**
  ******************************************************************************
  * File Name          : main.c
  * Description        : Main program body
  ******************************************************************************
  *
  * COPYRIGHT(c) 2016 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "cmsis_os.h"


/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);


void vArret_Urgence_Task(void *pvParameters); 

void vMD_Task (void *pvParameters);//Fonction generique

void Init_port ();


/* USER CODE BEGIN PFP */
/* Private function prototypes -----------------------------------------------*/

/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
TaskHandle_t  HM, HD, HU;
typedef struct
{GPIO_TypeDef* GPIO_Bouton;
	uint16_t Bouton;
	uint16_t LED;
	uint16_t capt;
}MD_type;

MD_type M, D;

/* USER CODE END 0 */

int main(void)
{

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();

  /* USER CODE BEGIN 2 */
M.GPIO_Bouton=GPIOC;
M.Bouton= GPIO_PIN_1;
M.LED=GPIO_PIN_3;
M.capt =GPIO_PIN_3;

D.GPIO_Bouton=GPIOA;	
D.Bouton= GPIO_PIN_2;
D.LED=GPIO_PIN_2;
D.capt =GPIO_PIN_4;	
  
	xTaskCreate( vArret_Urgence_Task, "Bouton Arret Urgence", 
		100, NULL, tskIDLE_PRIORITY+2, &HU );
		
  xTaskCreate( vMD_Task, (const signed char*)"Bouton Montee", 
		100, &M, tskIDLE_PRIORITY+1, &HM );
  xTaskCreate( vMD_Task, (const signed char*)"Bouton Descente", 
		100, &D, tskIDLE_PRIORITY+1, &HD );
	
 vTaskStartScheduler();
 //------------------------------------------------------------------
	}
	void vArret_Urgence_Task(void *pvParameters) 
{
	
	for(;;)
	{
		if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == SET) //tester si le bouton arret d'urgence est actionné , si oui alors :
		{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1, GPIO_PIN_RESET); //arreter la rotation du moteur
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3, GPIO_PIN_SET); //remonter
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4, GPIO_PIN_SET); //led defaut allumée
		
		while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == RESET); //tant que le capteur pos haut n'est pas actionné
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3, GPIO_PIN_RESET); //eteindre "led Montée"
		
		while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_7) == RESET); //tant que le bouton reparation defaut n'est pas appuié
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4, GPIO_PIN_RESET); //eteindre la led defaut
		}else{
		vTaskDelay(50);} 
		
	}
	
}
 void vMD_Task(void *pvParameters) 
{MD_type x;
	x=  * (MD_type*)pvParameters;
	for(;;)
   {		if (HAL_GPIO_ReadPin(x.GPIO_Bouton, x.Bouton) == SET) //tester si le bouton Descente est appuié, si oui alors:
			        
		 HAL_GPIO_WritePin(GPIOB,x.LED, GPIO_PIN_SET); //allumer la led "Descente"
      HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1, GPIO_PIN_SET); //faire tourner le moteur

			while (HAL_GPIO_ReadPin(GPIOA, x.capt) == RESET);		//tant que le capteur position Bas n'est pas activé faire :
        
              HAL_GPIO_WritePin(GPIOB,x.LED, GPIO_PIN_RESET); //eteindre la led "Descente"
              HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1, GPIO_PIN_RESET); //arreter le moteur
	   
	 vTaskDelay(100);
   }}
 




/** System Clock Configuration
*/
void SystemClock_Config(void)
{

  RCC_OscInitTypeDef RCC_OscInitStruct;
  RCC_ClkInitTypeDef RCC_ClkInitStruct;

  __HAL_RCC_PWR_CLK_ENABLE();

  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);

  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 15, 0);
}

/** Configure pins as 
        * Analog 
        * Input 
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct;

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pins : Bouton_Mont_e_Pin Bouton_descente_Pin Capteur_Position_Haut_Pin Capteur_position_Haut_Pin */
  GPIO_InitStruct.Pin = Bouton_Mont_e_Pin|Bouton_descente_Pin|Capteur_Position_Haut_Pin|Capteur_position_Haut_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : Bouton_arret_d_urgence_Pin R_paration_d_faut_Pin */
  GPIO_InitStruct.Pin = Bouton_arret_d_urgence_Pin|R_paration_d_faut_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : rotation_moteur_Pin Descente_Pin Mont_e_Pin D_faut_Pin */
  GPIO_InitStruct.Pin = rotation_moteur_Pin|Descente_Pin|Mont_e_Pin|D_faut_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, rotation_moteur_Pin|Descente_Pin|Mont_e_Pin|D_faut_Pin, GPIO_PIN_RESET);

}

/* USER CODE BEGIN 4 */
void Init_port ()
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_7, GPIO_PIN_RESET);
}
/* USER CODE END 4 */

/* StartDefaultTask function */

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
