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
#include "stm32f4xx_hal.h"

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
#define Y_F_Pin GPIO_PIN_2
#define Y_F_GPIO_Port GPIOE
#define Y_C_Pin GPIO_PIN_3
#define Y_C_GPIO_Port GPIOE
#define X_C_Pin GPIO_PIN_5
#define X_C_GPIO_Port GPIOE
#define Y_M2_Pin GPIO_PIN_13
#define Y_M2_GPIO_Port GPIOC
#define Y_TQ2_Pin GPIO_PIN_0
#define Y_TQ2_GPIO_Port GPIOC
#define Y_TQ1_Pin GPIO_PIN_1
#define Y_TQ1_GPIO_Port GPIOC
#define Y_ENABLE_Pin GPIO_PIN_2
#define Y_ENABLE_GPIO_Port GPIOC
#define Y_RESET_Pin GPIO_PIN_3
#define Y_RESET_GPIO_Port GPIOC
#define SPI1_CS_Pin GPIO_PIN_4
#define SPI1_CS_GPIO_Port GPIOA
#define Y_PROTECT_Pin GPIO_PIN_5
#define Y_PROTECT_GPIO_Port GPIOC
#define X_TQ2_Pin GPIO_PIN_0
#define X_TQ2_GPIO_Port GPIOB
#define X_TQ1_Pin GPIO_PIN_1
#define X_TQ1_GPIO_Port GPIOB
#define X_ENABLE_Pin GPIO_PIN_2
#define X_ENABLE_GPIO_Port GPIOB
#define X_F_Pin GPIO_PIN_7
#define X_F_GPIO_Port GPIOE
#define X_DCY2_Pin GPIO_PIN_14
#define X_DCY2_GPIO_Port GPIOB
#define X_DCY1_Pin GPIO_PIN_15
#define X_DCY1_GPIO_Port GPIOB
#define X_MO_Pin GPIO_PIN_6
#define X_MO_GPIO_Port GPIOC
#define Y_MO_Pin GPIO_PIN_7
#define Y_MO_GPIO_Port GPIOC
#define Y_DCY2_Pin GPIO_PIN_9
#define Y_DCY2_GPIO_Port GPIOC
#define KZ485_Pin GPIO_PIN_8
#define KZ485_GPIO_Port GPIOA
#define Y_DCY1_Pin GPIO_PIN_10
#define Y_DCY1_GPIO_Port GPIOC
#define Y_CW_CCW_Pin GPIO_PIN_11
#define Y_CW_CCW_GPIO_Port GPIOC
#define Y_M1_Pin GPIO_PIN_12
#define Y_M1_GPIO_Port GPIOC
#define X_RESET_Pin GPIO_PIN_3
#define X_RESET_GPIO_Port GPIOB
#define X_PROTECT_Pin GPIO_PIN_5
#define X_PROTECT_GPIO_Port GPIOB
#define X_CW_CCW_Pin GPIO_PIN_6
#define X_CW_CCW_GPIO_Port GPIOB
#define X_M2_Pin GPIO_PIN_7
#define X_M2_GPIO_Port GPIOB
#define X_M1_Pin GPIO_PIN_8
#define X_M1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
