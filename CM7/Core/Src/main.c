/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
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
#include "fatfs.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */









//Я тут на какал убирай













#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

SD_HandleTypeDef hsd1;

/* USER CODE BEGIN PV */
/*uint32_t add;
uint8_t dst[512];
uint8_t bmp_buffer[30054];
UINT br = 0; // Счётчик прочитанных байт
UINT bw = 0; // Счётчик записанных байт

uint8_t text_buffer[32] = {0};
UINT bytesRead = 0;
//FATFS fileSystem;
//FIL filetest;
uint8_t filetext[12] = "I Love STM32";
UINT testbyte;
FRESULT result;
*/

//защита
FATFS fileSystem;
FIL file;
FRESULT result;
UINT bytesRead, bytesWritten;
uint8_t bmp_buffer[30054];
char txt_buffer[256];


int laba4;
int laba42;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SDMMC1_SD_Init(void);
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
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
  Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
timeout = 0xFFFF;
while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
if ( timeout < 0 )
{
Error_Handler();
}
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
  if (f_mount(&fileSystem, SDPath, 1) == FR_OK)
    {
	  	f_unlink("R");
        // Считываем файл конфигурации LAB3.txt
        result = f_open(&file, "LAB3.txt", FA_READ);
        if (result == FR_OK)
        {
            memset(txt_buffer, 0, sizeof(txt_buffer));
            f_read(&file, txt_buffer, sizeof(txt_buffer) - 1, &bytesRead);
            f_close(&file);
        }

        // Разбираем строку через запятые (strtok)
        // Строка: "blue.bmp,red.bmp,orange.bmp,R,12,first.bmp,second.bmp,third.bmp"
        char src_files[3][32];
        char dst_files[3][32];
        char color_comp;
        uint8_t color_val;

        // Первые 3 файла
        strcpy(src_files[0], strtok(txt_buffer, ","));
        strcpy(src_files[1], strtok(NULL, ","));
        strcpy(src_files[2], strtok(NULL, ","));

        // Составляющая цвета ('R', 'G' или 'B')
        color_comp = strtok(NULL, ",")[0];

        // Новое значение цвета (12)
        color_val = (uint8_t)atoi(strtok(NULL, ","));

        // Следующие 3 файла (новые имена)
        strcpy(dst_files[0], strtok(NULL, ","));
        strcpy(dst_files[1], strtok(NULL, ","));
        strcpy(dst_files[2], strtok(NULL, ",\r\n "));

        // Определяем смещение нужного цвета: B=0, G=1, R=2
        uint8_t color_offset = 0;
        if (color_comp == 'B' || color_comp == 'b') color_offset = 0;
        else if (color_comp == 'G' || color_comp == 'g') color_offset = 1;
        else if (color_comp == 'R' || color_comp == 'r') color_offset = 2;

        // Обрабатываем каждый из трех BMP-файлов
        for (int i = 0; i < 3; i++)
        {
            result = f_open(&file, src_files[i], FA_READ | FA_WRITE);
            if (result == FR_OK)
            {
                // Считываем весь файл в память
                f_read(&file, bmp_buffer, 30054, &bytesRead);

                // Начиная с 54-го байта перебираем пиксели по 3 байта (B, G, R)
                for (uint32_t p = 54; p < bytesRead; p += 3)
                {
                    bmp_buffer[p + color_offset] = color_val; // Заменяем выбранный цвет
                }

                // Перемещаем указатель в начало файла и перезаписываем его
                f_lseek(&file, 0);
                f_write(&file, bmp_buffer, bytesRead, &bytesWritten);
                f_close(&file);

                // Переименовываем файл
                f_rename(src_files[i], dst_files[i]);
            }
        }
    }

  /*result = f_mount(&fileSystem, SDPath, 1);
  result = f_open(&filetest, "RED.BMP", FA_READ);
  if (result == FR_OK)
  {
      for (uint32_t offset = 0; offset < 30054; offset += 512)
      {
          uint32_t bytesToRead = 512;
          if (offset + bytesToRead > 30054)
          {
              bytesToRead = 30054 - offset;
          }

          f_read(&filetest, &bmp_buffer[offset], bytesToRead, &br);
      }
      f_close(&filetest);

      for (int y = 30; y < 70; y++)
      {
    	  for (int x = 30; x < 70; x++)
    	  {
    		  uint32_t pixel_offset = 54 + (y * 100 + x) * 3;
    		  bmp_buffer[pixel_offset + 0] = 0xFF; // Blue = 255
    		  bmp_buffer[pixel_offset + 1] = 0x00; // Green = 0
    		  bmp_buffer[pixel_offset + 2] = 0x00; // Red = 0
    	  }
      }

      result = f_open(&filetest, "RED2.BMP", FA_WRITE | FA_CREATE_ALWAYS);
      if (result == FR_OK)
      {
    	  for (uint32_t offset = 0; offset < 30054; offset += 512)
    	  {
    		  uint32_t bytesToWrite = 512;
    		  if (offset + bytesToWrite > 30054)
    		  {
    			  bytesToWrite = 30054 - offset;
    		  }
    		  result = f_write(&filetest, &bmp_buffer[offset], bytesToWrite, &bw);
    	  }
    	  result = f_close(&filetest);
      }
  }*/

//HAL_SD_ReadBlocks(&hsd1, dst, add, 1, 1000);//0x0bbe + 0x3a21 + 0x3a21

//HAL_SD_WriteBlocks(&hsd1, dst, add, 1, 1000);
  /* USER CODE END 2 */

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

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);
  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 10;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd1.Init.ClockDiv = 10;
  if (HAL_SD_Init(&hsd1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
