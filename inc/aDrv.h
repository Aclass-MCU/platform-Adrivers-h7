/**
 * @file aDrv_basic.h
 * @brief STM32G0 aDrv层基础定义和功能头文件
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
 * - v2.0 (2025): 完整的基础驱动框架，支持STM32G0系列
 */

#ifndef ADRV_H
#define ADRV_H

#ifdef __cplusplus
extern "C"
{
#endif

    // ==================== 包含文件 ====================
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

    /**
     * @brief aDrv初始化
     * @retval aDrv状态
     */
    void aDrvInit(void);

#ifdef __cplusplus
}
#endif

#endif /* ADRV_H */