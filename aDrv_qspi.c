#include "aDrv_qspi.h"
#include "stm32h7xx_ll_bus.h"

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

static void prv_send_cmd(QUADSPI_TypeDef *q, aDrvQspiCmd_t *cmd)
{
    uint32_t ccr = cmd->Instruction & 0xFF;
    ccr |= cmd->InstructionMode;
    ccr |= cmd->AddressMode;
    ccr |= cmd->AddressSize;
    ccr |= cmd->AlternateByteMode;
    ccr |= cmd->AlternateBytesSize;
    ccr |= cmd->DataMode;
    ccr |= cmd->DdrMode;
    ccr |= cmd->SIOOMode;
    ccr |= (cmd->DummyCycles << 18);
    ccr |= cmd->FunctionalMode;

    q->DLR = cmd->NbData;
    q->AR  = cmd->Address;
    q->ABR = cmd->AlternateBytes;
    q->CCR = ccr;
}

static int prv_poll_tcf(QUADSPI_TypeDef *q, uint32_t timeout)
{
    while (timeout--)
    {
        if (q->SR & QUADSPI_SR_TCF)
        {
            q->FCR = QUADSPI_FCR_CTCF;
            return 1;
        }
    }
    return 0;
}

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

    handle->Instance = NULL;
    handle->qspiId = ADRV_QSPI_MAX;
    handle->init_ok = 0;

    handle->clkPinInfo = (aDrvGpioInfo_t){NULL, 0, 0, 0};
    handle->csPinInfo  = (aDrvGpioInfo_t){NULL, 0, 0, 0};
    handle->io0PinInfo = (aDrvGpioInfo_t){NULL, 0, 0, 0};
    handle->io1PinInfo = (aDrvGpioInfo_t){NULL, 0, 0, 0};
    handle->io2PinInfo = (aDrvGpioInfo_t){NULL, 0, 0, 0};
    handle->io3PinInfo = (aDrvGpioInfo_t){NULL, 0, 0, 0};
}

aDrvStatus_t aDrvQspiInitStatic(const aDrvQspiConfig_t *config, aDrvQspiHandle_t *handle)
{
    if (config == NULL || handle == NULL)
        return ADRV_INVALID_PARAM;

    aDrvQspiHandleStructInit(handle);

    handle->Instance = QUADSPI;
    handle->qspiId = ADRV_QSPI_1;

    prv_EnableClock();

    if (prv_ConfigGpio(config, handle) != ADRV_OK)
    {
        prv_DisableClock();
        return ADRV_INVALID_PARAM;
    }

    QUADSPI_TypeDef *q = QUADSPI;

    q->CR = 0;
    q->CR = ((config->clockPrescaler & 0xFF) << 24)
          | ((config->fifoThreshold & 0x1F) << 8)
          | (config->sampleShifting ? QUADSPI_CR_SSHIFT : 0)
          | (config->dualFlash ? QUADSPI_CR_DFM : 0);

    q->DCR = ((config->flashSize & 0x1F) << 16)
           | ((config->chipSelectHighTime & 0x7) << 8)
           | (config->clockMode ? QUADSPI_DCR_CKMODE : 0);

    q->FCR = QUADSPI_FCR_CTCF | QUADSPI_FCR_CTEF | QUADSPI_FCR_CSMF | QUADSPI_FCR_CTOF;

    q->CR |= QUADSPI_CR_EN;

    handle->init_ok = 1;
    return ADRV_OK;
}

aDrvStatus_t aDrvQspiDeInitStatic(aDrvQspiHandle_t *handle)
{
    if (handle == NULL || handle->Instance == NULL)
        return ADRV_INVALID_PARAM;

    QUADSPI_TypeDef *q = handle->Instance;
    q->CR &= ~QUADSPI_CR_EN;

    prv_DeInitGpio(handle);
    prv_DisableClock();

    handle->Instance = NULL;
    handle->init_ok = 0;

    return ADRV_OK;
}

aDrvStatus_t aDrvQspiCommand(aDrvQspiHandle_t *handle, aDrvQspiCmd_t *cmd)
{
    if (handle == NULL || handle->init_ok == 0 || cmd == NULL)
        return ADRV_INVALID_PARAM;

    QUADSPI_TypeDef *q = handle->Instance;

    q->FCR = QUADSPI_FCR_CTCF | QUADSPI_FCR_CTEF;

    prv_send_cmd(q, cmd);

    if (cmd->NbData == 0)
    {
        if (!prv_poll_tcf(q, ADRV_QSPI_TIMEOUT_DEFAULT))
            return ADRV_TIMEOUT;
    }

    return ADRV_OK;
}

aDrvStatus_t aDrvQspiTransmit(aDrvQspiHandle_t *handle, const uint8_t *data, uint32_t len)
{
    if (handle == NULL || handle->init_ok == 0 || data == NULL || len == 0)
        return ADRV_INVALID_PARAM;

    QUADSPI_TypeDef *q = handle->Instance;
    uint32_t i;

    for (i = 0; i < len; i++)
    {
        uint32_t timeout = ADRV_QSPI_TIMEOUT_DEFAULT;
        while ((q->SR & QUADSPI_SR_FTF) == 0)
        {
            if (--timeout == 0)
                return ADRV_TIMEOUT;
        }
        *(volatile uint8_t *)&q->DR = data[i];
    }

    if (!prv_poll_tcf(q, ADRV_QSPI_TIMEOUT_DEFAULT))
        return ADRV_TIMEOUT;

    return ADRV_OK;
}

aDrvStatus_t aDrvQspiReceive(aDrvQspiHandle_t *handle, uint8_t *data, uint32_t len)
{
    if (handle == NULL || handle->init_ok == 0 || data == NULL || len == 0)
        return ADRV_INVALID_PARAM;

    QUADSPI_TypeDef *q = handle->Instance;
    uint32_t i;

    for (i = 0; i < len; i++)
    {
        uint32_t timeout = ADRV_QSPI_TIMEOUT_DEFAULT;
        while ((q->SR & QUADSPI_SR_FTF) == 0)
        {
            if (--timeout == 0)
                return ADRV_TIMEOUT;
        }
        data[i] = (uint8_t)q->DR;
    }

    if (!prv_poll_tcf(q, ADRV_QSPI_TIMEOUT_DEFAULT))
        return ADRV_TIMEOUT;

    return ADRV_OK;
}
