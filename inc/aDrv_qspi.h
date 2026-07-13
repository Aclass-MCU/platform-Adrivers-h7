#ifndef ADRV_QSPI_H
#define ADRV_QSPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "aDrv_basic.h"

#define ADRV_QSPI_TIMEOUT_DEFAULT   5000000UL

typedef enum
{
    ADRV_QSPI_1 = 0,
    ADRV_QSPI_MAX
} aDrvQspiId_t;

typedef struct
{
    aDrvQspiId_t  qspiId;

    uint32_t clockPrescaler;
    uint32_t fifoThreshold;
    uint32_t sampleShifting;
    uint32_t flashSize;
    uint32_t chipSelectHighTime;
    uint32_t clockMode;
    uint32_t dualFlash;

    aDrvGpioPin_t clkPin;
    aDrvGpioPin_t csPin;
    aDrvGpioPin_t io0Pin;
    aDrvGpioPin_t io1Pin;
    aDrvGpioPin_t io2Pin;
    aDrvGpioPin_t io3Pin;
    uint8_t clkAF;
    uint8_t csAF;
    uint8_t io0AF;
    uint8_t io1AF;
    uint8_t io2AF;
    uint8_t io3AF;
} aDrvQspiConfig_t;

typedef struct
{
    QUADSPI_TypeDef *Instance;
    aDrvQspiId_t     qspiId;
    uint8_t          init_ok;

    aDrvGpioInfo_t clkPinInfo;
    aDrvGpioInfo_t csPinInfo;
    aDrvGpioInfo_t io0PinInfo;
    aDrvGpioInfo_t io1PinInfo;
    aDrvGpioInfo_t io2PinInfo;
    aDrvGpioInfo_t io3PinInfo;
} aDrvQspiHandle_t;

#define ADRV_QSPI_FMODE_INDIRECT_WRITE  0
#define ADRV_QSPI_FMODE_INDIRECT_READ   QUADSPI_CCR_FMODE_0

typedef struct
{
    uint32_t Instruction;
    uint32_t InstructionMode;
    uint32_t Address;
    uint32_t AddressSize;
    uint32_t AddressMode;
    uint32_t AlternateBytes;
    uint32_t AlternateBytesSize;
    uint32_t AlternateByteMode;
    uint32_t DataMode;
    uint32_t NbData;
    uint32_t DummyCycles;
    uint32_t DdrMode;
    uint32_t SIOOMode;
    uint32_t FunctionalMode;
} aDrvQspiCmd_t;

void aDrvQspiConfigStructInit(aDrvQspiConfig_t *config);
void aDrvQspiHandleStructInit(aDrvQspiHandle_t *handle);

aDrvStatus_t aDrvQspiInitStatic(const aDrvQspiConfig_t *config, aDrvQspiHandle_t *handle);
aDrvStatus_t aDrvQspiDeInitStatic(aDrvQspiHandle_t *handle);

aDrvStatus_t aDrvQspiCommand(aDrvQspiHandle_t *handle, aDrvQspiCmd_t *cmd);
aDrvStatus_t aDrvQspiTransmit(aDrvQspiHandle_t *handle, const uint8_t *data, uint32_t len);
aDrvStatus_t aDrvQspiReceive(aDrvQspiHandle_t *handle, uint8_t *data, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* ADRV_QSPI_H */
