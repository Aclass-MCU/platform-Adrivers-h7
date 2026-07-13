# ═══════════════════════════════════════════════════════
# HAL/LL OBJECT 库 — 由 aDrv/CMakeLists.txt add_subdirectory
# ═══════════════════════════════════════════════════════
add_library(hal_sources OBJECT)

target_sources(hal_sources PRIVATE
    # ── 始终编译（RCC 依赖 GPIO）──
    Src/stm32h7xx_hal.c
    Src/stm32h7xx_hal_cortex.c
    Src/stm32h7xx_hal_rcc.c
    Src/stm32h7xx_hal_rcc_ex.c
    Src/stm32h7xx_hal_gpio.c
)

if(ADRV_HAL_FLASH)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_flash.c
        Src/stm32h7xx_hal_flash_ex.c
    )
endif()
if(ADRV_HAL_PWR)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_pwr.c
        Src/stm32h7xx_hal_pwr_ex.c
    )
endif()
if(ADRV_HAL_GPIO)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_gpio.c
    )
endif()
if(ADRV_HAL_EXTI)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_exti.c
    )
endif()
if(ADRV_HAL_DMA)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_dma.c
        Src/stm32h7xx_hal_dma_ex.c
    )
endif()
if(ADRV_HAL_MDMA)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_mdma.c
    )
endif()
if(ADRV_HAL_DMA2D)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_dma2d.c
    )
endif()
if(ADRV_HAL_HSEM)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_hsem.c
    )
endif()
if(ADRV_HAL_RAMECC)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_ramecc.c
    )
endif()
if(ADRV_HAL_TIM)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_tim.c
        Src/stm32h7xx_hal_tim_ex.c
    )
endif()
if(ADRV_HAL_LPTIM)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_lptim.c
    )
endif()
if(ADRV_HAL_HRTIM)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_hrtim.c
    )
endif()
if(ADRV_HAL_IWDG)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_iwdg.c
    )
endif()
if(ADRV_HAL_WWDG)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_wwdg.c
    )
endif()
if(ADRV_HAL_UART)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_uart.c
        Src/stm32h7xx_hal_uart_ex.c
    )
endif()
if(ADRV_HAL_USART)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_usart.c
        Src/stm32h7xx_hal_usart_ex.c
    )
endif()
if(ADRV_HAL_SPI)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_spi.c
        Src/stm32h7xx_hal_spi_ex.c
    )
endif()
if(ADRV_HAL_I2S)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_i2s.c
        Src/stm32h7xx_hal_i2s_ex.c
    )
endif()
if(ADRV_HAL_I2C)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_i2c.c
        Src/stm32h7xx_hal_i2c_ex.c
    )
endif()
if(ADRV_HAL_FDCAN)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_fdcan.c
    )
endif()
if(ADRV_HAL_ADC)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_adc.c
        Src/stm32h7xx_hal_adc_ex.c
    )
endif()
if(ADRV_HAL_DAC)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_dac.c
        Src/stm32h7xx_hal_dac_ex.c
    )
endif()
if(ADRV_HAL_COMP)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_comp.c
    )
endif()
if(ADRV_HAL_OPAMP)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_opamp.c
        Src/stm32h7xx_hal_opamp_ex.c
    )
endif()
if(ADRV_HAL_CORDIC)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_cordic.c
    )
endif()
if(ADRV_HAL_FMAC)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_fmac.c
    )
endif()
if(ADRV_HAL_QSPI)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_qspi.c
        Src/stm32h7xx_hal_ospi.c
    )
endif()
if(ADRV_HAL_SAI)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_sai.c
        Src/stm32h7xx_hal_sai_ex.c
    )
endif()
if(ADRV_HAL_ETH)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_eth.c
        Src/stm32h7xx_hal_eth_ex.c
    )
endif()
if(ADRV_HAL_RTC)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_hal_rtc.c
        Src/stm32h7xx_hal_rtc_ex.c
    )
endif()

# ── LL 驱动（低层驱动）──
if(ADRV_LL)
    target_sources(hal_sources PRIVATE
        Src/stm32h7xx_ll_adc.c
        Src/stm32h7xx_ll_bdma.c
        Src/stm32h7xx_ll_comp.c
        Src/stm32h7xx_ll_cordic.c
        Src/stm32h7xx_ll_crc.c
        Src/stm32h7xx_ll_crs.c
        Src/stm32h7xx_ll_dac.c
        Src/stm32h7xx_ll_delayblock.c
        Src/stm32h7xx_ll_dma.c
        Src/stm32h7xx_ll_dma2d.c
        Src/stm32h7xx_ll_exti.c
        Src/stm32h7xx_ll_fmac.c
        Src/stm32h7xx_ll_fmc.c
        Src/stm32h7xx_ll_gpio.c
        Src/stm32h7xx_ll_hrtim.c
        Src/stm32h7xx_ll_i2c.c
        Src/stm32h7xx_ll_lptim.c
        Src/stm32h7xx_ll_lpuart.c
        Src/stm32h7xx_ll_mdma.c
        Src/stm32h7xx_ll_opamp.c
        Src/stm32h7xx_ll_pwr.c
        Src/stm32h7xx_ll_rcc.c
        Src/stm32h7xx_ll_rng.c
        Src/stm32h7xx_ll_rtc.c
        Src/stm32h7xx_ll_sdmmc.c
        Src/stm32h7xx_ll_spi.c
        Src/stm32h7xx_ll_swpmi.c
        Src/stm32h7xx_ll_tim.c
        Src/stm32h7xx_ll_usart.c
        Src/stm32h7xx_ll_usb.c
        Src/stm32h7xx_ll_utils.c
    )
endif()

target_sources(hal_sources PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/Inc
        ${HAL_CONF_DIR}
        ${ADRV_CONF_DIR}
)

target_link_libraries(hal_sources PUBLIC aCore)

target_compile_definitions(hal_sources PUBLIC USE_HAL_DRIVER)

add_gcc_options(hal_sources)
