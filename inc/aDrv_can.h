/**
 * @file aDrv_can.h
 * @brief STM32H7 FDCAN驱动程序头文件（基于HAL）
 * @version 1.0
 * @date 2025
 * @author AClass Development Team
 *
 * @par 功能描述:
 * 基于HAL库封装的FDCAN驱动，提供简化的CAN操作接口
 */

#ifndef __ADRV_CAN_H
#define __ADRV_CAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_fdcan.h"

// ==================== GPIO引脚定义 ====================

typedef struct {
    GPIO_TypeDef *port;     ///< GPIO端口
    uint16_t pin;           ///< GPIO引脚
} aDrvGpioPin_t;

typedef struct {
    GPIO_TypeDef *port;     ///< GPIO端口
    uint16_t pin;           ///< GPIO引脚
} aDrvGpioInfo_t;

#define ADRV_PINNULL ((aDrvGpioPin_t){NULL, 0})

// ==================== CAN实例枚举 ====================

typedef enum {
    ADRV_CAN_1 = 0,
    ADRV_CAN_2,
    ADRV_CAN_MAX
} aDrvCanId_t;

// ==================== CAN配置结构体 ====================

typedef struct {
    aDrvCanId_t canId;              ///< CAN实例ID
    uint32_t mode;                  ///< 模式：FDCAN_MODE_NORMAL, FDCAN_MODE_LOOPBACK
    uint32_t nominal_prescaler;     ///< 预分频器
    uint32_t nominal_sync_jump_width; ///< 同步跳转宽度
    uint32_t nominal_time_seg1;     ///< 时间段1
    uint32_t nominal_time_seg2;     ///< 时间段2
    // GPIO配置
    aDrvGpioPin_t txPin;            ///< TX引脚配置
    aDrvGpioPin_t rxPin;            ///< RX引脚配置
    uint8_t txAF;                   ///< TX引脚复用功能
    uint8_t rxAF;                   ///< RX引脚复用功能
} aDrvCanConfig_t;

// ==================== CAN句柄结构体 ====================

typedef struct {
    FDCAN_HandleTypeDef hfdcan;     ///< HAL FDCAN句柄
    aDrvCanId_t canId;              ///< CAN ID
    aDrvGpioInfo_t txPinInfo;       ///< TX引脚信息
    aDrvGpioInfo_t rxPinInfo;       ///< RX引脚信息
    uint8_t init_ok;                ///< 初始化完成标志
} aDrvCanHandle_t;

// ==================== CAN消息结构体 ====================

typedef struct {
    uint32_t id;                    ///< 消息ID
    uint8_t data[8];                ///< 数据
    uint8_t dlc;                    ///< 数据长度
    uint8_t is_extended;            ///< 扩展帧标志
    uint8_t is_remote;              ///< 远程帧标志
} aDrvCanMessage_t;

// ==================== CAN过滤器结构体 ====================

typedef struct {
    uint32_t filter_id;             ///< 过滤器ID
    uint32_t filter_mask;           ///< 过滤器掩码
    uint8_t is_extended;            ///< 扩展帧标志
} aDrvCanFilterConfig_t;

// ==================== CAN状态定义 ====================

typedef enum {
    ADRV_CAN_OK = 0,
    ADRV_CAN_ERROR = -1,
    ADRV_CAN_BUSY = -2,
    ADRV_CAN_TIMEOUT = -3,
    ADRV_CAN_INVALID_PARAM = -4,
} aDrvCanStatus_t;

// ==================== 公共接口函数 ====================

void aDrvCanConfigStructInit(aDrvCanConfig_t *config);
void aDrvCanHandleStructInit(aDrvCanHandle_t *handle);
aDrvCanStatus_t aDrvCanInitStatic(const aDrvCanConfig_t *config, aDrvCanHandle_t *handle);
aDrvCanStatus_t aDrvCanDeInitStatic(aDrvCanHandle_t *handle);
aDrvCanStatus_t aDrvCanTransmit(aDrvCanHandle_t *handle, aDrvCanMessage_t *msg);
aDrvCanStatus_t aDrvCanReceive(aDrvCanHandle_t *handle, aDrvCanMessage_t *msg);
aDrvCanStatus_t aDrvCanConfigFilter(aDrvCanHandle_t *handle, aDrvCanFilterConfig_t *filter);

#ifdef __cplusplus
}
#endif

#endif /* __ADRV_CAN_H */
