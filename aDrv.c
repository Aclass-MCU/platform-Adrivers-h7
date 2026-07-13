/**
 ******************************************************************************
 * @file       aDrv.c
 * @brief      aDrv核心初始化模块实现 (STM32H745)
 ******************************************************************************
 */
#include "stm32h7xx_hal.h"
#include "aDrv_basic.h"
#include "aDrv_clock_config.h"

static void SystemClock_Config(void);

void aDrvInit(void)
{
    HAL_Init();
    SystemClock_Config();
}

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_PWR_VOLTAGESCALING_CONFIG(ADRV_CLK_VOS_SCALE);

    RCC_OscInitStruct.OscillatorType = ADRV_CLK_OSCILLATOR_TYPE;
    RCC_OscInitStruct.HSEState         = ADRV_CLK_HSE_STATE;
    RCC_OscInitStruct.PLL.PLLState     = ADRV_CLK_PLL_STATE;
    RCC_OscInitStruct.PLL.PLLSource    = ADRV_CLK_PLL_SOURCE;
    RCC_OscInitStruct.PLL.PLLM         = ADRV_CLK_PLLM;
    RCC_OscInitStruct.PLL.PLLN         = ADRV_CLK_PLLN;
    RCC_OscInitStruct.PLL.PLLP         = ADRV_CLK_PLLP;
    RCC_OscInitStruct.PLL.PLLQ         = ADRV_CLK_PLLQ;
    RCC_OscInitStruct.PLL.PLLR         = ADRV_CLK_PLLR;
    RCC_OscInitStruct.PLL.PLLRGE       = ADRV_CLK_PLLRGE;
    RCC_OscInitStruct.PLL.PLLVCOSEL    = ADRV_CLK_PLLVCOSEL;
    RCC_OscInitStruct.PLL.PLLFRACN     = ADRV_CLK_PLLFRACN;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2
                                | RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
    RCC_ClkInitStruct.SYSCLKSource   = ADRV_CLK_SYSCLK_SOURCE;
    RCC_ClkInitStruct.SYSCLKDivider  = ADRV_CLK_SYSCLK_DIV;
    RCC_ClkInitStruct.AHBCLKDivider  = ADRV_CLK_HCLK_DIV;
    RCC_ClkInitStruct.APB1CLKDivider = ADRV_CLK_APB1_DIV;
    RCC_ClkInitStruct.APB2CLKDivider = ADRV_CLK_APB2_DIV;
    RCC_ClkInitStruct.APB3CLKDivider = ADRV_CLK_APB3_DIV;
    RCC_ClkInitStruct.APB4CLKDivider = ADRV_CLK_APB4_DIV;

    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, ADRV_CLK_FLASH_LATENCY);
}

void HAL_MspInit(void)
{
    __HAL_RCC_SYSCFG_CLK_ENABLE();
}

