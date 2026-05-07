/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, Y_M2_Pin|Y_TQ2_Pin|Y_TQ1_Pin|Y_DCY2_Pin
                          |Y_DCY1_Pin|Y_CW_CCW_Pin|Y_M1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, Y_ENABLE_Pin|Y_RESET_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, SPI1_CS_Pin|KZ485_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, X_TQ2_Pin|X_TQ1_Pin|X_DCY2_Pin|X_DCY1_Pin
                          |X_CW_CCW_Pin|X_M2_Pin|X_M1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, X_ENABLE_Pin|X_RESET_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : Y_F_Pin Y_C_Pin X_C_Pin X_F_Pin */
  GPIO_InitStruct.Pin = Y_F_Pin|Y_C_Pin|X_C_Pin|X_F_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : Y_M2_Pin */
  GPIO_InitStruct.Pin = Y_M2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(Y_M2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : Y_TQ2_Pin Y_TQ1_Pin Y_ENABLE_Pin Y_RESET_Pin
                           Y_DCY2_Pin Y_DCY1_Pin Y_CW_CCW_Pin Y_M1_Pin */
  GPIO_InitStruct.Pin = Y_TQ2_Pin|Y_TQ1_Pin|Y_ENABLE_Pin|Y_RESET_Pin
                          |Y_DCY2_Pin|Y_DCY1_Pin|Y_CW_CCW_Pin|Y_M1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : SPI1_CS_Pin */
  GPIO_InitStruct.Pin = SPI1_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(SPI1_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : Y_PROTECT_Pin X_MO_Pin Y_MO_Pin */
  GPIO_InitStruct.Pin = Y_PROTECT_Pin|X_MO_Pin|Y_MO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : X_TQ2_Pin X_TQ1_Pin X_ENABLE_Pin X_DCY2_Pin
                           X_DCY1_Pin X_RESET_Pin X_CW_CCW_Pin X_M2_Pin
                           X_M1_Pin */
  GPIO_InitStruct.Pin = X_TQ2_Pin|X_TQ1_Pin|X_ENABLE_Pin|X_DCY2_Pin
                          |X_DCY1_Pin|X_RESET_Pin|X_CW_CCW_Pin|X_M2_Pin
                          |X_M1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : KZ485_Pin */
  GPIO_InitStruct.Pin = KZ485_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(KZ485_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : X_PROTECT_Pin */
  GPIO_InitStruct.Pin = X_PROTECT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(X_PROTECT_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
