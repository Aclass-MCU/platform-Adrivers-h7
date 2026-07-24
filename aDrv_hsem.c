#include "aDrv_hsem.h"

void aDrvHsemClockEnable(void)
{
    LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_HSEM);
}

aDrvStatus_t aDrvHsemInit(aDrvHsemHandle_t *h, uint32_t sem, uint32_t coreid)
{
    if (!h || sem > 31)
        return ADRV_INVALID_PARAM;

    aDrvHsemClockEnable();

    h->sem    = sem;
    h->coreid = coreid;
    h->procid = 0;

    return ADRV_OK;
}
