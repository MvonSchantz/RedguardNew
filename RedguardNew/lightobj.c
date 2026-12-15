
#include "redguard.h"
#include "lightobj.h"

#include "memory.h"

#include "map.h"

#include "speed.h"

#include "main.h"

#include "fxlights.h"

#include "vector.h"

// Address: 0x00084314
// Address: 0x00084314
void UpdateLightAnimation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;
    int16_t wFrameStep;

    pvLight = pvObject->pvLight;
    if (pvLight == NULL)
    {
        return;
    }

    if (pvLight->bLightOnRequest != 0)
    {
        pvLight->bLightOn = 1;
    }

    if (pvLight->bLightOn == 0)
    {
        pvLight->bLightOffFrames += (unsigned char)recFrameRateState1A461C.iFrameStep;
        if (pvLight->bLightOffFrames > 32)
        {
            --recMapSystemState1A37AE.iLightBlockCount1A37EA;
            recMapSystemState1A37AE.iLightBlockBytes1A380E -= (int)sizeof(LightBlock);
            FreeMemory(pvLight);
            pvObject->pvLight = NULL;
        }
        return;
    }

    wFrameStep = (int16_t)recFrameRateState1A461C.iFrameStep;

    if (pvLight->wFlickerAmount != 0)
    {
        pvLight->wFlickerTimer = (int16_t)(pvLight->wFlickerTimer + wFrameStep);
        if (pvLight->wFlickerTimer >= pvLight->wFlickerInterval)
        {
            pvLight->wFlickerTimer = 0;
            pvLight->wIntensityTarget = (int16_t)(pvLight->wIntensity + GetLimitedRandomNumber(pvLight->wFlickerAmount) - (pvLight->wFlickerAmount >> 1));
        }
    }

    if (pvLight->wSizeAmount != 0)
    {
        pvLight->wSizeTimer = (int16_t)(pvLight->wSizeTimer + wFrameStep);
        if (pvLight->wSizeTimer >= pvLight->wSizeInterval)
        {
            pvLight->wSizeTimer = 0;
            pvLight->wRadiusTarget = (int16_t)(pvLight->wRadius + GetLimitedRandomNumber(pvLight->wSizeAmount) - (pvLight->wSizeAmount >> 1));
        }
    }

    if (pvLight->wRadiusTarget < 1)
    {
        pvLight->wRadiusTarget = 1;
    }
}

// Address: 0x0008455D
// Address: 0x0008455D
intptr_t Light(ObjectRecord *pvObject, int16_t wRadius, int16_t wIntensity)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->bLightOn = 1;
    pvLight->wRadiusTarget = wRadius;
    pvLight->wRadius = pvLight->wRadiusTarget;
    pvLight->wIntensityTarget = wIntensity;
    pvLight->wIntensity = pvLight->wIntensityTarget;
    return 0;
}

// Address: 0x000845C5
// Address: 0x000845C5
intptr_t LightRadius(ObjectRecord *pvObject, int16_t wRadius)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->wRadiusTarget = wRadius;
    pvLight->wRadius = pvLight->wRadiusTarget;
    pvLight->bLightOn = 1;
    pvLight->bLightOffFrames = 0;
    return 0;
}

// Address: 0x0008461B
// Address: 0x0008461B
intptr_t LightIntensity(ObjectRecord *pvObject, int16_t wIntensity)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->wIntensityTarget = wIntensity;
    pvLight->wIntensity = pvLight->wIntensityTarget;
    pvLight->bLightOn = 1;
    pvLight->bLightOffFrames = 0;
    return 0;
}

// Address: 0x00084671
// Address: 0x00084671
intptr_t LightOff(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    if (pvObject->pvLight != NULL)
    {
        pvLight = GetLightBlock(pvObject);
        pvLight->bLightOn = 0;
        pvLight->bLightOnRequest = pvLight->bLightOn;
        pvLight->bLightOffFrames = 0;
    }
    return 0;
}

// Address: 0x000846CE
// Address: 0x000846CE
intptr_t LightOffset(ObjectRecord *pvObject, int16_t wOffsetX, int16_t wOffsetY, int16_t wOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->recOffset.wX = wOffsetX;
    pvLight->recOffset.wY = wOffsetY;
    pvLight->recOffset.wZ = wOffsetZ;
    return 0;
}

// Address: 0x0008471E
// Address: 0x0008471E
intptr_t LightFlicker(ObjectRecord *pvObject, int16_t wFlickerAmount, int16_t wFlickerInterval)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->wFlickerAmount = wFlickerAmount;
    pvLight->wFlickerInterval = wFlickerInterval;
    pvLight->wFlickerTimer = 0;
    return 0;
}

// Address: 0x0008476C
// Address: 0x0008476C
intptr_t FlickerLight(ObjectRecord *pvObject, int16_t wFlickerAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    return LightFlicker(pvObject, wFlickerAmount, 1);
}

// Address: 0x0008479D
// Address: 0x0008479D
intptr_t LightFlickerOff(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->wFlickerAmount = 0;
    return 0;
}

// Address: 0x000847D5
// Address: 0x000847D5
intptr_t LightSize(ObjectRecord *pvObject, int16_t wSizeAmount, int16_t wSizeInterval)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->wSizeAmount = wSizeAmount;
    pvLight->wSizeInterval = wSizeInterval;
    pvLight->wSizeTimer = 0;
    return 0;
}

// Address: 0x00084823
// Address: 0x00084823
intptr_t LightSizeOff(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = GetLightBlock(pvObject);
    pvLight->wSizeAmount = 0;
    return 0;
}

// Address: 0x0008485B
// Address: 0x0008485B
LightBlock *GetLightBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight;

    pvLight = pvObject->pvLight;
    if (pvLight == NULL)
    {
        ++recMapSystemState1A37AE.iLightBlockCount1A37EA;
        recMapSystemState1A37AE.iLightBlockBytes1A380E += (int)sizeof(LightBlock);
        pvLight = (LightBlock *)AllocateMemory(sizeof(LightBlock));
        pvObject->pvLight = pvLight;
        pvLight->bLightOn = 0;
        pvLight->bLightOnRequest = pvLight->bLightOn;
        pvLight->bLightOffFrames = 0;
        pvLight->recOffset.wZ = 0;
        pvLight->recOffset.wY = pvLight->recOffset.wZ;
        pvLight->recOffset.wX = pvLight->recOffset.wY;
        pvLight->wIntensityTarget = 256;
        pvLight->wIntensity = pvLight->wIntensityTarget;
        pvLight->wRadius = 100;
        pvLight->wRadiusTarget = pvLight->wRadius;
        pvLight->wSizeInterval = 0;
        pvLight->wSizeAmount = pvLight->wSizeInterval;
        pvLight->wSizeTimer = pvLight->wSizeAmount;
        pvLight->wFlickerInterval = pvLight->wSizeTimer;
        pvLight->wFlickerTimer = pvLight->wFlickerInterval;
        pvLight->wFlickerAmount = pvLight->wFlickerTimer;
    }
    return pvLight;
}

// Address: 0x0008446F
// Address: 0x0008446F
void DrawCodeRecordLight8446F(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recLightOffset;
    IntPoint *piLightPosition;
    LightBlock *pvLight;

    pvLight = pvObject->pvLight;
    if (pvLight == NULL)
    {
        return;
    }

    if (pvLight->bLightOn == 0)
    {
        return;
    }

    if (pvLight->wRadiusTarget < 1)
    {
        return;
    }

    recLightOffset.iX = pvLight->recOffset.wX;
    recLightOffset.iY = pvLight->recOffset.wY;
    recLightOffset.iZ = pvLight->recOffset.wZ;

    piLightPosition = RotateOffsetIntoObjectFrame32CEC(pvObject, &recLightOffset);

    recEffectDrawLight2009F8.recPosition.iX = piLightPosition->iX >> 8;
    recEffectDrawLight2009F8.recPosition.iY = piLightPosition->iY >> 8;
    recEffectDrawLight2009F8.recPosition.iZ = piLightPosition->iZ >> 8;
    recEffectDrawLight2009F8.wIntensity = pvLight->wIntensityTarget;
    recEffectDrawLight2009F8.wRadius = pvLight->wRadiusTarget;
    recEffectDrawLight2009F8.recColor.wRed = pvLight->recColor.wRed;
    recEffectDrawLight2009F8.recColor.wGreen = pvLight->recColor.wGreen;
    recEffectDrawLight2009F8.recColor.wBlue = pvLight->recColor.wBlue;

    PushLightRecord(&recEffectDrawLight2009F8, FALSE);

}
