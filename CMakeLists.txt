cmake_minimum_required(VERSION 3.23)

# ═══════════════════════════════════════════════════════
# aDrv 自有源文件
# ═══════════════════════════════════════════════════════
set(ADRV_SOURCES
    aDrv.c
    aDrv_can.c
    aDrv_basic.c
    aDrv_usart.c
    aDrv_qspi.c
    aDrv_hsem.c
)

# ── 外设开关默认值（adrv_hal_defaults.cmake → aDrv_config.cmake 覆盖）─
include(${CMAKE_CURRENT_SOURCE_DIR}/config/adrv_hal_defaults.cmake)
include(${CMAKE_SOURCE_DIR}/config/aDrv_config.cmake OPTIONAL)

# ── HAL/LL OBJECT 库 ──────────────────────────────────
set(HAL_CONF_DIR "${CMAKE_BINARY_DIR}/hal_config")
set(ADRV_CONF_DIR "${CMAKE_BINARY_DIR}/adrv_config")
add_subdirectory(STM32H7xx_HAL_Driver)

# ── 生成 stm32h7xx_hal_conf.h ─────────────────────────
set(HAL_CONF_DIR "${CMAKE_BINARY_DIR}/hal_config")
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/STM32H7xx_HAL_Driver/config/stm32h7xx_hal_conf.h.in
    ${HAL_CONF_DIR}/stm32h7xx_hal_conf.h
    @ONLY)

# ── 生成 aDrv_clock_config.h ─────────────────────────
set(ADRV_CONF_DIR "${CMAKE_BINARY_DIR}/adrv_config")
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config/aDrv_clock_config.h.in
    ${ADRV_CONF_DIR}/aDrv_clock_config.h
    @ONLY)

# ═══════════════════════════════════════════════════════
# aDrv 库
# ═══════════════════════════════════════════════════════
set(ADRV_PUBLIC_HEADERS
    inc/aDrv.h
    inc/aDrv_basic.h
    inc/aDrv_can.h
    inc/aDrv_dma.h
    inc/aDrv_gpio.h
    inc/aDrv_hsem.h
    inc/aDrv_qspi.h
    inc/aDrv_spi.h
    inc/aDrv_usart.h
)

add_library(aDrv STATIC ${ADRV_SOURCES})

target_sources(aDrv PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/inc
    FILES ${ADRV_PUBLIC_HEADERS}
)

target_sources(aDrv PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
        ${HAL_CONF_DIR}
        ${ADRV_CONF_DIR}
    FILES
        ${HAL_CONF_DIR}/stm32h7xx_hal_conf.h
        ${ADRV_CONF_DIR}/aDrv_clock_config.h
)

target_link_libraries(aDrv PUBLIC hal_sources aCore)

install(TARGETS aDrv
    ARCHIVE   DESTINATION lib
    FILE_SET HEADERS DESTINATION include/aDrv
)
