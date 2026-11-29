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
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
typedef enum { MODE_MEASURE, MODE_DEMO } Mode_t;

#define DEBOUNCE_MS  30U    /* silence minimum entre deux fronts */
#define STEP_MS      200U   /* durée d'un pas du chenillard      */

static Mode_t           mode          = MODE_MEASURE;
static volatile uint8_t  edge_flag    = 0;  /* levé par l'interruption */
static volatile uint32_t last_edge_ms = 0;  /* date du dernier front   */
static GPIO_PinState     btn_state    = GPIO_PIN_SET; /* état stable : relâché */
static uint8_t          step          = 0;
static uint32_t         step_ms       = 0;
static void leds_set(GPIO_PinState r, GPIO_PinState y, GPIO_PinState g);
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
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
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	    /* 1. Un appui validé : on change de mode (un seul endroit). */
	    /* 1. Anti-rebond : lire la broche quand elle ne bouge plus. */
	    if (edge_flag && ((HAL_GetTick() - last_edge_ms) >= DEBOUNCE_MS))
	    {
	      edge_flag = 0;
	      GPIO_PinState level = HAL_GPIO_ReadPin(BTN_MODE_GPIO_Port, BTN_MODE_Pin);

	      if (level != btn_state)
	      {
	        btn_state = level;

	        if (level == GPIO_PIN_RESET)   /* appui validé */
	        {
	          mode = (mode == MODE_MEASURE) ? MODE_DEMO : MODE_MEASURE;
	          step = 0;
	          step_ms = HAL_GetTick();
	          leds_set(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET);
	        }
	      }
	    }

	    /* 2. Comportement selon le mode. */
	    if (mode == MODE_MEASURE)
	    {
	      /* Mode mesure : tout allumé en continu. */
	      leds_set(GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET);
	    }
	    else
	    {
	      /* Mode démo : chenillard sans blocage. */
	      if ((HAL_GetTick() - step_ms) >= STEP_MS)
	      {
	        step_ms = HAL_GetTick();
	        leds_set((step == 0) ? GPIO_PIN_SET : GPIO_PIN_RESET,
	                 (step == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET,
	                 (step == 2) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	        step = (step + 1) % 3;
	      }
	    }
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

/* USER CODE BEGIN 4 */

static void leds_set(GPIO_PinState r, GPIO_PinState y, GPIO_PinState g)
{
  HAL_GPIO_WritePin(LED_RED_GPIO_Port,    LED_RED_Pin,    r);
  HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, y);
  HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,  LED_GREEN_Pin,  g);
}

/* Appelé par HAL à chaque front sur PB0 (EXTI0). */
/* Appelé par HAL à chaque front sur PB0 (EXTI0). */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin != BTN_MODE_Pin) return;

  last_edge_ms = HAL_GetTick();
  edge_flag = 1;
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
