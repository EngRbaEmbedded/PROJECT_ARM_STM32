/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "rtc.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1306.h"
#include "fonts.h"
#include "dwt_delay.h"
#include <stdio.h>
#include <strings.h>
#include <stdlib.h>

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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_NVIC_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int sign, i;
uint16_t count;
long value;
float resultmm, resultinch;
char x_char3[8], x_char4[8], buffer[32] = {0}, *buffer2;
unsigned long c = 0, u = 0;
_Bool flg = 0, serialOnOff, serialZerodata, flg1;
char str[8];

uint8_t TX[]="AT\r\n";

void display_data_3(float data3)
{
	sprintf(x_char3, "%3.3f ", data3);
	SSD1306_Puts(x_char3, &Font_16x26, 1);
}

void display_data_4(float data4)
{
	sprintf(x_char4, "%3.3f ", data4);
	SSD1306_Puts(x_char4, &Font_16x26, 1);
}

void display_mm(void)
{
	resultmm = (value * sign) / 100.00;
	SSD1306_GotoXY(28, 18);
	display_data_3(resultmm);
	SSD1306_GotoXY(47, 45);
	SSD1306_Puts(" mm ", &Font_11x18, 1);
	SSD1306_UpdateScreen();
}

void display_inch(void)
{
	resultinch = (value * sign) / 2000.00;
	SSD1306_GotoXY(28, 18);
	display_data_4(resultinch);
	SSD1306_GotoXY(47, 45);
	SSD1306_Puts(" in ", &Font_11x18, 1);
	SSD1306_UpdateScreen();
}

void pulse(void)
{
  HAL_GPIO_WritePin(mm_inch_GPIO_Port, mm_inch_Pin, 0);
  HAL_Delay(100);
  HAL_GPIO_WritePin(mm_inch_GPIO_Port, mm_inch_Pin, 1);
}

void mm_inch(void)
{
  if(count < 50)
	{
	  display_mm();
	  flg1 = 1;
	}
  if((count > 49) && (count < 100))
	{
	  if(flg == 0)
	    {
	      pulse();
	      flg = 1;
	    }
	  display_inch();
	  flg1 = 0;
	}
  if(count == 100)
	{
          pulse();
	  count = 0;
	  flg = 0;
	}
}

void onoff(_Bool dataonoff)
{
  if(dataonoff == 1)
    {
      HAL_GPIO_WritePin(OnOff_GPIO_Port, OnOff_Pin, 0);
      HAL_Delay(100);
      HAL_GPIO_WritePin(OnOff_GPIO_Port, OnOff_Pin, 1);
      dataonoff = 0;
    }
}

void zeropoint (_Bool datazeropoint)
  {
    if (datazeropoint == 1)
      {
	HAL_GPIO_WritePin (ZeroPoint_GPIO_Port, ZeroPoint_Pin, 0);
	HAL_Delay (100);
	HAL_GPIO_WritePin (ZeroPoint_GPIO_Port, ZeroPoint_Pin, 1);
	datazeropoint = 0;
      }
  }

void reading_caliper(void)
{
	while (HAL_GPIO_ReadPin(Clock_GPIO_Port, Clock_Pin) == 1)
	{
		c++, DWT_Delay(1);
	}
	while (HAL_GPIO_ReadPin(Clock_GPIO_Port, Clock_Pin) == 0)
	{
		u++, DWT_Delay(1);
	}
	if ((u - c) > 500)
	{
		sign = 1;
		value = 0;
		c = 0;
		u = 0;
		for (i = 0; i < 23; i++)
		{
			while (HAL_GPIO_ReadPin(Clock_GPIO_Port, Clock_Pin) == 1)
			{
			}
			while (HAL_GPIO_ReadPin(Clock_GPIO_Port, Clock_Pin) == 0)
			{
			}
			if (HAL_GPIO_ReadPin(Data_GPIO_Port, Data_Pin) == 0)
			{
				if (i < 20)
				{
					value |= (1 << i);
				}
				if (i == 20)
				{
					sign = -1;
				}
			}
		}
	}
}

void transmit_serial(float measure)
    {
	sprintf(str, "%3.3f\n", measure);
	HAL_UART_Transmit(&huart1, (uint8_t *)str, sizeof(str), 10);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, sizeof(str), 10);
    }

void transmit_serialCommand(void)
    {
	HAL_UART_Transmit(&huart1, TX, sizeof(TX), 10);
    }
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
  MX_I2C1_Init();
  MX_RTC_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();

  /* Initialize interrupts */
  MX_NVIC_Init();
  /* USER CODE BEGIN 2 */
  DWT_Init();
  SSD1306_Init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
/*      count++;
      reading_caliper();
      if(flg1 == 1)
	  {
	      transmit_serial(resultmm);
	  }
      else  transmit_serial(resultinch);*/
      transmit_serialCommand();
      HAL_Delay(2000);
/*      mm_inch();
      zeropoint(serialZerodata);
      onoff(serialOnOff);
      HAL_Delay(500);*/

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Configure LSE Drive Capability 
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
  /** Configure the main internal regulator output voltage 
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE|RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 40;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC|RCC_PERIPHCLK_USART1
                              |RCC_PERIPHCLK_USART2|RCC_PERIPHCLK_I2C1;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_PCLK1;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
  /** Enable MSI Auto calibration 
  */
  HAL_RCCEx_EnableMSIPLLMode();
}

/**
  * @brief NVIC Configuration.
  * @retval None
  */
static void MX_NVIC_Init(void)
{
  /* FPU_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(FPU_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(FPU_IRQn);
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
