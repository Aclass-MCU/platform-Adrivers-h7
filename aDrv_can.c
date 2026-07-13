/**
 * @file aDrv_can.c
 * @brief STM32H7 FDCAN驱动程序实现（基于HAL）
 * @version 1.0
 * @date 2025
 * @author AClass Development Team
 *
 * @par 功能描述:
 * 基于HAL库封装的FDCAN驱动，提供简化的CAN操作接口
 */

#include "aDrv_can.h"
#include <string.h>

// ==================== 内部函数 ====================

static void ADRV_CAN_GpioConfig(aDrvGpioPin_t pin, uint8_t af)
{
    GPIO_InitTypeDef gpio_init = {0};

    gpio_init.Pin = pin.pin;
    gpio_init.Mode = GPIO_MODE_AF_PP;
    gpio_init.Pull = GPIO_NOPULL;
    gpio_init.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio_init.Alternate = af;

    HAL_GPIO_Init(pin.port, &gpio_init);
}

// ==================== 公共接口函数实现 ====================

void aDrvCanConfigStructInit(aDrvCanConfig_t *config)
{
    if (config == NULL) return;

    memset(config, 0, sizeof(aDrvCanConfig_t));

    config->canId = ADRV_CAN_1;
    config->mode = FDCAN_MODE_NORMAL;
    config->nominal_prescaler = 10;
    config->nominal_sync_jump_width = 1;
    config->nominal_time_seg1 = 13;
    config->nominal_time_seg2 = 2;
    config->txPin = ADRV_PINNULL;
    config->rxPin = ADRV_PINNULL;
    config->txAF = 0;
    config->rxAF = 0;
}

void aDrvCanHandleStructInit(aDrvCanHandle_t *handle)
{
    if (handle == NULL) return;

    memset(handle, 0, sizeof(aDrvCanHandle_t));
    handle->canId = ADRV_CAN_MAX;
    handle->init_ok = 0;
}

aDrvCanStatus_t aDrvCanInitStatic(const aDrvCanConfig_t *config, aDrvCanHandle_t *handle)
{
    if ((config == NULL) || (handle == NULL))
    {
        return ADRV_CAN_INVALID_PARAM;
    }

    // 选择CAN实例
    switch (config->canId)
    {
    case ADRV_CAN_1:
        handle->hfdcan.Instance = FDCAN1;
        break;
    case ADRV_CAN_2:
        handle->hfdcan.Instance = FDCAN2;
        break;
    default:
        return ADRV_CAN_INVALID_PARAM;
    }

    // 配置GPIO
    ADRV_CAN_GpioConfig(config->txPin, config->txAF);
    ADRV_CAN_GpioConfig(config->rxPin, config->rxAF);

    // 保存引脚信息
    handle->txPinInfo.port = config->txPin.port;
    handle->txPinInfo.pin = config->txPin.pin;
    handle->rxPinInfo.port = config->rxPin.port;
    handle->rxPinInfo.pin = config->rxPin.pin;

    // 配置FDCAN初始化参数
    handle->hfdcan.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
    handle->hfdcan.Init.Mode = config->mode;
    handle->hfdcan.Init.AutoRetransmission = ENABLE;
    handle->hfdcan.Init.TransmitPause = DISABLE;
    handle->hfdcan.Init.ProtocolException = DISABLE;

    // 配置波特率
    handle->hfdcan.Init.NominalPrescaler = config->nominal_prescaler;
    handle->hfdcan.Init.NominalSyncJumpWidth = config->nominal_sync_jump_width;
    handle->hfdcan.Init.NominalTimeSeg1 = config->nominal_time_seg1;
    handle->hfdcan.Init.NominalTimeSeg2 = config->nominal_time_seg2;

    // 数据段配置（CAN FD）
    handle->hfdcan.Init.DataPrescaler = 1;
    handle->hfdcan.Init.DataSyncJumpWidth = 1;
    handle->hfdcan.Init.DataTimeSeg1 = 1;
    handle->hfdcan.Init.DataTimeSeg2 = 1;

    // Message RAM配置
    handle->hfdcan.Init.MessageRAMOffset = 0;
    handle->hfdcan.Init.StdFiltersNbr = 1;
    handle->hfdcan.Init.ExtFiltersNbr = 0;
    handle->hfdcan.Init.RxFifo0ElmtsNbr = 8;
    handle->hfdcan.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;
    handle->hfdcan.Init.RxFifo1ElmtsNbr = 0;
    handle->hfdcan.Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_8;
    handle->hfdcan.Init.RxBuffersNbr = 0;
    handle->hfdcan.Init.RxBufferSize = FDCAN_DATA_BYTES_8;
    handle->hfdcan.Init.TxEventsNbr = 0;
    handle->hfdcan.Init.TxBuffersNbr = 0;
    handle->hfdcan.Init.TxFifoQueueElmtsNbr = 8;
    handle->hfdcan.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
    handle->hfdcan.Init.TxElmtSize = FDCAN_DATA_BYTES_8;

    // HAL初始化
    if (HAL_FDCAN_Init(&handle->hfdcan) != HAL_OK)
    {
        return ADRV_CAN_ERROR;
    }

    // 配置全局过滤器：接收所有标准帧到FIFO0
    HAL_FDCAN_ConfigGlobalFilter(&handle->hfdcan,
                                  FDCAN_ACCEPT_IN_RX_FIFO0,
                                  FDCAN_REJECT,
                                  FDCAN_REJECT,
                                  FDCAN_REJECT);

    handle->canId = config->canId;
    handle->init_ok = 1;

    return ADRV_CAN_OK;
}

aDrvCanStatus_t aDrvCanDeInitStatic(aDrvCanHandle_t *handle)
{
    if (handle == NULL)
    {
        return ADRV_CAN_INVALID_PARAM;
    }

    if (handle->init_ok)
    {
        HAL_FDCAN_DeInit(&handle->hfdcan);
    }

    handle->canId = ADRV_CAN_MAX;
    handle->init_ok = 0;

    return ADRV_CAN_OK;
}

aDrvCanStatus_t aDrvCanTransmit(aDrvCanHandle_t *handle, aDrvCanMessage_t *msg)
{
    FDCAN_TxHeaderTypeDef tx_header;

    if ((handle == NULL) || (msg == NULL))
    {
        return ADRV_CAN_INVALID_PARAM;
    }

    if ((handle->init_ok == 0))
    {
        return ADRV_CAN_ERROR;
    }

    // 配置发送头
    if (msg->is_extended)
    {
        tx_header.IdType = FDCAN_EXTENDED_ID;
    }
    else
    {
        tx_header.IdType = FDCAN_STANDARD_ID;
    }
    tx_header.Identifier = msg->id;
    tx_header.TxFrameType = msg->is_remote ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
    tx_header.DataLength = msg->dlc;
    tx_header.BitRateSwitch = FDCAN_BRS_OFF;
    tx_header.FDFormat = FDCAN_CLASSIC_CAN;

    // 发送消息
    if (HAL_FDCAN_AddMessageToTxFifoQ(&handle->hfdcan, &tx_header, msg->data) != HAL_OK)
    {
        return ADRV_CAN_ERROR;
    }

    // 启动FDCAN
    HAL_FDCAN_Start(&handle->hfdcan);

    return ADRV_CAN_OK;
}

aDrvCanStatus_t aDrvCanReceive(aDrvCanHandle_t *handle, aDrvCanMessage_t *msg)
{
    FDCAN_RxHeaderTypeDef rx_header;

    if ((handle == NULL) || (msg == NULL))
    {
        return ADRV_CAN_INVALID_PARAM;
    }

    if ((handle->init_ok == 0))
    {
        return ADRV_CAN_ERROR;
    }

    // 从FIFO0接收消息
    if (HAL_FDCAN_GetRxMessage(&handle->hfdcan, FDCAN_RX_FIFO0, &rx_header, msg->data) != HAL_OK)
    {
        return ADRV_CAN_ERROR;
    }

    // 解析接收头
    msg->id = rx_header.Identifier;
    msg->is_extended = (rx_header.IdType == FDCAN_EXTENDED_ID) ? 1 : 0;
    msg->is_remote = (rx_header.RxFrameType == FDCAN_REMOTE_FRAME) ? 1 : 0;
    msg->dlc = rx_header.DataLength;

    return ADRV_CAN_OK;
}

aDrvCanStatus_t aDrvCanConfigFilter(aDrvCanHandle_t *handle, aDrvCanFilterConfig_t *filter)
{
    FDCAN_FilterTypeDef filter_config;

    if ((handle == NULL) || (filter == NULL))
    {
        return ADRV_CAN_INVALID_PARAM;
    }

    if ((handle->init_ok == 0))
    {
        return ADRV_CAN_ERROR;
    }

    // 配置过滤器
    filter_config.IdType = filter->is_extended ? FDCAN_EXTENDED_ID : FDCAN_STANDARD_ID;
    filter_config.FilterIndex = 0;
    filter_config.FilterType = FDCAN_FILTER_MASK;
    filter_config.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
    filter_config.FilterID1 = filter->filter_id;
    filter_config.FilterID2 = filter->filter_mask;

    if (HAL_FDCAN_ConfigFilter(&handle->hfdcan, &filter_config) != HAL_OK)
    {
        return ADRV_CAN_ERROR;
    }

    return ADRV_CAN_OK;
}
