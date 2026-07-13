/**
 * @file aDrv_basic.h
 * @brief STM32H7 aDrv层基础定义和功能头文件
 * @version 2.0
 * @date 2025
 * @author YLab Development Team
 *
 * @par 功能描述:
 * 提供aDrv层的基础类型定义、错误状态枚举、GPIO和DMA解析函数等核心功能
 *
 * @par 主要特性:
 * - 统一的错误状态和返回值定义
 * - 完整的GPIO引脚映射和解析功能
 * - DMA通道映射和解析功能
 * - 系统信息查询接口
 * - 全局中断控制接口
 * - 统一的中断回调函数结构体
 *
 * @par 更新历史:
 * - v2.0 (2025): 完整的基础驱动框架，支持STM32H7系列
 */

#ifndef ADRV_BASIC_H
#define ADRV_BASIC_H

#ifdef __cplusplus
extern "C"
{
#endif

    // ==================== 包含文件 ====================
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

    // 平台相关头文件
#include "stm32h7xx_ll_gpio.h"

    // ==================== GPIO 复用功能 (AF) 编号 ====================
    // 封装 LL_GPIO_AF_x，应用层用宏代替裸写数字。
    // 具体外设对应哪个 AF 请参考数据手册的 Alternate function mapping 表。
#define ADRV_GPIO_AF0   LL_GPIO_AF_0
#define ADRV_GPIO_AF1   LL_GPIO_AF_1
#define ADRV_GPIO_AF2   LL_GPIO_AF_2
#define ADRV_GPIO_AF3   LL_GPIO_AF_3
#define ADRV_GPIO_AF4   LL_GPIO_AF_4
#define ADRV_GPIO_AF5   LL_GPIO_AF_5
#define ADRV_GPIO_AF6   LL_GPIO_AF_6
#define ADRV_GPIO_AF7   LL_GPIO_AF_7
#define ADRV_GPIO_AF8   LL_GPIO_AF_8
#define ADRV_GPIO_AF9   LL_GPIO_AF_9
#define ADRV_GPIO_AF10  LL_GPIO_AF_10
#define ADRV_GPIO_AF11  LL_GPIO_AF_11
#define ADRV_GPIO_AF12  LL_GPIO_AF_12
#define ADRV_GPIO_AF13  LL_GPIO_AF_13
#define ADRV_GPIO_AF14  LL_GPIO_AF_14
#define ADRV_GPIO_AF15  LL_GPIO_AF_15

    // ==================== 基础类型定义 ====================

    /**
     * @brief aDrv层返回状态枚举
     * @note 统一的错误状态定义，用于所有aDrv层函数的返回值
     */
    typedef enum
    {
        ADRV_OK = 0,               /*!< 操作成功 */
        ADRV_ERROR,                /*!< 通用错误 */
        ADRV_BUSY,                 /*!< 设备忙 */
        ADRV_TIMEOUT,              /*!< 操作超时 */
        ADRV_INVALID_PARAM,        /*!< 无效参数 */
        ADRV_NOT_INITIALIZED,      /*!< 设备未初始化 */
        ADRV_NOT_SUPPORTED,        /*!< 功能不支持 */
        ADRV_OVERFLOW,             /*!< 缓冲区溢出 */
        ADRV_UNDERFLOW             /*!< 缓冲区下溢 */
    } aDrvStatus_t;

    /**
     * @brief 使能/禁用状态枚举
     * @note 用于控制外设的使能状态
     */
    typedef enum
    {
        ADRV_DISABLE = 0,          /*!< 禁用状态 */
        ADRV_ENABLE = 1            /*!< 使能状态 */
    } aDrvState_t;

    /**
     * @brief 功能标志状态枚举
     * @note 用于表示功能标志的设置/复位状态
     */
    typedef enum
    {
        ADRV_RESET = 0,            /*!< 复位状态 */
        ADRV_SET = 1               /*!< 设置状态 */
    } aDrvFlagStatus_t;

    // ==================== GPIO配置结构体 ====================
    
    /**
     * @brief GPIO引脚编号枚举 (适配STM32H7系列，GPIOA ~ GPIOK)
     * @note 提供统一的GPIO引脚映射，支持STM32H7系列的所有可用引脚
     */
    typedef enum
    {
        ADRV_PINNULL = (0U),       /*!< 空引脚，用于表示未使用的引脚 */

        // GPIOA端口引脚定义
        ADRV_PINA0,                /*!< GPIOA引脚0 */
        ADRV_PINA1,                /*!< GPIOA引脚1 */
        ADRV_PINA2,                /*!< GPIOA引脚2 */
        ADRV_PINA3,                /*!< GPIOA引脚3 */
        ADRV_PINA4,                /*!< GPIOA引脚4 */
        ADRV_PINA5,                /*!< GPIOA引脚5 */
        ADRV_PINA6,                /*!< GPIOA引脚6 */
        ADRV_PINA7,                /*!< GPIOA引脚7 */
        ADRV_PINA8,                /*!< GPIOA引脚8 */
        ADRV_PINA9,                /*!< GPIOA引脚9 */
        ADRV_PINA10,               /*!< GPIOA引脚10 */
        ADRV_PINA11,               /*!< GPIOA引脚11 */
        ADRV_PINA12,               /*!< GPIOA引脚12 */
        ADRV_PINA13,               /*!< GPIOA引脚13 */
        ADRV_PINA14,               /*!< GPIOA引脚14 */
        ADRV_PINA15,               /*!< GPIOA引脚15 */

        // GPIOB端口引脚定义
        ADRV_PINB0,                /*!< GPIOB引脚0 */
        ADRV_PINB1,                /*!< GPIOB引脚1 */
        ADRV_PINB2,                /*!< GPIOB引脚2 */
        ADRV_PINB3,                /*!< GPIOB引脚3 */
        ADRV_PINB4,                /*!< GPIOB引脚4 */
        ADRV_PINB5,                /*!< GPIOB引脚5 */
        ADRV_PINB6,                /*!< GPIOB引脚6 */
        ADRV_PINB7,                /*!< GPIOB引脚7 */
        ADRV_PINB8,                /*!< GPIOB引脚8 */
        ADRV_PINB9,                /*!< GPIOB引脚9 */
        ADRV_PINB10,               /*!< GPIOB引脚10 */
        ADRV_PINB11,               /*!< GPIOB引脚11 */
        ADRV_PINB12,               /*!< GPIOB引脚12 */
        ADRV_PINB13,               /*!< GPIOB引脚13 */
        ADRV_PINB14,               /*!< GPIOB引脚14 */
        ADRV_PINB15,               /*!< GPIOB引脚15 */

        // GPIOC端口引脚定义
        ADRV_PINC0,                /*!< GPIOC引脚0 */
        ADRV_PINC1,                /*!< GPIOC引脚1 */
        ADRV_PINC2,                /*!< GPIOC引脚2 */
        ADRV_PINC3,                /*!< GPIOC引脚3 */
        ADRV_PINC4,                /*!< GPIOC引脚4 */
        ADRV_PINC5,                /*!< GPIOC引脚5 */
        ADRV_PINC6,                /*!< GPIOC引脚6 */
        ADRV_PINC7,                /*!< GPIOC引脚7 */
        ADRV_PINC8,                /*!< GPIOC引脚8 */
        ADRV_PINC9,                /*!< GPIOC引脚9 */
        ADRV_PINC10,               /*!< GPIOC引脚10 */
        ADRV_PINC11,               /*!< GPIOC引脚11 */
        ADRV_PINC12,               /*!< GPIOC引脚12 */
        ADRV_PINC13,               /*!< GPIOC引脚13 */
        ADRV_PINC14,               /*!< GPIOC引脚14 */
        ADRV_PINC15,               /*!< GPIOC引脚15 */

        // GPIOD端口引脚定义
        ADRV_PIND0,                /*!< GPIOD引脚0 */
        ADRV_PIND1,                /*!< GPIOD引脚1 */
        ADRV_PIND2,                /*!< GPIOD引脚2 */
        ADRV_PIND3,                /*!< GPIOD引脚3 */
        ADRV_PIND4,                /*!< GPIOD引脚4 */
        ADRV_PIND5,                /*!< GPIOD引脚5 */
        ADRV_PIND6,                /*!< GPIOD引脚6 */
        ADRV_PIND7,                /*!< GPIOD引脚7 */
        ADRV_PIND8,                /*!< GPIOD引脚8 */
        ADRV_PIND9,                /*!< GPIOD引脚9 */
        ADRV_PIND10,               /*!< GPIOD引脚10 */
        ADRV_PIND11,               /*!< GPIOD引脚11 */
        ADRV_PIND12,               /*!< GPIOD引脚12 */
        ADRV_PIND13,               /*!< GPIOD引脚13 */
        ADRV_PIND14,               /*!< GPIOD引脚14 */
        ADRV_PIND15,               /*!< GPIOD引脚15 */

        // GPIOE端口引脚定义
        ADRV_PINE0,                /*!< GPIOE引脚0 */
        ADRV_PINE1,                /*!< GPIOE引脚1 */
        ADRV_PINE2,                /*!< GPIOE引脚2 */
        ADRV_PINE3,                /*!< GPIOE引脚3 */
        ADRV_PINE4,                /*!< GPIOE引脚4 */
        ADRV_PINE5,                /*!< GPIOE引脚5 */
        ADRV_PINE6,                /*!< GPIOE引脚6 */
        ADRV_PINE7,                /*!< GPIOE引脚7 */
        ADRV_PINE8,                /*!< GPIOE引脚8 */
        ADRV_PINE9,                /*!< GPIOE引脚9 */
        ADRV_PINE10,               /*!< GPIOE引脚10 */
        ADRV_PINE11,               /*!< GPIOE引脚11 */
        ADRV_PINE12,               /*!< GPIOE引脚12 */
        ADRV_PINE13,               /*!< GPIOE引脚13 */
        ADRV_PINE14,               /*!< GPIOE引脚14 */
        ADRV_PINE15,               /*!< GPIOE引脚15 */

        // GPIOF端口引脚定义
        ADRV_PINF0,                /*!< GPIOF引脚0 */
        ADRV_PINF1,                /*!< GPIOF引脚1 */
        ADRV_PINF2,                /*!< GPIOF引脚2 */
        ADRV_PINF3,                /*!< GPIOF引脚3 */
        ADRV_PINF4,                /*!< GPIOF引脚4 */
        ADRV_PINF5,                /*!< GPIOF引脚5 */
        ADRV_PINF6,                /*!< GPIOF引脚6 */
        ADRV_PINF7,                /*!< GPIOF引脚7 */
        ADRV_PINF8,                /*!< GPIOF引脚8 */
        ADRV_PINF9,                /*!< GPIOF引脚9 */
        ADRV_PINF10,               /*!< GPIOF引脚10 */
        ADRV_PINF11,               /*!< GPIOF引脚11 */
        ADRV_PINF12,               /*!< GPIOF引脚12 */
        ADRV_PINF13,               /*!< GPIOF引脚13 */
        ADRV_PINF14,               /*!< GPIOF引脚14 */
        ADRV_PINF15,               /*!< GPIOF引脚15 */

        // GPIOG端口引脚定义
        ADRV_PING0,                /*!< GPIOG引脚0 */
        ADRV_PING1,                /*!< GPIOG引脚1 */
        ADRV_PING2,                /*!< GPIOG引脚2 */
        ADRV_PING3,                /*!< GPIOG引脚3 */
        ADRV_PING4,                /*!< GPIOG引脚4 */
        ADRV_PING5,                /*!< GPIOG引脚5 */
        ADRV_PING6,                /*!< GPIOG引脚6 */
        ADRV_PING7,                /*!< GPIOG引脚7 */
        ADRV_PING8,                /*!< GPIOG引脚8 */
        ADRV_PING9,                /*!< GPIOG引脚9 */
        ADRV_PING10,               /*!< GPIOG引脚10 */
        ADRV_PING11,               /*!< GPIOG引脚11 */
        ADRV_PING12,               /*!< GPIOG引脚12 */
        ADRV_PING13,               /*!< GPIOG引脚13 */
        ADRV_PING14,               /*!< GPIOG引脚14 */
        ADRV_PING15,               /*!< GPIOG引脚15 */

        // GPIOH端口引脚定义
        ADRV_PINH0,                /*!< GPIOH引脚0 */
        ADRV_PINH1,                /*!< GPIOH引脚1 */
        ADRV_PINH2,                /*!< GPIOH引脚2 */
        ADRV_PINH3,                /*!< GPIOH引脚3 */
        ADRV_PINH4,                /*!< GPIOH引脚4 */
        ADRV_PINH5,                /*!< GPIOH引脚5 */
        ADRV_PINH6,                /*!< GPIOH引脚6 */
        ADRV_PINH7,                /*!< GPIOH引脚7 */
        ADRV_PINH8,                /*!< GPIOH引脚8 */
        ADRV_PINH9,                /*!< GPIOH引脚9 */
        ADRV_PINH10,               /*!< GPIOH引脚10 */
        ADRV_PINH11,               /*!< GPIOH引脚11 */
        ADRV_PINH12,               /*!< GPIOH引脚12 */
        ADRV_PINH13,               /*!< GPIOH引脚13 */
        ADRV_PINH14,               /*!< GPIOH引脚14 */
        ADRV_PINH15,               /*!< GPIOH引脚15 */

        // GPIOI端口引脚定义
        ADRV_PINI0,                /*!< GPIOI引脚0 */
        ADRV_PINI1,                /*!< GPIOI引脚1 */
        ADRV_PINI2,                /*!< GPIOI引脚2 */
        ADRV_PINI3,                /*!< GPIOI引脚3 */
        ADRV_PINI4,                /*!< GPIOI引脚4 */
        ADRV_PINI5,                /*!< GPIOI引脚5 */
        ADRV_PINI6,                /*!< GPIOI引脚6 */
        ADRV_PINI7,                /*!< GPIOI引脚7 */
        ADRV_PINI8,                /*!< GPIOI引脚8 */
        ADRV_PINI9,                /*!< GPIOI引脚9 */
        ADRV_PINI10,               /*!< GPIOI引脚10 */
        ADRV_PINI11,               /*!< GPIOI引脚11 */
        ADRV_PINI12,               /*!< GPIOI引脚12 */
        ADRV_PINI13,               /*!< GPIOI引脚13 */
        ADRV_PINI14,               /*!< GPIOI引脚14 */
        ADRV_PINI15,               /*!< GPIOI引脚15 */

        // GPIOJ端口引脚定义
        ADRV_PINJ0,                /*!< GPIOJ引脚0 */
        ADRV_PINJ1,                /*!< GPIOJ引脚1 */
        ADRV_PINJ2,                /*!< GPIOJ引脚2 */
        ADRV_PINJ3,                /*!< GPIOJ引脚3 */
        ADRV_PINJ4,                /*!< GPIOJ引脚4 */
        ADRV_PINJ5,                /*!< GPIOJ引脚5 */
        ADRV_PINJ6,                /*!< GPIOJ引脚6 */
        ADRV_PINJ7,                /*!< GPIOJ引脚7 */
        ADRV_PINJ8,                /*!< GPIOJ引脚8 */
        ADRV_PINJ9,                /*!< GPIOJ引脚9 */
        ADRV_PINJ10,               /*!< GPIOJ引脚10 */
        ADRV_PINJ11,               /*!< GPIOJ引脚11 */
        ADRV_PINJ12,               /*!< GPIOJ引脚12 */
        ADRV_PINJ13,               /*!< GPIOJ引脚13 */
        ADRV_PINJ14,               /*!< GPIOJ引脚14 */
        ADRV_PINJ15,               /*!< GPIOJ引脚15 */

        // GPIOK端口引脚定义
        ADRV_PINK0,                /*!< GPIOK引脚0 */
        ADRV_PINK1,                /*!< GPIOK引脚1 */
        ADRV_PINK2,                /*!< GPIOK引脚2 */
        ADRV_PINK3,                /*!< GPIOK引脚3 */
        ADRV_PINK4,                /*!< GPIOK引脚4 */
        ADRV_PINK5,                /*!< GPIOK引脚5 */
        ADRV_PINK6,                /*!< GPIOK引脚6 */
        ADRV_PINK7,                /*!< GPIOK引脚7 */
        ADRV_PINK8,                /*!< GPIOK引脚8 */
        ADRV_PINK9,                /*!< GPIOK引脚9 */
        ADRV_PINK10,               /*!< GPIOK引脚10 */
        ADRV_PINK11,               /*!< GPIOK引脚11 */
        ADRV_PINK12,               /*!< GPIOK引脚12 */
        ADRV_PINK13,               /*!< GPIOK引脚13 */
        ADRV_PINK14,               /*!< GPIOK引脚14 */
        ADRV_PINK15,               /*!< GPIOK引脚15 */

        ADRV_PINMAX,               /*!< 引脚数量上限，用于数组大小定义 */
    } aDrvGpioPin_t;

    /**
     * @brief GPIO解析结构体
     * @note 包含GPIO端口的完整信息，用于高效访问GPIO寄存器
     */
    typedef struct
    {
        GPIO_TypeDef *port;        /*!< GPIO端口寄存器基地址指针 */
        uint16_t pinMask;          /*!< GPIO引脚位掩码，用于位操作 */
        uint8_t pinIndex;          /*!< GPIO引脚索引号(0-15) */
        uint8_t flag;              /*!< 保留标志位，用于扩展功能 */
    } aDrvGpioInfo_t;

    /**
     * @brief DMA通道枚举 (STM32H7: DMA1 × 8 streams + DMA2 × 8 streams)
     */
    typedef enum
    {
        ADRV_DMA1_CHANNEL1 = 0,
        ADRV_DMA1_CHANNEL2,
        ADRV_DMA1_CHANNEL3,
        ADRV_DMA1_CHANNEL4,
        ADRV_DMA1_CHANNEL5,
        ADRV_DMA1_CHANNEL6,
        ADRV_DMA1_CHANNEL7,
        ADRV_DMA1_CHANNEL8,
        ADRV_DMA2_CHANNEL1,
        ADRV_DMA2_CHANNEL2,
        ADRV_DMA2_CHANNEL3,
        ADRV_DMA2_CHANNEL4,
        ADRV_DMA2_CHANNEL5,
        ADRV_DMA2_CHANNEL6,
        ADRV_DMA2_CHANNEL7,
        ADRV_DMA2_CHANNEL8,
        ADRV_DMA_CHANNEL_MAX
    } aDrvDmaChannel_t;

    /**
     * @brief DMA解析结构体
     */
    typedef struct
    {
        DMA_TypeDef *dma; // DMA控制器寄存器指针
        uint32_t channel; // DMA通道号
    } aDrvDmaInfo_t;

    // ==================== 回调函数结构体 ====================

    /**
     * @brief 统一的中断回调函数结构体
     */
    typedef struct
    {
        void (*function)(void *para); // 回调函数指针
        void *arg;                    // 回调函数参数
    } aDrvInterruptCallback_t;

    // ==================== 全局中断管理函数 ====================

    /**
     * @brief 全局中断使能
     */
    __USED __STATIC_INLINE void aDrvEnableIrq(void)
    {
        __enable_irq();
    }

    /**
     * @brief 全局中断禁用
     */
    __USED __STATIC_INLINE void aDrvDisableIrq(void)
    {
        __disable_irq();
    }

    // ==================== GPIO解析函数 ====================

    /**
     * @brief 解析GPIO位置信息
     * @param index GPIO引脚索引枚举
     * @param pGpioInfo 输出的GPIO信息结构体指针
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvParseGpio(aDrvGpioPin_t index, aDrvGpioInfo_t *pGpioInfo);

    /**
     * @brief 检查GPIO配置是否有效
     * @param index GPIO引脚索引枚举
     * @retval 1=有效, 0=无效, -1=参数错误
     */
    int32_t aDrvIsGpioValid(aDrvGpioPin_t index);

    // ==================== DMA解析函数 ====================

    /**
     * @brief 解析DMA通道信息
     * @param index DMA通道索引枚举
     * @param pDmaInfo 输出的DMA信息结构体指针
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvParseDma(aDrvDmaChannel_t index, aDrvDmaInfo_t *pDmaInfo);

    /**
     * @brief 检查DMA通道配置是否有效
     * @param index DMA通道索引枚举
     * @retval 1=有效, 0=无效, -1=参数错误
     */
    int32_t aDrvIsDmaValid(aDrvDmaChannel_t index);

    // ==================== 系统信息函数 ====================

    /**
     * @brief 获取芯片ID
     * @retval 芯片ID
     */
    uint32_t aDrvGetChipId(void);

    /**
     * @brief 获取芯片修订版本
     * @retval 修订版本
     */
    uint32_t aDrvGetRevisionId(void);

    /**
     * @brief 获取Flash大小
     * @retval Flash大小(KB)
     */
    uint16_t aDrvGetFlashSize(void);

    /**
     * @brief 获取唯一设备ID
     * @param uid 输出缓冲区(12字节)
     * @retval aDrv状态
     */
    aDrvStatus_t aDrvGetUniqueId(uint8_t uid[12]);

#ifdef __cplusplus
}
#endif

#endif /* ADRV_BASIC_H */