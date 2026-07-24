#ifndef ADRV_HSEM_H
#define ADRV_HSEM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32h7xx_ll_hsem.h"
#include "stm32h7xx_ll_bus.h"
#include "aDrv_basic.h"

#define ADRV_HSEM_COREID_CM7   HSEM_CPU1_COREID
#define ADRV_HSEM_COREID_CM4   HSEM_CPU2_COREID

typedef enum {
    ADRV_HSEM_0, ADRV_HSEM_1, ADRV_HSEM_2, ADRV_HSEM_3,
    ADRV_HSEM_4, ADRV_HSEM_5, ADRV_HSEM_6, ADRV_HSEM_7,
    ADRV_HSEM_8, ADRV_HSEM_9, ADRV_HSEM_10, ADRV_HSEM_11,
    ADRV_HSEM_12, ADRV_HSEM_13, ADRV_HSEM_14, ADRV_HSEM_15,
    ADRV_HSEM_16, ADRV_HSEM_17, ADRV_HSEM_18, ADRV_HSEM_19,
    ADRV_HSEM_20, ADRV_HSEM_21, ADRV_HSEM_22, ADRV_HSEM_23,
    ADRV_HSEM_24, ADRV_HSEM_25, ADRV_HSEM_26, ADRV_HSEM_27,
    ADRV_HSEM_28, ADRV_HSEM_29, ADRV_HSEM_30, ADRV_HSEM_31,
    ADRV_HSEM_MAX
} aDrvHsemId_t;

typedef struct {
    uint32_t sem;
    uint32_t coreid;
    uint32_t procid;
} aDrvHsemHandle_t;

void      aDrvHsemClockEnable(void);
aDrvStatus_t aDrvHsemInit(aDrvHsemHandle_t *h, uint32_t sem, uint32_t coreid);

__STATIC_INLINE void aDrvHsemLock(aDrvHsemHandle_t *h)
{
    LL_HSEM_SetLock(HSEM, h->sem, h->procid);
}

__STATIC_INLINE void aDrvHsemRelease(aDrvHsemHandle_t *h)
{
    LL_HSEM_ReleaseLock(HSEM, h->sem, h->procid);
}

__STATIC_INLINE bool aDrvHsemIsLocked(aDrvHsemHandle_t *h)
{
    return LL_HSEM_GetStatus(HSEM, h->sem) != 0;
}

__STATIC_INLINE uint32_t aDrvHsemGetCoreId(aDrvHsemHandle_t *h)
{
    return (READ_REG(HSEM->R[h->sem]) & HSEM_R_COREID_Msk) >> HSEM_RLR_COREID_Pos;
}

__STATIC_INLINE void aDrvHsemReadR(aDrvHsemHandle_t *h, uint32_t *val)
{
    *val = READ_REG(HSEM->R[h->sem]);
}

__STATIC_INLINE void aDrvHsemEnableIrq_C1(uint32_t sem_mask)
{
    SET_BIT(HSEM->C1IER, sem_mask);
}

__STATIC_INLINE void aDrvHsemEnableIrq_C2(uint32_t sem_mask)
{
    SET_BIT(HSEM->C2IER, sem_mask);
}

__STATIC_INLINE void aDrvHsemClearIrq_C1(uint32_t sem_mask)
{
    WRITE_REG(HSEM->C1ICR, sem_mask);
}

__STATIC_INLINE void aDrvHsemClearIrq_C2(uint32_t sem_mask)
{
    WRITE_REG(HSEM->C2ICR, sem_mask);
}

#ifdef __cplusplus
}
#endif

#endif
