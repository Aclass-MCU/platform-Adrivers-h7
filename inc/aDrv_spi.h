/**
 * @file aDrv_spi.h
 * @brief STM32G0 SPI驱动程序头文件
 * @version 2.0
 * @date 2025
 * @author YLab Development Team
 *
 * @par 功能描述:
 * 提供STM32G0系列MCU的SPI通用驱动接口，支持轮询和DMA模式
 *
 * @par 主要特性:
 * - 支持SPI1/SPI2
 * - 支持主/从模式
 * - 支持全双工、单向接收、单向发送
 * - 支持DMA传输
 * - 统一的错误处理和状态查询
 */

#ifndef ADRV_SPI_H
#define ADRV_SPI_H

#ifdef __cplusplus
extern "C"
{
#endif

// ==================== 包含文件 ====================
#include "stm32h7xx_ll_spi.h"
#include "stm32h7xx_ll_gpio.h"
#include "stm32h7xx_ll_bus.h"

#include "aDrv_basic.h"

    // ==================== SPI配置枚举 ====================

    /**
     * @brief SPI实例ID枚举
     */
    typedef enum
    {
        ADRV_SPI_SOFT = 0, /*!< 软件模拟SPI */
        ADRV_SPI_1,
        ADRV_SPI_2,
        ADRV_SPI_MAX
    } aDrvSpiId_t;

    /**
     * @brief SPI模式枚举
     */
    typedef enum
    {
        ADRV_SPI_MODE_SLAVE = LL_SPI_MODE_SLAVE,
        ADRV_SPI_MODE_MASTER = LL_SPI_MODE_MASTER
    } aDrvSpiMode_t;

    /**
     * @brief SPI传输方向枚举
     */
    typedef enum
    {
        ADRV_SPI_DIR_2LINES_FULL_DUPLEX = LL_SPI_FULL_DUPLEX, /*!< 全双工，2线模式 */
        ADRV_SPI_DIR_1LINES_RX_ONLY = LL_SPI_SIMPLEX_RX,      /*!< 单工接收，2线模式 */
        ADRV_SPI_DIR_1LINE_RX = LL_SPI_HALF_DUPLEX_RX,        /*!< 半双工接收，1线模式 */
        ADRV_SPI_DIR_1LINE_TX = LL_SPI_HALF_DUPLEX_TX         /*!< 半双工发送，1线模式 */
    } aDrvSpiDirection_t;

    /**
     * @brief SPI时钟极性 (CPOL)
     */
    typedef enum
    {
        ADRV_SPI_POLARITY_LOW = LL_SPI_POLARITY_LOW,
        ADRV_SPI_POLARITY_HIGH = LL_SPI_POLARITY_HIGH
    } aDrvSpiClockPolarity_t;

    /**
     * @brief SPI时钟相位 (CPHA)
     */
    typedef enum
    {
        ADRV_SPI_PHASE_1EDGE = LL_SPI_PHASE_1EDGE,
        ADRV_SPI_PHASE_2EDGE = LL_SPI_PHASE_2EDGE
    } aDrvSpiClockPhase_t;

    /**
     * @brief SPI从机选择 (NSS) 模式
     */
    typedef enum
    {
        ADRV_SPI_CS_SOFT = LL_SPI_NSS_SOFT,
        ADRV_SPI_CS_HARD_INPUT = LL_SPI_NSS_HARD_INPUT,
        ADRV_SPI_CS_HARD_OUTPUT = LL_SPI_NSS_HARD_OUTPUT
    } aDrvSpiCsMode_t;

    /**
     * @brief SPI波特率分频系数
     */
    typedef enum
    {
        ADRV_SPI_SPEED_LEVEL0 = LL_SPI_BAUDRATEPRESCALER_DIV256,
        ADRV_SPI_SPEED_LEVEL1 = LL_SPI_BAUDRATEPRESCALER_DIV128,
        ADRV_SPI_SPEED_LEVEL2 = LL_SPI_BAUDRATEPRESCALER_DIV64,
        ADRV_SPI_SPEED_LEVEL3 = LL_SPI_BAUDRATEPRESCALER_DIV32,
        ADRV_SPI_SPEED_LEVEL4 = LL_SPI_BAUDRATEPRESCALER_DIV16,
        ADRV_SPI_SPEED_LEVEL5 = LL_SPI_BAUDRATEPRESCALER_DIV8,
        ADRV_SPI_SPEED_LEVEL6 = LL_SPI_BAUDRATEPRESCALER_DIV4,
        ADRV_SPI_SPEED_LEVEL7 = LL_SPI_BAUDRATEPRESCALER_DIV2,
    } aDrvSpiSpeedLevel_t;

    /**
     * @brief SPI位传输顺序
     */
    typedef enum
    {
        ADRV_SPI_BITORDER_MSB = LL_SPI_MSB_FIRST,
        ADRV_SPI_BITORDER_LSB = LL_SPI_LSB_FIRST
    } aDrvSpiBitOrder_t;

    // ==================== SPI配置和句柄结构体 ====================

    /**
     * @brief SPI配置结构体
     */
    typedef struct
    {
        aDrvSpiId_t spiId;

        aDrvSpiMode_t mode;
        aDrvSpiDirection_t direction;
        uint16_t dataBits;
        uint16_t crc;
        aDrvSpiClockPolarity_t polarity;
        aDrvSpiClockPhase_t phase;
        aDrvSpiCsMode_t csMode;
        aDrvSpiSpeedLevel_t speed;
        aDrvSpiBitOrder_t bitOrder;

        aDrvGpioPin_t sckPin;
        aDrvGpioPin_t misoPin;
        aDrvGpioPin_t mosiPin;
        aDrvGpioPin_t csPin;

        uint32_t sckAF;
        uint32_t misoAF;
        uint32_t mosiAF;
        uint32_t csAF;
    } aDrvSpiConfig_t;

    /**
     * @brief SPI句柄结构体
     */
    typedef struct
    {
        SPI_TypeDef *instance;
        IRQn_Type IRQ;
        aDrvSpiId_t spiId;
        aDrvGpioInfo_t sckPinInfo;
        aDrvGpioInfo_t misoPinInfo;
        aDrvGpioInfo_t mosiPinInfo;
        aDrvGpioInfo_t csPinInfo;
        uint8_t flagBtyeSend;
        uint8_t flagCsControl; /*!< CS控制标志，0表示软件控制CS，1表示硬件控制CS */

    } aDrvSpiHandle_t;

    // ==================== 公共函数声明 ====================

    /**
     * @brief 初始化SPI
     * @param handle SPI句柄指针
     * @param config 配置参数指针（包含SPI ID和引脚配置）
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvSpiInitStatic(aDrvSpiConfig_t *config, aDrvSpiHandle_t *handle);

    /**
     * @brief 反初始化SPI
     * @param handle SPI句柄指针
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvSpiDeInitStatic(aDrvSpiHandle_t *handle);

    /**
     * @brief 初始化SPI配置结构体为默认值
     * @param config 配置结构体指针
     * @retval 无
     */
    void aDrvSpiConfigStructInit(aDrvSpiConfig_t *config);

    /**
     * @brief 初始化SPI句柄结构体为默认值
     * @param handle 句柄结构体指针
     * @retval 无
     */
    void aDrvSpiHandleStructInit(aDrvSpiHandle_t *handle);

    // ==================== SPI数据传输函数 ====================

    /**
     * @brief 发送单个字节（非阻塞，内联优化）
     * @param handle SPI句柄指针
     * @param data 要发送的字节
     * @retval aDrv状态
     */
    __STATIC_INLINE int32_t aDrvSpiWriteByte(aDrvSpiHandle_t *handle, const void *data)
    {
        if (LL_SPI_IsActiveFlag_TXE(handle->instance) == 0)
        {
            return 0;
        }

        // 根据字节大小发送数据
        if (handle->flagBtyeSend == 0)
        {
            LL_SPI_TransmitData8(handle->instance, *((const uint8_t *)data));
            return 1;
        }
        else
        {
            LL_SPI_TransmitData16(handle->instance, *((const uint16_t *)data));
            return 2;
        }
    }

    /**
     * @brief 接收单个字节（非阻塞，内联优化）
     * @param handle USART句柄指针
     * @param pData 接收数据指针
     * @retval aDrv状态
     */
    __STATIC_INLINE int32_t aDrvSpiReadByte(aDrvSpiHandle_t *handle, void *pData)
    {
        if (LL_SPI_IsActiveFlag_RXNE(handle->instance) == 0)
        {
            return 0;
        }

        if (handle->flagBtyeSend == 0)
        {
            *((uint8_t *)pData) = LL_SPI_ReceiveData8(handle->instance);
            return 1;
        }
        else
        {
            *((uint16_t *)pData) = LL_SPI_ReceiveData16(handle->instance);
            return 2;
        }
    }

    /**
     * @brief 接收单个字节（非阻塞，内联优化）
     * @param handle USART句柄指针
     * @param pData 接收数据指针
     * @retval aDrv状态
     */
    __STATIC_INLINE aDrvStatus_t aDrvSpiCsControl(aDrvSpiHandle_t *handle, uint8_t state)
    {
        if (handle->flagCsControl == 0)
        {
            return ADRV_OK;
        }

        if (handle == NULL || handle->csPinInfo.flag == 0)
        {
            return ADRV_INVALID_PARAM;
        }

        if (state == 0)
        {
            LL_GPIO_ResetOutputPin(handle->csPinInfo.port, handle->csPinInfo.pinMask);
        }
        else
        {
            LL_GPIO_SetOutputPin(handle->csPinInfo.port, handle->csPinInfo.pinMask);
        }

        return ADRV_OK;
    }

    // ==================== SPI状态查询函数（内联优化） ====================

    /**
     * @brief 检查发送器是否为空（可以发送新数据）
     * @param handle SPI句柄指针
     * @retval ADRV_OK=为空, ADRV_BUSY=忙碌, ADRV_INVALID_PARAM=参数错误
     */
    __STATIC_INLINE aDrvStatus_t aDrvSpiIsTxEmpty(aDrvSpiHandle_t *handle)
    {

        return LL_SPI_IsActiveFlag_TXE(handle->instance) ? ADRV_OK : ADRV_BUSY;
    }

    /**
     * @brief 检查接收器是否不为空（有数据可读）
     * @param handle SPI句柄指针
     * @retval ADRV_OK=有数据, ADRV_BUSY=无数据, ADRV_INVALID_PARAM=参数错误
     */
    __STATIC_INLINE aDrvStatus_t aDrvSpiIsRxNotEmpty(aDrvSpiHandle_t *handle)
    {
        return LL_SPI_IsActiveFlag_RXNE(handle->instance) ? ADRV_OK : ADRV_BUSY;
    }

    /**
     * @brief 检查SPI总线是否忙碌
     * @param handle SPI句柄指针
     * @retval ADRV_OK=不忙, ADRV_BUSY=忙碌, ADRV_INVALID_PARAM=参数错误
     */
    __STATIC_INLINE aDrvStatus_t aDrvSpiIsBusy(aDrvSpiHandle_t *handle)
    {
        return LL_SPI_IsActiveFlag_BSY(handle->instance) ? ADRV_BUSY : ADRV_OK;
    }

    // ==================== SPI控制函数 ====================

    /**
     * @brief 使能SPI（内联优化）
     * @param handle SPI句柄指针
     * @retval aDrv状态
     */
    __STATIC_INLINE void aDrvSpiEnable(aDrvSpiHandle_t *handle)
    {
        LL_SPI_Enable(handle->instance);
    }

    /**
     * @brief 禁用SPI（内联优化）
     * @param handle SPI句柄指针
     * @retval aDrv状态
     */
    __STATIC_INLINE void aDrvSpiDisable(aDrvSpiHandle_t *handle)
    {
        LL_SPI_Disable(handle->instance);
    }

    /**
     * @brief 检查SPI句柄是否有效（内联优化）
     * @param handle SPI句柄指针
     * @retval ADRV_OK=句柄有效, ADRV_INVALID_PARAM=句柄无效
     */
    __STATIC_INLINE aDrvStatus_t aDrvSpiHandleIsValid(aDrvSpiHandle_t *handle)
    {
        if (handle == NULL || handle->instance == NULL)
        {
            return ADRV_INVALID_PARAM;
        }

        return ADRV_OK;
    }

#ifdef __cplusplus
}
#endif

#endif /* ADRV_SPI_H */