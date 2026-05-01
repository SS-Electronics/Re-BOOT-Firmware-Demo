/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "booloader.h"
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
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
volatile uint8_t uart_rx_byte;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

void mcu_uart_init(void);
void mcu_uart_close(void);
int32_t mcu_uart_tx(const uint8_t *data, int16_t len);
int32_t mcu_uart_rx(uint8_t *data, uint16_t maxlen);

/* ---- Flash driver callbacks --------------------------------------- */
static int32_t mcu_flash_erase(uint32_t address, uint32_t size);
static int32_t mcu_flash_write(uint32_t address, const uint8_t *data,
                                uint32_t size);
static int32_t mcu_flash_read (uint32_t address, uint8_t *buf,
                                uint32_t size);

/* ---- Flash helper -------------------------------------------------- */
static int32_t  addr_to_sector(uint32_t address, uint32_t *sector);

/* ---- Jump driver callback ----------------------------------------- */
static void mcu_jump_to_application(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uart_ops_t uart_ops =
{
    .init     = mcu_uart_init,
    .close    = mcu_uart_close,
    .transmit = mcu_uart_tx,
    .receive  = mcu_uart_rx
};

static const flash_ops_t flash_ops =
{
    .erase = mcu_flash_erase,
    .write = mcu_flash_write,
    .read  = mcu_flash_read,
};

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
  /* USER CODE BEGIN 2 */

  bl_uart_driver_register(&uart_ops);
  bl_flash_driver_register(&flash_ops);
  bl_delay_driver_register(HAL_Delay);
  bl_jump_driver_register(mcu_jump_to_application);
  bootloader_exe();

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
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void mcu_uart_init(void)
{
    /* Already initialized in MX_USART2_UART_Init() */
	 HAL_UART_Receive_IT(&huart2, (uint8_t *)&uart_rx_byte, 1);
}

void mcu_uart_close(void)
{
    HAL_UART_AbortReceive_IT(&huart2);
    HAL_UART_DeInit(&huart2);
}

int32_t mcu_uart_tx(const uint8_t *data, int16_t len)
{
    if (HAL_UART_Transmit(&huart2, (uint8_t *)data, len, HAL_MAX_DELAY) == HAL_OK)
    {
        return len;
    }

    return -1;
}

int32_t mcu_uart_rx(uint8_t *data, uint16_t maxlen)
{
    if (HAL_UART_Receive(&huart2, data, maxlen, HAL_MAX_DELAY) == HAL_OK)
    {
        return maxlen;
    }

    return -1;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	drv_cb_uart_rx_byte(uart_rx_byte);
	/* Restart RX interrupt for next byte */
	HAL_UART_Receive_IT(&huart2, (uint8_t *)&uart_rx_byte, 1);

}

/**
 * @brief Convert an absolute flash address to an STM32F4 sector number.
 *
 * STM32F4 (512 KB variant) sector map:
 *   Sector 0 : 0x0800_0000 – 0x0800_3FFF   16 KB
 *   Sector 1 : 0x0800_4000 – 0x0800_7FFF   16 KB
 *   Sector 2 : 0x0800_8000 – 0x0800_BFFF   16 KB
 *   Sector 3 : 0x0800_C000 – 0x0800_FFFF   16 KB
 *   Sector 4 : 0x0801_0000 – 0x0801_FFFF   64 KB
 *   Sector 5 : 0x0802_0000 – 0x0803_FFFF  128 KB
 *   Sector 6 : 0x0804_0000 – 0x0805_FFFF  128 KB
 *   Sector 7 : 0x0806_0000 – 0x0807_FFFF  128 KB
 *
 * @param address  Any address within the target sector.
 * @param sector   Output: HAL sector number (FLASH_SECTOR_x).
 *
 * @return  0  success.
 * @return -1  address outside internal flash.
 */
static int32_t addr_to_sector(uint32_t address, uint32_t *sector)
{
    if      (address < 0x08004000u) { *sector = FLASH_SECTOR_0; }
    else if (address < 0x08008000u) { *sector = FLASH_SECTOR_1; }
    else if (address < 0x0800C000u) { *sector = FLASH_SECTOR_2; }
    else if (address < 0x08010000u) { *sector = FLASH_SECTOR_3; }
    else if (address < 0x08020000u) { *sector = FLASH_SECTOR_4; }
    else if (address < 0x08040000u) { *sector = FLASH_SECTOR_5; }
    else if (address < 0x08060000u) { *sector = FLASH_SECTOR_6; }
    else if (address < 0x08080000u) { *sector = FLASH_SECTOR_7; }
    else
    {
        return -1;  /* Address outside flash */
    }

    return 0;
}

/**
 * @brief Erase one flash sector that contains @p address.
 *
 * The bootloader calls this with sector-aligned addresses, so exactly
 * one sector is erased per call.  The @p size parameter is accepted
 * for API compatibility but the STM32F4 HAL always erases whole
 * sectors — partial-sector erase is not possible on this device.
 *
 * Steps:
 *  1. Unlock the flash programming interface.
 *  2. Translate the address to a sector number.
 *  3. Call HAL_FLASHEx_Erase() for that sector.
 *  4. Lock the flash interface.
 *
 * @param address  Sector-aligned start address (from reboot_config.h).
 * @param size     Number of bytes (ignored — whole sector is erased).
 *
 * @return  0  success.
 * @return -1  unlock failed, address invalid, or HAL erase error.
 */
static int32_t mcu_flash_erase(uint32_t address, uint32_t size)
{
    (void)size;  /* STM32F4 erases full sectors only */

    uint32_t sector = 0u;

    if (addr_to_sector(address, &sector) != 0)
        return -1;

    if (HAL_FLASH_Unlock() != HAL_OK)
        return -1;

    FLASH_EraseInitTypeDef erase_cfg =
    {
        .TypeErase    = FLASH_TYPEERASE_SECTORS,
        .VoltageRange = FLASH_VOLTAGE_RANGE_3,  /* 2.7 V – 3.6 V supply */
        .Sector       = sector,
        .NbSectors    = 1u,
    };

    uint32_t sector_error = 0u;

    HAL_StatusTypeDef status = HAL_FLASHEx_Erase(&erase_cfg, &sector_error);

    HAL_FLASH_Lock();

    if (status != HAL_OK)
        return -1;

    return 0;
}

/**
 * @brief Program a buffer into previously erased flash.
 *
 * STM32F4 supports byte, half-word, word, and double-word programming.
 * This implementation uses word (32-bit) programming for maximum
 * throughput.  @p data and @p size must therefore be 4-byte aligned.
 *
 * If the buffer is not word-aligned (e.g. final bytes of a sector),
 * the loop pads the last word with 0xFF (erased value).
 *
 * Steps:
 *  1. Unlock flash.
 *  2. Program one 32-bit word at a time.
 *  3. Lock flash.
 *
 * @param address  Destination flash address (word-aligned recommended).
 * @param data     Source buffer.
 * @param size     Number of bytes to write.
 *
 * @return  0  success.
 * @return -1  unlock failed or HAL program error.
 */
static int32_t mcu_flash_write(uint32_t address,
                                const uint8_t *data,
                                uint32_t size)
{
    if (HAL_FLASH_Unlock() != HAL_OK)
        return -1;

    HAL_StatusTypeDef status = HAL_OK;

    /* ------------------------------------------------------------------
     * Single-byte write path
     *
     * Used when writing the firmware-validity flag byte at
     * (APP_START_ADDRESS - 1), which is not word-aligned.
     * STM32F4 FLASH_TYPEPROGRAM_BYTE handles any byte address.
     * ------------------------------------------------------------------ */
    if (size == 1u)
    {
        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE,
                                   address,
                                   (uint64_t)data[0]);
        HAL_FLASH_Lock();
        return (status == HAL_OK) ? 0 : -1;
    }

    /* ------------------------------------------------------------------
     * Multi-byte word-aligned write path (normal sector programming)
     *
     * Packs up to 4 bytes per iteration, little-endian, padding the
     * final partial word with 0xFF (erased flash value).
     * The caller (bootloader pipeline) always passes word-aligned
     * addresses and FLASH_SECTOR_SIZE-multiple lengths for sector data.
     * ------------------------------------------------------------------ */
    uint32_t i = 0u;

    while ((i < size) && (status == HAL_OK))
    {
        uint32_t word = 0xFFFFFFFFu;  /* default: erased flash value */

        uint32_t bytes_left = size - i;
        uint32_t chunk = (bytes_left >= 4u) ? 4u : bytes_left;

        /* Pack up to 4 bytes, little-endian, padding with 0xFF */
        for (uint32_t b = 0u; b < chunk; b++)
            word = (word & ~(0xFFu << (b * 8u))) |
                   ((uint32_t)data[i + b] << (b * 8u));

        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
                                   (uint32_t)(address + i),
                                   (uint64_t)word);
        i += 4u;  /* advance by word size regardless of chunk */
    }

    HAL_FLASH_Lock();

    return (status == HAL_OK) ? 0 : -1;
}

/**
 * @brief Read bytes from internal flash.
 *
 * STM32F4 flash is memory-mapped at 0x0800_0000 and can be read
 * with a plain memcpy — no special unlock or HAL call needed.
 *
 * @param address  Source flash address.
 * @param buf      Destination buffer.
 * @param size     Number of bytes to read.
 *
 * @return  0  always (reads from mapped flash never fail on STM32F4).
 * @return -1  NULL buffer guard.
 */
static int32_t mcu_flash_read(uint32_t address, uint8_t *buf, uint32_t size)
{
    if (buf == NULL)
        return -1;

    /*
     * Internal flash is memory-mapped — a direct pointer cast + memcpy
     * is the correct and efficient read method on Cortex-M.
     */
    memcpy(buf, (const void *)address, size);

    return 0;
}

/**
 * @brief Transfer execution from the bootloader to the application firmware.
 *
 * This is the MCU-specific implementation registered with the jump driver.
 * It is the only function in main.c that requires direct CMSIS register
 * access (SCB, NVIC, SysTick) and compiler intrinsics (__set_MSP,
 * __disable_irq).  Keeping it here ensures bootloader.c has zero MCU
 * dependencies.
 *
 * Sequence:
 *  1. Disable global interrupts so no IRQ fires mid-teardown.
 *  2. Stop SysTick — prevents the bootloader SysTick_Handler from firing
 *     after VTOR is redirected to the application's vector table.
 *  3. Clear all NVIC ICER/ICPR registers — ensures no bootloader peripheral
 *     interrupt is pending when the application starts.
 *  4. Relocate the vector table base (SCB->VTOR) to APP_START_ADDRESS.
 *  5. Load the application's initial stack pointer from its vector table.
 *  6. Re-enable interrupts — application starts with PRIMASK = 0.
 *  7. Branch to the application Reset_Handler (vector table offset +4).
 *
 * STM32F411 sector map reminder:
 *   Sector 0 (0x0800_0000): bootloader code
 *   Sector 1 (0x0800_4000): flag byte at 0x0800_7FFF
 *   Sector 2 (0x0800_8000): APP_START_ADDRESS — application code starts here
 */
static void mcu_jump_to_application(void)
{
    /* Disable all interrupts while tearing down bootloader state */
    __disable_irq();

    /* Stop SysTick — prevent bootloader SysTick_Handler firing
       after VTOR is redirected to the app's vector table          */
    SysTick->CTRL = 0u;
    SysTick->LOAD = 0u;
    SysTick->VAL  = 0u;

    /* Clear all NVIC interrupt enable and pending bits.
       Prevents any bootloader peripheral IRQ firing in the app.
       STM32F4 has 8 × 32-bit ICER/ICPR registers (covers 240 IRQs) */
    for (uint8_t i = 0u; i < 8u; i++)
    {
        NVIC->ICER[i] = 0xFFFFFFFFu;
        NVIC->ICPR[i] = 0xFFFFFFFFu;
    }

    /* Relocate vector table to the application */
    SCB->VTOR = (uint32_t)APP_START_ADDRESS;

    /* Load application's initial stack pointer from its vector table */
    __set_MSP(*((volatile uint32_t *)APP_START_ADDRESS));

    /* Re-enable interrupts BEFORE branching — the app starts with
       PRIMASK = 0 so HAL_Delay() and SysTick work immediately      */
    __enable_irq();

    /* Branch to application Reset_Handler (word at vector table + 4) */
    void (*app_reset_handler)(void) =
        (void (*)(void))(*((volatile uint32_t *)(APP_START_ADDRESS + 4u)));

    app_reset_handler();

    /* Should never reach here */
    while (1) {}
}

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
#ifdef USE_FULL_ASSERT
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
