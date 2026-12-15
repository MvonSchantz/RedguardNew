
#include "redguard.h"
#include "rain.h"

#include "memory.h"

#include "3dlib.h"

#include "world.h"

#include <string.h>

#include <stdlib.h>

#include "WatcomEmulation.h"

#include "camera.h"

#include "speed.h"

#include "vector.h"

#include "xngine.h"

// Address: 0x001A6FAB
RainDropRecord *pvRainDropArray1A6FAB;

// Address: 0x001A6FAF
int bRainSystemOpen1A6FAF;

// Address: 0x001A6FBF
int iRainDelay1A6FBF;

// Address: 0x00200CA0
int iRainUnknown200CA0;

// Address: 0x00200CA4
struct ResourceSubBlock *pvRainDropSubBlock200CA4;

// Address: 0x00200CA8
int iRainSpawnedCount200CA8;

// Address: 0x00200CAC
int iRainStartPlaneSHL8200CAC;

// Address: 0x00200CB0
int iRainEndPlaneSHL8200CB0;

// Address: 0x00200CB4
int iRainDropCount200CB4;

// Address: 0x000BF5FB
// Address: 0x000BF5FB
void OpenRainSystem(int iRainDrops, int iRainStart, int iRainEnd)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseRainSystem();

    if (iRainDrops > 0)
    {
        pvRainDropArray1A6FAB = AllocateMemory(56 * iRainDrops);
        memset(pvRainDropArray1A6FAB, 0, 56 * iRainDrops);

        bRainSystemOpen1A6FAF = TRUE;
        iRainDropCount200CB4 = iRainDrops;
        pvRainDropSubBlock200CA4 = GetResourceSubBlockByName("RAINDROP");
        iRainSpawnedCount200CA8 = 0;
        iRainEndPlaneSHL8200CB0 = iRainEnd << 8;
        iRainStartPlaneSHL8200CAC = iRainStart << 8;
        iRainUnknown200CA0 = 0;
        iRainDelay1A6FBF = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iRainDelay;
    }
}

// Address: 0x000BF6A4
void CloseRainSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bRainSystemOpen1A6FAF != FALSE)
    {
        if (pvRainDropArray1A6FAB != NULL)
        {
            FreeMemory(pvRainDropArray1A6FAB);
        }
        pvRainDropArray1A6FAB = NULL;
        bRainSystemOpen1A6FAF = FALSE;
        iRainDropCount200CB4 = 0;
        iRainSpawnedCount200CA8 = 0;
    }
}
// Address: 0x000BF6FD
// Address: 0x000BF6FD
void FillRainSystemDrops()
{
    LOG_INCOMPLETE_FUNCTION()

    RainDropRecord *pvRainDrop = pvRainDropArray1A6FAB;
    int i;

    for (i = 0; i < iRainDropCount200CB4; i++)
    {
        SetIdentityMatrix(&pvRainDrop->rgfltMatrix[0]);
        RotateMatrixY(&pvRainDrop->rgfltMatrix[0], 0);
        RotateMatrixX(&pvRainDrop->rgfltMatrix[0], 1024);
        RotateMatrixZ(&pvRainDrop->rgfltMatrix[0], 0);

        if ((rand_() & 3) == 1)
        {
            iRainSpawnedCount200CA8++;
            pvRainDrop->bActive = TRUE;
            pvRainDrop->iVelocity = (rand_() & 0x30) + 48;
            pvRainDrop->recPosition.iY = iRainStartPlaneSHL8200CAC + ((rand_() & 0x1FF) << 8);
            pvRainDrop->recPosition.iX = recCameraState1DE95C.recSceneState.recPosition.iX
                                        + ((rand_() & 0xFFF) << 8) - 0x80000;
            pvRainDrop->recPosition.iZ = recCameraState1DE95C.recSceneState.recPosition.iZ
                                        + ((rand_() & 0xFFF) << 8) - 0x80000;
            pvRainDrop->recPosition.iZ -= 86 * pvRainDrop->iVelocity
                                        * (abs(iRainEndPlaneSHL8200CB0 - pvRainDrop->recPosition.iY)
                                           / (241 * pvRainDrop->iVelocity));
        }

        pvRainDrop++;
    }
}

// Address: 0x000BF928
// Address: 0x000BF928
void RainSystemFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    RainDropRecord *pvRainDrop;
    int i;

    if (bRainSystemOpen1A6FAF != FALSE)
    {
        if (iRainDelay1A6FBF != 0)
        {
            if ((unsigned int)iRainDelay1A6FBF >= (unsigned int)recFrameRateState1A461C.iFrameStep)
            {
                iRainDelay1A6FBF -= recFrameRateState1A461C.iFrameStep;
                return;
            }

            iRainDelay1A6FBF = 0;
        }

        pvRainDrop = pvRainDropArray1A6FAB;

        for (i = 0; i < iRainDropCount200CB4; i++)
        {
            if (pvRainDrop->bActive != 0)
            {
                pvRainDrop->recPosition.iZ += (recFrameTimingState1EEBF4.iFrameStepPublished * 86 * pvRainDrop->iVelocity) >> 8;
                pvRainDrop->recPosition.iY += (recFrameTimingState1EEBF4.iFrameStepPublished * 241 * pvRainDrop->iVelocity) >> 8;

                if (pvRainDrop->recPosition.iY > iRainEndPlaneSHL8200CB0
                    || IsRainDropInRainSphere(pvRainDrop) == 1)
                {
                    pvRainDrop->bActive = FALSE;
                    iRainSpawnedCount200CA8--;
                }
            }
            else if ((rand_() & 3) == 1)
            {
                iRainSpawnedCount200CA8++;
                pvRainDrop->bActive = TRUE;
                pvRainDrop->iVelocity = (rand_() & 0x30) + 48;
                pvRainDrop->recPosition.iY = iRainStartPlaneSHL8200CAC;
                pvRainDrop->recPosition.iX = recCameraState1DE95C.recSceneState.recPosition.iX
                                            + ((rand_() & 0xFFF) << 8) - 0x80000;
                pvRainDrop->recPosition.iZ = recCameraState1DE95C.recSceneState.recPosition.iZ
                                            + ((rand_() & 0xFFF) << 8) - 0x80000;
                pvRainDrop->recPosition.iZ -= 86 * pvRainDrop->iVelocity
                                            * (abs(iRainEndPlaneSHL8200CB0 - iRainStartPlaneSHL8200CAC)
                                               / (241 * pvRainDrop->iVelocity));
            }

            pvRainDrop++;
        }
    }
}

// Address: 0x000BFADD
// Address: 0x000BFADD
int IsRainDropInRainSphere(RainDropRecord *pvRainDrop)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < WORLD_RAIN_SPHERE_COUNT; i++)
    {
        if (rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgiRainSphereScale[i] > 0)
        {
            if (Distance(pvRainDrop->recPosition.iX - rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgiRainSphere[i].iX,
                         pvRainDrop->recPosition.iY - rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgiRainSphere[i].iY,
                         pvRainDrop->recPosition.iZ - rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgiRainSphere[i].iZ)
                <= rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgiRainSphereScale[i])
            {
                return TRUE;
            }
        }
    }

    return FALSE;
}

// Address: 0x000BF84C
// Address: 0x000BF84C
void DrawRainDrops()
{
    LOG_INCOMPLETE_FUNCTION()

    RainDropRecord *pvRainDrop = pvRainDropArray1A6FAB;
    AnimationRecord *pvAnimation;
    int i;

    if (bRainSystemOpen1A6FAF != FALSE && iRainSpawnedCount200CA8 != 0 && iRainDelay1A6FBF == 0)
    {
        for (i = 0; i < iRainDropCount200CB4; i++)
        {
            if (pvRainDrop->bActive != 0)
            {
                pvAnimation = XngineNextAnimationRecord();
                pvAnimation->pvSubBlock = pvRainDropSubBlock200CA4;
                pvAnimation->recPosition.fltX = (float)(pvRainDrop->recPosition.iX >> 8);
                pvAnimation->recPosition.fltY = (float)(pvRainDrop->recPosition.iY >> 8);
                pvAnimation->recPosition.fltZ = (float)(pvRainDrop->recPosition.iZ >> 8);
                memcpy(&pvAnimation->rgfltMatrix2C[0], &pvRainDrop->rgfltMatrix[0], sizeof(pvAnimation->rgfltMatrix2C));
            }

            pvRainDrop++;
        }
    }
}

