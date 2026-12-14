/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_it.h"
#include "stm32f4xx_exti.h"

#include "discoveryf4utils.h"
#include "FreeRTOS.h"
#include "semphr.h"

extern xSemaphoreHandle semIsrCapt, semIsrTMR ;
void isrClearFlagsPending(void);
//Q-II-3*************( pts)*******************************************
void	isrHandlerCardDetection(void)
{
 static signed portBASE_TYPE xHigherPriorityTaskWoken;
	
	  xHigherPriorityTaskWoken = pdFALSE;
		
		xSemaphoreGiveFromISR( semIsrCapt, &xHigherPriorityTaskWoken );
	
    isrClearFlagsPending();   
}
//Q-V-2*************( pts)*******************************************
void isrHandlerTmr()
{static signed portBASE_TYPE xHigherPriorityTaskWoken;
	
	  xHigherPriorityTaskWoken = pdFALSE;
		
		xSemaphoreGiveFromISR( semIsrTMR, &xHigherPriorityTaskWoken );
	
    isrClearFlagsPending(); 
}
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
// void SVC_Handler(void)
// {
// }

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
// void PendSV_Handler(void)
// {
// }

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
// void SysTick_Handler(void)
// {
// }

/******************************************************************************/
/*                 STM32Fxxx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32fxxx.s).                                               */
/******************************************************************************/

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

/**
  * @brief  This function handles EXTI0_IRQ Handler.
  * @param  None
  * @retval None
  */
//void EXTI0_IRQHandler(void)


/**
  * @brief  This function handles EXTI15_10_IRQ Handler.
  * @param  None
  * @retval None
  */
void OTG_FS_WKUP_IRQHandler(void)
{
}

/**
  * @brief  This function handles OTG_HS Handler.
  * @param  None
  * @retval None
  */
void OTG_FS_IRQHandler(void)
{
}

/**
  * @brief  This function handles SDIO global interrupt request.
  * @param  None
  * @retval None
  */
// void SDIO_IRQHandler(void)
// {
//   /* Process All SDIO Interrupt Sources */
//   SD_ProcessIRQSrc();
// }

// void SD_SDIO_DMA_IRQHANDLER(void)
// {
// 	SD_ProcessDMAIRQ();
// }


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
