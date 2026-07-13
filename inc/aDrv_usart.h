/**
 * @file aDrv_usart.h
 * @brief STM32H7 USART驱动程序头文件
 */

#ifndef ADRV_USART_H
#define ADRV_USART_H

#ifdef __cplusplus
extern "C"
{
#endif

// ==================== 包含文件 ====================
#include "stm32h7xx_ll_usart.h"
#include "stm32h7xx_ll_bus.h"
#include "stm32h7xx_hal_rcc.h"

#include "aDrv_basic.h"
    // ==================== USART配置枚举 ====================

    /**
     * @brief USART实例枚举
     * @note 定义STM32G0系列可用的USART/UART实例
     */
    typedef enum
    {
        ADRV_USART_1 = 0, /*!< USART1实例 */
        ADRV_USART_2,     /*!< USART2实例 */
        ADRV_USART_3,     /*!< USART3实例 */
        ADRV_USART_4,     /*!< USART4实例 */
        ADRV_USART_5,     /*!< USART5实例 */
        ADRV_USART_6,     /*!< USART6实例 */
        ADRV_USART_7,     /*!< USART7实例 */
        ADRV_USART_8,     /*!< USART8实例 */
        ADRV_LPUART_1,    /*!< LPUART1实例 */
        ADRV_USART_MAX /*!< USART实例数量上限 */
    } aDrvUsartId_t;

    /**
     * @brief USART数据位枚举
     * @note 定义USART数据帧的位宽
     */
    typedef enum
    {
        ADRV_USART_DATA_7BIT = LL_USART_DATAWIDTH_7B, /*!< 7位数据位 */
        ADRV_USART_DATA_8BIT = LL_USART_DATAWIDTH_8B, /*!< 8位数据位 */
        ADRV_USART_DATA_9BIT = LL_USART_DATAWIDTH_9B, /*!< 9位数据位 */
    } aDrvUsartDataBits_t;

    /**
     * @brief USART停止位枚举
     * @note 定义USART数据帧的停止位数量
     */
    typedef enum
    {
        ADRV_USART_STOP_0_5BIT = LL_USART_STOPBITS_0_5, /*!< 0.5个停止位 */
        ADRV_USART_STOP_1BIT = LL_USART_STOPBITS_1,     /*!< 1个停止位 */
        ADRV_USART_STOP_1_5BIT = LL_USART_STOPBITS_1_5, /*!< 1.5个停止位 */
        ADRV_USART_STOP_2BIT = LL_USART_STOPBITS_2,     /*!< 2个停止位 */
    } aDrvUsartStopBits_t;

    /**
     * @brief USART校验位枚举
     * @note 定义USART数据帧的校验方式
     */
    typedef enum
    {
        ADRV_USART_PARITY_NONE = LL_USART_PARITY_NONE, /*!< 无校验 */
        ADRV_USART_PARITY_EVEN = LL_USART_PARITY_EVEN, /*!< 偶校验 */
        ADRV_USART_PARITY_ODD = LL_USART_PARITY_ODD    /*!< 奇校验 */
    } aDrvUsartParity_t;

    /**
     * @brief USART传输方向枚举
     * @note 定义USART的工作方向
     */
    typedef enum
    {
        ADRV_USART_DIR_TX = LL_USART_DIRECTION_TX,      /*!< 仅发送 */
        ADRV_USART_DIR_RX = LL_USART_DIRECTION_RX,      /*!< 仅接收 */
        ADRV_USART_DIR_TX_RX = LL_USART_DIRECTION_TX_RX /*!< 收发双向 */
    } aDrvUsartDirection_t;

    /**
     * @brief USART硬件流控枚举
     * @note 定义USART的硬件流控制选项
     */
    typedef enum
    {
        ADRV_USART_FLOW_NONE = LL_USART_HWCONTROL_NONE,      /*!< 无硬件流控 */
        ADRV_USART_FLOW_RTS = LL_USART_HWCONTROL_RTS,        /*!< 仅RTS流控 */
        ADRV_USART_FLOW_CTS = LL_USART_HWCONTROL_CTS,        /*!< 仅CTS流控 */
        ADRV_USART_FLOW_RTS_CTS = LL_USART_HWCONTROL_RTS_CTS /*!< RTS+CTS流控 */
    } aDrvUsartFlowControl_t;

    /**
     * @brief USART工作模式枚举
     * @note 定义USART的各种工作模式
     */
    typedef enum
    {
        ADRV_USART_MODE_ASYNCHRONOUS = 0, /*!< 标准UART异步模式 */
        ADRV_USART_MODE_SYNCHRONOUS,      /*!< 同步模式（带时钟输出） */
        ADRV_USART_MODE_SMARTCARD,        /*!< 智能卡模式 */
        ADRV_USART_MODE_SINGLE_WIRE,      /*!< 单线半双工模式 */
        ADRV_USART_MODE_IRDA,             /*!< IrDA红外模式 */
        ADRV_USART_MODE_LIN               /*!< LIN总线模式 */
    } aDrvUsartMode_t;

    // ==================== USART配置结构体 ====================

    /**
     * @brief USART初始化配置结构体
     * @note 包含USART初始化所需的全部配置参数
     */
    typedef struct
    {
        aDrvUsartId_t usartId; /*!< USART实例ID */

        uint32_t baudRate;                  /*!< 波特率设置 */
        aDrvUsartDataBits_t dataBits;       /*!< 数据位数设置 */
        aDrvUsartStopBits_t stopBits;       /*!< 停止位数设置 */
        aDrvUsartParity_t parity;           /*!< 校验位设置 */
        aDrvUsartDirection_t direction;     /*!< 传输方向设置 */
        aDrvUsartFlowControl_t flowControl; /*!< 硬件流控设置 */
        aDrvUsartMode_t mode;               /*!< USART工作模式 */

        aDrvGpioPin_t txPin;  /*!< TX发送引脚配置 */
        aDrvGpioPin_t rxPin;  /*!< RX接收引脚配置 */
        aDrvGpioPin_t rtsPin; /*!< RTS流控引脚配置 */
        aDrvGpioPin_t ctsPin; /*!< CTS流控引脚配置 */

        uint8_t txAF;  /*!< TX引脚复用功能选择 */
        uint8_t rxAF;  /*!< RX引脚复用功能选择 */
        uint8_t ctsAF; /*!< CTS引脚复用功能选择 */
        uint8_t rtsAF; /*!< RTS引脚复用功能选择 */
    } aDrvUsartConfig_t;

/**
 * @brief USART配置结构体默认初始化宏
 * @note 提供最常用的默认配置，适用于标准UART通信
 */
#define ADRV_USART_CONFIG_DEFAULT()           \
    ((aDrvUsartConfig_t){                     \
        .usartId = ADRV_USART_MAX,            \
        .txPin = ADRV_PINNULL,                \
        .rxPin = ADRV_PINNULL,                \
        .rtsPin = ADRV_PINNULL,               \
        .ctsPin = ADRV_PINNULL,               \
        .baudRate = 115200,                   \
        .dataBits = ADRV_USART_DATA_8BIT,     \
        .stopBits = ADRV_USART_STOP_1BIT,     \
        .parity = ADRV_USART_PARITY_NONE,     \
        .direction = ADRV_USART_DIR_TX_RX,    \
        .flowControl = ADRV_USART_FLOW_NONE,  \
        .mode = ADRV_USART_MODE_ASYNCHRONOUS, \
        .txAF = 0,                            \
        .rxAF = 0,                            \
        .ctsAF = 0,                           \
        .rtsAF = 0,                           \
    })

    // ==================== USART句柄结构体 ====================

    // USART句柄结构体（极简版）
    typedef struct
    {
        USART_TypeDef *instance; // USART硬件实例
        IRQn_Type IRQ;
        aDrvUsartId_t usartId;     // USART ID
        aDrvGpioInfo_t txPinInfo;  // TX引脚（用于反初始化时复位GPIO）
        aDrvGpioInfo_t rxPinInfo;  // RX引脚（用于反初始化时复位GPIO）
        aDrvGpioInfo_t rtsPinInfo; // RTS引脚（用于反初始化时复位GPIO）
        aDrvGpioInfo_t ctsPinInfo; // CTS引脚（用于反初始化时复位GPIO）
        uint32_t flagBtyeSend;     // 是否使用uint16做数据
    } aDrvUsartHandle_t;

/**
 * @brief USART句柄结构体默认初始化宏
 * @note 提供安全的默认初始化值
 */
#define ADRV_USART_HANDLE_DEFAULT() \
    ((aDrvUsartHandle_t){           \
        .instance = NULL,           \
        .IRQ = (IRQn_Type)0,        \
        .usartId = ADRV_USART_MAX,  \
        .txPinInfo = {NULL, 0},     \
        .rxPinInfo = {NULL, 0},     \
        .rtsPinInfo = {NULL, 0},    \
        .ctsPinInfo = {NULL, 0},    \
        .flagBtyeSend = 0,          \
    })

    // ==================== USART中断管理 ====================

    // USART中断类型枚举 - 按位掩码设计，支持组合操作
    typedef enum
    {
        ADRV_USART_EXTI_TXE = 0, // 发送寄存器空中断
        ADRV_USART_EXTI_RXNE,    // 接收寄存器非空中断
        ADRV_USART_EXTI_TC,      // 传输完成中断
        ADRV_USART_EXTI_IDLE,    // 空闲线路检测中断
        ADRV_USART_EXTI_PE,      // 奇偶校验错误中断
        ADRV_USART_EXTI_ERR,     // 错误中断（帧错误、噪声错误、溢出错误）
        ADRV_USART_EXTI_LBD,     // LIN断开检测中断
        ADRV_USART_EXTI_CTS,     // CTS状态变化中断
        ADRV_USART_EXTI_MAX      // 所有中断
    } aDrvUsartExti_t;

    /**
     * @brief EXIT配置句柄结构体
     */
    typedef struct
    {
        aDrvUsartExti_t trigger;
        uint32_t prio;
        void (*function)(void *para); // 回调函数指针
        void *arg;                    // 回调函数参数
        uint32_t enable;
    } aDrvUsartExtiConfig_t;

/**
 * @brief USART中断配置结构体默认初始化宏
 * @note 提供安全的默认中断配置
 */
#define ADRV_USART_EXTI_CONFIG_DEFAULT() \
    ((aDrvUsartExtiConfig_t){            \
        .trigger = ADRV_USART_EXTI_MAX,  \
        .prio = 0,                       \
        .function = NULL,                \
        .arg = NULL,                     \
        .enable = 0,                     \
    })

    // ==================== USART基础函数 ====================

    /**
     * @brief 初始化USART
     * @param handle USART句柄指针
     * @param config 配置参数指针（包含USART ID和引脚配置）
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvUsartInitStatic(const aDrvUsartConfig_t *config,
                                     aDrvUsartHandle_t *handle);
    /**
     * @brief 反初始化USART
     * @param handle USART句柄指针
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvUsartDeInitStatic(aDrvUsartHandle_t *handle);

    /**
     * @brief 初始化USART配置结构体为默认值（内联优化）
     * @param config 配置结构体指针
     * @retval 无
     */
    void aDrvUsartConfigStructInit(aDrvUsartConfig_t *config);

    /**
     * @brief 初始化USART句柄结构体为默认值（内联优化）
     * @param handle 句柄结构体指针
     * @retval 无
     */
    void aDrvUsartHandleStructInit(aDrvUsartHandle_t *handle);

    /**
     * @brief 初始化USART中断配置结构体为默认值
     * @param extiConfig 中断配置结构体指针
     * @retval 无
     */
    void aDrvUsartExtiConfigStructInit(aDrvUsartExtiConfig_t *extiConfig);

    // ==================== USART数据传输函数 ====================

    /**
     * @brief 发送单个字节（非阻塞，内联优化）
     * @param handle USART句柄指针
     * @param data 要发送的字节
     * @retval aDrv状态
     */
    __STATIC_INLINE int32_t aDrvUsartWriteByte(aDrvUsartHandle_t *handle, const void *data)
    {
        if (!LL_USART_IsActiveFlag_TXE(handle->instance))
        {
            return 0;
        }
        LL_USART_TransmitData9(handle->instance,
                               (handle->flagBtyeSend == 0) ? ((uint16_t)*((const uint8_t *)data)) : *((const uint16_t *)data));
        return (handle->flagBtyeSend == 0) ? 1 : 2;
    }

    /**
     * @brief 接收单个字节（非阻塞，内联优化）
     * @param handle USART句柄指针
     * @param pData 接收数据指针
     * @retval aDrv状态
     */
    __STATIC_INLINE int32_t aDrvUsartReadByte(aDrvUsartHandle_t *handle, void *pData)
    {
        if (pData == NULL)
        {
            return 0;
        }

        if (!LL_USART_IsActiveFlag_RXNE(handle->instance))
        {
            LL_USART_ClearFlag_ORE(handle->instance);
            return 0;
        }

        if (handle->flagBtyeSend == 0)
        {
            *((uint8_t *)pData) = LL_USART_ReceiveData8(handle->instance);
        }
        else
        {
            *((uint16_t *)pData) = LL_USART_ReceiveData9(handle->instance);
        }

        LL_USART_ClearFlag_ORE(handle->instance);

        return (handle->flagBtyeSend == 0) ? 1 : 2;
    }

    __STATIC_INLINE int32_t aDrvUsartRead(aDrvUsartHandle_t *handle, void *buffer, uint16_t size)
    {
        uint16_t count = 0;
        uint16_t recv_len;

        if (((size & 0x01) != 0) && (handle->flagBtyeSend != 0))
        {
            return -1;
        }
        

        while (count < size)
        {
            recv_len = aDrvUsartReadByte(handle, (uint8_t *)buffer + count);
            if (recv_len == 0)
            {
                return count;
            }
            count += recv_len;
        }
        return count;
    }

    __STATIC_INLINE int32_t aDrvUsartWrite(aDrvUsartHandle_t *handle, const void *buffer, uint16_t size)
    {
        uint16_t count = 0;
        uint16_t send_len;

        if ((size & 0x01) != 0 && handle->flagBtyeSend != 0)
            return -1;

        while (count < size)
        {
            send_len = aDrvUsartWriteByte(handle, (const uint8_t *)buffer + count);
            if (send_len == 0)
                return count;
            count += send_len;
        }
        return count;
    }

    // ==================== USART状态查询函数（内联优化） ====================

    /**
     * @brief 检查发送器是否空闲（内联优化）
     * @param handle USART句柄指针
     * @retval ADRV_OK=空闲, ADRV_BUSY=忙碌, ADRV_INVALID_PARAM=参数错误
     */
    __STATIC_INLINE aDrvStatus_t aDrvUsartIsTxEmpty(aDrvUsartHandle_t *handle)
    {
        return LL_USART_IsActiveFlag_TXE(handle->instance) ? ADRV_OK : ADRV_BUSY;
    }

    /**
     * @brief 检查接收器是否有数据（内联优化）
     * @param handle USART句柄指针
     * @retval ADRV_OK=无数据, ADRV_BUSY=有数据 , ADRV_INVALID_PARAM=参数错误
     */
    __STATIC_INLINE aDrvStatus_t aDrvUsartIsRxEmpty(aDrvUsartHandle_t *handle)
    {
        return LL_USART_IsActiveFlag_RXNE(handle->instance) ? ADRV_BUSY : ADRV_OK;
    }

    /**
     * @brief 检查传输是否完成（内联优化）
     * @param handle USART句柄指针
     * @retval ADRV_OK=传输完成, ADRV_BUSY=传输未完成, ADRV_INVALID_PARAM=参数错误
     */
    __STATIC_INLINE aDrvStatus_t aDrvUsartIsTransmitComplete(aDrvUsartHandle_t *handle)
    {
        return LL_USART_IsActiveFlag_TC(handle->instance) ? ADRV_OK : ADRV_BUSY;
    }

    // ==================== USART控制函数 ====================

    /**
     * @brief 使能USART（内联优化）
     * @param handle USART句柄指针
     * @retval aDrv状态
     */
    __STATIC_INLINE aDrvStatus_t aDrvUsartEnable(aDrvUsartHandle_t *handle)
    {
        LL_USART_Enable(handle->instance);
        return ADRV_OK;
    }

    /**
     * @brief 禁用USART（内联优化）
     * @param handle USART句柄指针
     * @retval aDrv状态
     */
    __STATIC_INLINE aDrvStatus_t aDrvUsartDisable(aDrvUsartHandle_t *handle)
    {
        LL_USART_Disable(handle->instance);
        return ADRV_OK;
    }

    /**
     * @brief 检查USART句柄是否有效（内联优化）
     * @param handle USART句柄指针
     * @retval ADRV_OK=句柄有效, ADRV_INVALID_PARAM=句柄无效
     */
    __STATIC_INLINE aDrvStatus_t aDrvUsartHandleIsValid(aDrvUsartHandle_t *handle)
    {
        if (handle == NULL || handle->instance == NULL)
        {
            return ADRV_INVALID_PARAM;
        }

        return ADRV_OK;
    }

    // ==================== USART专用模式函数 ====================

    // ==================== USART中断管理函数 ====================
    /**
     * @brief 使能指定中断
     * @param handle USART句柄指针
     * @param prio 优先级
     * @retval aDrv状态
     */
    __STATIC_INLINE void aDrvUsartEnableInterrupt(aDrvUsartHandle_t *handle)
    {
        // 设置中断优先级并使能中断
        NVIC_EnableIRQ(handle->IRQ);
    }

    /**
     * @brief 禁用指定中断
     * @param handle USART句柄指针
     * @param interrupts 中断类型位掩码
     * @retval aDrv状态
     */
    __STATIC_INLINE void aDrvUsartDisableInterrupt(aDrvUsartHandle_t *handle)
    {
        // 设置中断优先级并使能中断
        NVIC_DisableIRQ(handle->IRQ);
    }

    /**
     * @brief 注册中断回调函数
     * @param handle USART句柄指针
     * @param interruptType 中断类型
     * @param callback 回调函数指针
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvUsartRegisterCallback(aDrvUsartHandle_t *handle,
                                           aDrvUsartExtiConfig_t *exti);

    /**
     * @brief 反注册中断回调函数
     * @param handle USART句柄指针
     * @param interruptType 中断类型
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvUsartUnregisterCallback(aDrvUsartHandle_t *handle,
                                             aDrvUsartExti_t type);

    /**
     * @brief 获取USART溢出错误标志状态（内联优化）
     * @param handle USART句柄指针
     * @retval 1 溢出错误标志已设置
     * @retval 0 溢出错误标志未设置
     * @note 溢出错误发生在接收器无法及时处理接收到的数据时
     */
    __STATIC_INLINE uint32_t aDrvUsartGetFlagORE(aDrvUsartHandle_t *handle)
    {
        return LL_USART_IsActiveFlag_ORE(handle->instance);
    }

    /**
     * @brief 获取USART溢出错误标志状态（内联优化）
     * @param handle USART句柄指针
     * @retval 1 溢出错误标志已设置
     * @retval 0 溢出错误标志未设置
     * @note 溢出错误发生在接收器无法及时处理接收到的数据时
     */
    __STATIC_INLINE void aDrvUsartResetFlagORE(aDrvUsartHandle_t *handle)
    {
        LL_USART_ClearFlag_ORE(handle->instance);
    }

    // ==================== USART 配置函数 ====================
    __STATIC_INLINE aDrvStatus_t aDrvUsartSetBaudrate(aDrvUsartHandle_t *handle, uint32_t baudrate)
    {
        uint32_t clock = HAL_RCC_GetPCLK1Freq();
        LL_USART_SetBaudRate(handle->instance, clock, 0, LL_USART_OVERSAMPLING_16, baudrate);
        return ADRV_OK;
    }

    __STATIC_INLINE void aDrvUsartGetBaudrate(aDrvUsartHandle_t *handle, uint32_t *baudrate)
    {
        (void)handle;
        *baudrate = 115200;
    }

    __STATIC_INLINE aDrvStatus_t aDrvUsartSetDatabits(aDrvUsartHandle_t *handle, uint8_t databits)
    {
        LL_USART_SetDataWidth(handle->instance, databits);
        return ADRV_OK;
    }

    __STATIC_INLINE void aDrvUsartGetDatabits(aDrvUsartHandle_t *handle, uint8_t *databits)
    {
        *databits = LL_USART_GetDataWidth(handle->instance);
    }

    __STATIC_INLINE aDrvStatus_t aDrvUsartSetStopbits(aDrvUsartHandle_t *handle, uint8_t stopbits)
    {
        LL_USART_SetStopBitsLength(handle->instance, stopbits);
        return ADRV_OK;
    }

    __STATIC_INLINE void aDrvUsartGetStopbits(aDrvUsartHandle_t *handle, uint8_t *stopbits)
    {
        *stopbits = LL_USART_GetStopBitsLength(handle->instance);
    }

    __STATIC_INLINE aDrvStatus_t aDrvUsartSetParity(aDrvUsartHandle_t *handle, uint8_t parity)
    {
        LL_USART_SetParity(handle->instance, parity);
        return ADRV_OK;
    }

    __STATIC_INLINE void aDrvUsartGetParity(aDrvUsartHandle_t *handle, uint8_t *parity)
    {
        *parity = LL_USART_GetParity(handle->instance);
    }


#ifdef __cplusplus
}
#endif

#endif /* ADRV_USART_H */
