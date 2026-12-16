/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

#include "stm32g4xx_nucleo.h"
#include <stdio.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RCC_OSC32_IN_Pin GPIO_PIN_14
#define RCC_OSC32_IN_GPIO_Port GPIOC
#define RCC_OSC32_OUT_Pin GPIO_PIN_15
#define RCC_OSC32_OUT_GPIO_Port GPIOC
#define RCC_OSC_IN_Pin GPIO_PIN_0
#define RCC_OSC_IN_GPIO_Port GPIOF
#define RCC_OSC_OUT_Pin GPIO_PIN_1
#define RCC_OSC_OUT_GPIO_Port GPIOF
#define Led1_Pin GPIO_PIN_5
#define Led1_GPIO_Port GPIOA
#define BBK1_Pin GPIO_PIN_6
#define BBK1_GPIO_Port GPIOA
#define BBK2_Pin GPIO_PIN_7
#define BBK2_GPIO_Port GPIOA
#define TERM_ESTRELA_Pin GPIO_PIN_5
#define TERM_ESTRELA_GPIO_Port GPIOC
#define CT_43_44_KT_Pin GPIO_PIN_10
#define CT_43_44_KT_GPIO_Port GPIOB
#define TERM_K1_Pin GPIO_PIN_6
#define TERM_K1_GPIO_Port GPIOC
#define BBKT_Pin GPIO_PIN_7
#define BBKT_GPIO_Port GPIOC
#define CT_21_22_K3_Pin GPIO_PIN_8
#define CT_21_22_K3_GPIO_Port GPIOC
#define CT_13_14_K1_Pin GPIO_PIN_8
#define CT_13_14_K1_GPIO_Port GPIOA
#define CT_3_4_B1_Pin GPIO_PIN_9
#define CT_3_4_B1_GPIO_Port GPIOA
#define CT_21_22_K2_Pin GPIO_PIN_10
#define CT_21_22_K2_GPIO_Port GPIOA
#define BB0_Pin GPIO_PIN_11
#define BB0_GPIO_Port GPIOA
#define TERM_TRIANGULO_Pin GPIO_PIN_12
#define TERM_TRIANGULO_GPIO_Port GPIOA
#define T_SWDIO_Pin GPIO_PIN_13
#define T_SWDIO_GPIO_Port GPIOA
#define T_SWCLK_Pin GPIO_PIN_14
#define T_SWCLK_GPIO_Port GPIOA
#define T_SWO_Pin GPIO_PIN_3
#define T_SWO_GPIO_Port GPIOB
#define CT_15_18_KT_Pin GPIO_PIN_4
#define CT_15_18_KT_GPIO_Port GPIOB
#define CT_25_28_KT_Pin GPIO_PIN_5
#define CT_25_28_KT_GPIO_Port GPIOB
#define BBK3_Pin GPIO_PIN_6
#define BBK3_GPIO_Port GPIOB
#define B1_Pin GPIO_PIN_9
#define B1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
