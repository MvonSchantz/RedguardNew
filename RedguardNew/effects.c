
#include "redguard.h"
#include "effects.h"

#include "memory.h"

#include "main.h"

#include "speed.h"

#include "fxlights.h"

#include "fx.h"

#include "object.h"

#include "vector.h"

#include "camera.h"

#include "3dobjman.h"

// Address: 0x001A648E
EffectRecord *pvEffectChain1A648E;

// Address: 0x001A6492
int bEffectsSystemOpen1A6492;

// Address: 0x001A6496
int iEffectCount1A6496;

// Address: 0x001A649A
int iEffectRequestCount1A649A;

// Address: 0x001F86F0
IntPoint recCameraOffsetPosition1F86F0;

// Address: 0x000AAD33
void OpenEffectsSystem(int iEffectCount)
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;
    int i;

    CloseEffectsSystem();

    if (iEffectCount != FALSE && iSystemDisableEffects == FALSE)
    {
        iEffectRequestCount1A649A = iEffectCount;
        iEffectCount1A6496 = iEffectCount;

        for (i = 0; i < iEffectCount1A6496; i++)
        {
            pvRecord = (EffectRecord *)AllocateMemory(sizeof(EffectRecord));
            memset(pvRecord, 0, sizeof(EffectRecord));
            pvRecord->pNext = pvEffectChain1A648E;
            pvRecord->iIndex = i;
            pvEffectChain1A648E = pvRecord;
        }

        bEffectsSystemOpen1A6492 = TRUE;
    }
}

// Address: 0x000AADD8
void CloseEffectsSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;
    EffectRecord *pvNext;

    if (bEffectsSystemOpen1A6492 != FALSE)
    {
        pvRecord = pvEffectChain1A648E;
        while (pvRecord != NULL)
        {
            pvNext = pvRecord->pNext;
            FreeMemory(pvRecord);
            pvRecord = pvNext;
        }
        bEffectsSystemOpen1A6492 = FALSE;
        iEffectRequestCount1A649A = 0;
        iEffectCount1A6496 = iEffectRequestCount1A649A;
        pvEffectChain1A648E = NULL;
    }
}

// Address: 0x000AAE46
// Address: 0x000AAE46
void UpdateEffects()
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;

    if (bEffectsSystemOpen1A6492 != FALSE && iEffectRequestCount1A649A != iEffectCount1A6496)
    {
        for (pvRecord = pvEffectChain1A648E; pvRecord != NULL; pvRecord = pvRecord->pNext)
        {
            if (pvRecord->bEffectType == EFFECT_TYPE_FLAT)
            {
                if (UpdateFlatEffect(pvRecord) == FALSE)
                {
                    ReleaseEffectRecord(pvRecord);
                }
            }
            else if (pvRecord->bEffectType == EFFECT_TYPE_LIGHT)
            {
                if (UpdateLightEffect(pvRecord) == FALSE)
                {
                    ReleaseEffectRecord(pvRecord);
                }
            }
        }
    }
}

// Address: 0x000AAED9
// Address: 0x000AAED9
void DrawEffects()
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;
    int iFlatScale;

    if (bEffectsSystemOpen1A6492 != FALSE && iEffectRequestCount1A649A != iEffectCount1A6496)
    {
        for (pvRecord = pvEffectChain1A648E; pvRecord != NULL; pvRecord = pvRecord->pNext)
        {
            if ((pvRecord->bEffectFlags & EFFECT_FLAG_FALLING) != 0)
            {
                pvRecord->recPosition.iY -= recFrameRateState1A461C.iFrameStep + 2;
            }

            if ((pvRecord->bEffectFlags & EFFECT_FLAG_SMALL_SCALE) != 0)
            {
                iFlatScale = 90;
            }
            else
            {
                iFlatScale = 256;
            }

            if (pvRecord->bEffectType == EFFECT_TYPE_FLAT)
            {
                if (pvRecord->iFlatColor > 0)
                {
                    DrawFlatEffect(pvRecord, iFlatScale);
                }
            }
            else if (pvRecord->bEffectType == EFFECT_TYPE_LIGHT)
            {
                if (pvRecord->iIntensity > 0)
                {
                    recEffectDrawLight2009F8.recPosition.iX = pvRecord->recPosition.iX;
                    recEffectDrawLight2009F8.recPosition.iY = pvRecord->recPosition.iY;
                    recEffectDrawLight2009F8.recPosition.iZ = pvRecord->recPosition.iZ;
                    recEffectDrawLight2009F8.wIntensity = (int16_t)pvRecord->iRadius;
                    recEffectDrawLight2009F8.wRadius = (int16_t)pvRecord->iIntensity;
                    PushLightRecord(&recEffectDrawLight2009F8, FALSE);
                }
            }
        }
    }
}

// Address: 0x000AAFE7
// Address: 0x000AAFE7
int UpdateFlatEffect(EffectRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bEffectsSystemOpen1A6492 == FALSE || pvRecord == NULL || pvRecord->bEffectType != EFFECT_TYPE_FLAT)
    {
        return FALSE;
    }

    if (pvRecord->iFlatColor == 0)
    {
        return FALSE;
    }

    if (pvRecord->iAnimationFrame != -1 && pvRecord->iAnimationStartFrame != pvRecord->iAnimationEndFrame)
    {
        if (pvRecord->iAnimationStartFrame >= pvRecord->iAnimationEndFrame)
        {
            pvRecord->iAnimationFrame -= pvRecord->iAnimationSpeed * recFrameRateState1A461C.iFrameStep;
            if (pvRecord->iAnimationFrame < pvRecord->iAnimationEndFrame)
            {
                return FALSE;
            }
        }
        else
        {
            pvRecord->iAnimationFrame += pvRecord->iAnimationSpeed * recFrameRateState1A461C.iFrameStep;
            if (pvRecord->iAnimationFrame > pvRecord->iAnimationEndFrame)
            {
                return FALSE;
            }
        }
    }

    return TRUE;
}

// Address: 0x000AB0C5
// Address: 0x000AB0C5
int UpdateLightEffect(EffectRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bEffectsSystemOpen1A6492 == FALSE || pvRecord == NULL || pvRecord->bEffectType != EFFECT_TYPE_LIGHT)
    {
        return FALSE;
    }

    pvRecord->iLifetimeFrames -= recFrameRateState1A461C.iFrameStep;
    if (pvRecord->iLifetimeFrames <= 0)
    {
        return FALSE;
    }

    if (pvRecord->iRadiusFlickerAmount != 0)
    {
        pvRecord->iRadiusFlickerTimer += recFrameRateState1A461C.iFrameStep;
        if (pvRecord->iRadiusFlickerTimer >= pvRecord->iRadiusFlickerPeriod)
        {
            pvRecord->iRadiusFlickerTimer = 0;
            pvRecord->iRadius = GetLimitedRandomNumber(pvRecord->iRadiusFlickerAmount)
                - (pvRecord->iRadiusFlickerAmount >> 1) + pvRecord->iRadiusBase;
        }
    }

    if (pvRecord->iIntensityFlickerAmount != 0)
    {
        pvRecord->iIntensityFlickerTimer += recFrameRateState1A461C.iFrameStep;
        if (pvRecord->iIntensityFlickerTimer >= pvRecord->iIntensityFlickerPeriod)
        {
            pvRecord->iIntensityFlickerTimer = 0;
            pvRecord->iIntensity = GetLimitedRandomNumber(pvRecord->iIntensityFlickerAmount)
                - (pvRecord->iIntensityFlickerAmount >> 1) + pvRecord->iIntensityBase;
        }
    }

    return TRUE;
}

// Address: 0x000AB1D4
// Address: 0x000AB1D4
EffectRecord *AcquireEffectRecord(int iEffectType)
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;
    EffectRecord *pvNext;

    if (bEffectsSystemOpen1A6492 == FALSE || iEffectRequestCount1A649A <= 0 || iEffectType <= 0)
    {
        return NULL;
    }

    for (pvRecord = pvEffectChain1A648E; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (pvRecord->bEffectType == EFFECT_TYPE_FREE)
        {
            iEffectRequestCount1A649A--;
            pvNext = pvRecord->pNext;
            memset(pvRecord, 0, sizeof(pvRecord->pNext));
            pvRecord->pNext = pvNext;
            pvRecord->bEffectType = (unsigned char)iEffectType;
            return pvRecord;
        }
    }

    return NULL;
}

// Address: 0x000AB272
// Address: 0x000AB272
void ReleaseEffectRecord(EffectRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bEffectsSystemOpen1A6492 != FALSE && pvRecord != NULL && pvRecord->bEffectType != EFFECT_TYPE_FREE)
    {
        pvRecord->bEffectType = EFFECT_TYPE_FREE;
        if (iEffectRequestCount1A649A < iEffectCount1A6496)
        {
            iEffectRequestCount1A649A++;
        }
    }
}

// Address: 0x000AB2C0
// Address: 0x000AB2C0
EffectRecord *AddLightEffect(int iIntensity, int iIntensityFlickerAmount, int iRadius,
                             int iRadiusFlickerAmount, int iLifetimeFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;

    if (bEffectsSystemOpen1A6492 == FALSE)
    {
        return NULL;
    }

    pvRecord = AcquireEffectRecord(EFFECT_TYPE_LIGHT);
    if (pvRecord == NULL)
    {
        return NULL;
    }

    pvRecord->iIntensity = iIntensity;
    pvRecord->iIntensityBase = pvRecord->iIntensity;
    pvRecord->iRadius = iRadius;
    pvRecord->iRadiusBase = pvRecord->iRadius;
    pvRecord->iLifetimeFrames = iLifetimeFrames;
    pvRecord->iRadiusFlickerAmount = iRadiusFlickerAmount;
    pvRecord->iRadiusFlickerPeriod = 1;
    pvRecord->iRadiusFlickerTimer = 0;
    pvRecord->iIntensityFlickerAmount = iIntensityFlickerAmount;
    pvRecord->iIntensityFlickerPeriod = 1;
    pvRecord->iIntensityFlickerTimer = 0;

    return pvRecord;
}

// Address: 0x000AB37A
// Address: 0x000AB37A
void SetEffectRecordPosition(EffectRecord *pvRecord, int iPositionX, int iPositionY, int iPositionZ,
                             int iPositionJitter)
{
    LOG_INCOMPLETE_FUNCTION()

    int iJitterLimit;
    int iHalfJitterLimit;

    if (pvRecord == NULL)
    {
        return;
    }

    if (iPositionJitter != 0)
    {
        iJitterLimit = iPositionJitter >> 7;
        iHalfJitterLimit = iJitterLimit >> 1;
        pvRecord->recPosition.iX = GetLimitedRandomNumber(iJitterLimit) - iHalfJitterLimit + (iPositionX >> 8);
        pvRecord->recPosition.iY = GetLimitedRandomNumber(iJitterLimit) - iHalfJitterLimit + (iPositionY >> 8);
        pvRecord->recPosition.iZ = GetLimitedRandomNumber(iJitterLimit) - iHalfJitterLimit + (iPositionZ >> 8);
    }
    else
    {
        pvRecord->recPosition.iX = iPositionX >> 8;
        pvRecord->recPosition.iY = iPositionY >> 8;
        pvRecord->recPosition.iZ = iPositionZ >> 8;
    }
}

// Address: 0x000AB42C
// Address: 0x000AB42C
IntPoint *OffsetPositionTowardCamera(IntPoint *precPosition, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;

    iAngle = (1024 - AngleFromPositionDelta(precPosition->iX - recCameraState1DE95C.recSceneState.recPosition.iX,
                                            precPosition->iZ - recCameraState1DE95C.recSceneState.recPosition.iZ))
        & 0x7FF;

    recCameraOffsetPosition1F86F0.iX = precPosition->iX;
    recCameraOffsetPosition1F86F0.iY = precPosition->iY;
    recCameraOffsetPosition1F86F0.iZ = precPosition->iZ;

    OffsetPositionByAngle(&recCameraOffsetPosition1F86F0.iX, &recCameraOffsetPosition1F86F0.iZ, iAngle, iDistance);

    return &recCameraOffsetPosition1F86F0;
}

// Address: 0x000AB49E
// Address: 0x000AB49E
void golemsteam(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recVertexOffset;
    int iVertexPick;

    if (pvObject->bHidden == 1)
    {
        return;
    }

    if (GetLimitedRandomNumber(GOLEM_STEAM_PICK_LIMIT) != 0)
    {
        return;
    }

    iVertexPick = GetLimitedRandomNumber(GOLEM_STEAM_PICK_LIMIT);

    if (iVertexPick == 0)
    {
        recVertexOffset = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
            pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex);
    }
    else if (iVertexPick == 1)
    {
        recVertexOffset = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
            pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex4);
    }
    else if (iVertexPick == 2)
    {
        recVertexOffset = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
            pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex2);
    }
    else
    {
        recVertexOffset = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
            pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex3);
    }

    RotateVectorByMatrix(&recVertexOffset.iX, &recVertexOffset.iY, &recVertexOffset.iZ,
        pvObject->recAnimation.rgfltMatrix2C);

    if ((iMainLoopFrame1E9F78 & 1) != 0)
    {
        AddFlatEffect(pvObject, pvObject->recPosition.iX + recVertexOffset.iX,
                      pvObject->recPosition.iY + recVertexOffset.iY,
                      pvObject->recPosition.iZ + recVertexOffset.iZ, 0, 205952, 1);
    }
    else
    {
        AddFlatEffect(pvObject, pvObject->recPosition.iX + recVertexOffset.iX,
                      pvObject->recPosition.iY + recVertexOffset.iY,
                      pvObject->recPosition.iZ + recVertexOffset.iZ, 0, 140416, 1);
    }
}
