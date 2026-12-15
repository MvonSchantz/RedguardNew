
#include "redguard.h"
#include "gentask.h"

#include "system.h"

#include "3dlib.h"
#include "3dfx.h"
#include "3dobjman.h"
#include "camera.h"
#include "combat.h"
#include "debug.h"
#include "fxtex.h"
#include "main.h"
#include "map.h"
#include "mapfam.h"
#include "message.h"
#include "mnumain.h"
#include "node.h"
#include "object.h"
#include "player.h"
#include "rai.h"
#include "speed.h"
#include "surface.h"
#include "task.h"
#include "vector.h"
#include "weaponai.h"

// Address: 0x001A391E
int16_t perhaps_wPlayerLoadFlag1A391E;

// Address: 0x0004A46B
intptr_t viewgxa(ObjectRecord *pvObject, char *strFileName, int iFrame, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    BitmapEntry *pvBitmapChain;

    pvBitmapChain = (BitmapEntry *)ptrScriptRunHandle16000C;

    if (iScriptRunFramesElapsed == 0 && pvBitmapChain == NULL)
    {
        pvBitmapChain = OpenBitmap(strFileName, rgbStartupPalette201FB8);
        LoadPalette(rgbStartupPalette201FB8, 6);
        ptrScriptRunHandle16000C = (intptr_t)pvBitmapChain;
        BindTextures();
    }

    if (iFrames - 1 > iScriptRunFramesElapsed)
    {
        dwGxaFrameX1E9F54 = (640 - pvBitmapChain->wWidth) >> 1;
        dwMainloopSplash2Y1E9F48 = (480 - pvBitmapChain->wHeight) >> 1;
        pvMainloopSplashBitmap1E9F60 = pvBitmapChain->rgpChainEntries[iFrame];
        pvMainloopSplashBitmap21E9F70 = NULL;

        return TRUE;
    }

    FreeLinkedChain(pvBitmapChain);
    BindTextures();
    pvMainloopSplashBitmap1E9F60 = NULL;

    return FALSE;
}

// Address: 0x0004A554
intptr_t animategxa(ObjectRecord *pvObject, char *strFileName, int iFrame, int iFrameDelay, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    BitmapEntry *pvBitmapChain;
    int iNextFrame;

    pvBitmapChain = (BitmapEntry *)ptrScriptRunHandle16000C;

    if (iScriptRunFramesElapsed == 0 && pvBitmapChain == NULL)
    {
        pvBitmapChain = OpenBitmap(strFileName, NULL);
        ptrScriptRunHandle16000C = (intptr_t)pvBitmapChain;
        iScriptRunState160010 = 0;
        BindTextures();
    }

    if (iFrames - 1 > iScriptRunFramesElapsed)
    {
        dwGxaFrameX1E9F54 = (640 - pvBitmapChain->wWidth) >> 1;
        dwMainloopSplash2Y1E9F48 = (480 - pvBitmapChain->wHeight) >> 1;
        pvMainloopSplashBitmap1E9F60 = pvBitmapChain->rgpChainEntries[iFrame];

        iNextFrame = iScriptRunState160010 + iFrame + 1;

        if (pvBitmapChain->iTotalBitmaps <= iNextFrame)
        {
            iNextFrame = iFrame + 1;
        }

        dwMainloopSplash1X1E9F50 = (640 - pvBitmapChain->wWidth) >> 1;
        dwMainloopSplash2X1E9F4C = (480 - pvBitmapChain->wHeight) >> 1;
        pvMainloopSplashBitmap21E9F70 = pvBitmapChain->rgpChainEntries[iNextFrame];

        for (iScriptRunState160010 += recFrameRateState1A461C.iFrameStep; iScriptRunState160010 > iFrameDelay; iScriptRunState160010 -= iFrameDelay)
        {
            ;
        }

        return TRUE;
    }

    FreeLinkedChain(pvBitmapChain);
    pvMainloopSplashBitmap1E9F60 = NULL;
    pvMainloopSplashBitmap21E9F70 = NULL;
    BindTextures();

    return FALSE;
}

// Address: 0x0004A6C3
// Address: 0x0004A6C3
intptr_t playeronscape(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return recPlayerSurfaceUnderBlock1DEA42.bSurfaceReadClass == SURFACE_READ_CLASS_OBJECT_POSITION;
}

// Address: 0x0004A6F9
// Address: 0x0004A6F9
intptr_t mainloopexit(ObjectRecord *pvObject, int iExitState)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iExitState >= MAIN_STATE_LOAD_LAST_GAME)
    {
        dwMainloopExitState1E9F7C = iExitState;
    }

    return 0;
}

// Address: 0x0004A7C0
// Address: 0x0004A7C0
intptr_t playeroffset(ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recPosition;
    int *piMapPosition;

    recPosition.iX = iOffsetX;
    recPosition.iY = iOffsetY;
    recPosition.iZ = iOffsetZ;
    piMapPosition = GetMapPositionBlock(pvObject);
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    pvPlayerObject->recPosition.iX = recPosition.iX + piMapPosition[0];
    pvPlayerObject->recPosition.iY = recPosition.iY + piMapPosition[1];
    pvPlayerObject->recPosition.iZ = recPosition.iZ + piMapPosition[2];

    return 0;
}

// Address: 0x0004A843
// Address: 0x0004A843
intptr_t playeroffsettask(ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recPosition;
    int *piMapPosition;

    recPosition.iX = iOffsetX;
    recPosition.iY = iOffsetY;
    recPosition.iZ = iOffsetZ;
    piMapPosition = GetMapPositionBlock(pvObject);

    if (pvObject->recPosition.iX == pvObject->iPositionX3
        && pvObject->recPosition.iY == pvObject->iPositionY3
        && pvObject->recPosition.iZ == pvObject->iPositionZ3
        && pvObject->recAngle.iX == pvObject->recAppliedAngle.iX
        && pvObject->recAngle.iY == pvObject->recAppliedAngle.iY
        && pvObject->recAngle.iZ == pvObject->recAppliedAngle.iZ)
    {
        ptrScriptRunHandle16000C += recFrameRateState1A461C.iFrameStep;
    }

    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    pvPlayerObject->recPosition.iX = recPosition.iX + piMapPosition[0];
    pvPlayerObject->recPosition.iY = recPosition.iY + piMapPosition[1];
    pvPlayerObject->recPosition.iZ = recPosition.iZ + piMapPosition[2];
    memcpy(&pvPlayerObject->recAnimation.rgfltMatrix2C[0], &pvObject->recAnimation.rgfltMatrix2C[0], sizeof(pvObject->recAnimation.rgfltMatrix2C));
    pvPlayerObject->recAngle = pvObject->recAngle;
    pvPlayerObject->recAppliedAngle = pvObject->recAppliedAngle;

    return TRUE;
}

// Address: 0x0004A9D5
int *GetMapPositionBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsSlave(pvObject) != 0)
    {
        return &pvObject->iPositionX2;
    }

    if (HasPositionBlock(pvObject) != 0)
    {
        return &pvObject->pvPositionBlock->recPosition.iX;
    }

    return &pvObject->recPosition.iX;
}

// Address: 0x0004AA30
// Address: 0x0004AA30
int *GetMapTargetPositionBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsSlave(pvObject) != 0)
    {
        return &pvObject->recTargetPosition.iX;
    }

    if (HasPositionBlock(pvObject) != 0)
    {
        return &pvObject->pvPositionBlock->recTargetPosition.iX;
    }

    return &pvObject->iPositionX3;
}

// Address: 0x001A4DC9
struct BitmapEntry *pBitmapEntryGameBitmapChain1A4DC9;

// Address: 0x001A4DCD
struct BitmapEntry *pBitmapEntryGameBitmapFrame1A4DCD;

// Address: 0x001A4DD1
struct BitmapEntry *pBitmapEntryGameBitmapFrame21A4DD1;

// Address: 0x0004AAE9
// Address: 0x0004AAE9
intptr_t showbitmap(ObjectRecord *pvObject, int iLayer, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    struct BitmapEntry *pvGameBitmap = pBitmapEntryGameBitmapChain1A4DC9;

    if (pvGameBitmap == NULL)
    {
        return FALSE;
    }

    if (iLayer < 0 || iLayer > 1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(201);
    }

    if (pvGameBitmap->iTotalBitmaps <= iFrame || iFrame < 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(201);
    }

    if (pvGameBitmap->rgpChainEntries[iFrame] == pBitmapEntryGameBitmapFrame1A4DCD ||
        pvGameBitmap->rgpChainEntries[iFrame] == pBitmapEntryGameBitmapFrame21A4DD1)
    {
        return FALSE;
    }

    if (SelectGameBitmapFrameSlot() != FALSE)
    {
        pBitmapEntryGameBitmapFrame21A4DD1 = pvGameBitmap->rgpChainEntries[iFrame];
        iGameBitmapFrame2Layer1F0058 = iLayer;
        perhaps_iHudFrameIndex1F0050 = iFrame;
    }
    else
    {
        pBitmapEntryGameBitmapFrame1A4DCD = pvGameBitmap->rgpChainEntries[iFrame];
        iGameBitmapFrame1Layer1F005C = iLayer;
        perhaps_iHudFrameIndex1F0054 = iFrame;
    }

    return FALSE;
}

// Address: 0x0004ACCB
// Address: 0x0004ACCB
int SelectGameBitmapFrameSlot()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pBitmapEntryGameBitmapFrame1A4DCD == NULL)
    {
        perhaps_bHudFlipFlag1F004C = TRUE;

        return FALSE;
    }

    if (pBitmapEntryGameBitmapFrame21A4DD1 == NULL)
    {
        perhaps_bHudFlipFlag1F004C = FALSE;

        return TRUE;
    }

    if (perhaps_bHudFlipFlag1F004C == FALSE)
    {
        perhaps_bHudFlipFlag1F004C = TRUE;

        return FALSE;
    }

    perhaps_bHudFlipFlag1F004C = FALSE;

    return TRUE;
}

// Address: 0x0004AD4A
// Address: 0x0004AD4A
intptr_t unshowbitmap(ObjectRecord *pvObject, int iLayer)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pBitmapEntryGameBitmapChain1A4DC9 == NULL)
    {
        return FALSE;
    }

    if (iGameBitmapFrame1Layer1F005C == iLayer)
    {
        pBitmapEntryGameBitmapFrame1A4DCD = NULL;
        perhaps_iHudFrameIndex1F0054 = -1;
    }
    else if (iGameBitmapFrame2Layer1F0058 == iLayer)
    {
        pBitmapEntryGameBitmapFrame21A4DD1 = NULL;
        perhaps_iHudFrameIndex1F0050 = -1;
    }
    else
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(201);
    }

    return FALSE;
}

// Address: 0x0004AC22
struct BitmapEntry *GetGameBitmap4AC22()
{
    LOG_INCOMPLETE_FUNCTION()

    struct BitmapEntry *pvGameBitmap = pBitmapEntryGameBitmapChain1A4DC9;

    if (pBitmapEntryGameBitmapChain1A4DC9 != NULL)
    {
        if (perhaps_iHudFrameIndex1F0054 == -1)
        {
            pBitmapEntryGameBitmapFrame1A4DCD = NULL;
        }
        else
        {
            pvGameBitmap = pBitmapEntryGameBitmapChain1A4DC9->rgpChainEntries[perhaps_iHudFrameIndex1F0054];
            pBitmapEntryGameBitmapFrame1A4DCD = pvGameBitmap;
        }

        if (perhaps_iHudFrameIndex1F0050 == -1)
        {
            pBitmapEntryGameBitmapFrame21A4DD1 = NULL;
        }
        else
        {
            pvGameBitmap = pBitmapEntryGameBitmapChain1A4DC9->rgpChainEntries[perhaps_iHudFrameIndex1F0050];
            pBitmapEntryGameBitmapFrame21A4DD1 = pvGameBitmap;
        }
    }
    else
    {
        perhaps_iHudFrameIndex1F0050 = -1;
        perhaps_iHudFrameIndex1F0054 = -1;
        pBitmapEntryGameBitmapFrame1A4DCD = NULL;
        pBitmapEntryGameBitmapFrame21A4DD1 = NULL;
    }

    return pvGameBitmap;
}

// Address: 0x00045038
// Address: 0x00045038
intptr_t playerdistance(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDelta;
    int *piMapPosition;

    if (iUnknown1F29D8 != 0)
    {
        return 9999999;
    }

    if (pvObject == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(116);
    }

    if (pvPlayerObject != NULL)
    {
        recDelta.iX = pvPlayerObject->recPosition.iX;
        recDelta.iY = pvPlayerObject->recPosition.iY;
        recDelta.iZ = pvPlayerObject->recPosition.iZ;
    }
    else
    {
        recDelta.iX = recCameraState1DE95C.recSceneState.recPosition.iX;
        recDelta.iY = recCameraState1DE95C.recSceneState.recPosition.iY;
        recDelta.iZ = recCameraState1DE95C.recSceneState.recPosition.iZ;
    }

    piMapPosition = GetMapPositionBlock(pvObject);

    recDelta.iX = abs(recDelta.iX - piMapPosition[0]);
    recDelta.iY = abs(recDelta.iY - piMapPosition[1]);
    recDelta.iZ = abs(recDelta.iZ - piMapPosition[2]);

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        DebugPrint5E89E("PlayerDist( 0x%p ) distance %d", pvObject, recDelta.iX + recDelta.iY + recDelta.iZ);
    }

    return recDelta.iX + recDelta.iY + recDelta.iZ;
}

// Address: 0x000451C5
// Address: 0x000451C5
intptr_t acurateplayerdistance(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;
    int *piCharacterPosition;

    piMapPosition = GetMapPositionBlock(pvObject);

    if (iUnknown1F29D8 != 0)
    {
        return 9999999;
    }

    if (pvPlayerObject != NULL)
    {
        piCharacterPosition = GetMapPositionBlock(pvPlayerObject);
    }
    else
    {
        piCharacterPosition = (int *)&recCameraState1DE95C.recSceneState.recPosition;
    }

    return Distance(piMapPosition[0] - piCharacterPosition[0],
                    piMapPosition[1] - piCharacterPosition[1],
                    piMapPosition[2] - piCharacterPosition[2]);
}

// Address: 0x0004530A
// Address: 0x0004530A
intptr_t playerfacing(ObjectRecord *pvObject, short iAngle, int iTolerance)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *pvAngleTriple;
    int iBaseAngle;

    pvAngleTriple = GetAngleTripleOfObject(pvObject);
    iBaseAngle = (iAngle + pvAngleTriple->iY) & 0x7FF;

    return abs(AngleDifference(pvPlayerObject->recAngle.iY, iBaseAngle)) <= iTolerance;
}

// Address: 0x00045378
// Address: 0x00045378
intptr_t playerarc(ObjectRecord *pvObject, short iAngle, int iTolerance)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;
    IntPoint *pvAngleTriple;
    int iBaseAngle;

    piMapPosition = GetMapPositionBlock(pvObject);
    pvAngleTriple = GetAngleTripleOfObject(pvObject);
    iBaseAngle = (-AngleFromPositionDelta(piMapPosition[0] - pvPlayerObject->recPosition.iX,
                                          piMapPosition[2] - pvPlayerObject->recPosition.iZ)) & 0x7FF;

    return abs(AngleDifference((pvAngleTriple->iY - iAngle) & 0x7FF, iBaseAngle)) <= iTolerance;
}

// Address: 0x00045473
// Address: 0x00045473
intptr_t playerlooking(ObjectRecord *pvObject, int iTolerance)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;
    int iBaseAngle;

    piMapPosition = GetMapPositionBlock(pvObject);
    iBaseAngle = (-AngleFromPositionDelta(pvPlayerObject->recPosition.iX - piMapPosition[0],
                                          pvPlayerObject->recPosition.iZ - piMapPosition[2])) & 0x7FF;

    return abs(AbsDiffClamp2048((pvPlayerObject->recAngle.iY + 1024) & 0x7FF, iBaseAngle)) <= iTolerance;
}

// Address: 0x0004550D
// Address: 0x0004550D
intptr_t playertilt(ObjectRecord *pvObject, int iAngle, int iSpeed, int iFrameDivide)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMaxDistance;
    int iBaseAngle;
    int iTiltAngle;
    int iTurnAngle;
    int iDistance;
    int iScale;
    int iStartTiltDistance;
    int iStartTurnDistance;
    int iTiltStep;
    int iTurnStep;

    if (IsSlave(pvObject) != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(137);
    }

    if (pvObject->recSize.recRadius.iX <= pvObject->recSize.recRadius.iZ)
    {
        iMaxDistance = (pvObject->recSize.recRadius.iZ << 8) / 2;
    }
    else
    {
        iMaxDistance = (pvObject->recSize.recRadius.iX << 8) / 2;
    }

    if (pvPlayerObject->pvCollideObject1D4 == pvObject)
    {
        iBaseAngle = (pvObject->recAngle.iY + playerarctan(pvObject) + iAngle) & 0x7FF;

        if (iBaseAngle < 1024)
        {
            iTiltAngle = 1024 - iBaseAngle - 512;
        }
        else
        {
            iTiltAngle = iBaseAngle - 1536;
        }

        if (iBaseAngle >= 512)
        {
            if (iBaseAngle < 1536)
            {
                iTurnAngle = 1024 - iBaseAngle;
            }
            else
            {
                iTurnAngle = iBaseAngle - 2048;
            }
        }
        else
        {
            iTurnAngle = iBaseAngle;
        }
        iTiltAngle = -iTiltAngle;

        iDistance = Distance(pvObject->recPosition.iX - pvPlayerObject->recPosition.iX,
                             0,
                             pvObject->recPosition.iZ - pvPlayerObject->recPosition.iZ);
        if (iDistance > iMaxDistance)
        {
            iDistance = iMaxDistance;
        }

        iScale = (((iDistance * (0x1000000 / iMaxDistance)) >> 16) * iSpeed) >> 8;
        iTiltAngle = ((iScale * iTiltAngle) >> 8) & 0x7FF;
        iTurnAngle = ((iScale * iTurnAngle) >> 8) & 0x7FF;
    }
    else
    {
        iTiltAngle = 0;
        iTurnAngle = 0;
    }

    if (pvObject->recAngle.iX == iTiltAngle && pvObject->recAngle.iZ == iTurnAngle)
    {
        return TRUE;
    }

    iStartTiltDistance = AbsDiffClamp2048(pvObject->recAngle.iX, iTiltAngle);
    iStartTurnDistance = AbsDiffClamp2048(pvObject->recAngle.iZ, iTurnAngle);
    iTiltStep = iStartTiltDistance;
    iTurnStep = iStartTurnDistance;

    if (iFrameDivide != 0)
    {
        iTiltStep /= iFrameDivide;
        if (iTiltStep < 1)
        {
            iTiltStep = 1;
        }
        iTurnStep /= iFrameDivide;
        if (iTurnStep < 1)
        {
            iTurnStep = 1;
        }
    }

    iTiltStep = recFrameRateState1A461C.iFrameStep * iTiltStep;
    iTurnStep = recFrameRateState1A461C.iFrameStep * iTurnStep;

    if (iStartTiltDistance > iTiltStep)
    {
        pvObject->recAngle.iX += iTiltStep;
    }
    else
    {
        pvObject->recAngle.iX = iTiltAngle;
    }

    if (iStartTurnDistance > iTurnStep)
    {
        pvObject->recAngle.iZ += iTurnStep;
    }
    else
    {
        pvObject->recAngle.iZ = iTurnAngle;
    }

    reloadrotation(pvObject);

    return TRUE;
}

// Address: 0x000457E6
// Address: 0x000457E6
intptr_t playertiltrevx(ObjectRecord *pvObject, short iAngle, int iSpeed, int iFrameDivide)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMaxDistance;
    int iBaseAngle;
    int iTiltAngle;
    int iTurnAngle;
    int iDistance;
    int iScale;
    int iStartTiltDistance;
    int iStartTurnDistance;
    int iTiltStep;
    int iTurnStep;

    if (IsSlave(pvObject) != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(137);
    }

    if (pvObject->recSize.recRadius.iX <= pvObject->recSize.recRadius.iZ)
    {
        iMaxDistance = (pvObject->recSize.recRadius.iZ << 8) / 2;
    }
    else
    {
        iMaxDistance = (pvObject->recSize.recRadius.iX << 8) / 2;
    }

    if (pvPlayerObject->pvCollideObject1D4 == pvObject)
    {
        iBaseAngle = (playerarctan(pvObject) + iAngle) & 0x7FF;

        if (iBaseAngle < 1024)
        {
            iTiltAngle = 1024 - iBaseAngle - 512;
        }
        else
        {
            iTiltAngle = iBaseAngle - 1536;
        }

        if (iBaseAngle >= 512)
        {
            if (iBaseAngle < 1536)
            {
                iTurnAngle = 1024 - iBaseAngle;
            }
            else
            {
                iTurnAngle = iBaseAngle - 2048;
            }
        }
        else
        {
            iTurnAngle = iBaseAngle;
        }
        iTurnAngle = -iTurnAngle;

        iDistance = Distance(pvObject->recPosition.iX - pvPlayerObject->recPosition.iX,
                             0,
                             pvObject->recPosition.iZ - pvPlayerObject->recPosition.iZ);
        if (iDistance > iMaxDistance)
        {
            iDistance = iMaxDistance;
        }

        iScale = (((iDistance * (0x1000000 / iMaxDistance)) >> 16) * iSpeed) >> 8;
        iTiltAngle = ((iScale * iTiltAngle) >> 8) & 0x7FF;
        iTurnAngle = ((iScale * iTurnAngle) >> 8) & 0x7FF;
    }
    else
    {
        iTiltAngle = 0;
        iTurnAngle = 0;
    }

    if (pvObject->recAngle.iX == iTiltAngle && pvObject->recAngle.iZ == iTurnAngle)
    {
        return TRUE;
    }

    iStartTiltDistance = AbsDiffClamp2048(pvObject->recAngle.iX, iTiltAngle);
    iStartTurnDistance = AbsDiffClamp2048(pvObject->recAngle.iZ, iTurnAngle);
    iTiltStep = iStartTiltDistance;
    iTurnStep = iStartTurnDistance;

    if (iFrameDivide != 0)
    {
        iTiltStep /= iFrameDivide;
        if (iTiltStep < 1)
        {
            iTiltStep = 1;
        }
        iTurnStep /= iFrameDivide;
        if (iTurnStep < 1)
        {
            iTurnStep = 1;
        }
    }

    iTiltStep = recFrameRateState1A461C.iFrameStep * iTiltStep;
    iTurnStep = recFrameRateState1A461C.iFrameStep * iTurnStep;

    if (iStartTiltDistance > iTiltStep)
    {
        pvObject->recAngle.iX += iTiltStep;
    }
    else
    {
        pvObject->recAngle.iX = iTiltAngle;
    }

    if (iStartTurnDistance > iTurnStep)
    {
        pvObject->recAngle.iZ += iTurnStep;
    }
    else
    {
        pvObject->recAngle.iZ = iTurnAngle;
    }

    reloadrotation(pvObject);

    return TRUE;
}

// Address: 0x00045AB3
// Address: 0x00045AB3
intptr_t playerarctan(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;

    piMapPosition = GetMapPositionBlock(pvObject);

    return AngleFromPositionDelta(piMapPosition[0] - pvPlayerObject->recPosition.iX,
                                  piMapPosition[2] - pvPlayerObject->recPosition.iZ) & 0x7FF;
}

// Address: 0x00046867
intptr_t resurrect(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ClearNodeTags(pvObject);

    if (pvObject->bDead == 1 || pvObject->bAiType == 8)
    {
        pvObject->bDead = FALSE;

        if (pvObject->pvCombat != NULL)
        {
            if (pvObject->bAiType == 6)
            {
                ClearObjectCombatState(pvObject);
            }

            BuildCombatRecord(pvObject);

            if (ismessagewaiting(pvObject) != 0)
            {
                deletemessage(pvObject);
            }
        }
    }

    return 0;
}

// Address: 0x0004B265
intptr_t inrectangle(ObjectRecord *pvObject, int iRectX1, int iRectZ1, int iRectX2, int iRectZ2)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;
    int iMinX;
    int iMaxX;
    int iMinZ;
    int iMaxZ;
    int iSwap;

    piMapPosition = GetMapPositionBlock(pvObject);
    iMinX = iRectX1;
    iMaxX = iRectX2;
    iMinZ = iRectZ1;
    iMaxZ = iRectZ2;

    if (iMinX > iMaxX)
    {
        iSwap = iMinX;
        iMinX = iMaxX;
        iMaxX = iSwap;
    }

    if (iMinZ > iMaxZ)
    {
        iSwap = iMinZ;
        iMinZ = iMaxZ;
        iMaxZ = iSwap;
    }

    return piMapPosition[0] >= iMinX && piMapPosition[0] <= iMaxX && piMapPosition[2] >= iMinZ && piMapPosition[2] <= iMaxZ;
}

// Address: 0x0004B306
intptr_t incircle(ObjectRecord *pvObject, int iCenterX, int iCenterZ, int iRadius)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;

    piMapPosition = GetMapPositionBlock(pvObject);

    return Distance(piMapPosition[0] - iCenterX, 0, piMapPosition[2] - iCenterZ) <= iRadius;
}

// Address: 0x0004B3EA
struct ObjectRecord *loadstatic(struct ObjectRecord *pvObject, char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pv3DArtFrame = GetResourceSubBlockByName(strName);
    pvObject->b3DArtObject = TRUE;

    return pvObject;
}

// Address: 0x0004B422
struct ObjectRecord *unloadstatic(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvAiAnimation != NULL)
    {
        pvObject->b3DArtObject = FALSE;
    }

    return pvObject;
}

// Address: 0x000468F1
intptr_t movetolocation(ObjectRecord *pvObject, int iLocation, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    IntPoint recMoveVector;
    IntPoint recPosition;
    int iMoveDistance;
    int iFrameMeasure;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);

    if (IsSlave(pvObject) != 0)
    {
        recPosition.iX = pvObject->iPositionX2;
        recPosition.iY = pvObject->iPositionY2;
        recPosition.iZ = pvObject->iPositionZ2;
    }
    else
    {
        recPosition.iX = pvObject->recPosition.iX;
        recPosition.iY = pvObject->recPosition.iY;
        recPosition.iZ = pvObject->recPosition.iZ;
    }

    if (iScriptRunFramesElapsed <= iFrames)
    {
        recMoveVector.iX = piLocation->iX - recPosition.iX;
        recMoveVector.iY = piLocation->iY - recPosition.iY;
        recMoveVector.iZ = piLocation->iZ - recPosition.iZ;
        NormalizeVector(&recMoveVector);

        iMoveDistance = Distance(recPosition.iX - piLocation->iX, recPosition.iY - piLocation->iY, recPosition.iZ - piLocation->iZ);
        iFrameMeasure = (recFrameTimingState1EEBF4.iFrameStepPublished * (iMoveDistance / (iFrames + 1 - iScriptRunFramesElapsed))) >> 8;

        recMoveVector.iX = ((recMoveVector.iX >> 8) * iFrameMeasure) >> 8;
        recMoveVector.iY = ((recMoveVector.iY >> 8) * iFrameMeasure) >> 8;
        recMoveVector.iZ = ((recMoveVector.iZ >> 8) * iFrameMeasure) >> 8;

        pvObject->recPosition.iX += recMoveVector.iX;
        pvObject->recPosition.iY += recMoveVector.iY;
        pvObject->recPosition.iZ += recMoveVector.iZ;
        AddObjectToMapRemapQueue(pvObject);

        return 1;
    }

    pvObject->recPosition.iX = piLocation->iX;
    pvObject->recPosition.iY = piLocation->iY;
    pvObject->recPosition.iZ = piLocation->iZ;
    AddObjectToMapRemapQueue(pvObject);

    return 0;
}

// Address: 0x00046A6E
intptr_t wandertolocation(ObjectRecord *pvObject, int iLocation, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    IntPoint recMoveVector;
    IntPoint recPosition;
    int iFrameMeasure;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);

    if (IsSlave(pvObject) != 0)
    {
        recPosition.iX = pvObject->iPositionX2;
        recPosition.iY = pvObject->iPositionY2;
        recPosition.iZ = pvObject->iPositionZ2;
    }
    else
    {
        recPosition.iX = pvObject->recPosition.iX;
        recPosition.iY = pvObject->recPosition.iY;
        recPosition.iZ = pvObject->recPosition.iZ;
    }

    if (wScriptRunState160018 == 0)
    {
        wScriptRunState160018 = 1;
        iScriptRunState160010 = Distance(recPosition.iX - piLocation->iX, recPosition.iY - piLocation->iY, recPosition.iZ - piLocation->iZ) / iFrames;
    }

    recMoveVector.iX = piLocation->iX - recPosition.iX;
    recMoveVector.iY = piLocation->iY - recPosition.iY;
    recMoveVector.iZ = piLocation->iZ - recPosition.iZ;
    NormalizeVector(&recMoveVector);

    iFrameMeasure = (iScriptRunState160010 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;

    if (Distance(recPosition.iX - piLocation->iX, recPosition.iY - piLocation->iY, recPosition.iZ - piLocation->iZ) > iFrameMeasure)
    {
        recMoveVector.iX = ((recMoveVector.iX >> 8) * iFrameMeasure) >> 8;
        recMoveVector.iY = ((recMoveVector.iY >> 8) * iFrameMeasure) >> 8;
        recMoveVector.iZ = ((recMoveVector.iZ >> 8) * iFrameMeasure) >> 8;

        pvObject->recPosition.iX += recMoveVector.iX;
        pvObject->recPosition.iY += recMoveVector.iY;
        pvObject->recPosition.iZ += recMoveVector.iZ;
        AddObjectToMapRemapQueue(pvObject);

        return 1;
    }

    pvObject->recPosition.iX = piLocation->iX;
    pvObject->recPosition.iY = piLocation->iY;
    pvObject->recPosition.iZ = piLocation->iZ;
    AddObjectToMapRemapQueue(pvObject);

    return 0;
}

// Address: 0x00046C18
intptr_t movetomarker(ObjectRecord *pvObject, int iMarker, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    MapMarkerRecord *pvMarker;
    IntPoint recMoveVector;
    IntPoint recPosition;
    int iMoveMeasure;
    int iMoveDistance;
    int iFrameMeasure;

    iMoveMeasure = ((iFrames - 1 - iScriptRunFramesElapsed) << 8) / recFrameTimingState1EEBF4.iFrameStepPublished;
    pvMarker = GetMapMarker(iMarker);

    if (IsSlave(pvObject) != 0)
    {
        recPosition.iX = pvObject->iPositionX2;
        recPosition.iY = pvObject->iPositionY2;
        recPosition.iZ = pvObject->iPositionZ2;
    }
    else
    {
        recPosition.iX = pvObject->recPosition.iX;
        recPosition.iY = pvObject->recPosition.iY;
        recPosition.iZ = pvObject->recPosition.iZ;
    }

    if (iFrames - 1 > iScriptRunFramesElapsed)
    {
        recMoveVector.iX = pvMarker->recPosition.iX - recPosition.iX;
        recMoveVector.iY = pvMarker->recPosition.iY - recPosition.iY;
        recMoveVector.iZ = pvMarker->recPosition.iZ - recPosition.iZ;
        NormalizeVector(&recMoveVector);

        iMoveDistance = Distance(recPosition.iX - pvMarker->recPosition.iX, recPosition.iY - pvMarker->recPosition.iY, recPosition.iZ - pvMarker->recPosition.iZ);

        if (iMoveMeasure != 0)
        {
            iFrameMeasure = iMoveDistance / iMoveMeasure;

            recMoveVector.iX = ((recMoveVector.iX >> 10) * (iFrameMeasure >> 2)) >> 4;
            recMoveVector.iY = ((recMoveVector.iY >> 10) * (iFrameMeasure >> 2)) >> 4;
            recMoveVector.iZ = ((recMoveVector.iZ >> 10) * (iFrameMeasure >> 2)) >> 4;

            pvObject->recPosition.iX += recMoveVector.iX;
            pvObject->recPosition.iY += recMoveVector.iY;
            pvObject->recPosition.iZ += recMoveVector.iZ;
            AddObjectToMapRemapQueue(pvObject);
        }

        return 1;
    }

    pvObject->recPosition.iX = pvMarker->recPosition.iX;
    pvObject->recPosition.iY = pvMarker->recPosition.iY;
    pvObject->recPosition.iZ = pvMarker->recPosition.iZ;
    AddObjectToMapRemapQueue(pvObject);

    return 0;
}

// Address: 0x00049C06
intptr_t moveaboveme(ObjectRecord *pvTargetObject, int iOffsetX, int iOffsetY, int iOffsetZ, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvScriptObject;
    int *piPositionBlock;
    IntPoint recPosition;

    pvScriptObject = pvScriptObject16001D;
    piPositionBlock = GetMapPositionBlock(pvScriptObject);

    if (IsSlave(pvScriptObject) != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "gentask.c");
        SysExit(137);
    }

    RotateVectorByMatrix(&iOffsetX, &iOffsetY, &iOffsetZ, pvScriptObject->recAnimation.rgfltMatrix2C);

    recPosition.iX = iOffsetX + piPositionBlock[0];
    recPosition.iY = iOffsetY + piPositionBlock[1];
    recPosition.iZ = iOffsetZ + piPositionBlock[2];

    if (pvTargetObject == pvPlayerObject)
    {
        iPlayerState1A3885 = TRUE;
        recUnknownTriple1DEA34.iUnknown0 = recPosition.iX;
        recUnknownTriple1DEA34.iUnknown4 = iSystemStandingHeight + recPosition.iY - (pvTargetObject->recSize.recMax.iY << 8);
        recUnknownTriple1DEA34.iUnknown8 = recPosition.iZ;
        iPlayerState1A3889 = iAngle;
    }
    else
    {
        pvTargetObject->recPosition.iX = recPosition.iX;
        pvTargetObject->recPosition.iY = iSystemStandingHeight + recPosition.iY - (pvTargetObject->recSize.recMax.iY << 8);
        pvTargetObject->recPosition.iZ = recPosition.iZ;
        pvTargetObject->recAngle.iY = iAngle & 0x7FF;
        AddObjectToMapRemapQueue(pvTargetObject);
    }

    return 0;
}

// Address: 0x00049D4F
// Address: 0x00049D4F
intptr_t moveplayeraboveme(ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvTargetObject;
    int *piPositionBlock;
    IntPoint recPosition;

    pvTargetObject = pvPlayerObject;
    piPositionBlock = GetMapPositionBlock(pvObject);
    RotateVectorByMatrix(&iOffsetX, &iOffsetY, &iOffsetZ, pvObject->recAnimation.rgfltMatrix2C);
    recPosition.iX = iOffsetX + piPositionBlock[0];
    recPosition.iY = iOffsetY + piPositionBlock[1];
    recPosition.iZ = iOffsetZ + piPositionBlock[2];

    if (pvTargetObject == pvPlayerObject)
    {
        iPlayerState1A3885 = TRUE;
        recUnknownTriple1DEA34.iUnknown0 = recPosition.iX;
        recUnknownTriple1DEA34.iUnknown4 = recPosition.iY - (pvTargetObject->recSize.recMax.iY << 8) - iSystemStandingHeight;
        recUnknownTriple1DEA34.iUnknown8 = recPosition.iZ;
        iPlayerState1A3889 = iAngle;
    }
    else
    {
        pvTargetObject->recPosition.iX = recPosition.iX;
        pvTargetObject->recPosition.iY = recPosition.iY - (pvTargetObject->recSize.recMax.iY << 8) - iSystemStandingHeight;
        pvTargetObject->recPosition.iZ = recPosition.iZ;
        pvTargetObject->recAngle.iY = iAngle & 0x7FF;
        pvTargetObject->bJumpState = 0;
        pvTargetObject->bFallFlag = pvTargetObject->bJumpState;
    }

    return 0;
}

// Address: 0x0004B138
// Address: 0x0004B138
intptr_t pointat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointZX recDelta;

    recDelta.iZ = (int)(pvScriptObject16001D->recAnimation.recPosition.fltZ
                    - pvObject->recAnimation.recPosition.fltZ);
    recDelta.iX = (int)(pvScriptObject16001D->recAnimation.recPosition.fltX
                    - pvObject->recAnimation.recPosition.fltX);
    pvObject->recAngle.iY = -AngleFromPositionDelta(recDelta.iX, recDelta.iZ) & 0x7FF;

    return 0;
}

// Address: 0x0004B452
// Address: 0x0004B452
intptr_t collideplayerweapon(ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ, int iRadius)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;
    IntPoint recPosition;

    if (IsHoldingWeapon(pvPlayerObject) == 0
        || pvPlayerObject->pvFamily->Flags.bPlayerSheathed == TRUE)
    {
        return 0;
    }

    if (pvPlayerObject->pvCombat->iCombatAnimationState != COMBAT_ANIMATION_STATE_ATTACK)
    {
        return 0;
    }

    piMapPosition = GetMapPositionBlock(pvObject);
    recPosition.iX = piMapPosition[0] + iOffsetX;
    recPosition.iY = piMapPosition[1] + iOffsetY;
    recPosition.iZ = piMapPosition[2] + iOffsetZ;

    return SphereSegmentCollisionTest(recPosition.iX >> 8, recPosition.iY >> 8, recPosition.iZ >> 8, iRadius >> 8,
                                      &pvPlayerObject->pvCombat->recLineTop10,
                                      &pvPlayerObject->pvCombat->recLineTop10);
}

