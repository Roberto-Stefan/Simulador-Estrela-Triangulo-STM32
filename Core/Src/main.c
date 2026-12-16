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
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
// Estados do ciclo de partida
typedef enum
{
  ESTADO_PARADO = 0,        // aguardando B1
  ESTADO_ESTRELA,           // K1 e K3 ligados, contando o tempo da estrela
  ESTADO_TEMPO_MORTO,       // K1 ligado, K3 e K2 desligados
  ESTADO_TRIANGULO          // K1 e K2 ligados
} Estado_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define TEMPO_ESTRELA   15000U   // tempo da estrela em ms (ajustar o valor real)
#define TEMPO_MORTO     100U    // tempo morto estrela -> triângulo em ms
#define PERIODO_PISCA   250U    // LED do temporizador troca de estado a cada 250 ms enquanto conta

// Atalhos: x é o label do pino no CubeMX (ex.: LIGA(BBK1) usa BBK1_GPIO_Port e BBK1_Pin)
#define LIGA(x)         HAL_GPIO_WritePin(x##_GPIO_Port, x##_Pin, GPIO_PIN_SET)         // nível alto: LED aceso
#define DESLIGA(x)      HAL_GPIO_WritePin(x##_GPIO_Port, x##_Pin, GPIO_PIN_RESET)       // nível baixo: LED apagado
#define INVERTE(x)      HAL_GPIO_TogglePin(x##_GPIO_Port, x##_Pin)                      // troca o nível: aceso <-> apagado
#define ESTA_LIGADO(x)  (HAL_GPIO_ReadPin(x##_GPIO_Port, x##_Pin) == GPIO_PIN_SET)      // lê o nível do pino de saída
#define PRESSIONADO(x)  (HAL_GPIO_ReadPin(x##_GPIO_Port, x##_Pin) == GPIO_PIN_RESET)    // pull-up: pressionado = nível baixo
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

COM_InitTypeDef BspCOMInit;

/* USER CODE BEGIN PV */
static Estado_t estado = ESTADO_PARADO;    // estado atual do ciclo
static uint32_t inicio_tempo = 0;             // instante de início da contagem atual (ms)
static uint32_t ultimo_pisca = 0;             // instante da última troca do LED do temporizador (ms)
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
static void DesligarTudo(void);
static void ExecutarPartida(void);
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
  DesligarTudo();                             // começa em estado seguro (tudo em repouso)
  /* USER CODE END 2 */

  /* Initialize COM1 port (115200, 8 bits (7-bit data + 1 stop bit), no parity */
  BspCOMInit.BaudRate   = 115200;
  BspCOMInit.WordLength = COM_WORDLENGTH_8B;
  BspCOMInit.StopBits   = COM_STOPBITS_1;
  BspCOMInit.Parity     = COM_PARITY_NONE;
  BspCOMInit.HwFlowCtl  = COM_HWCONTROL_NONE;
  if (BSP_COM_Init(COM1, &BspCOMInit) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    ExecutarPartida();                        // BB0, B1 e a sequência estrela -> triângulo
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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, Led1_Pin|BBK1_Pin|BBK2_Pin|CT_13_14_K1_Pin
                          |CT_3_4_B1_Pin|TERM_TRIANGULO_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, TERM_ESTRELA_Pin|TERM_K1_Pin|BBKT_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, CT_43_44_KT_Pin|CT_15_18_KT_Pin|CT_25_28_KT_Pin|BBK3_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CT_21_22_K3_GPIO_Port, CT_21_22_K3_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CT_21_22_K2_GPIO_Port, CT_21_22_K2_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : Led1_Pin BBK1_Pin BBK2_Pin CT_13_14_K1_Pin
                           CT_3_4_B1_Pin CT_21_22_K2_Pin TERM_TRIANGULO_Pin */
  GPIO_InitStruct.Pin = Led1_Pin|BBK1_Pin|BBK2_Pin|CT_13_14_K1_Pin
                          |CT_3_4_B1_Pin|CT_21_22_K2_Pin|TERM_TRIANGULO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : TERM_ESTRELA_Pin TERM_K1_Pin BBKT_Pin CT_21_22_K3_Pin */
  GPIO_InitStruct.Pin = TERM_ESTRELA_Pin|TERM_K1_Pin|BBKT_Pin|CT_21_22_K3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : CT_43_44_KT_Pin CT_15_18_KT_Pin CT_25_28_KT_Pin BBK3_Pin */
  GPIO_InitStruct.Pin = CT_43_44_KT_Pin|CT_15_18_KT_Pin|CT_25_28_KT_Pin|BBK3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : BB0_Pin */
  GPIO_InitStruct.Pin = BB0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(BB0_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
// ============================================================
// Coloca todas as saídas em repouso e volta ao estado inicial
static void DesligarTudo(void)
{
  DESLIGA(Led1);                              // Led1 apagado (volta a acender no teste de BB0)

  DESLIGA(BBK1);                              // desliga K1 (linha)
  DESLIGA(BBK2);                              // desliga K2 (triângulo)
  DESLIGA(BBK3);                              // desliga K3 (estrela)
  DESLIGA(BBKT);                              // desliga o temporizador

  DESLIGA(CT_3_4_B1);                         // contato NA aberto
  DESLIGA(CT_13_14_K1);                       // contato NA aberto
  DESLIGA(CT_43_44_KT);                       // contato NA aberto
  DESLIGA(CT_15_18_KT);                       // contato aberto em repouso
  DESLIGA(CT_25_28_KT);                       // contato aberto em repouso
  LIGA(CT_21_22_K2);                          // NF fechado em repouso (LED aceso)
  LIGA(CT_21_22_K3);                          // NF fechado em repouso (LED aceso)

  DESLIGA(TERM_K1);                           // abre TT_1_2, TT_3_4, TT_5_6
  DESLIGA(TERM_ESTRELA);                      // abre TE_U2, TE_V2, TE_W2
  DESLIGA(TERM_TRIANGULO);                    // abre TT_U2, TT_V2, TT_W2

  estado = ESTADO_PARADO;                     // volta ao início
}

// ============================================================
// Chamada a cada volta do while(1): testa BB0 e executa o estado atual
static void ExecutarPartida(void)
{
  // ----- 1. EMERGÊNCIA (testada em todas as fases) -----
  if (PRESSIONADO(BB0))
  {
    DesligarTudo();                           // desliga tudo e volta ao início
    return;                                   // BB0 tem prioridade sobre o resto
  }

  LIGA(Led1);                                 // sistema ligado, liberado para B1

  // ----- 2. SEQUÊNCIA DO CICLO -----
  switch (estado)
  {
    // ===== PARADO: aguardando B1 =====
    case ESTADO_PARADO:
      if (PRESSIONADO(B1))
      {
        LIGA(CT_3_4_B1);                      // B1 acionada (permanece após soltar)
        LIGA(CT_13_14_K1);                    // contato 13-14 de K1

        LIGA(BBK1);                           // CT_3_4_B1 aciona K1 (linha)
        LIGA(TERM_K1);                        // fecha TT_1_2, TT_3_4, TT_5_6

        LIGA(CT_43_44_KT);                    // libera o caminho do temporizador
        LIGA(BBKT);                           // aciona o relê temporizador (software)
        inicio_tempo = HAL_GetTick();         // inicia a contagem da estrela
        ultimo_pisca = inicio_tempo;          // inicia o piscar do LED do temporizador

        LIGA(CT_15_18_KT);                    // libera o caminho de K3
        if (ESTA_LIGADO(CT_21_22_K2))         // intertravamento: K2 não pode estar ligado
        {
          LIGA(BBK3);                         // energiza K3 (estrela)
          LIGA(TERM_ESTRELA);                 // fecha TE_U2, TE_V2, TE_W2
          DESLIGA(CT_21_22_K3);               // NF de K3 abre (trava K2)
          estado = ESTADO_ESTRELA;            // vai para ESTRELA
        }
      }
      break;

    // ===== ESTRELA: aguardando o fim do tempo =====
    case ESTADO_ESTRELA:
      if ((HAL_GetTick() - inicio_tempo) >= TEMPO_ESTRELA)
      {
        LIGA(BBKT);                           // contagem terminou: LED do temporizador aceso fixo
        DESLIGA(CT_15_18_KT);                 // fim do tempo: contato abre
        DESLIGA(BBK3);                        // desenergiza K3
        DESLIGA(TERM_ESTRELA);                // abre TE_U2, TE_V2, TE_W2
        LIGA(CT_21_22_K3);                    // NF de K3 volta a fechar
        // K1 (linha) permanece ligado
        inicio_tempo = HAL_GetTick();         // inicia o tempo morto
        estado = ESTADO_TEMPO_MORTO;          // vai para TEMPO MORTO
      }
      else if ((HAL_GetTick() - ultimo_pisca) >= PERIODO_PISCA)
      {
        INVERTE(BBKT);                        // contando: LED do temporizador pisca
        ultimo_pisca = HAL_GetTick();         // marca o instante da última troca
      }
      break;

    // ===== TEMPO MORTO: ~100 ms com K3 e K2 desligados =====
    case ESTADO_TEMPO_MORTO:
      if ((HAL_GetTick() - inicio_tempo) >= TEMPO_MORTO)
      {
        LIGA(CT_25_28_KT);                    // contato fecha após o tempo morto
        if (ESTA_LIGADO(CT_21_22_K3))         // intertravamento: K3 não pode estar ligado
        {
          LIGA(BBK2);                         // energiza K2 (triângulo)
          LIGA(TERM_TRIANGULO);               // fecha TT_U2, TT_V2, TT_W2
          DESLIGA(CT_21_22_K2);               // NF de K2 abre (trava K3)
          estado = ESTADO_TRIANGULO;          // vai para TRIÂNGULO
        }
      }
      break;

    // ===== TRIÂNGULO: regime permanente, só BB0 desliga =====
    case ESTADO_TRIANGULO:
    default:
      break;
  }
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
