/**
 * @file aDrv_basic.c
 * @brief STM32H7 aDrv层基础功能实现
 * @version 2.0
 * @date 2025
 * @author YLab Development Team
 *
 * @par 功能描述:
 * 实现aDrv层的基础功能，包括GPIO解析、DMA解析、系统信息查询等核心功能
 *
 * @par 主要功能:
 * - GPIO引脚信息解析和映射
 * - DMA通道信息解析和映射
 * - 系统信息查询（芯片ID、修订版本、Flash大小、唯一ID等）
 * - GPIO时钟使能控制
 * - 硬件抽象层基础服务
 */

#include "stm32h7xx_ll_system.h"
#include "stm32h7xx_ll_bus.h"
#include "stm32h7xx_ll_dma.h"
#include "aDrv_basic.h"

// ==================== GPIO端口映射表 ====================

/**
 * @brief GPIO端口映射表 (STM32H745II: GPIOA ~ GPIOK)
 * @note 提供从端口索引到GPIO寄存器基地址的映射
 */
static GPIO_TypeDef *const gpioPortMap[] = {
    GPIOA,
    GPIOB,
    GPIOC,
    GPIOD,
    GPIOE,
    GPIOF,
    GPIOG,
    GPIOH,
    GPIOI,
    GPIOJ,
    GPIOK,
};

// ==================== 私有函数声明 ====================

/**
 * @brief 使能GPIO端口时钟
 * @param port GPIO端口寄存器指针
 * @retval 无
 * @note 根据不同的GPIO端口使能对应的IOP时钟
 */
static void prv_EnableGpioClock(GPIO_TypeDef *port);

// ==================== 私有函数实现 ====================

/**
 * @brief 使能GPIO端口时钟
 * @param port GPIO端口寄存器指针
 * @retval 无
 * @note 根据不同的GPIO端口使能对应的IOP时钟
 */
static void prv_EnableGpioClock(GPIO_TypeDef *port)
{
    if (port == GPIOA)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOA);
    }
    else if (port == GPIOB)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOB);
    }
    else if (port == GPIOC)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOC);
    }
    else if (port == GPIOD)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOD);
    }
    else if (port == GPIOE)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOE);
    }
    else if (port == GPIOF)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOF);
    }
    else if (port == GPIOG)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOG);
    }
    else if (port == GPIOH)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOH);
    }
    else if (port == GPIOI)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOI);
    }
    else if (port == GPIOJ)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOJ);
    }
    else if (port == GPIOK)
    {
        LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOK);
    }
}

// ==================== GPIO解析函数实现 ====================

aDrvStatus_t aDrvParseGpio(aDrvGpioPin_t index, aDrvGpioInfo_t *pGpioInfo)
{
    if (pGpioInfo == NULL || index >= ADRV_PINMAX || index <= ADRV_PINNULL)
    {
        return ADRV_INVALID_PARAM;
    }

    // 计算端口索引和引脚编号
    uint8_t portIndex = ((uint32_t)index - 1) / 16; // 每个端口16个引脚
    uint8_t pinNumber = ((uint32_t)index - 1) % 16; // 引脚编号0-15

    // 检查端口是否存在
    if ((portIndex >= (sizeof(gpioPortMap) / sizeof(gpioPortMap[0]))) ||
        (gpioPortMap[portIndex] == NULL))
    {
        return ADRV_INVALID_PARAM;
    }

    // 填充GPIO信息
    pGpioInfo->port = gpioPortMap[portIndex];
    pGpioInfo->pinIndex = pinNumber;
    pGpioInfo->pinMask = (1UL << pinNumber);

    // 使能GPIO端口时钟
    prv_EnableGpioClock(pGpioInfo->port);

    return ADRV_OK;
}

int32_t aDrvIsGpioValid(aDrvGpioPin_t index)
{
    if (index <= ADRV_PINNULL || index >= ADRV_PINMAX)
    {
        return -1; // 参数错误
    }

    uint8_t portIndex = ((uint32_t)index - 1) / 16;

    // 检查端口是否存在
    if (portIndex >= sizeof(gpioPortMap) / sizeof(gpioPortMap[0]) ||
        gpioPortMap[portIndex] == NULL)
    {
        return 0; // 无效
    }

    return 1; // 有效
}

// ==================== 系统信息函数实现 ====================

uint32_t aDrvGetChipId(void)
{
    return LL_DBGMCU_GetDeviceID();
}

uint32_t aDrvGetRevisionId(void)
{
    return LL_DBGMCU_GetRevisionID();
}

uint16_t aDrvGetFlashSize(void)
{
    // STM32H7系列Flash大小存储在0x1FF1E880地址
    return (*((uint16_t *)0x1FF1E880));
}

aDrvStatus_t aDrvGetUniqueId(uint8_t uid[12])
{
    if (uid == NULL)
    {
        return ADRV_INVALID_PARAM;
    }

    // STM32H7系列唯一ID存储在0x1FF1E800-0x1FF1E80B
    uint32_t *uidBase = (uint32_t *)0x1FF1E800;

    // 复制12字节的唯一ID
    for (int i = 0; i < 3; i++)
    {
        uint32_t word = uidBase[i];
        uid[i * 4 + 0] = (word >> 0) & 0xFF;
        uid[i * 4 + 1] = (word >> 8) & 0xFF;
        uid[i * 4 + 2] = (word >> 16) & 0xFF;
        uid[i * 4 + 3] = (word >> 24) & 0xFF;
    }

    return ADRV_OK;
}

// ==================== DMA解析函数实现 ====================

/**
 * @brief DMA stream 信息查找表
 * @note STM32H7: DMA1 × 8 streams + DMA2 × 8 streams
 */
static const aDrvDmaInfo_t g_dmaInfoTable[ADRV_DMA_CHANNEL_MAX] = {
    {DMA1, LL_DMA_STREAM_0},  // ADRV_DMA1_CHANNEL1
    {DMA1, LL_DMA_STREAM_1},  // ADRV_DMA1_CHANNEL2
    {DMA1, LL_DMA_STREAM_2},  // ADRV_DMA1_CHANNEL3
    {DMA1, LL_DMA_STREAM_3},  // ADRV_DMA1_CHANNEL4
    {DMA1, LL_DMA_STREAM_4},  // ADRV_DMA1_CHANNEL5
    {DMA1, LL_DMA_STREAM_5},  // ADRV_DMA1_CHANNEL6
    {DMA1, LL_DMA_STREAM_6},  // ADRV_DMA1_CHANNEL7
    {DMA1, LL_DMA_STREAM_7},  // ADRV_DMA1_CHANNEL8
    {DMA2, LL_DMA_STREAM_0},  // ADRV_DMA2_CHANNEL1
    {DMA2, LL_DMA_STREAM_1},  // ADRV_DMA2_CHANNEL2
    {DMA2, LL_DMA_STREAM_2},  // ADRV_DMA2_CHANNEL3
    {DMA2, LL_DMA_STREAM_3},  // ADRV_DMA2_CHANNEL4
    {DMA2, LL_DMA_STREAM_4},  // ADRV_DMA2_CHANNEL5
    {DMA2, LL_DMA_STREAM_5},  // ADRV_DMA2_CHANNEL6
    {DMA2, LL_DMA_STREAM_6},  // ADRV_DMA2_CHANNEL7
    {DMA2, LL_DMA_STREAM_7},  // ADRV_DMA2_CHANNEL8
};

aDrvStatus_t aDrvParseDma(aDrvDmaChannel_t index, aDrvDmaInfo_t *pDmaInfo)
{
    // 参数有效性检查
    if (pDmaInfo == NULL)
    {
        return ADRV_INVALID_PARAM;
    }

    // 检查索引范围
    if (index >= ADRV_DMA_CHANNEL_MAX)
    {
        return ADRV_INVALID_PARAM;
    }

    // 使能 DMA 时钟
    if (index < ADRV_DMA2_CHANNEL1)
    {
        LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);
    }
    else
    {
        LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA2);
    }

    // 复制DMA信息
    pDmaInfo->dma = g_dmaInfoTable[index].dma;
    pDmaInfo->channel = g_dmaInfoTable[index].channel;

    return ADRV_OK;
}

int32_t aDrvIsDmaValid(aDrvDmaChannel_t index)
{
    // 检查索引范围
    if (index >= ADRV_DMA_CHANNEL_MAX)
    {
        return -1; // 参数错误
    }

    // 检查DMA控制器是否存在
    if (g_dmaInfoTable[index].dma == NULL)
    {
        return 0; // 无效
    }

    return 1; // 有效
}

// ==================== 弱函数实现 ====================

__attribute__((weak)) void aDrvErrorHandler(uint32_t errorCode)
{
    // 默认错误处理：无限循环
    // 用户可以重新定义此函数来实现自定义错误处理
    (void)errorCode;
    while (1)
    {
        // 等待调试器或看门狗复位
    }
}
