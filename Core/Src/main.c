/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "usb_host.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "my_UART.h"
#include "my_SPI.h"
#include "my_I2C.h"
#include <string.h>
#include "arm_math.h"
#include "arm_const_structs.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

arm_rfft_fast_instance_f32 fft_Handler;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;

I2S_HandleTypeDef hi2s3;

QSPI_HandleTypeDef hqspi;

SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart2;

SRAM_HandleTypeDef hsram1;

osThreadId LEDHandle;
osThreadId SensorHandle;
osThreadId CommunicationHandle;
osMessageQId LEDQueueHandle;
osMessageQId SensorQueueHandle;
osMutexId UARTMutexHandle;
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_FSMC_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_I2S3_Init(void);
static void MX_QUADSPI_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_SPI1_Init(void);
void StartLEDTask(void const * argument);
void StartSensorTask(void const * argument);
void StartCommunicationTask(void const * argument);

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
  MX_FSMC_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_I2S3_Init();
  MX_QUADSPI_Init();
  MX_USART2_UART_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Create the mutex(es) */
  /* definition and creation of UARTMutex */
  osMutexDef(UARTMutex);
  UARTMutexHandle = osMutexCreate(osMutex(UARTMutex));

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* definition and creation of LEDQueue */
  osMessageQDef(LEDQueue, 16, uint16_t);
  LEDQueueHandle = osMessageCreate(osMessageQ(LEDQueue), NULL);

  /* definition and creation of SensorQueue */
  osMessageQDef(SensorQueue, 16, uint16_t);
  SensorQueueHandle = osMessageCreate(osMessageQ(SensorQueue), NULL);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of LED */
  osThreadDef(LED, StartLEDTask, osPriorityNormal, 0, 128);
  LEDHandle = osThreadCreate(osThread(LED), NULL);

  /* definition and creation of Sensor */
  osThreadDef(Sensor, StartSensorTask, osPriorityNormal, 0, 2048);
  SensorHandle = osThreadCreate(osThread(Sensor), NULL);

  /* definition and creation of Communication */
  osThreadDef(Communication, StartCommunicationTask, osPriorityNormal, 0, 128);
  CommunicationHandle = osThreadCreate(osThread(Communication), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  osKernelStart();
  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1){
	  //switch_UART_LED();

	// show_Temp_deg_on_call();


  }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSI, RCC_MCODIV_1);
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief I2S3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2S3_Init(void)
{

  /* USER CODE BEGIN I2S3_Init 0 */

  /* USER CODE END I2S3_Init 0 */

  /* USER CODE BEGIN I2S3_Init 1 */

  /* USER CODE END I2S3_Init 1 */
  hi2s3.Instance = SPI3;
  hi2s3.Init.Mode = I2S_MODE_MASTER_TX;
  hi2s3.Init.Standard = I2S_STANDARD_PHILIPS;
  hi2s3.Init.DataFormat = I2S_DATAFORMAT_16B;
  hi2s3.Init.MCLKOutput = I2S_MCLKOUTPUT_ENABLE;
  hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_32K;
  hi2s3.Init.CPOL = I2S_CPOL_LOW;
  hi2s3.Init.ClockSource = I2S_CLOCK_PLL;
  hi2s3.Init.FullDuplexMode = I2S_FULLDUPLEXMODE_ENABLE;
  if (HAL_I2S_Init(&hi2s3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2S3_Init 2 */

  /* USER CODE END I2S3_Init 2 */

}

/**
  * @brief QUADSPI Initialization Function
  * @param None
  * @retval None
  */
static void MX_QUADSPI_Init(void)
{

  /* USER CODE BEGIN QUADSPI_Init 0 */

  /* USER CODE END QUADSPI_Init 0 */

  /* USER CODE BEGIN QUADSPI_Init 1 */

  /* USER CODE END QUADSPI_Init 1 */
  /* QUADSPI parameter configuration*/
  hqspi.Instance = QUADSPI;
  hqspi.Init.ClockPrescaler = 0;
  hqspi.Init.FifoThreshold = 4;
  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_HALFCYCLE;
  hqspi.Init.FlashSize = 24;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_5_CYCLE;
  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;
  hqspi.Init.FlashID = QSPI_FLASH_ID_1;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_DISABLE;
  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN QUADSPI_Init 2 */

  /* USER CODE END QUADSPI_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_128;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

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
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED3_Pin|LED4_Pin|LED1_Pin|LED2_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, LCD_BLCTRL_Pin|EXT_RESET_Pin|CTP_RST_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(USB_OTGFS_PPWR_EN_GPIO_Port, USB_OTGFS_PPWR_EN_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SW_CS1_SPI_GPIO_Port, SW_CS1_SPI_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : LED3_Pin LED4_Pin LED1_Pin LED2_Pin */
  GPIO_InitStruct.Pin = LED3_Pin|LED4_Pin|LED1_Pin|LED2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : DFSDM_DATIN3_Pin */
  GPIO_InitStruct.Pin = DFSDM_DATIN3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF8_DFSDM1;
  HAL_GPIO_Init(DFSDM_DATIN3_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LCD_BLCTRL_Pin EXT_RESET_Pin CTP_RST_Pin */
  GPIO_InitStruct.Pin = LCD_BLCTRL_Pin|EXT_RESET_Pin|CTP_RST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pin : DFSDM_CKOUT_Pin */
  GPIO_InitStruct.Pin = DFSDM_CKOUT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF8_DFSDM1;
  HAL_GPIO_Init(DFSDM_CKOUT_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : JOY_SEL_Pin */
  GPIO_InitStruct.Pin = JOY_SEL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(JOY_SEL_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : DFSDM_DATIN0_Pin */
  GPIO_InitStruct.Pin = DFSDM_DATIN0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF8_DFSDM1;
  HAL_GPIO_Init(DFSDM_DATIN0_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : JOY_RIGHT_Pin JOY_LEFT_Pin */
  GPIO_InitStruct.Pin = JOY_RIGHT_Pin|JOY_LEFT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pins : JOY_UP_Pin JOY_DOWN_Pin LCD_TE_Pin USB_OTGFS_OVRCR_Pin */
  GPIO_InitStruct.Pin = JOY_UP_Pin|JOY_DOWN_Pin|LCD_TE_Pin|USB_OTGFS_OVRCR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pin : M2_CKIN_Pin */
  GPIO_InitStruct.Pin = M2_CKIN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
  HAL_GPIO_Init(M2_CKIN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_RESET_Pin */
  GPIO_InitStruct.Pin = LCD_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : CODEC_INT_Pin CTP_INT_Pin */
  GPIO_InitStruct.Pin = CODEC_INT_Pin|CTP_INT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pin : USB_OTGFS_PPWR_EN_Pin */
  GPIO_InitStruct.Pin = USB_OTGFS_PPWR_EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(USB_OTGFS_PPWR_EN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : uSD_D0_Pin uSD_D1_Pin uSD_D2_Pin uSD_D3_Pin
                           uSD_CLK_Pin */
  GPIO_InitStruct.Pin = uSD_D0_Pin|uSD_D1_Pin|uSD_D2_Pin|uSD_D3_Pin
                          |uSD_CLK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF12_SDIO;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : M2_CKINA8_Pin */
  GPIO_InitStruct.Pin = M2_CKINA8_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF0_MCO;
  HAL_GPIO_Init(M2_CKINA8_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : uSD_CMD_Pin */
  GPIO_InitStruct.Pin = uSD_CMD_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF12_SDIO;
  HAL_GPIO_Init(uSD_CMD_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : uSD_DETECT_Pin */
  GPIO_InitStruct.Pin = uSD_DETECT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(uSD_DETECT_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : SW_CS1_SPI_Pin */
  GPIO_InitStruct.Pin = SW_CS1_SPI_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(SW_CS1_SPI_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* FSMC initialization function */
static void MX_FSMC_Init(void)
{

  /* USER CODE BEGIN FSMC_Init 0 */

  /* USER CODE END FSMC_Init 0 */

  FSMC_NORSRAM_TimingTypeDef Timing = {0};

  /* USER CODE BEGIN FSMC_Init 1 */

  /* USER CODE END FSMC_Init 1 */

  /** Perform the SRAM1 memory initialization sequence
  */
  hsram1.Instance = FSMC_NORSRAM_DEVICE;
  hsram1.Extended = FSMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram1.Init */
  hsram1.Init.NSBank = FSMC_NORSRAM_BANK1;
  hsram1.Init.DataAddressMux = FSMC_DATA_ADDRESS_MUX_DISABLE;
  hsram1.Init.MemoryType = FSMC_MEMORY_TYPE_SRAM;
  hsram1.Init.MemoryDataWidth = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram1.Init.BurstAccessMode = FSMC_BURST_ACCESS_MODE_DISABLE;
  hsram1.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram1.Init.WaitSignalActive = FSMC_WAIT_TIMING_BEFORE_WS;
  hsram1.Init.WriteOperation = FSMC_WRITE_OPERATION_ENABLE;
  hsram1.Init.WaitSignal = FSMC_WAIT_SIGNAL_DISABLE;
  hsram1.Init.ExtendedMode = FSMC_EXTENDED_MODE_DISABLE;
  hsram1.Init.AsynchronousWait = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram1.Init.WriteBurst = FSMC_WRITE_BURST_DISABLE;
  hsram1.Init.ContinuousClock = FSMC_CONTINUOUS_CLOCK_SYNC_ONLY;
  hsram1.Init.WriteFifo = FSMC_WRITE_FIFO_ENABLE;
  hsram1.Init.PageSize = FSMC_PAGE_SIZE_NONE;
  /* Timing */
  Timing.AddressSetupTime = 15;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 255;
  Timing.BusTurnAroundDuration = 15;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FSMC_ACCESS_MODE_A;
  /* ExtTiming */

  if (HAL_SRAM_Init(&hsram1, &Timing, NULL) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FSMC_Init 2 */

  /* USER CODE END FSMC_Init 2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartLEDTask */
/**
  * @brief  Function implementing the LED thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartLEDTask */
void StartLEDTask(void const * argument)
{
  /* init code for USB_HOST */
  MX_USB_HOST_Init();
  /* USER CODE BEGIN 5 */
  int QueueValue;
  /* Infinite loop */
  for(;;)
  {
	  if(xQueueReceive(LEDQueueHandle, (void*)&QueueValue, QUEUE_TIMEOUT_MS) == pdTRUE){
	  		  QueueValue &=~(0b1000000000000000000000000000);
	  		  /*
	  		   * switch LED's
	  		   * QueueValue:
	  		   * 1 --> LED 1 ein
	  		   * 2 --> LED 2 ein
	  		   * 3 --> LED 3 ein
	  		   * 4 --> LED 4 ein
	  		   * 5 --> LED 1 aus
	  		   * 6 --> LED 2 aus
	  		   * 7 --> LED 3 aus
	  		   * 8 --> LED 4 aus
	  		   */
	  		  switch(QueueValue){
				case 1:
					HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
					break;
				case 2:
					HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
					break;
				case 3:
					HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET);
					break;
				case 4:
					HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_RESET);
					break;
				case 5:
					HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
					break;
				case 6:
					HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
					break;
				case 7:
					HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET);
					break;
				case 8:
					HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_SET);
					break;
				default:
					break;
	  		  }
	  }
    osDelay(1);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_StartSensorTask */
/**
* @brief Function implementing the Sensor thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartSensorTask */
void StartSensorTask(void const * argument)
{
  /* USER CODE BEGIN StartSensorTask */
	int QueueValue;
	float Temp_deg;

	char tx_buffer[TX_BUFFER_SIZE];

	float32_t Acc_x[NUMBOFSAMPLES]={0, 3, 6, 9, 12, 15, 18, 21, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58, 61, 64, 67, 70, 73, 76, 78, 81, 84, 87, 90, 93, 96, 98, 101, 104, 107, 110, 112, 115, 118, 121, 123, 126, 129, 131, 134, 136, 139, 141, 144, 146, 149, 151, 154, 156, 159, 161, 163, 166, 168, 170, 172, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 204, 206, 208, 210, 211, 213, 214, 216, 218, 219, 220, 222, 223, 225, 226, 227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 243, 244, 245, 245, 246, 246, 247, 247, 248, 248, 248, 249, 249, 249, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 248, 248, 248, 247, 247, 246, 246, 245, 245, 244, 243, 243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232, 231, 230, 229, 227, 226, 225, 223, 222, 220, 219, 218, 216, 214, 213, 211, 210, 208, 206, 204, 203, 201, 199, 197, 195, 193, 191, 189, 187, 185, 183, 181, 179, 177, 175, 172, 170, 168, 166, 163, 161, 159, 156, 154, 151, 149, 146, 144, 141, 139, 136, 134, 131, 129, 126, 123, 121, 118, 115, 112, 110, 107, 104, 101, 98, 96, 93, 90, 87, 84, 81, 78, 76, 73, 70, 67, 64, 61, 58, 55, 52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 21, 18, 15, 12, 9, 6, 3, 0, -3, -6, -9, -12, -15, -18, -21, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -78, -81, -84, -87, -90, -93, -96, -98, -101, -104, -107, -110, -112, -115, -118, -121, -123, -126, -129, -131, -134, -136, -139, -141, -144, -146, -149, -151, -154, -156, -159, -161, -163, -166, -168, -170, -172, -175, -177, -179, -181, -183, -185, -187, -189, -191, -193, -195, -197, -199, -201, -203, -204, -206, -208, -210, -211, -213, -214, -216, -218, -219, -220, -222, -223, -225, -226, -227, -229, -230, -231, -232, -233, -234, -235, -236, -237, -238, -239, -240, -241, -242, -243, -243, -244, -245, -245, -246, -246, -247, -247, -248, -248, -248, -249, -249, -249, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -249, -249, -249, -248, -248, -248, -247, -247, -246, -246, -245, -245, -244, -243, -243, -242, -241, -240, -239, -238, -237, -236, -235, -234, -233, -232, -231, -230, -229, -227, -226, -225, -223, -222, -220, -219, -218, -216, -214, -213, -211, -210, -208, -206, -204, -203, -201, -199, -197, -195, -193, -191, -189, -187, -185, -183, -181, -179, -177, -175, -172, -170, -168, -166, -163, -161, -159, -156, -154, -151, -149, -146, -144, -141, -139, -136, -134, -131, -129, -126, -123, -121, -118, -115, -112, -110, -107, -104, -101, -98, -96, -93, -90, -87, -84, -81, -78, -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -21, -18, -15, -12, -9, -6, -3, 0, 3, 6, 9, 12, 15, 18, 21, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58, 61, 64, 67, 70, 73, 76, 78, 81, 84, 87, 90, 93, 96, 98, 101, 104, 107, 110, 112, 115, 118, 121, 123, 126, 129, 131, 134, 136, 139, 141, 144, 146, 149, 151, 154, 156, 159, 161, 163, 166, 168, 170, 172, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 204, 206, 208, 210, 211, 213, 214, 216, 218, 219, 220, 222, 223, 225, 226, 227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 243, 244, 245, 245, 246, 246, 247, 247, 248, 248, 248, 249, 249, 249, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 248, 248, 248, 247, 247, 246, 246, 245, 245, 244, 243, 243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232, 231, 230, 229, 227, 226, 225, 223, 222, 220, 219, 218, 216, 214, 213, 211, 210, 208, 206, 204, 203, 201, 199, 197, 195, 193, 191, 189, 187, 185, 183, 181, 179, 177, 175, 172, 170, 168, 166, 163, 161, 159, 156, 154, 151, 149, 146, 144, 141, 139, 136, 134, 131, 129, 126, 123, 121, 118, 115, 112, 110, 107, 104, 101, 98, 96, 93, 90, 87, 84, 81, 78, 76, 73, 70, 67, 64, 61, 58, 55, 52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 21, 18, 15, 12, 9, 6, 3, 0, -3, -6, -9, -12, -15, -18, -21, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -78, -81, -84, -87, -90, -93, -96, -98, -101, -104, -107, -110, -112, -115, -118, -121, -123, -126, -129, -131, -134, -136, -139, -141, -144, -146, -149, -151, -154, -156, -159, -161, -163, -166, -168, -170, -172, -175, -177, -179, -181, -183, -185, -187, -189, -191, -193, -195, -197, -199, -201, -203, -204, -206, -208, -210, -211, -213, -214, -216, -218, -219, -220, -222, -223, -225, -226, -227, -229, -230, -231, -232, -233, -234, -235, -236, -237, -238, -239, -240, -241, -242, -243, -243, -244, -245, -245, -246, -246, -247, -247, -248, -248, -248, -249, -249, -249, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -249, -249, -249, -248, -248, -248, -247, -247, -246, -246, -245, -245, -244, -243, -243, -242, -241, -240, -239, -238, -237, -236, -235, -234, -233, -232, -231, -230, -229, -227, -226, -225, -223, -222, -220, -219, -218, -216, -214, -213, -211, -210, -208, -206, -204, -203, -201, -199, -197, -195, -193, -191, -189, -187, -185, -183, -181, -179, -177, -175, -172, -170, -168, -166, -163, -161, -159, -156, -154, -151, -149, -146, -144, -141, -139, -136, -134, -131, -129, -126, -123, -121, -118, -115, -112, -110, -107, -104, -101, -98, -96, -93, -90, -87, -84, -81, -78, -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -21, -18, -15, -12, -9, -6, -3, 0, 3, 6, 9, 12, 15, 18, 21, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58, 61, 64, 67, 70, 73, 76, 78, 81, 84, 87, 90, 93, 96, 98, 101, 104, 107, 110, 112, 115, 118, 121, 123, 126, 129, 131, 134, 136, 139, 141, 144, 146, 149, 151, 154, 156, 159, 161, 163, 166, 168, 170, 172, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 204, 206, 208, 210, 211, 213, 214, 216, 218, 219, 220, 222, 223, 225, 226, 227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 243, 244, 245, 245, 246, 246, 247, 247, 248, 248, 248, 249, 249, 249, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 248, 248, 248, 247, 247, 246, 246, 245, 245, 244, 243, 243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232, 231, 230, 229, 227, 226, 225, 223, 222, 220, 219, 218, 216, 214, 213, 211, 210, 208, 206, 204, 203, 201, 199, 197, 195, 193, 191, 189, 187, 185, 183, 181, 179, 177, 175, 172, 170, 168, 166, 163, 161, 159, 156, 154, 151, 149, 146, 144, 141, 139, 136, 134, 131, 129, 126, 123, 121, 118, 115, 112, 110, 107, 104, 101, 98, 96, 93, 90, 87, 84, 81, 78, 76, 73, 70, 67, 64, 61, 58, 55, 52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 21, 18, 15, 12, 9, 6, 3, 0, -3, -6, -9, -12, -15, -18, -21, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -78, -81, -84, -87, -90, -93, -96, -98, -101, -104, -107, -110, -112, -115, -118, -121, -123, -126, -129, -131, -134, -136, -139, -141, -144, -146, -149, -151, -154, -156, -159, -161, -163, -166, -168, -170, -172, -175, -177, -179, -181, -183, -185, -187, -189, -191, -193, -195, -197, -199, -201, -203, -204, -206, -208, -210, -211, -213, -214, -216, -218, -219, -220, -222, -223, -225, -226, -227, -229, -230, -231, -232, -233, -234, -235, -236, -237, -238, -239, -240, -241, -242, -243, -243, -244, -245, -245, -246, -246, -247, -247, -248, -248, -248, -249, -249, -249, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -249, -249, -249, -248, -248, -248, -247, -247, -246, -246, -245, -245, -244, -243, -243, -242, -241, -240, -239, -238, -237, -236, -235, -234, -233, -232, -231, -230, -229, -227, -226, -225, -223, -222, -220, -219, -218, -216, -214, -213, -211, -210, -208, -206, -204, -203, -201, -199, -197, -195, -193, -191, -189, -187, -185, -183, -181, -179, -177, -175, -172, -170, -168, -166, -163, -161, -159, -156, -154, -151, -149, -146, -144, -141, -139, -136, -134, -131, -129, -126, -123, -121, -118, -115, -112, -110, -107, -104, -101, -98, -96, -93, -90, -87, -84, -81, -78, -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -21, -18, -15, -12, -9, -6, -3, 0, 3, 6, 9, 12, 15, 18, 21, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58, 61, 64, 67, 70, 73, 76, 78, 81, 84, 87, 90, 93, 96, 98, 101, 104, 107, 110, 112, 115, 118, 121, 123, 126, 129, 131, 134, 136, 139, 141, 144, 146, 149, 151, 154, 156, 159, 161, 163, 166, 168, 170, 172, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 204, 206, 208, 210, 211, 213, 214, 216, 218, 219, 220, 222, 223, 225, 226, 227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 243, 244, 245, 245, 246, 246, 247, 247, 248, 248, 248, 249, 249, 249, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 248, 248, 248, 247, 247, 246, 246, 245, 245, 244, 243, 243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232, 231, 230, 229, 227, 226, 225, 223, 222, 220, 219, 218, 216, 214, 213, 211, 210, 208, 206, 204, 203, 201, 199, 197, 195, 193, 191, 189, 187, 185, 183, 181, 179, 177, 175, 172, 170, 168, 166, 163, 161, 159, 156, 154, 151, 149, 146, 144, 141, 139, 136, 134, 131, 129, 126, 123, 121, 118, 115, 112, 110, 107, 104, 101, 98, 96, 93, 90, 87, 84, 81, 78, 76, 73, 70, 67, 64, 61, 58, 55, 52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 21, 18, 15, 12, 9, 6, 3, 0, -3, -6, -9, -12, -15, -18, -21, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -78, -81, -84, -87, -90, -93, -96, -98, -101, -104, -107, -110, -112, -115, -118, -121, -123, -126, -129, -131, -134, -136, -139, -141, -144, -146, -149, -151, -154, -156, -159, -161, -163, -166, -168, -170, -172, -175, -177, -179, -181, -183, -185, -187, -189, -191, -193, -195, -197, -199, -201, -203, -204, -206, -208, -210, -211, -213, -214, -216, -218, -219, -220, -222, -223, -225, -226, -227, -229, -230, -231, -232, -233, -234, -235, -236, -237, -238, -239, -240, -241, -242, -243, -243, -244, -245, -245, -246, -246, -247, -247, -248, -248, -248, -249, -249, -249, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -249, -249, -249, -248, -248, -248, -247, -247, -246, -246, -245, -245, -244, -243, -243, -242, -241, -240, -239, -238, -237, -236, -235, -234, -233, -232, -231, -230, -229, -227, -226, -225, -223, -222, -220, -219, -218, -216, -214, -213, -211, -210, -208, -206, -204, -203, -201, -199, -197, -195, -193, -191, -189, -187, -185, -183, -181, -179, -177, -175, -172, -170, -168, -166, -163, -161, -159, -156, -154, -151, -149, -146, -144, -141, -139, -136, -134, -131, -129, -126, -123, -121, -118, -115, -112, -110, -107, -104, -101, -98, -96, -93, -90, -87, -84, -81, -78, -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -21, -18, -15, -12, -9, -6, -3, 0, 3, 6, 9, 12, 15, 18, 21, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58, 61, 64, 67, 70, 73, 76, 78, 81, 84, 87, 90, 93, 96, 98, 101, 104, 107, 110, 112, 115, 118, 121, 123, 126, 129, 131, 134, 136, 139, 141, 144, 146, 149, 151, 154, 156, 159, 161, 163, 166, 168, 170, 172, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 204, 206, 208, 210, 211, 213, 214, 216, 218, 219, 220, 222, 223, 225, 226, 227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 243, 244, 245, 245, 246, 246, 247, 247, 248, 248, 248, 249, 249, 249, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 248, 248, 248, 247, 247, 246, 246, 245, 245, 244, 243, 243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232, 231, 230, 229, 227, 226, 225, 223, 222, 220, 219, 218, 216, 214, 213, 211, 210, 208, 206, 204, 203, 201, 199, 197, 195, 193, 191, 189, 187, 185, 183, 181, 179, 177, 175, 172, 170, 168, 166, 163, 161, 159, 156, 154, 151, 149, 146, 144, 141, 139, 136, 134, 131, 129, 126, 123, 121, 118, 115, 112, 110, 107, 104, 101, 98, 96, 93, 90, 87, 84, 81, 78, 76, 73, 70, 67, 64, 61, 58, 55, 52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 21, 18, 15, 12, 9, 6, 3, 0, -3, -6, -9, -12, -15, -18, -21, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -78, -81, -84, -87, -90, -93, -96, -98, -101, -104, -107, -110, -112, -115, -118, -121, -123, -126, -129, -131, -134, -136, -139, -141, -144, -146, -149, -151, -154, -156, -159, -161, -163, -166, -168, -170, -172, -175, -177, -179, -181, -183, -185, -187, -189, -191, -193, -195, -197, -199, -201, -203, -204, -206, -208, -210, -211, -213, -214, -216, -218, -219, -220, -222, -223, -225, -226, -227, -229, -230, -231, -232, -233, -234, -235, -236, -237, -238, -239, -240, -241, -242, -243, -243, -244, -245, -245, -246, -246, -247, -247, -248, -248, -248, -249, -249, -249, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -249, -249, -249, -248, -248, -248, -247, -247, -246, -246, -245, -245, -244, -243, -243, -242, -241, -240, -239, -238, -237, -236, -235, -234, -233, -232, -231, -230, -229, -227, -226, -225, -223, -222, -220, -219, -218, -216, -214, -213, -211, -210, -208, -206, -204, -203, -201, -199, -197, -195, -193, -191, -189, -187, -185, -183, -181, -179, -177, -175, -172, -170, -168, -166, -163, -161, -159, -156, -154, -151, -149, -146, -144, -141, -139, -136, -134, -131, -129, -126, -123, -121, -118, -115, -112, -110, -107, -104, -101, -98, -96, -93, -90, -87, -84, -81, -78, -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -21, -18, -15, -12, -9, -6, -3, 0, 3, 6, 9, 12, 15, 18, 21, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58, 61, 64, 67, 70, 73, 76, 78, 81, 84, 87, 90, 93, 96, 98, 101, 104, 107, 110, 112, 115, 118, 121, 123, 126, 129, 131, 134, 136, 139, 141, 144, 146, 149, 151, 154, 156, 159, 161, 163, 166, 168, 170, 172, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 204, 206, 208, 210, 211, 213, 214, 216, 218, 219, 220, 222, 223, 225, 226, 227, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 243, 244, 245, 245, 246, 246, 247, 247, 248, 248, 248, 249, 249, 249, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 249, 249, 249, 248, 248, 248, 247, 247, 246, 246, 245, 245, 244, 243, 243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232, 231, 230, 229, 227, 226, 225, 223, 222, 220, 219, 218, 216, 214, 213, 211, 210, 208, 206, 204, 203, 201, 199, 197, 195, 193, 191, 189, 187, 185, 183, 181, 179, 177, 175, 172, 170, 168, 166, 163, 161, 159, 156, 154, 151, 149, 146, 144, 141, 139, 136, 134, 131, 129, 126, 123, 121, 118, 115, 112, 110, 107, 104, 101, 98, 96, 93, 90, 87, 84, 81, 78, 76, 73, 70, 67, 64, 61, 58, 55, 52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 21, 18, 15, 12, 9, 6, 3, 0, -3, -6, -9, -12, -15, -18, -21, -25, -28, -31, -34, -37, -40, -43, -46, -49, -52, -55, -58, -61, -64, -67, -70, -73, -76, -78, -81, -84, -87, -90, -93, -96, -98, -101, -104, -107, -110, -112, -115, -118, -121, -123, -126, -129, -131, -134, -136, -139, -141, -144, -146, -149, -151, -154, -156, -159, -161, -163, -166, -168, -170, -172, -175, -177, -179, -181, -183, -185, -187, -189, -191, -193, -195, -197, -199, -201, -203, -204, -206, -208, -210, -211, -213, -214, -216, -218, -219, -220, -222, -223, -225, -226, -227, -229, -230, -231, -232, -233, -234, -235, -236, -237, -238, -239, -240, -241, -242, -243, -243, -244, -245, -245, -246, -246, -247, -247, -248, -248, -248, -249, -249, -249, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -250, -249, -249, -249, -248, -248, -248, -247, -247, -246, -246, -245, -245, -244, -243, -243, -242, -241, -240, -239, -238, -237, -236, -235, -234, -233, -232, -231, -230, -229, -227, -226, -225, -223, -222, -220, -219, -218, -216, -214, -213, -211, -210, -208, -206, -204, -203, -201, -199, -197, -195, -193, -191, -189, -187, -185, -183, -181, -179, -177, -175, -172, -170, -168, -166, -163, -161, -159, -156, -154, -151, -149, -146, -144, -141, -139, -136, -134, -131, -129, -126, -123, -121, -118, -115, -112, -110, -107, -104, -101, -98, -96, -93, -90, -87, -84, -81, -78, -76, -73, -70, -67, -64, -61, -58, -55, -52, -49, -46, -43, -40, -37, -34, -31, -28, -25, -21, -18, -15, -12, -9, -6, -3};
	//long Acc_y[NUMBOFSAMPLES];
	//long Acc_z[NUMBOFSAMPLES];

	float32_t Acc[NUMBOFSAMPLES];

	TickType_t xLastWakeTime;
	const TickType_t xFrequency = pdMS_TO_TICKS(SAMPLETIME_MS);

	arm_rfft_fast_init_f32(&fft_Handler, NUMBOFSAMPLES);


#ifdef I2C_MODE
	if(INI_MPU9250A_Accelerometer()){
		 xSemaphoreTake(UARTMutexHandle, portMAX_DELAY);
		 strcpy(tx_buffer, "Acc Ini OK \n");
		 HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
		 xSemaphoreGive(UARTMutexHandle);
	}
	else{
		 xSemaphoreTake(UARTMutexHandle, portMAX_DELAY);
		 strcpy(tx_buffer, "Acc Ini failed \n");
		 HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
		 xSemaphoreGive(UARTMutexHandle);
	}
#endif


  /* Infinite loop */
  for(;;)
  {
	  if(xQueueReceive(SensorQueueHandle, (void*)&QueueValue, QUEUE_TIMEOUT_MS) == pdTRUE){
		  QueueValue &=~ (0b11111111111111110000000000000000);
		  if(QueueValue == 1){

#ifdef SPI_MODE
			  Temp_deg = SPI_get_Temp_deg();
#endif

#ifdef I2C_MODE
			  Temp_deg = I2C_get_Temp_deg();

			  /*
			  if(write_register_I2C(MPU9250A_ADRESS, ACCEL_CONFIG, ACC_CONFIG_8G)){
				  strcpy(tx_buffer, "write register failed");
			  }
			  else{
				  strcpy(tx_buffer, "write register ok");
			  }
			  */
#endif
			  xSemaphoreTake(UARTMutexHandle, portMAX_DELAY);
			  show_Temp_deg_on_call(Temp_deg);
			  //HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, strlen(tx_buffer), UART_TX_TIMEOUT_MS);
			  xSemaphoreGive(UARTMutexHandle);
			  QueueValue = 0;
		  }

//Begin Frequenz
		  else if(QueueValue == 2){


			  /*
			  xLastWakeTime = xTaskGetTickCount();
			  for(int i = 0; i < NUMBOFSAMPLES; i++){
				  Acc_x[i] = I2C_get_Accel('X');
				  //Acc_y[i] = I2C_get_Accel('Y');
				  //Acc_z[i] = I2C_get_Accel('Z');
				  vTaskDelayUntil(&xLastWakeTime, xFrequency);
			  }
			  */

			  /*
			  for(int i = 0; i < NUMBOFSAMPLES; i++){
				  //Acc[i*2] = sqrt((Acc_x[i]*Acc_x[i])+(Acc_y[i]*Acc_y[i])+(Acc_z[i]*Acc_z[i]));
				  Acc[i*2] = Acc_x[i];
				  Acc[i*2+1] = 0;
			  }
			  */


			  float peakVal = 0.0f;
			  float peakHz = 0.0f;

			  uint16_t frequIndex = 0;

			  arm_rfft_fast_f32(&fft_Handler, Acc_x, Acc, 0);

			  for(int i = 0; i < NUMBOFSAMPLES; i += 2){
				  float curVal = sqrtf(Acc[i]*Acc[i] + Acc[i+1]*Acc[i+1]);
				  if (curVal > peakVal){
					  peakVal = curVal;
					  peakHz = (frequIndex * (1000/SAMPLETIME_MS)/((float) NUMBOFSAMPLES));
				  }
				  frequIndex++;
			  }
			  int testvar = 0;
		  }
	  }
    osDelay(1);
  }
  /* USER CODE END StartSensorTask */
}

/* USER CODE BEGIN Header_StartCommunicationTask */
/**
* @brief Function implementing the Communication thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartCommunicationTask */
void StartCommunicationTask(void const * argument)
{
  /* USER CODE BEGIN StartCommunicationTask */

	uint16_t QueueValue = 0;
	char Character[RX_BUFFER_SIZE];
	char rx_buffer[MAX_MESSAGE_LENGTH];
	uint8_t UART_counter = 0;
	uint8_t string_end = 0;

	//memset(rx_buffer, '0', MAX_MESSAGE_LENGTH);

  /* Infinite loop */
  for(;;)
  {
	  xSemaphoreTake(UARTMutexHandle, portMAX_DELAY);
	  while(HAL_UART_Receive(&huart2,(uint8_t *) Character, RX_BUFFER_SIZE, UART_TIMEOUT_MS) != HAL_TIMEOUT && string_end == 0){
		  if(Character[0] == 'A' || rx_buffer[0] == 'A'){
			  rx_buffer[UART_counter] = Character[0];
			  if(rx_buffer[UART_counter] == '\0'){
				  xSemaphoreGive(UARTMutexHandle);
				  string_end = 1;
				  UART_counter = 0;
			  }
			  else{
			  UART_counter++;
			  }
		  }
	  }
	  xSemaphoreGive(UARTMutexHandle);

	  if(string_end == 1){
		  if(strstr(rx_buffer, GET_TEMP_COMMAND) != NULL){
			  QueueValue = 1;
			  xQueueSend(SensorQueueHandle, (void*) &QueueValue, 0);
		  }
		  else if(strstr(rx_buffer, GETFREQU) != NULL){
			  QueueValue = 2;
			  xQueueSend(SensorQueueHandle, (void*) &QueueValue, 0);
		  }
		  /*
		   * switch LED's
		   * QueueValue:
		   * 1 --> LED 1 ein
		   * 2 --> LED 2 ein
		   * 3 --> LED 3 ein
		   * 4 --> LED 4 ein
		   * 5 --> LED 1 aus
		   * 6 --> LED 2 aus
		   * 7 --> LED 3 aus
		   * 8 --> LED 4 aus
		   */
		  if(strstr(rx_buffer, SWITCH_LED_COMMAND) != NULL){
			  if(strstr(rx_buffer, "ein") != NULL){
				  switch(rx_buffer[6]){
				  case '1':
					  QueueValue = 1;
					  break;
				  case '2':
					  QueueValue = 2;
					  break;
				  case '3':
					  QueueValue = 3;
					  break;
				  case '4':
					  QueueValue = 4;
				  default:
					  break;
				  }
			  }
			  if(strstr(rx_buffer, "aus") != NULL){
				  switch(rx_buffer[6]){
				  case '1':
					  QueueValue = 5;
					  break;
				  case '2':
					  QueueValue = 6;
					  break;
				  case '3':
					  QueueValue = 7;
					  break;
				  case '4':
					  QueueValue = 8;
				  default:
					  break;
				  }
			  }
			  xQueueSend(LEDQueueHandle, (void*) &QueueValue, 0);
		  }
		  memset(rx_buffer, '\0', MAX_MESSAGE_LENGTH);
		  string_end = 0;
	  }
    //osDelay(1);
  }
  /* USER CODE END StartCommunicationTask */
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
