/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
#include "can.h"

/* USER CODE BEGIN 0 */
volatile uint32_t CANSendBuffer[64] = {0};
volatile uint8_t CANSendBufferPW = 0, CANSendBufferPR = 0;

void CAN_Init(void)
{
    CAN_FilterTypeDef sFilterConfig = {0};
    sFilterConfig.FilterBank = 0;
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh = 0x060 << 5;
    sFilterConfig.FilterIdLow = 0x0000;
    sFilterConfig.FilterMaskIdHigh = 0x7FF << 5;
    sFilterConfig.FilterMaskIdLow = 0x0000;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
    sFilterConfig.FilterActivation = ENABLE;

    HAL_CAN_ConfigFilter(&hcan2, &sFilterConfig);
    HAL_CAN_Start(&hcan2);
    HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_TX_MAILBOX_EMPTY);
}

//CAN发送函数，flag为标志位，dataA和dataB为数据，每次调用发送3个uint32_t（1个标志位+2个数据
void CAN_Send(uint32_t flag, uint32_t dataA, uint32_t dataB)
{
    CANSendBuffer[(CANSendBufferPW++) & 0x3F] = 0x0006;
    CANSendBuffer[(CANSendBufferPW++) & 0x3F] = dataA;
    CANSendBuffer[(CANSendBufferPW++) & 0x3F] = dataB;
}

void CAN_Send_Task(void)
{
    if (CANSendBufferPR == CANSendBufferPW) return;

    CAN_TxHeaderTypeDef TxHeader;
    uint32_t TxMailbox;
    uint8_t data[8];

    TxHeader.StdId = CANSendBuffer[CANSendBufferPR & 0x3F];
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 8;

    uint32_t idx = (CANSendBufferPR + 1) & 0x3F;
    for (int i = 0; i < 4; i++) data[i] = (CANSendBuffer[idx] >> (i*8)) & 0xFF;
    idx = (CANSendBufferPR + 2) & 0x3F;
    for (int i = 0; i < 4; i++) data[4+i] = (CANSendBuffer[idx] >> (i*8)) & 0xFF;

    if (HAL_CAN_AddTxMessage(&hcan2, &TxHeader, data, &TxMailbox) == HAL_OK)
        CANSendBufferPR = (CANSendBufferPR + 3) & 0x3F;
}

// CAN接收回调函数，接收数据并根据标志位进行处理
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef RxHeader;
    uint8_t rxData[8];
    uint32_t RA, RB;

    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, rxData);

    if (RxHeader.StdId != 0x60) return;

    RA = ((uint32_t)rxData[3]<<24) | ((uint32_t)rxData[2]<<16) |
         ((uint32_t)rxData[1]<<8)  | rxData[0];
    RB = ((uint32_t)rxData[7]<<24) | ((uint32_t)rxData[6]<<16) |
         ((uint32_t)rxData[5]<<8)  | rxData[4];


    switch (RA & 0xFF)
    {
        case 0x01: //X/Y/Z电机位置设定
            if (RA & 0x00000200) Target_Buff[0] = RB;
            if (RA & 0x00000400) Target_Buff[1] = RB;
            if (RA & 0x00000800) Target_Buff[2] = RB;
            break;
        case 0x02: //X/Y/Z电机转矩设定
					  if (RA & 0x00000200) TQ_Buff[0] = (uint8_t)RB; 
				    if (RA & 0x00000400) TQ_Buff[1] = (uint8_t)RB; 
				    if (RA & 0x00000800) TQ_Buff[2] = (uint8_t)RB; 
				break;
        case 0x03: //X/Y/Z电机细分设定
            if (RA & 0x00000200) PH_Buff[0] = (uint8_t)RB;
            if (RA & 0x00000400) PH_Buff[1] = (uint8_t)RB;
            if (RA & 0x00000800) PH_Buff[2] = (uint8_t)RB;
            break;
        case 0x04: //X/Y/Z电机衰减设定
            if (RA & 0x00000200) DCY_Buff[0] = (uint8_t)RB;
            if (RA & 0x00000400) DCY_Buff[1] = (uint8_t)RB;
            if (RA & 0x00000800) DCY_Buff[2] = (uint8_t)RB;
            break;
        case 0x05: // 三维平台复位
        case 0x06: // 三维平台位置校准
        case 0x07: // 三维平台当前位置强制为10mm
        case 0xFF:// 版本查询 
        VersionInquiry = 1;
				break;
        default:
					break;
    }
}


/* USER CODE END 0 */

CAN_HandleTypeDef hcan2;

/* CAN2 init function */
void MX_CAN2_Init(void)
{

  /* USER CODE BEGIN CAN2_Init 0 */

  /* USER CODE END CAN2_Init 0 */

  /* USER CODE BEGIN CAN2_Init 1 */

  /* USER CODE END CAN2_Init 1 */
  hcan2.Instance = CAN2;
  hcan2.Init.Prescaler = 16;
  hcan2.Init.Mode = CAN_MODE_NORMAL;
  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan2.Init.TimeSeg1 = CAN_BS1_12TQ;
  hcan2.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan2.Init.TimeTriggeredMode = DISABLE;
  hcan2.Init.AutoBusOff = DISABLE;
  hcan2.Init.AutoWakeUp = DISABLE;
  hcan2.Init.AutoRetransmission = DISABLE;
  hcan2.Init.ReceiveFifoLocked = DISABLE;
  hcan2.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN2_Init 2 */

  /* USER CODE END CAN2_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspInit 0 */

  /* USER CODE END CAN2_MspInit 0 */
    /* CAN2 clock enable */
    __HAL_RCC_CAN2_CLK_ENABLE();
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN2 GPIO Configuration
    PB12     ------> CAN2_RX
    PB13     ------> CAN2_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* CAN2 interrupt Init */
    HAL_NVIC_SetPriority(CAN2_TX_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN2_TX_IRQn);
    HAL_NVIC_SetPriority(CAN2_RX0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN2_RX0_IRQn);
  /* USER CODE BEGIN CAN2_MspInit 1 */

  /* USER CODE END CAN2_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspDeInit 0 */

  /* USER CODE END CAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN2_CLK_DISABLE();
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN2 GPIO Configuration
    PB12     ------> CAN2_RX
    PB13     ------> CAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_12|GPIO_PIN_13);

    /* CAN2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN2_TX_IRQn);
    HAL_NVIC_DisableIRQ(CAN2_RX0_IRQn);
  /* USER CODE BEGIN CAN2_MspDeInit 1 */

  /* USER CODE END CAN2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
