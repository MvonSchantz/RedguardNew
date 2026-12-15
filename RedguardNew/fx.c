
#include "redguard.h"
#include "3dfx.h"
#include "3dlib.h"
#include "andyvid.h"
#include "flatobj.h"
#include "fx.h"
#include "fxtex.h"
#include "lightobj.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnumain.h"
#include "object.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "vector.h"
#include "world.h"
#include "xngine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Address: 0x00200714
int iPreLightListCount200714;

// Address: 0x0020071C
void **pvPreLightList20071C;

// Address: 0x001A6E6D
int iUnknown1A6E6D = 0;

// Address: 0x001A6E71
int iUnknown1A6E71 = 0;

// Address: 0x000BAA26
// Address: 0x000BAA26
void Pre_Light_Entire_World()
{
    LOG_INCOMPLETE_FUNCTION()

    float fLightCount;
    float fStepSize;
    float fCurrentStep;
    MapStaticRecord *pvStaticChainHead;
    MapLightRecord *pvLightChainHead;
    ObjectRecord *pvMapObject;
    int iEntry;

    if (bPreLighting1A6F6A == 0)
    {
        return;
    }

    Log("GENERAL.LOG", "Enter Pre_Light_Entire_World\n");
    NewScene();
    ResetMapSystem();
    BuildEntireMap();
    CountMapChains();

    if (recMapSystemState1A37AE.pvStaticChainHead == NULL || recMapSystemState1A37AE.pvLightChainHead == NULL)
    {
        return;
    }

    fLightCount = 0.0f;
    pvStaticChainHead = recMapSystemState1A37AE.pvStaticChainHead;
    while (pvStaticChainHead != NULL)
    {
        fLightCount = fLightCount + 1.0f;
        pvStaticChainHead = pvStaticChainHead->pLast;
    }

    pvMapObject = recMapSystemState1A37AE.pvMapChainHead;
    while (pvMapObject != NULL)
    {
        if (pvMapObject->pvFamily->Flags.bFlag7A != 0)
        {
            fLightCount = fLightCount + 1.0f;
        }
        pvMapObject = pvMapObject->pLast;
    }

    if ((*(int *)&fLightCount & 0x7FFFFFFF) == 0)
    {
        fLightCount = 1.0f;
    }

    fStepSize = (float)((float)(100 - iBarLastPercent1E05B0) / fLightCount);
    fCurrentStep = (float)iBarLastPercent1E05B0;

    pvStaticChainHead = recMapSystemState1A37AE.pvStaticChainHead;
    pvLightChainHead = recMapSystemState1A37AE.pvLightChainHead;
    if (pvLightChainHead == NULL || pvStaticChainHead == NULL)
    {
        return;
    }

    SetPalette(iPaletteNumber1A6E82);

    while (pvLightChainHead != NULL)
    {
        PushSceneLight((float)pvLightChainHead->recPosition.iX, (float)pvLightChainHead->recPosition.iY,
                       (float)pvLightChainHead->recPosition.iZ, (float)pvLightChainHead->recColor.wRed,
                       (float)pvLightChainHead->recColor.wGreen, (float)pvLightChainHead->recColor.wBlue,
                       (float)pvLightChainHead->wRadius);

        pvLightChainHead = (MapLightRecord *)pvLightChainHead->ptrLastChain;
    }

    if (iPreLightListCount200714 > 0 && pvPreLightList20071C != NULL)
    {
        Close_PreLight_List();
    }

    iPreLightListCount200714 = iMapFlaggedObjectCount1DE29C;
    pvPreLightList20071C = NULL;
    while (pvStaticChainHead != NULL)
    {
        iPreLightListCount200714++;
        pvStaticChainHead = pvStaticChainHead->pLast;
    }

    pvPreLightList20071C = (void **)AllocateMemory(sizeof(void *) * (iPreLightListCount200714 + 1));

    pvStaticChainHead = recMapSystemState1A37AE.pvStaticChainHead;
    iEntry = 0;
    while (pvStaticChainHead != NULL)
    {
        if (pvStaticChainHead->pvAnimation != NULL)
        {
            pvStaticChainHead->pvAnimation->pvPackedColorList = NULL;
            if (PlaneLightingFill(pvStaticChainHead->pvAnimation) == FALSE)
            {
                ErrorLog("Out of Mem Allocating Light information\n");
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "fx.c");
                SysExit(2);
            }
            pvPreLightList20071C[iEntry] = pvStaticChainHead->pvAnimation->pvPackedColorList;
            pvPreLightList20071C[iEntry + 1] = NULL;
            iEntry++;
        }
        else
        {
            printf("NULL PRELIGHT POINTER IN STATICS\n");
        }
        pvStaticChainHead = pvStaticChainHead->pLast;
        DrawLoadingBar(100, (int)fCurrentStep);
        fCurrentStep = fCurrentStep + fStepSize;
    }

    pvMapObject = recMapSystemState1A37AE.pvMapChainHead;
    while (pvMapObject != NULL)
    {
        if (pvMapObject->pvFamily->Flags.bFlag7A != 0)
        {
            DrawLoadingBar(100, (int)fCurrentStep);
            fCurrentStep = fCurrentStep + fStepSize;
            if (pvMapObject->b3DArtObject == 1)
            {
                pvMapObject->pvAnimationBlock = &pvMapObject->recAnimation;
                pvMapObject->recAnimation.pvSubBlock = pvMapObject->pv3DArtFrame;
                pvMapObject->recAnimation.pvPackedColorList = NULL;
                if (pvMapObject->pvAnimationBlock != NULL && pvMapObject->recAnimation.pvSubBlock != NULL)
                {
                    if (PlaneLightingFill(pvMapObject->pvAnimationBlock) == FALSE)
                    {
                        ErrorLog("Out of Mem Allocating Light information\n");
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "fx.c");
                        SysExit(2);
                    }
                    pvPreLightList20071C[iEntry] = pvMapObject->pvAnimationBlock->pvPackedColorList;
                    pvPreLightList20071C[iEntry + 1] = NULL;
                    iEntry++;
                }
                else
                {
                    ErrorLog("Non moving object not initialised for prelight\n");
                    iPreLightListCount200714--;
                }
            }
            else
            {
                iPreLightListCount200714--;
            }
        }
        pvMapObject = pvMapObject->pLast;
    }

    Log("GENERAL.LOG", "Exit Pre_Light_Entire_World\n");
}

// Address: 0x000BAE37
// Address: 0x000BAE37
void Close_PreLight_List()
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvEntry;
    int i;

    if (bPreLighting1A6F6A != 0)
    {
        Log("GENERAL.LOG", "Enter Close_PreLight_List\n");
        if (iPreLightListCount200714 > 0 && pvPreLightList20071C != NULL)
        {
            for (i = 0; ; i++)
            {
                if (i >= iPreLightListCount200714)
                {
                    FreeMemory(pvPreLightList20071C);
                    pvPreLightList20071C = NULL;
                    iPreLightListCount200714 = 0;
                    Log("GENERAL.LOG", "Exit Close_PreLight_List\n");
                    return;
                }
                pvEntry = pvPreLightList20071C[i];
                if (pvEntry == NULL)
                {
                    break;
                }
                FreeMemory(pvEntry);
                pvPreLightList20071C[i] = NULL;
            }

            ErrorLog("Corrupt PreLight Free List\n");
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "fx.c");
            SysExit(2);
            return;
        }

        iPreLightListCount200714 = 0;
        pvPreLightList20071C = NULL;
    }
}

// Address: 0x000BBBDA
// Address: 0x000BBBDA
intptr_t FlatAnimate(ObjectRecord *pvObject, int16_t wTextureBits, unsigned char bAnimationLoopFlag, unsigned char bAnimationSpeed)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatBlock *pvFlat = GetFlatBlock(pvObject);
    int iTextureIndex;

    if (pvFlat->wTextureBits != wTextureBits || pvFlat->wTextureIndex == 0)
    {
        iTextureIndex = FindTextureIndexByNumber((wTextureBits >> 7) & 0x1FF, wTextureBits & 0x7F);
        if (iTextureIndex == 0)
        {
            iTextureIndex = LoadFlatPaletteTexture(wTextureBits);
            if (iTextureIndex == -1)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "fx.c");
                SysExit(36);
            }
        }

        pvFlat->wTextureIndex = (int16_t)iTextureIndex;
    }

    pvFlat->wAnimationEndFrame = (int16_t)(rec3dfxTextureList2CA2C4.rgRecords[(unsigned short)pvFlat->wTextureIndex].dwChainCount - 1);
    pvFlat->wTextureBits = wTextureBits;
    pvFlat->wAnimationStartFrame = 0;
    pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
    pvFlat->bFlatOn = 1;
    pvFlat->bFlatOffFrames = 0;
    pvFlat->bAnimationLoopFlag = bAnimationLoopFlag;
    pvFlat->bAnimationSpeed = bAnimationSpeed;

    return 0;
}

// Address: 0x000BBCDC
// Address: 0x000BBCDC
intptr_t FlatSetTexture(ObjectRecord *pvObject, int iTextureNumber, int iUnused, int iSubNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iUnused;

    FlatBlock *pvFlat = GetFlatBlock(pvObject);
    int iFlatColor = ((iTextureNumber << 7) & 0xFF80) | (iSubNumber & 7);
    int iTextureIndex;

    if (pvFlat->wTextureBits != iFlatColor || pvFlat->wTextureIndex == 0)
    {
        iTextureIndex = FindTextureIndexByNumber(iTextureNumber, iSubNumber);
        if (iTextureIndex == 0)
        {
            iTextureIndex = LoadFlatPaletteTexture(iFlatColor);
            if (iTextureIndex == -1)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "fx.c");
                SysExit(36);
            }
        }

        pvFlat->wTextureIndex = (int16_t)iTextureIndex;
        pvFlat->wTextureBits = (int16_t)iFlatColor;
        pvFlat->wAnimationEndFrame = (int16_t)(rec3dfxTextureList2CA2C4.rgRecords[iTextureIndex].dwChainCount - 1);
        if (pvFlat->wAnimationEndFrame < 0)
        {
            pvFlat->wAnimationEndFrame = 0;
        }

        pvFlat->wAnimationStartFrame = 0;
        pvFlat->wCharacterAnimationFrame = pvFlat->wAnimationStartFrame;
    }

    pvFlat->bFlatOn = 1;
    pvFlat->bFlatOffFrames = 0;
    pvFlat->bAnimationLoopFlag = 0;

    return 0;
}

// Address: 0x000BB949
// Address: 0x000BB949
EffectRecord *AddFlatEffect(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ,
                            int iPositionJitter, int iFlatColor, int iAnimationSpeed)
{
    LOG_INCOMPLETE_FUNCTION()

    EffectRecord *pvRecord;

    (void)pvObject;

    if (bEffectsSystemOpen1A6492 == FALSE)
    {
        return NULL;
    }

    pvRecord = AcquireEffectRecord(EFFECT_TYPE_FLAT);
    if (pvRecord == NULL)
    {
        return NULL;
    }

    pvRecord->wOffset15 = 0;
    pvRecord->bEffectFlags = (unsigned char)(iFlatColor >> 16);
    pvRecord->bOffset18 = (unsigned char)(iFlatColor >> 24);
    iFlatColor &= 0xFFFF;
    pvRecord->wTextureIndex = (int16_t)LoadFlatPaletteTexture(iFlatColor);
    if (pvRecord->wTextureIndex == -1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fx.c");
        SysExit(36);
    }

    pvRecord->iAnimationEndFrame = rec3dfxTextureList2CA2C4.rgRecords[(unsigned short)pvRecord->wTextureIndex].dwChainCount - 1;

    if (iPositionJitter == 0)
    {
        iPositionY -= (int)(rec3dfxTextureList2CA2C4.rgRecords[(unsigned short)pvRecord->wTextureIndex].dwTextureWidth << 7);
    }

    pvRecord->iFlatColor = iFlatColor;
    pvRecord->iAnimationFrame = 0;
    pvRecord->iAnimationStartFrame = 0;
    pvRecord->iAnimationSpeed = iAnimationSpeed;
    SetEffectRecordPosition(pvRecord, iPositionX, iPositionY, iPositionZ, iPositionJitter);

    return pvRecord;
}

// Address: 0x000B84B5
// Address: 0x000B84B5
void DrawFlatEffect(EffectRecord *pvRecord, int iFlatScale)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatPaletteColorRecord *pvPaletteColor;
    float fAlpha = 255.0f;
    int iDrawFlags = 1;
    float fScale;

    if ((unsigned short)pvRecord->iFlatColor == 0xFFFF)
    {
        return;
    }

    if ((pvRecord->bEffectFlags & EFFECT_FLAG_FALLING) != 0)
    {
        DrawEffectFlatB8223(pvRecord->recPosition.iX, pvRecord->recPosition.iY,
            (unsigned short)pvRecord->wTextureIndex, pvRecord->recPosition.iZ, pvRecord->iAnimationFrame, 1, 128);
        return;
    }

    pvPaletteColor = FindFlatPaletteColorRecord(pvRecord->iFlatColor);
    if (pvPaletteColor != NULL)
    {
        fAlpha = (float)(pvPaletteColor->bScale + 1);
        iDrawFlags = pvPaletteColor->bFlags | 1;
    }

    fScale = (float)iFlatScale * 0.015625f;
    FillDrawTableEntryDB614((unsigned short)pvRecord->wTextureIndex, -1, (float)pvRecord->recPosition.iX, (float)pvRecord->recPosition.iY, (float)pvRecord->recPosition.iZ,
        255.0f, fScale, fAlpha, 1.0f, iDrawFlags);
}

// Address: 0x000BBF0C
// Address: 0x000BBF0C
int ReadWorldSurfaceCellAtPoint(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bWorldSystemOpen1A3671 == FALSE)
    {
        return 0;
    }

    return ReadWorldSurfaceByteAtPoint((float)iPositionX, (float)iPositionZ);
}

// Address: 0x000BBF62
// Address: 0x000BBF62
int ReadWorldSurfaceCellAtPointInWater(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bWorldSystemOpen1A3671 == FALSE)
    {
        return 0;
    }

    return ReadWorldSurfaceByteAtPoint((float)iPositionX, (float)iPositionZ);
}

// Address: 0x000BC8BB
// Address: 0x000BC8BB
void DrawObjectFlatBC8BB(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    struct FlatBlock *pvFlat;
    FlatPaletteColorRecord *pvPaletteColor;
    IntPoint recLightOffset;
    IntPoint *piLightPosition;
    float fAlpha;
    int iDrawFlags;

    pvFlat = pvObject->pvFlat;
    fAlpha = 255.0f;
    iDrawFlags = 1;

    if (pvFlat != NULL && pvFlat->bFlatOn != 0 && pvFlat->wTextureBits != 0)
    {
        recLightOffset.iX = pvFlat->recOffset.wX;
        recLightOffset.iY = pvFlat->recOffset.wY;
        recLightOffset.iZ = pvFlat->recOffset.wZ;

        piLightPosition = RotateOffsetIntoObjectFrame32CEC(pvObject, &recLightOffset);

        if (pvFlat->wTextureIndex == 0)
        {
            pvFlat->wTextureIndex = LoadFlatPaletteTexture(pvFlat->wTextureBits);
        }

        pvPaletteColor = FindFlatPaletteColorRecord(pvFlat->wTextureBits);
        if (pvPaletteColor != NULL)
        {
            fAlpha = (float)(pvPaletteColor->bScale + 1);
            iDrawFlags |= pvPaletteColor->bFlags;
        }

        if (pvFlat->wTextureIndex == 0 || (unsigned short)pvFlat->wTextureIndex > 30000)
        {
            Log("ERROR.LOG", "Bad Texture Index %d", pvFlat->wTextureIndex);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "fx.c");
            SysExit(0x7F);
        }

        piLightPosition->iX >>= 8;
        piLightPosition->iY >>= 8;
        piLightPosition->iZ >>= 8;

        if ((iDrawFlags & 0x80) != 0)
        {
            iDrawFlags |= 0x200;
            FillDrawTableEntryDB614((unsigned short)pvFlat->wTextureIndex, pvFlat->wCharacterAnimationFrame, (float)piLightPosition->iX, (float)piLightPosition->iY, (float)piLightPosition->iZ,
                200.0f, 1.0f, 200.0f, 200.0f, iDrawFlags);
        }
        else
        {
            FillDrawTableEntryDB614((unsigned short)pvFlat->wTextureIndex, pvFlat->wCharacterAnimationFrame, (float)piLightPosition->iX, (float)piLightPosition->iY, (float)piLightPosition->iZ,
                (float)iXngineAmbientLight, 1.0f, fAlpha, 1.0f, iDrawFlags);
        }
    }
}

// Address: 0x000C6986
intptr_t fxphase(ObjectRecord *pvObject, int iColorStartRed, int iColorStartGreen, int iColorStartBlue,
            int iColorEndRed, int iColorEndGreen, int iColorEndBlue, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight = GetLightBlock(pvObject);
    IntColor recColor;

    if (iFrames == 0)
    {
        return FALSE;
    }

    iScriptRunState160010 += recFrameRateState1A461C.iFrameStep;

    if (iScriptRunState160010 > iFrames)
    {
        iScriptRunState160010 = 0;
        iScriptRunState160014 = (iScriptRunState160014 + 1) & 1;
    }

    if (iScriptRunState160014 != 0)
    {
        recColor.iRed = (iColorEndRed << 8) - (iColorStartRed << 8);
        recColor.iGreen = (iColorEndGreen << 8) - (iColorStartGreen << 8);
        recColor.iBlue = (iColorEndBlue << 8) - (iColorStartBlue << 8);

        if (recColor.iRed != 0)
        {
            recColor.iRed /= iFrames;
        }
        if (recColor.iGreen != 0)
        {
            recColor.iGreen /= iFrames;
        }
        if (recColor.iBlue != 0)
        {
            recColor.iBlue /= iFrames;
        }

        recColor.iRed = ((iScriptRunState160010 * recColor.iRed) >> 8) + iColorStartRed;
        recColor.iGreen = ((iScriptRunState160010 * recColor.iGreen) >> 8) + iColorStartGreen;
        recColor.iBlue = ((iScriptRunState160010 * recColor.iBlue) >> 8) + iColorStartBlue;
    }
    else
    {
        recColor.iRed = (iColorStartRed << 8) - (iColorEndRed << 8);
        recColor.iGreen = (iColorStartGreen << 8) - (iColorEndGreen << 8);
        recColor.iBlue = (iColorStartBlue << 8) - (iColorEndBlue << 8);

        if (recColor.iRed != 0)
        {
            recColor.iRed /= iFrames;
        }
        if (recColor.iGreen != 0)
        {
            recColor.iGreen /= iFrames;
        }
        if (recColor.iBlue != 0)
        {
            recColor.iBlue /= iFrames;
        }

        recColor.iRed = ((iScriptRunState160010 * recColor.iRed) >> 8) + iColorEndRed;
        recColor.iGreen = ((iScriptRunState160010 * recColor.iGreen) >> 8) + iColorEndGreen;
        recColor.iBlue = ((iScriptRunState160010 * recColor.iBlue) >> 8) + iColorEndBlue;
    }

    pvLight->recColor.wRed = recColor.iRed;
    pvLight->recColor.wGreen = recColor.iGreen;
    pvLight->recColor.wBlue = recColor.iBlue;

    return TRUE;
}

// Address: 0x000C6B8B
intptr_t fxflickeronoff(ObjectRecord *pvObject, int iRandomLimit)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight = GetLightBlock(pvObject);

    if (GetLimitedRandomNumber(iRandomLimit) == 0)
    {
        if (pvLight->wRadiusTarget != 0)
        {
            pvLight->wRadiusTarget = 0;
        }
        else
        {
            pvLight->wRadiusTarget = pvLight->wRadius;
        }
    }

    return TRUE;
}

// Address: 0x000C6BEA
intptr_t fxflickerdim(ObjectRecord *pvObject, int iDropAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight = GetLightBlock(pvObject);
    int iRandomDrop = GetLimitedRandomNumber(abs(iDropAmount));

    pvLight->recColor.wRed = pvLight->wColorRedTarget - iRandomDrop;
    if (pvLight->recColor.wRed < -255)
    {
        pvLight->recColor.wRed = -255;
    }

    pvLight->recColor.wGreen = pvLight->wColorGreenTarget - iRandomDrop;
    if (pvLight->recColor.wGreen < -255)
    {
        pvLight->recColor.wGreen = -255;
    }

    pvLight->recColor.wBlue = pvLight->wColorBlueTarget - iRandomDrop;
    if (pvLight->recColor.wBlue < -255)
    {
        pvLight->recColor.wBlue = -255;
    }

    return TRUE;
}

// Address: 0x000C6CA8
intptr_t fxlightsize(ObjectRecord *pvObject, int16_t wSizeAmount, int16_t wSizeInterval)
{
    LOG_INCOMPLETE_FUNCTION()

    LightBlock *pvLight = GetLightBlock(pvObject);

    pvLight->wSizeAmount = wSizeAmount;
    pvLight->wSizeInterval = wSizeInterval;
    pvLight->wSizeTimer = 0;

    return FALSE;
}
