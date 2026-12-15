
#include "redguard.h"
#include "flatobj.h"

#include "memory.h"

#include "map.h"

#include "speed.h"

// Address: 0x00084F59
// Address: 0x00084F59
void UpdateFlatAnimation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;
    int16_t wFrameStep;

    pvFlat = pvObject->pvFlat;
    if (pvFlat == NULL)
    {
        return;
    }

    if (pvFlat->wTextureBits == 0 || pvFlat->wTextureBits == -1)
    {
        pvFlat->bFlatOn = 0;
    }

    if (pvFlat->bFlatOn == 0)
    {
        pvFlat->bFlatOffFrames += (unsigned char)recFrameRateState1A461C.iFrameStep;
        if (pvFlat->bFlatOffFrames > 32)
        {
            --recMapSystemState1A37AE.iFlatBlockCount1A37EE;
            recMapSystemState1A37AE.iFlatBlockBytes1A3812 -= (int)sizeof(FlatBlock);
            FreeMemory(pvFlat);
            pvObject->pvFlat = NULL;
        }
        return;
    }

    if ((pvFlat->bAnimationLoopFlag & 0x80) != 0)
    {
        pvFlat->bAnimationLoopFlag &= (unsigned char)~0x80;
        pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
    }

    if (pvFlat->wCharacterAnimationFrame == -1)
    {
        return;
    }

    if (pvFlat->wAnimationStartFrame == pvFlat->wAnimationEndFrame)
    {
        return;
    }

    wFrameStep = (int16_t)recFrameRateState1A461C.iFrameStep;
    if (pvFlat->wAnimationStartFrame < pvFlat->wAnimationEndFrame)
    {
        pvFlat->wCharacterAnimationFrame += (int16_t)(pvFlat->bAnimationSpeed * wFrameStep);
        if (pvFlat->wCharacterAnimationFrame <= pvFlat->wAnimationEndFrame)
        {
            return;
        }
        if (pvFlat->bAnimationLoopFlag == 0)
        {
            pvFlat->bFlatOn = 0;
            pvFlat->bFlatOffFrames = 0;
            return;
        }
        pvFlat->bAnimationLoopFlag |= 0x80;
        pvFlat->wCharacterAnimationFrame = (int16_t)(pvFlat->wCharacterAnimationFrame - pvFlat->wAnimationEndFrame + pvFlat->wAnimationStartFrame);
        if (pvFlat->wCharacterAnimationFrame > pvFlat->wAnimationEndFrame)
        {
            pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
        }
        return;
    }

    pvFlat->wCharacterAnimationFrame -= (int16_t)(pvFlat->bAnimationSpeed * wFrameStep);
    if (pvFlat->wCharacterAnimationFrame >= pvFlat->wAnimationEndFrame)
    {
        return;
    }
    if (pvFlat->bAnimationLoopFlag == 0)
    {
        pvFlat->bFlatOn = 0;
        pvFlat->bFlatOffFrames = 0;
        return;
    }
    pvFlat->bAnimationLoopFlag |= 0x80;
    pvFlat->wCharacterAnimationFrame = (int16_t)(pvFlat->wCharacterAnimationFrame - pvFlat->wAnimationEndFrame + pvFlat->wAnimationStartFrame);
    if (pvFlat->wCharacterAnimationFrame < pvFlat->wAnimationEndFrame)
    {
        pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
    }
}

// Address: 0x00085151
// Address: 0x00085151
intptr_t flat(ObjectRecord *pvObject, int16_t wTextureBits)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;

    pvFlat = GetFlatBlock(pvObject);
    pvFlat->bFlatOn = 1;
    pvFlat->bFlatOffFrames = 0;
    pvFlat->wTextureBits = wTextureBits;
    pvFlat->bAnimationLoopFlag = 0;
    pvFlat->wAnimationEndFrame = 0;
    pvFlat->wAnimationStartFrame = pvFlat->wAnimationEndFrame;
    pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
    return 0;
}

// Address: 0x000851C4
// Address: 0x000851C4
intptr_t FlatLikeStatic(ObjectRecord *pvObject, int16_t wTextureBits)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;

    pvFlat = GetFlatBlock(pvObject);
    pvFlat->bFlatOn = 1;
    pvFlat->bFlatOffFrames = 0;
    pvFlat->wTextureBits = wTextureBits;
    pvFlat->bAnimationLoopFlag = 0;
    pvFlat->wCharacterAnimationFrame = -1;
    pvFlat->wAnimationEndFrame = 0;
    pvFlat->wAnimationStartFrame = pvFlat->wAnimationEndFrame;
    return 0;
}

// Address: 0x00085232
// Address: 0x00085232
intptr_t FlatOff(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;

    if (pvObject->pvFlat != NULL)
    {
        pvFlat = GetFlatBlock(pvObject);
        pvFlat->bFlatOn = 0;
        pvFlat->bFlatOffFrames = 0;
    }
    return 0;
}

// Address: 0x00085283
// Address: 0x00085283
intptr_t FlatOffset(ObjectRecord *pvObject, int16_t wOffsetX, int16_t wOffsetZ, int16_t wOffsetY)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;

    pvFlat = GetFlatBlock(pvObject);
    pvFlat->bFlatOffFrames = 0;
    pvFlat->recOffset.wX = wOffsetX;
    pvFlat->recOffset.wY = wOffsetY;
    pvFlat->recOffset.wZ = wOffsetZ;
    return 0;
}

// Address: 0x000852DA
// Address: 0x000852DA
intptr_t FlatStop(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;

    pvFlat = GetFlatBlock(pvObject);
    pvFlat->wAnimationEndFrame = pvFlat->wCharacterAnimationFrame;
    pvFlat->wAnimationStartFrame = pvFlat->wAnimationEndFrame;
    pvFlat->bFlatOn = 1;
    pvFlat->bFlatOffFrames = 0;
    pvFlat->bAnimationLoopFlag = 0;
    return 0;
}

// Address: 0x00085339
// Address: 0x00085339
FlatBlock *GetFlatBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat;

    pvFlat = pvObject->pvFlat;
    if (pvFlat == NULL)
    {
        ++recMapSystemState1A37AE.iFlatBlockCount1A37EE;
        recMapSystemState1A37AE.iFlatBlockBytes1A3812 += (int)sizeof(FlatBlock);
        pvFlat = (FlatBlock *)AllocateMemory(sizeof(FlatBlock));
        pvObject->pvFlat = pvFlat;
        pvFlat->bFlatOn = 0;
        pvFlat->bFlatOffFrames = 0;
        pvFlat->recOffset.wZ = 0;
        pvFlat->recOffset.wY = pvFlat->recOffset.wZ;
        pvFlat->recOffset.wX = pvFlat->recOffset.wY;
        pvFlat->bAnimationLoopFlag = 0;
        pvFlat->wAnimationEndFrame = (int16_t)pvFlat->bAnimationLoopFlag;
        pvFlat->wAnimationStartFrame = pvFlat->wAnimationEndFrame;
        pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
        pvFlat->wTextureBits = pvFlat->wCharacterAnimationFrame;
        pvFlat->wTextureIndex = 0;
    }
    return pvFlat;
}
