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
#include "cmsis_os.h"
#include "i2c.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ds18b20.h"
#include "fonts.h"
#include "ssd1306.h"
#include "test.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "bitmap.h"
#include "SUNWHeater_anime_b.h"
#include "dwt_delay.h"
#include "UartRingbuffer_multi.h"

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
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define pc_uart &huart2
#define wifi_uart &huart1


void display_data(uint8_t data);
void display_data_2(uint8_t data2);
void display_data_3(float data3);
void display_data_4(uint8_t data);
void display_data_5(uint8_t data5);
uint32_t ultrasonic_read (void);
void display_data_6(uint32_t data6);
void readkey4x4(void);
void measure_distance(void);
void dispfix3 (void);
void dispfix4 (void);
void dispTime2 (void);

RTC_TimeTypeDef gTime;
RTC_DateTypeDef gDate;

char x_char[4];
char x_char2[4];
char x_char3[10];
char x_char5[4];
char x_char6[20];
uint16_t xpos1 = 24;
uint16_t xpos2 = 88;
_Bool flg4 = 0, flg2;
uint32_t sensor_time;
uint8_t distance, distancememo, Hour, Minute, Second, Year, Month, Day;
_Bool flgEcho = 1, L = 0;
uint32_t local_time = 0;
uint8_t setup_A = 00, setup_B = 01, setup_C = 02, setup_D = 00;

void dispfix(void)
{
	SSD1306_GotoXY(1, 1);
	SSD1306_Puts("Time>", &Font_7x10, 1);

	SSD1306_GotoXY(80, 1);
	SSD1306_Puts(":", &Font_7x10, 1);

	SSD1306_GotoXY(55, 1);
	SSD1306_Puts(":", &Font_7x10, 1);

	SSD1306_GotoXY(1, 20);
	SSD1306_Puts("Date>", &Font_7x10, 1);

	SSD1306_GotoXY(80, 20);
	SSD1306_Puts("/", &Font_7x10, 1);

	SSD1306_GotoXY(55, 20);
	SSD1306_Puts("/", &Font_7x10, 1);

	SSD1306_GotoXY(1, 40);
	SSD1306_Puts("T1:", &Font_7x10, 1);

	SSD1306_GotoXY(65, 40);
	SSD1306_Puts("T2:", &Font_7x10, 1);

	SSD1306_UpdateScreen();  // update display
}

void dispfix4(void)
{
	SSD1306_GotoXY(1, 1);
	SSD1306_Puts("Time>", &Font_7x10, 1);

	SSD1306_GotoXY(80, 1);
	SSD1306_Puts(":", &Font_7x10, 1);

	SSD1306_GotoXY(55, 1);
	SSD1306_Puts(":", &Font_7x10, 1);

	SSD1306_GotoXY(1, 20);
	SSD1306_Puts("Date>", &Font_7x10, 1);

	SSD1306_GotoXY(80, 20);
	SSD1306_Puts("/", &Font_7x10, 1);

	SSD1306_GotoXY(55, 20);
	SSD1306_Puts("/", &Font_7x10, 1);

	SSD1306_GotoXY(1, 30);
	SSD1306_Puts("----------------------", &Font_7x10, 1);

	SSD1306_UpdateScreen();  // update display
}

void dispfix3(void)
{
	SSD1306_GotoXY(1, 1);
	SSD1306_Puts("SETUP Date/Time", &Font_7x10, 1);

	SSD1306_GotoXY(1, 16);
	SSD1306_Puts("Hour:", &Font_7x10, 1);

	SSD1306_GotoXY(1, 31);
	SSD1306_Puts("Min:", &Font_7x10, 1);

	SSD1306_GotoXY(1, 46);
	SSD1306_Puts("Seg:", &Font_7x10, 1);

	SSD1306_GotoXY(60, 16);
	SSD1306_Puts("Year:", &Font_7x10, 1);

	SSD1306_GotoXY(60, 31);
	SSD1306_Puts("Month:", &Font_7x10, 1);

	SSD1306_GotoXY(60, 46);
	SSD1306_Puts("Day:", &Font_7x10, 1);

	SSD1306_UpdateScreen();  // update display
}

void dispfix2(void)
{

	SSD1306_GotoXY(1, 1);
	SSD1306_Puts("S:", &Font_7x10, 1);
	SSD1306_GotoXY(15, 1);
	display_data_4(setup_A);

	SSD1306_GotoXY(33, 1);
	SSD1306_Puts("F:", &Font_7x10, 1);
	SSD1306_GotoXY(47, 1);
	display_data_4(setup_D);

	SSD1306_GotoXY(64, 1);
	SSD1306_Puts("L:", &Font_7x10, 1);
	SSD1306_GotoXY(78, 1);
	display_data_4(setup_B);

	SSD1306_GotoXY(95, 1);
	SSD1306_Puts("D:", &Font_7x10, 1);
	SSD1306_GotoXY(109, 1);
	display_data_4(setup_C);

	SSD1306_UpdateScreen();  // update display

}

void dispTemp(void)
{
	SSD1306_GotoXY(24, 40);
	display_data_2(ds18b20[0].Temperature);

	SSD1306_GotoXY(88, 40);
	display_data_2(ds18b20[1].Temperature);

	//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3); //for test
}

void dispTemp_b(void)
{
	SSD1306_GotoXY(14, 41);
	display_data(ds18b20[0].Temperature);

	SSD1306_GotoXY(79, 38);
	display_data(ds18b20[1].Temperature);

	//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3); //for test
}

void display_data(uint8_t data)
{
	sprintf(x_char, "%02d", data);
	SSD1306_Puts(x_char, &Font_7x10, 1);
	SSD1306_Puts("C", &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display
}

void display_data_4(uint8_t data)
{
	sprintf(x_char, "%02d", data);
	SSD1306_Puts(x_char, &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display
}

void display_data_2(uint8_t data2)
{
	sprintf(x_char2, "%02d", data2);
	SSD1306_Puts(x_char2, &Font_11x18, 1);
	SSD1306_Puts("C", &Font_11x18, 1);
	SSD1306_UpdateScreen();  // update display
}

void display_data_3(float data3)
{
	sprintf(x_char3, "%5.2f\r", data3);
	SSD1306_Puts(x_char3, &Font_7x10, 1);
	SSD1306_Puts("C", &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display
}

void display_data_5(uint8_t data5)
{
	sprintf(x_char5, "%c", data5);
	SSD1306_Puts(x_char5, &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display
}

void display_data_6(uint32_t data6)
{
	sprintf(x_char6, "%lu", data6);
	SSD1306_Puts(x_char6, &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display
}

void setTime(void)
{
	RTC_TimeTypeDef sTime;
	RTC_DateTypeDef sDate;

	 /** Initialize RTC and set the Time and Date
	  */
	  sTime.Hours = Hour;
	  sTime.Minutes = Minute;
	  sTime.Seconds = Second;
	  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
	  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
	  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
	  {
	    Error_Handler();
	  }
	  sDate.WeekDay = RTC_WEEKDAY_THURSDAY;
	  sDate.Month = Month;
	  sDate.Date = Day;
	  sDate.Year = Year;

	  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
	  {
	    Error_Handler();
	  }
	  HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR1, 0x32F2); //BACKUP REGISTER
}

void dispTime(void)
{
	HAL_RTC_GetTime(&hrtc, &gTime, RTC_FORMAT_BIN); // Get Time
	HAL_RTC_GetDate(&hrtc, &gDate, RTC_FORMAT_BIN); // Get Date

	SSD1306_GotoXY(90, 1);
	display_data_4(gTime.Seconds);

	SSD1306_GotoXY(65, 1);
	display_data_4(gTime.Minutes);

	SSD1306_GotoXY(40, 1);
	display_data_4(gTime.Hours);

	SSD1306_GotoXY(90, 20);
	display_data_4(gDate.Year);

	SSD1306_GotoXY(65, 20);
	display_data_4(gDate.Month);

	SSD1306_GotoXY(40, 20);
	display_data_4(gDate.Date);

	//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3); //for test
}

uint8_t incr = 0;
void dispTime2(void)
{
	HAL_RTC_GetTime(&hrtc, &gTime, RTC_FORMAT_BIN); // Get Time
	HAL_RTC_GetDate(&hrtc, &gDate, RTC_FORMAT_BIN); // Get Date

	SSD1306_GotoXY(90, 1);
	display_data_4(gTime.Seconds);

	SSD1306_GotoXY(65, 1);
	display_data_4(gTime.Minutes);

	SSD1306_GotoXY(40, 1);
	display_data_4(gTime.Hours);

	SSD1306_GotoXY(90, 20);
	display_data_4(gDate.Year);

	SSD1306_GotoXY(65, 20);
	display_data_4(gDate.Month);

	SSD1306_GotoXY(40, 20);
	display_data_4(gDate.Date);

	incr++;
	if (incr > 10) incr = 1;

	SSD1306_GotoXY(incr, 40);
	SSD1306_Puts(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>", &Font_11x18, 1);


	//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3); //for test
}

void wait(void)
 {
	SSD1306_GotoXY(xpos1++, 40);
	SSD1306_Puts(">>  ", &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display
	SSD1306_GotoXY(xpos2++, 40);
	SSD1306_Puts(">>  ", &Font_7x10, 1);
	SSD1306_UpdateScreen();  // update display

	if(xpos1==35) xpos1 = 24;
	if(xpos2==99) xpos2 = 88;
}

void displayonoff(void)
{
	if(Hour == setup_B) SSD1306_ON();
	if(Hour == setup_C) SSD1306_OFF();
	//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3); //for test
}

void anime(void)
{
	SSD1306_Clear();

	SSD1306_GotoXY(10, 0);
	SSD1306_Puts(">CheckSYS<", &Font_11x18, 1);

	SSD1306_GotoXY(30, 30);
	SSD1306_Puts("Loading.", &Font_7x10, 1);
    SSD1306_UpdateScreen();
	HAL_Delay(1000);

	SSD1306_GotoXY(30, 30);
	SSD1306_Puts("Loading..", &Font_7x10, 1);
    SSD1306_UpdateScreen();
	HAL_Delay(1000);

	SSD1306_GotoXY(30, 30);
	SSD1306_Puts("Loading...", &Font_7x10, 1);
    SSD1306_UpdateScreen();
	HAL_Delay(1000);

	while (flgEcho == 0)
	{
		SSD1306_GotoXY(30, 30);
		SSD1306_Puts("Ultrassom ", &Font_7x10, 1);
		SSD1306_GotoXY(40, 45);
		SSD1306_Puts("EchoERR", &Font_7x10, 1);
		SSD1306_UpdateScreen();

		HAL_Delay(500);

		SSD1306_GotoXY(30, 30);
		SSD1306_Puts("          ", &Font_7x10, 1);
		SSD1306_GotoXY(40, 45);
		SSD1306_Puts("       ", &Font_7x10, 1);
		SSD1306_UpdateScreen();

		HAL_Delay(500);
	}

	SSD1306_Clear();
}

uint32_t ultrasonic_read (void)
{
	uint32_t k = 0, local_time = 0;

	HAL_GPIO_WritePin(Trig_GPIO_Port, Trig_Pin, GPIO_PIN_SET); //pull the trig pin high
	DWT_Delay(10); //wait for 10us
	HAL_GPIO_WritePin(Trig_GPIO_Port, Trig_Pin, GPIO_PIN_RESET); //pull the trig pin low

	//wait for the echo pin to go high
	while (!(HAL_GPIO_ReadPin(Echo_GPIO_Port, Echo_Pin)))
	{
       k++;
       if(k > 2000)
    	   {
    	   flgEcho = 0;
    	   goto A;
    	   }
	}
	//while the pin is high
	while ((HAL_GPIO_ReadPin(Echo_GPIO_Port, Echo_Pin)))
	{
		local_time++; //increment local time
		DWT_Delay(1); //every 1 us
	}
	A:
	return local_time*2;
}

void measure_distance(void)
{
	sensor_time = ultrasonic_read();      //get the high time
	distance = ((sensor_time * .034) / 2);

	//SSD1306_GotoXY(95, 1);
	//SSD1306_Puts("D:", &Font_7x10, 1);
	//display_data_4(distance);
}
_Bool flg13 = 0;
void dispLevel(void)
{
	if(flg13 == 0) SSD1306_Clear(), flg13 = 1;
	measure_distance();
	L = !L;
	if(L == 0) distancememo = distance;
	if((L == 1) && (distance > distancememo)) SSD1306_Clear();

	//To Jsn-sr04t


	if(distance < 20) distance = 20;
	if(distance > 54) distance = 54;

	if (distance == 20)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_35, 128, 64, 1);
	if (distance == 21)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_34, 128, 64, 1);
	if (distance == 22)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_33, 128, 64, 1);
	if (distance == 23)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_32, 128, 64, 1);
	if (distance == 24)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_31, 128, 64, 1);
	if (distance == 25)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_30, 128, 64, 1);
	if (distance == 26)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_29, 128, 64, 1);
	if (distance == 27)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_28, 128, 64, 1);
	if (distance == 28)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_27, 128, 64, 1);
	if (distance == 29)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_26, 128, 64, 1);
	if (distance == 30)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_25, 128, 64, 1);
	if (distance == 31)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_24, 128, 64, 1);
	if (distance == 32)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_23, 128, 64, 1);
	if (distance == 33)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_22, 128, 64, 1);
	if (distance == 34)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_21, 128, 64, 1);
	if (distance == 35)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_20, 128, 64, 1);
	if (distance == 36)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_19, 128, 64, 1);
	if (distance == 37)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_18, 128, 64, 1);
	if (distance == 38)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_17, 128, 64, 1);
	if (distance == 39)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_16, 128, 64, 1);
	if (distance == 40)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_15, 128, 64, 1);
	if (distance == 41)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_14, 128, 64, 1);
	if (distance == 42)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_13, 128, 64, 1);
	if (distance == 43)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_12, 128, 64, 1);
	if (distance == 44)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_11, 128, 64, 1);
	if (distance == 45)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_10, 128, 64, 1);
	if (distance == 46)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_09, 128, 64, 1);
	if (distance == 47)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_08, 128, 64, 1);
	if (distance == 48)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_07, 128, 64, 1);
	if (distance == 49)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_06, 128, 64, 1);
	if (distance == 50)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_05, 128, 64, 1);
	if (distance == 51)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_04, 128, 64, 1);
	if (distance == 52)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_03, 128, 64, 1);
	if (distance == 53)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_02, 128, 64, 1);
	if (distance == 54)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_01, 128, 64, 1);

	//To HY-SRF05

/*	if (distance == 3)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_35, 128, 64, 1);
	if (distance == 4)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_34, 128, 64, 1);
	if (distance == 5)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_33, 128, 64, 1);
	if (distance == 6)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_32, 128, 64, 1);
	if (distance == 7)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_31, 128, 64, 1);
	if (distance == 8)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_30, 128, 64, 1);
	if (distance == 9)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_29, 128, 64, 1);
	if (distance == 10)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_28, 128, 64, 1);
	if (distance == 11)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_27, 128, 64, 1);
	if (distance == 12)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_26, 128, 64, 1);
	if (distance == 13)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_25, 128, 64, 1);
	if (distance == 14)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_24, 128, 64, 1);
	if (distance == 15)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_23, 128, 64, 1);
	if (distance == 16)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_22, 128, 64, 1);
	if (distance == 17)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_21, 128, 64, 1);
	if (distance == 18)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_20, 128, 64, 1);
	if (distance == 19)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_19, 128, 64, 1);
	if (distance == 20)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_18, 128, 64, 1);
	if (distance == 21)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_17, 128, 64, 1);
	if (distance == 22)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_16, 128, 64, 1);
	if (distance == 23)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_15, 128, 64, 1);
	if (distance == 24)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_14, 128, 64, 1);
	if (distance == 25)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_13, 128, 64, 1);
	if (distance == 26)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_12, 128, 64, 1);
	if (distance == 27)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_11, 128, 64, 1);
	if (distance == 28)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_10, 128, 64, 1);
	if (distance == 29)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_09, 128, 64, 1);
	if (distance == 30)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_08, 128, 64, 1);
	if (distance == 31)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_07, 128, 64, 1);
	if (distance == 32)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_06, 128, 64, 1);
	if (distance == 33)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_05, 128, 64, 1);
	if (distance == 34)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_04, 128, 64, 1);
	if (distance == 35)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_03, 128, 64, 1);
	if (distance == 36)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_02, 128, 64, 1);
	if (distance == 37)
		SSD1306_DrawBitmap(0, 0, SUNWHEATER_RUN_01, 128, 64, 1);*/
	//dispfix2();

	SSD1306_UpdateScreen();
}

char key;
_Bool flg5 = 0, action1, action2, action3, action4;
uint8_t count_a = 0, flg7 = 0, a = 0, b = 0, c = 0, d = 0, flg11 = 0, flg12 = 0; //flg14 = 0;
void readkey4x4(void)
{
	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_SET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_RESET);

	    if (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1) {while (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1); key = 'A', a++;}

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_SET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_RESET);

	    if (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1) {while (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1); key = 'B', b++;}

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_SET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_RESET);

	    if (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1) {while (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1); key = 'C', c++;}

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_SET);

	    if (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1) {while (HAL_GPIO_ReadPin (C4_GPIO_Port, C4_Pin) == 1); key = 'D', d++;}



	    if ((a > 0) || (b > 0) || (c > 0) || (d > 0))
	    {

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_SET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_RESET);

		if (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1) {action1 = 1; while (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1); key = '1';}
		if (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1) {action2 = 1; while (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1); key = '2';}
		if (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1) {action3 = 1; while (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1); key = '3';}

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_SET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_RESET);

		if (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1) {action1 = 1; while (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1); key = '4';}
		if (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1) {action2 = 1; while (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1); key = '5';}
		if (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1) {action3 = 1; while (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1); key = '6';}

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_SET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_RESET);

		if (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1) {action1 = 1; while (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1); key = '7';}
		if (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1) {action2 = 1; while (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1); key = '8';}
		if (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1) {action3 = 1; while (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1); key = '9';}

	    HAL_GPIO_WritePin (R1_GPIO_Port, R1_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R2_GPIO_Port, R2_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R3_GPIO_Port, R3_Pin, GPIO_PIN_RESET);
	    HAL_GPIO_WritePin (R4_GPIO_Port, R4_Pin, GPIO_PIN_SET);

   	    if (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1) {action1 = 1; while (HAL_GPIO_ReadPin (C1_GPIO_Port, C1_Pin) == 1); key = '*';}
		if (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1) {action2 = 1; while (HAL_GPIO_ReadPin (C2_GPIO_Port, C2_Pin) == 1); key = '0';}
		if (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1) {action3 = 1; while (HAL_GPIO_ReadPin (C3_GPIO_Port, C3_Pin) == 1); key = '#';}

	    }

		if((key == 'A') && (a == 1))
		{
			SSD1306_GotoXY(15, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(15, 1);
			display_data_4(setup_A);
			HAL_Delay(200);

			SSD1306_GotoXY(15, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(15, 1);
			display_data_4(setup_A);
			HAL_Delay(200);
		}

		if ((a > 0) && ((action1 == 1)||(action2 == 1)||(action3 == 1)))
		   {
			flg7 = flg7+1;
		   }


		if((key == 'B') && (b == 1))
		{
			SSD1306_GotoXY(78, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(78, 1);
			display_data_4(setup_B);
			HAL_Delay(200);

			SSD1306_GotoXY(78, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(78, 1);
			display_data_4(setup_B);
			HAL_Delay(200);
		}

		if ((b > 0) && ((action1 == 1)||(action2 == 1)||(action3 == 1)))
		   {
			flg11 = flg11+1;
		   }


		if((key == 'C') && (c == 1))
		{
			SSD1306_GotoXY(109, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(109, 1);
			display_data_4(setup_C);
			HAL_Delay(200);

			SSD1306_GotoXY(109, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(109, 1);
			display_data_4(setup_C);
			HAL_Delay(200);
		}

		if ((c > 0) && ((action1 == 1)||(action2 == 1)||(action3 == 1)))
		   {
			flg12 = flg12+1;
		   }

}

char datehour(void)
{
	if(d > 2) d = 1;
	return d;
}

_Bool flg14 = 0, flg15 = 0, flg22 = 0;
uint8_t flg16 = 0, flg17 = 0, flg18 = 0, flg19 = 0, flg20 = 0, flg21 = 0;
char H_unity, H_decimal, M_unity, M_decimal, S_unity, S_decimal, Y_unity, Y_decimal, MO_unity, MO_decimal, D_unity, D_decimal ;

void setdatehour(void)
{
	if (flg14 == 0) SSD1306_Clear(), flg14 = 1, flg15 = 0, dispfix3();

	while(flg16 != 2)
	{
		readkey4x4();
		if (flg16 == 0)
		{
			SSD1306_GotoXY(37, 16);
			SSD1306_Puts("  ", &Font_7x10, 0);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
			SSD1306_GotoXY(37, 16);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
		}
		if ((action1 == 1)||(action2 == 1)||(action3 == 1)) flg16++, action1 = 0, action2 = 0, action3 = 0;
		if (flg16 == 1)
		{
			H_unity = key;
			SSD1306_GotoXY(45, 16);
			display_data_5 (H_unity);
		}
		if (flg16 == 2)
		{

			SSD1306_GotoXY(37, 16);
			display_data_5 (H_unity);

			H_decimal = key;
			SSD1306_GotoXY(45, 16);
			display_data_5 (H_decimal);

			Hour = (((H_unity - '0') * 10) + (H_decimal - '0'));
			if (Hour > 24) Hour = 24;
			SSD1306_GotoXY(37, 16);
			display_data_4 (Hour);

		}

	}

	while(flg17 != 2)
	{
		readkey4x4();
		if (flg17 == 0)
		{
			SSD1306_GotoXY(30, 31);
			SSD1306_Puts("  ", &Font_7x10, 0);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
			SSD1306_GotoXY(30, 31);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
		}
		if ((action1 == 1)||(action2 == 1)||(action3 == 1)) flg17++, action1 = 0, action2 = 0, action3 = 0;
		if (flg17 == 1)
		{
			M_unity = key;
			SSD1306_GotoXY(38, 31);
			display_data_5 (M_unity);
		}
		if (flg17 == 2)
		{

			SSD1306_GotoXY(30, 31);
			display_data_5 (M_unity);

			M_decimal = key;
			SSD1306_GotoXY(38, 31);
			display_data_5 (M_decimal);

			Minute = (((M_unity - '0') * 10) + (M_decimal - '0'));
			if (Minute > 59) Minute = 59;
			SSD1306_GotoXY(30, 31);
			display_data_4 (Minute);

		}

	}

	while(flg18 != 2)
	{
		readkey4x4();
		if (flg18 == 0)
		{
			SSD1306_GotoXY(30, 46);
			SSD1306_Puts("  ", &Font_7x10, 0);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
			SSD1306_GotoXY(30, 46);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
		}
		if ((action1 == 1)||(action2 == 1)||(action3 == 1)) flg18++, action1 = 0, action2 = 0, action3 = 0;
		if (flg18 == 1)
		{
			S_unity = key;
			SSD1306_GotoXY(38, 46);
			display_data_5 (S_unity);
		}
		if (flg18 == 2)
		{

			SSD1306_GotoXY(30, 46);
			display_data_5 (S_unity);

			S_decimal = key;
			SSD1306_GotoXY(38, 46);
			display_data_5 (S_decimal);

			Second = (((S_unity - '0') * 10) + (S_decimal - '0'));
			if (Second > 59) Second = 59;
			SSD1306_GotoXY(30, 46);
			display_data_4 (Second);

		}

	}

	while(flg19 != 2)
	{
		readkey4x4();
		if (flg19 == 0)
		{
			SSD1306_GotoXY(95, 16);
			SSD1306_Puts("  ", &Font_7x10, 0);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
			SSD1306_GotoXY(95, 16);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
		}
		if ((action1 == 1)||(action2 == 1)||(action3 == 1)) flg19++, action1 = 0, action2 = 0, action3 = 0;
		if (flg19 == 1)
		{
			Y_unity = key;
			SSD1306_GotoXY(103, 16);
			display_data_5 (Y_unity);
		}
		if (flg19 == 2)
		{

			SSD1306_GotoXY(95, 16);
			display_data_5 (Y_unity);

			Y_decimal = key;
			SSD1306_GotoXY(103, 16);
			display_data_5 (Y_decimal);

			Year = (((Y_unity - '0') * 10) + (Y_decimal - '0'));
			if (Year > 30) Year = 30;
			SSD1306_GotoXY(95, 16);
			display_data_4 (Year);

		}

	}

	while(flg20 != 2)
	{
		readkey4x4();
		if (flg20 == 0)
		{
			SSD1306_GotoXY(102, 31);
			SSD1306_Puts("  ", &Font_7x10, 0);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
			SSD1306_GotoXY(102, 31);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
		}
		if ((action1 == 1)||(action2 == 1)||(action3 == 1)) flg20++, action1 = 0, action2 = 0, action3 = 0;
		if (flg20 == 1)
		{
			MO_unity = key;
			SSD1306_GotoXY(110, 31);
			display_data_5 (MO_unity);
		}
		if (flg20 == 2)
		{

			SSD1306_GotoXY(102, 31);
			display_data_5 (MO_unity);

			MO_decimal = key;
			SSD1306_GotoXY(110, 31);
			display_data_5 (MO_decimal);

			Month = (((MO_unity - '0') * 10) + (MO_decimal - '0'));
			if (Month > 12) Month = 12;
			SSD1306_GotoXY(102, 31);
			display_data_4 (Month);

		}

	}

	while(flg21 != 2)
	{
		readkey4x4();
		if (flg21 == 0)
		{
			SSD1306_GotoXY(88, 46);
			SSD1306_Puts("  ", &Font_7x10, 0);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
			SSD1306_GotoXY(88, 46);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(250);
		}
		if ((action1 == 1)||(action2 == 1)||(action3 == 1)) flg21++, action1 = 0, action2 = 0, action3 = 0;
		if (flg21 == 1)
		{
			D_unity = key;
			SSD1306_GotoXY(95, 46);
			display_data_5 (D_unity);
		}
		if (flg21 == 2)
		{

			SSD1306_GotoXY(88, 46);
			display_data_5 (D_unity);

			D_decimal = key;
			SSD1306_GotoXY(95, 46);
			display_data_5 (D_decimal);

			Day = (((D_unity - '0') * 10) + (D_decimal - '0'));
			if (Day > 31) Day = 31;
			SSD1306_GotoXY(88, 46);
			display_data_4 (Day);

		}

	}
	if (flg22 == 0) SSD1306_Clear(), dispfix4(), flg22 = 1, setTime();
	dispTime2();

}

void comfirmdatehour(void)
{
	if (flg15 == 0) SSD1306_Clear(), flg15 = 1, flg14 = 0, flg22 = 0, flg16 = 0, flg17 = 0, flg18 = 0, flg19 = 0, flg20 = 0, flg21 = 0;
}

char unitykey = '0', decimalkey = '0';
void setdata(void)
{
	    readkey4x4();
		while(a == 1)
		{
			if(flg7 == 1)
			{
			action1 = 0;
			action2 = 0;
			action3 = 0;
			unitykey = key;
			if((unitykey == '*') || (unitykey == '#')) unitykey = '0';
			SSD1306_GotoXY(15, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			SSD1306_GotoXY(22, 1);
			display_data_5(unitykey);
			HAL_Delay(200);
			SSD1306_GotoXY(22, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(22, 1);
			display_data_5(unitykey);
			}

			if(flg7 == 2)
			{
			action1 = 0;
			action2 = 0;
			action3 = 0;
			decimalkey = key;
			if((decimalkey == '*') || (decimalkey == '#')) decimalkey = '0';
			SSD1306_GotoXY(15, 1);
			display_data_5(unitykey);
			SSD1306_GotoXY(22, 1);
			display_data_5(decimalkey);
			HAL_Delay(200);
			SSD1306_GotoXY(22, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(22, 1);
			display_data_5(decimalkey);
			}
			readkey4x4();
		}
		if(a == 2)
		{
			uint8_t x = unitykey-'0';
			uint8_t y = decimalkey-'0';
			setup_A = (x*10)+y;

			SSD1306_GotoXY(15, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(15, 1);
			display_data_4(setup_A);
			HAL_Delay(200);
			flg7 = 0;
			a = 0;
		}


		while(b == 1)
		{
			if(flg11 == 1)
			{
			action1 = 0;
			action2 = 0;
			action3 = 0;
			unitykey = key;
			if((unitykey == '*') || (unitykey == '#')) unitykey = '0';
			SSD1306_GotoXY(78, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			SSD1306_GotoXY(85, 1);
			display_data_5(unitykey);
			HAL_Delay(200);
			SSD1306_GotoXY(85, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(85, 1);
			display_data_5(unitykey);
			}

			if(flg11 == 2)
			{
			action1 = 0;
			action2 = 0;
			action3 = 0;
			decimalkey = key;
			if((decimalkey == '*') || (decimalkey == '#')) decimalkey = '0';
			SSD1306_GotoXY(78, 1);
			display_data_5(unitykey);
			SSD1306_GotoXY(85, 1);
			display_data_5(decimalkey);
			HAL_Delay(200);
			SSD1306_GotoXY(85, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(85, 1);
			display_data_5(decimalkey);
			}
			readkey4x4();
		}
		if(b == 2)
		{
			uint8_t x = unitykey-'0';
			uint8_t y = decimalkey-'0';

			if (x > 2) x = 2;
			if (x == 2)
			{
				if (y > 4) y = 4;
			}

			setup_B = (x*10)+y;

			SSD1306_GotoXY(78, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(78, 1);
			display_data_4(setup_B);
			HAL_Delay(200);
			flg11 = 0;
			b = 0;
		}

		while(c == 1)
		{
			if(flg12 == 1)
			{
			action1 = 0;
			action2 = 0;
			action3 = 0;
			unitykey = key;
			if((unitykey == '*') || (unitykey == '#')) unitykey = '0';
			SSD1306_GotoXY(109, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			SSD1306_GotoXY(116, 1);
			display_data_5(unitykey);
			HAL_Delay(200);
			SSD1306_GotoXY(116, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(116, 1);
			display_data_5(unitykey);
			}

			if(flg12 == 2)
			{
			action1 = 0;
			action2 = 0;
			action3 = 0;
			decimalkey = key;
			if((decimalkey == '*') || (decimalkey == '#')) decimalkey = '0';
			SSD1306_GotoXY(109, 1);
			display_data_5(unitykey);
			SSD1306_GotoXY(116, 1);
			display_data_5(decimalkey);
			HAL_Delay(200);
			SSD1306_GotoXY(116, 1);
			SSD1306_Puts(" ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(116, 1);
			display_data_5(decimalkey);
			}
			readkey4x4();
		}
		if(c == 2)
		{
			uint8_t x = unitykey-'0';
			uint8_t y = decimalkey-'0';

			if (x > 2) x = 2;
			if (x == 2)
			{
				if (y > 4) y = 4;
			}

			setup_C = (x*10)+y;

			SSD1306_GotoXY(109, 1);
			SSD1306_Puts("  ", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(200);
			SSD1306_GotoXY(109, 1);
			display_data_4(setup_C);
			HAL_Delay(200);
			flg12 = 0;
			c = 0;
		}

}

void serialfunction(void)
{
	if(IsDataAvailable(pc_uart))
	{
		int data = Uart_read(pc_uart);
		Uart_write(data, wifi_uart);
	}

	if(IsDataAvailable(wifi_uart))
	{
		int data = Uart_read(wifi_uart);
		Uart_write(data, pc_uart);
	}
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
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  MX_RTC_Init();
  MX_TIM1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  DWT_Init();
  Ringbuf_init();

  //HAL_ADC_Start_DMA(&hadc1, value, 2);

  //mpr121init();

  if( HAL_RTCEx_BKUPRead(&hrtc, RTC_BKP_DR1) != 0x32F2)
      {
      	 setTime();
      }

  SSD1306_Init();

  //INTRO
  SSD1306_DrawBitmap(0,0,Intro_SUNWHeater, 128, 64, 1);
  SSD1306_UpdateScreen();

  SSD1306_ScrollRight(0,7);  // scroll entire screen
  HAL_Delay(100);  // 2 sec

  SSD1306_ScrollLeft(0,7);  // scroll entire screen
  HAL_Delay(100);  // 2 sec

  SSD1306_Scrolldiagleft(0x00, 0x0f);

  HAL_Delay(100);

  SSD1306_Scrolldiagright(0x00, 0x0f);

  HAL_Delay(100);

  SSD1306_Stopscroll();

  SSD1306_InvertDisplay(1);   // invert the display

  HAL_Delay(500);

  SSD1306_InvertDisplay(0);  // normalize the display

  HAL_Delay(500);

  SSD1306_Clear();

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in freertos.c) */
  MX_FREERTOS_Init(); 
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 9;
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
  /** Enables the Clock Security System 
  */
  HAL_RCCEx_EnableLSECSS();
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM16 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM16) {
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
