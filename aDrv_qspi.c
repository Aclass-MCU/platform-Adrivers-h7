#include "aDrv_qspi.h"
#include "stm32h7xx_ll_bus.h"
#include <string.h>
#include <stdio.h>

static void prv_EnableClock(void)
{
    LL_AHB3_GRP1_EnableClock(LL_AHB3_GRP1_PERIPH_QSPI);
    LL_AHB3_GRP1_ForceReset(LL_AHB3_GRP1_PERIPH_QSPI);
    LL_AHB3_GRP1_ReleaseReset(LL_AHB3_GRP1_PERIPH_QSPI);
}

static void prv_DisableClock(void)
{
    LL_AHB3_GRP1_DisableClock(LL_AHB3_GRP1_PERIPH_QSPI);
}

static aDrvStatus_t prv_ConfigGpio(const aDrvQspiConfig_t *config, aDrvQspiHandle_t *handle)
{
    LL_GPIO_InitTypeDef gpio_init;

    LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOF);
    LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOE);
    LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOG);

    LL_GPIO_StructInit(&gpio_init);
    gpio_init.Mode = LL_GPIO_MODE_ALTERNATE;
    gpio_init.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
    gpio_init.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio_init.Pull = LL_GPIO_PULL_NO;

    if (aDrvParseGpio(config->clkPin, &handle->clkPinInfo) != ADRV_OK)
        return ADRV_INVALID_PARAM;
    gpio_init.Pin = handle->clkPinInfo.pinMask;
    gpio_init.Alternate = config->clkAF;
    LL_GPIO_Init(handle->clkPinInfo.port, &gpio_init);

    if (aDrvParseGpio(config->csPin, &handle->csPinInfo) != ADRV_OK)
        return ADRV_INVALID_PARAM;
    handle->csAF = config->csAF;
    gpio_init.Pin = handle->csPinInfo.pinMask;
    gpio_init.Alternate = config->csAF;
    gpio_init.Pull = LL_GPIO_PULL_UP;
    LL_GPIO_Init(handle->csPinInfo.port, &gpio_init);
    gpio_init.Pull = LL_GPIO_PULL_NO;

    if (aDrvParseGpio(config->io0Pin, &handle->io0PinInfo) != ADRV_OK)
        return ADRV_INVALID_PARAM;
    gpio_init.Pin = handle->io0PinInfo.pinMask;
    gpio_init.Alternate = config->io0AF;
    LL_GPIO_Init(handle->io0PinInfo.port, &gpio_init);

    if (aDrvParseGpio(config->io1Pin, &handle->io1PinInfo) != ADRV_OK)
        return ADRV_INVALID_PARAM;
    gpio_init.Pin = handle->io1PinInfo.pinMask;
    gpio_init.Alternate = config->io1AF;
    LL_GPIO_Init(handle->io1PinInfo.port, &gpio_init);

    if (aDrvParseGpio(config->io2Pin, &handle->io2PinInfo) != ADRV_OK)
        return ADRV_INVALID_PARAM;
    gpio_init.Pin = handle->io2PinInfo.pinMask;
    gpio_init.Alternate = config->io2AF;
    LL_GPIO_Init(handle->io2PinInfo.port, &gpio_init);

    if (aDrvParseGpio(config->io3Pin, &handle->io3PinInfo) != ADRV_OK)
        return ADRV_INVALID_PARAM;
    gpio_init.Pin = handle->io3PinInfo.pinMask;
    gpio_init.Alternate = config->io3AF;
    LL_GPIO_Init(handle->io3PinInfo.port, &gpio_init);

    return ADRV_OK;
}

static void prv_DeInitGpio(aDrvQspiHandle_t *handle)
{
    LL_GPIO_InitTypeDef gpio_init;
    LL_GPIO_StructInit(&gpio_init);
    gpio_init.Mode = LL_GPIO_MODE_ANALOG;
    gpio_init.Speed = LL_GPIO_SPEED_FREQ_LOW;
    gpio_init.Pull = LL_GPIO_PULL_NO;
    gpio_init.OutputType = LL_GPIO_OUTPUT_PUSHPULL;

    gpio_init.Pin = handle->clkPinInfo.pinMask;
    LL_GPIO_Init(handle->clkPinInfo.port, &gpio_init);

    gpio_init.Pin = handle->csPinInfo.pinMask;
    LL_GPIO_Init(handle->csPinInfo.port, &gpio_init);

    gpio_init.Pin = handle->io0PinInfo.pinMask;
    LL_GPIO_Init(handle->io0PinInfo.port, &gpio_init);

    gpio_init.Pin = handle->io1PinInfo.pinMask;
    LL_GPIO_Init(handle->io1PinInfo.port, &gpio_init);

    gpio_init.Pin = handle->io2PinInfo.pinMask;
    LL_GPIO_Init(handle->io2PinInfo.port, &gpio_init);

    gpio_init.Pin = handle->io3PinInfo.pinMask;
    LL_GPIO_Init(handle->io3PinInfo.port, &gpio_init);
}

/* HAL MSP callbacks — empty, GPIO/clock done in aDrv */
void HAL_QSPI_MspInit(QSPI_HandleTypeDef *hqspi)
{
    (void)hqspi;
}

void HAL_QSPI_MspDeInit(QSPI_HandleTypeDef *hqspi)
{
    (void)hqspi;
}

/* ------------------------------------------------------------------ */
/*  Public API                                                         */
/* ------------------------------------------------------------------ */

void aDrvQspiConfigStructInit(aDrvQspiConfig_t *config)
{
    if (config == NULL) return;

    config->qspiId = ADRV_QSPI_1;

    config->clockPrescaler     = 4;
    config->fifoThreshold      = 1;
    config->sampleShifting     = 0;
    config->flashSize          = 25;
    config->chipSelectHighTime = 2;
    config->clockMode          = 0;
    config->dualFlash          = 0;

    config->clkPin  = ADRV_PINNULL;
    config->csPin   = ADRV_PINNULL;
    config->io0Pin  = ADRV_PINNULL;
    config->io1Pin  = ADRV_PINNULL;
    config->io2Pin  = ADRV_PINNULL;
    config->io3Pin  = ADRV_PINNULL;
    config->clkAF  = 0;
    config->csAF   = 0;
    config->io0AF  = 0;
    config->io1AF  = 0;
    config->io2AF  = 0;
    config->io3AF  = 0;
}

void aDrvQspiHandleStructInit(aDrvQspiHandle_t *handle)
{
    if (handle == NULL) return;

    memset(handle, 0, sizeof(*handle));
    handle->qspiId = ADRV_QSPI_MAX;
    handle->init_ok = 0;
}

aDrvStatus_t aDrvQspiInitStatic(const aDrvQspiConfig_t *config, aDrvQspiHandle_t *handle)
{
    if (config == NULL || handle == NULL)
        return ADRV_INVALID_PARAM;

    aDrvQspiHandleStructInit(handle);

    handle->hal.Instance = QUADSPI;
    handle->qspiId = ADRV_QSPI_1;

    prv_EnableClock();

    if (prv_ConfigGpio(config, handle) != ADRV_OK)
    {
        prv_DisableClock();
        return ADRV_INVALID_PARAM;
    }

    QUADSPI_TypeDef *q = QUADSPI;
    q->FCR = QUADSPI_FCR_CTCF | QUADSPI_FCR_CTEF | QUADSPI_FCR_CSMF | QUADSPI_FCR_CTOF;

    handle->hal.Init.ClockPrescaler     = config->clockPrescaler;
    handle->hal.Init.FifoThreshold      = config->fifoThreshold;
    handle->hal.Init.SampleShifting     = config->sampleShifting ? QSPI_SAMPLE_SHIFTING_HALFCYCLE
                                                                  : QSPI_SAMPLE_SHIFTING_NONE;
    handle->hal.Init.FlashSize          = config->flashSize;
    handle->hal.Init.ChipSelectHighTime = config->chipSelectHighTime;
    handle->hal.Init.ClockMode          = config->clockMode ? QSPI_CLOCK_MODE_3 : QSPI_CLOCK_MODE_0;
    handle->hal.Init.FlashID            = QSPI_FLASH_ID_1;
    handle->hal.Init.DualFlash          = config->dualFlash ? QSPI_DUALFLASH_ENABLE : QSPI_DUALFLASH_DISABLE;

    if (HAL_QSPI_Init(&handle->hal) != HAL_OK)
    {
        prv_DisableClock();
        return ADRV_ERROR;
    }

    handle->init_ok = 1;
    return ADRV_OK;
}

aDrvStatus_t aDrvQspiDeInitStatic(aDrvQspiHandle_t *handle)
{
    if (handle == NULL || handle->init_ok == 0)
        return ADRV_INVALID_PARAM;

    HAL_QSPI_DeInit(&handle->hal);

    prv_DeInitGpio(handle);
    prv_DisableClock();

    handle->init_ok = 0;
    return ADRV_OK;
}

/* ------------------------------------------------------------------ */

static void qspi_dbg(uint8_t ins, uint32_t addr, uint32_t nb, uint32_t rx)
{
    QUADSPI_TypeDef *q = QUADSPI;
    printf("CCR=0x%08lX DLR=%lu AR=0x%08lX SR=0x%08lX CR=0x%08lX\n",
           q->CCR, q->DLR, q->AR, q->SR, q->CR);
    printf("postCCR SR=0x%08lX BUSY=%d CR=0x%08lX\n",
           q->SR, (q->SR & QUADSPI_SR_BUSY) ? 1 : 0, q->CR);
    printf("aDbg: ins=0x%02X nb=%lu rx=%lu\n", ins, nb, rx);
}

aDrvStatus_t aDrvQspiCommand(aDrvQspiHandle_t *handle, aDrvQspiCmd_t *cmd)
{
    if (handle == NULL || handle->init_ok == 0 || cmd == NULL)
        return ADRV_INVALID_PARAM;

    QSPI_CommandTypeDef hcmd;

    hcmd.Instruction          = cmd->Instruction & 0xFF;
    hcmd.Address              = cmd->Address;
    hcmd.AlternateBytes       = cmd->AlternateBytes;
    hcmd.AddressSize          = cmd->AddressSize;
    hcmd.AlternateBytesSize   = cmd->AlternateBytesSize;
    hcmd.DummyCycles          = cmd->DummyCycles;
    hcmd.InstructionMode      = cmd->InstructionMode;
    hcmd.AddressMode          = cmd->AddressMode;
    hcmd.AlternateByteMode    = cmd->AlternateByteMode;
    hcmd.DataMode             = cmd->DataMode;
    hcmd.NbData               = cmd->NbData;
    hcmd.DdrMode              = cmd->DdrMode;
    hcmd.DdrHoldHalfCycle     = QSPI_DDR_HHC_ANALOG_DELAY;
    hcmd.SIOOMode             = cmd->SIOOMode;

    HAL_StatusTypeDef hs = HAL_QSPI_Command(&handle->hal, &hcmd, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);

    qspi_dbg(cmd->Instruction, cmd->Address, cmd->NbData,
             (cmd->FunctionalMode == ADRV_QSPI_FMODE_INDIRECT_READ) ? cmd->NbData : 0);

    if (hs != HAL_OK)
        return (hs == HAL_TIMEOUT) ? ADRV_TIMEOUT : ADRV_ERROR;

    return ADRV_OK;
}

aDrvStatus_t aDrvQspiTransmit(aDrvQspiHandle_t *handle, const uint8_t *data, uint32_t len)
{
    if (handle == NULL || handle->init_ok == 0 || data == NULL || len == 0)
        return ADRV_INVALID_PARAM;

    HAL_StatusTypeDef hs = HAL_QSPI_Transmit(&handle->hal, (uint8_t *)data, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    return (hs == HAL_OK) ? ADRV_OK : ADRV_TIMEOUT;
}

aDrvStatus_t aDrvQspiReceive(aDrvQspiHandle_t *handle, uint8_t *data, uint32_t len)
{
    if (handle == NULL || handle->init_ok == 0 || data == NULL || len == 0)
        return ADRV_INVALID_PARAM;

    HAL_StatusTypeDef hs = HAL_QSPI_Receive(&handle->hal, data, HAL_QSPI_TIMEOUT_DEFAULT_VALUE);
    return (hs == HAL_OK) ? ADRV_OK : ADRV_TIMEOUT;
}

/* ------------------------------------------------------------------ */
/*  CS manual / auto  (LL GPIO, no HAL)                                */
/* ------------------------------------------------------------------ */

void aDrvQspiCsManual(aDrvQspiHandle_t *handle, bool low)
{
    if (handle == NULL || handle->init_ok == 0) return;

    LL_GPIO_InitTypeDef gpio_init = {0};
    gpio_init.Pin       = handle->csPinInfo.pinMask;
    gpio_init.Mode      = LL_GPIO_MODE_OUTPUT;
    gpio_init.Speed     = LL_GPIO_SPEED_FREQ_VERY_HIGH;
    gpio_init.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio_init.Pull      = LL_GPIO_PULL_NO;
    LL_GPIO_Init(handle->csPinInfo.port, &gpio_init);

    if (low)
        LL_GPIO_ResetOutputPin(handle->csPinInfo.port, handle->csPinInfo.pinMask);
    else
        LL_GPIO_SetOutputPin(handle->csPinInfo.port, handle->csPinInfo.pinMask);
}

void aDrvQspiCsAuto(aDrvQspiHandle_t *handle)
{
    if (handle == NULL || handle->init_ok == 0) return;

    LL_GPIO_InitTypeDef gpio_init = {0};
    gpio_init.Pin       = handle->csPinInfo.pinMask;
    gpio_init.Mode      = LL_GPIO_MODE_ALTERNATE;
    gpio_init.Speed     = LL_GPIO_SPEED_FREQ_VERY_HIGH;
    gpio_init.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio_init.Pull      = LL_GPIO_PULL_UP;
    gpio_init.Alternate = handle->csAF;
    LL_GPIO_Init(handle->csPinInfo.port, &gpio_init);
}
