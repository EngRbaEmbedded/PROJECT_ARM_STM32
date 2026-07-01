/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */     
#include "ds18b20.h"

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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .priority = (osPriority_t) osPriorityAboveNormal,
  .stack_size = 300 * 4
};
/* Definitions for TempSensor */
osThreadId_t TempSensorHandle;
const osThreadAttr_t TempSensor_attributes = {
  .name = "TempSensor",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 300 * 4
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void dispfix (void);
void dispTemp (void);
void dispTime (void);
void Ds18b20(void);
void wait(void);
void displayonoff(void);
void anime(void);
void dispTemp_b(void);
void dispfix2 (void);
void dispLevel(void);
void setdata(void);
uint8_t datehour(void);
void setdatehour(void);
void readkey4x4(void);
void comfirmdatehour(void);
void serialfunction(void);

_Bool flg = 0;

   
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTempSensor(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
       
  /* USER CODE END Init */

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
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of TempSensor */
  TempSensorHandle = osThreadNew(StartTempSensor, NULL, &TempSensor_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used 
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
	/* Infinite loop */

	_Bool flag = 1, flg2 = 0, flg16 = 0;

	for (;;)
	{
		if (flag == 1)
		{
			osDelay(1);
			dispfix();
			flag = 0;
		}
		if(flg2 == 0) dispTime();
		if (flg == 0) wait();
		if ((flg == 1) && (flg2 == 0))
			{
			   for (uint8_t i = 0; i < 10; i++)
			   {
				flg2 = 1;
				dispTemp();
				dispTime();
			   }
			}

		//if (flg3 == 0) anime(), flg3 = 1;
		if ((flg2 == 1) && (flg16 == 0))dispLevel(), dispfix2(), dispTemp_b(), setdata(), displayonoff();
		readkey4x4();
		if (datehour() == 1) flg16 = 1, setdatehour();
		if (datehour() == 2) flg16 = 0, comfirmdatehour();

		serialfunction();

		osDelay(100);
	}

  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTempSensor */
/**
* @brief Function implementing the TempSensor thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTempSensor */
void StartTempSensor(void *argument)
{
  /* USER CODE BEGIN StartTempSensor */
  /* Infinite loop */
  Ds18b20_Init();
  for(;;)
  {
	Ds18b20();
	flg = 1;
    osDelay(100);
  }
  /* USER CODE END StartTempSensor */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
