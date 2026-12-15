
#include "redguard.h"
#include "fxlights.h"
#include "3dfx.h"
#include "andyvid.h"
#include "credits.h"
#include "fileio.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnumain.h"
#include "player.h"
#include "rai.h"
#include "rtx.h"
#include "sky.h"
#include "speed.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "KeyboardEmulation.h"

// Address: 0x002009F8
IncompleteLightRecord recEffectDrawLight2009F8;

static int LightFloorDivideBy256(int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSign = iValue >> 31;

    return (iValue - ((iSign << 8) + (iSign & 1))) >> 8;
}

// Address: 0x000BB039
int PushLightRecord(IncompleteLightRecord *pvLightRecord, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    MapLightRecord *pvSelectedLightRecord;
    MapLightRecord *pvChainLightRecord;
    FloatPoint recLightPosition;
    float fDepthNear;
    float fDepthFar;

    if (iMode == 1)
    {
        SetDepthRange(1.0f, 65535.0f);
        recLightPosition.fltX = (float)(-pvLightRecord->recPosition.iX) + rec3dfxCameraPosition2CA268.recPosition.fltX;
        recLightPosition.fltY = (float)(-pvLightRecord->recPosition.iY) + rec3dfxCameraPosition2CA268.recPosition.fltY;
        recLightPosition.fltZ = (float)(-pvLightRecord->recPosition.iZ) + rec3dfxCameraPosition2CA268.recPosition.fltZ;
        if (iSunImageTextureRecord1A6F09 != -1)
        {
            SetDepthRange(1.0f, 65535.0f);

            SetFog(THREEDFX_FOG_MODE_DISABLE, NULL, 0, 0, 0.0f, 0.0f);
            Set3dfxAmbientColor(255.0f, 255.0f, 255.0f);
            FillDrawTableEntryDB614(iSunImageTextureRecord1A6F09, 0, recLightPosition.fltX, recLightPosition.fltY, recLightPosition.fltZ,
                recXngineSunImageColor1A6F35.recColor.fltRed, recXngineSunAngle1A6F0D.fScale,
                recXngineSunImageColor1A6F35.recColor.fltGreen, recXngineSunImageColor1A6F35.recColor.fltBlue,
                THREEDFX_FILL_FLAG_DEPTH_ALWAYS | THREEDFX_FILL_FLAG_CONSTANT_COLOR | THREEDFX_FILL_FLAG_CENTERED_PLANE);
            FlushDrawQueue(0);

            SetFog(THREEDFX_FOG_MODE_FOG_LEVELS, (unsigned char *)rgFogLevelTable1FFEC4, 0, 0, 0.0f, 0.0f);
            fDepthFar = (float)LightFloorDivideBy256(recXngineClipPlanes2009F0.iBackPlaneSHL8);
            fDepthNear = (float)LightFloorDivideBy256(recXngineClipPlanes2009F0.iFrontPlaneSHL8);
            SetDepthRange(fDepthNear, fDepthFar);
            Set3dfxAmbientColor(recMenuAmbientColor1A6EF1.recColor.fltRed, recMenuAmbientColor1A6EF1.recColor.fltGreen, recMenuAmbientColor1A6EF1.recColor.fltBlue);
            ClearRenderBuffer(2);
        }
    }
    else
    {
        PushSceneLight((float)pvLightRecord->recPosition.iX, (float)pvLightRecord->recPosition.iY, (float)pvLightRecord->recPosition.iZ,
            (float)pvLightRecord->recColor.wRed, (float)pvLightRecord->recColor.wGreen, (float)pvLightRecord->recColor.wBlue, (float)pvLightRecord->wRadius);
        if (bFxLightFlag1A5B7C != 0 && pvRtxLightRecord1A6F41 != NULL)
        {
            if (i3dfxFlatTexture200718 != -1)
            {
                if (pvLightRecord->recPosition.iX == pvRtxLightRecord1A6F41->recPosition.iX
                    && pvLightRecord->recPosition.iY == pvRtxLightRecord1A6F41->recPosition.iY
                    && pvLightRecord->recPosition.iZ == pvRtxLightRecord1A6F41->recPosition.iZ)
                {
                    FillDrawTableEntryDB614(i3dfxFlatTexture200718, 0, (float)pvLightRecord->recPosition.iX, (float)pvLightRecord->recPosition.iY, (float)pvLightRecord->recPosition.iZ,
                        255.0f, 1.0f, 255.0f, 1.0f, iRtxLightDepthFlag1A6F46 | THREEDFX_FILL_FLAG_CENTERED_PLANE);
                }
                else
                {
                    FillDrawTableEntryDB614(i3dfxFlatTexture200718, 0, (float)pvLightRecord->recPosition.iX, (float)pvLightRecord->recPosition.iY, (float)pvLightRecord->recPosition.iZ,
                        64.0f, 1.0f, 100.0f, 1.0f, iRtxLightDepthFlag1A6F46 | THREEDFX_FILL_FLAG_CENTERED_PLANE);
                }
            }
            if (recKeyboardData2055C0.rgKeyState[36] != 0)
            {
                pvSelectedLightRecord = (MapLightRecord *)pvRtxLightRecord1A6F41->ptrLastChain;
                if (pvSelectedLightRecord != NULL)
                {
                    pvRtxLightRecord1A6F41 = pvSelectedLightRecord;
                }
                else
                {
                    pvRtxLightRecord1A6F41 = recMapSystemState1A37AE.pvLightChainHead;
                }
                while (recKeyboardData2055C0.rgKeyState[36] != 0)
                {
#if defined(PORTED)
                        Keyboard_Pump();
                        delay(1);
#endif
                }
            }
            if (recKeyboardData2055C0.rgKeyState[37] != 0)
            {
                if (pvRtxLightRecord1A6F41 == recMapSystemState1A37AE.pvLightChainHead)
                {
                    while ((MapLightRecord *)pvRtxLightRecord1A6F41->ptrLastChain != NULL)
                    {
                        pvRtxLightRecord1A6F41 = (MapLightRecord *)pvRtxLightRecord1A6F41->ptrLastChain;
                    }
                }
                else
                {
                    pvChainLightRecord = recMapSystemState1A37AE.pvLightChainHead;
                    while ((MapLightRecord *)pvChainLightRecord->ptrLastChain != pvRtxLightRecord1A6F41)
                    {
                        pvChainLightRecord = (MapLightRecord *)pvChainLightRecord->ptrLastChain;
                    }
                    pvRtxLightRecord1A6F41 = pvChainLightRecord;
                }
                while (recKeyboardData2055C0.rgKeyState[37] != 0)
                {
#if defined(PORTED)
                        Keyboard_Pump();
                        delay(1);
#endif
                }
            }
            if (recKeyboardData2055C0.rgKeyState[19] != 0)
            {
                pvRtxLightRecord1A6F41->recPosition.iX -= (recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightMoveStep1A6E75) >> 8;
            }
            if (recKeyboardData2055C0.rgKeyState[20] != 0)
            {
                pvRtxLightRecord1A6F41->recPosition.iX += (recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightMoveStep1A6E75) >> 8;
            }
            if (recKeyboardData2055C0.rgKeyState[33] != 0)
            {
                pvRtxLightRecord1A6F41->recPosition.iY -= (recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightMoveStep1A6E75) >> 8;
            }
            if (recKeyboardData2055C0.rgKeyState[34] != 0)
            {
                pvRtxLightRecord1A6F41->recPosition.iY += (recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightMoveStep1A6E75) >> 8;
            }
            if (recKeyboardData2055C0.rgKeyState[47] != 0)
            {
                pvRtxLightRecord1A6F41->recPosition.iZ -= (recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightMoveStep1A6E75) >> 8;
            }
            if (recKeyboardData2055C0.rgKeyState[48] != 0)
            {
                pvRtxLightRecord1A6F41->recPosition.iZ += (recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightMoveStep1A6E75) >> 8;
            }
            if (recKeyboardData2055C0.rgKeyState[21] != 0)
            {
                if (iRtxLightDepthFlag1A6F46 != 0)
                {
                    iRtxLightDepthFlag1A6F46 = 0;
                }
                else
                {
                    iRtxLightDepthFlag1A6F46 = THREEDFX_FILL_FLAG_DEPTH_ALWAYS;
                }
                while (recKeyboardData2055C0.rgKeyState[21] != 0)
                {
#if defined(PORTED)
                        Keyboard_Pump();
                        delay(1);
#endif
                }
            }
            if (recKeyboardData2055C0.rgKeyState[11] != 0)
            {
                if (bRtxLightRadiusLive1A6F45 != 0)
                {
                    bRtxLightRadiusLive1A6F45 = 0;
                    iRtxLightRadiusSave1A6F4A = pvRtxLightRecord1A6F41->wRadius;
                    pvRtxLightRecord1A6F41->wRadius = 0;
                }
                else
                {
                    bRtxLightRadiusLive1A6F45 = 1;
                    pvRtxLightRecord1A6F41->wRadius = (int16_t)iRtxLightRadiusSave1A6F4A;
                }
                while (recKeyboardData2055C0.rgKeyState[11] != 0)
                {
#if defined(PORTED)
                        Keyboard_Pump();
                        delay(1);
#endif
                }
            }
            if (recKeyboardData2055C0.rgKeyState[16] != 0)
            {
                pvRtxLightRecord1A6F41->wRadius = (int16_t)(pvRtxLightRecord1A6F41->wRadius + ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
            }
            if (recKeyboardData2055C0.rgKeyState[17] != 0)
            {
                pvRtxLightRecord1A6F41->wRadius = (int16_t)(pvRtxLightRecord1A6F41->wRadius - ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                if (pvRtxLightRecord1A6F41->wRadius < 0)
                {
                    pvRtxLightRecord1A6F41->wRadius = 0;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[2] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = (int16_t)(pvRtxLightRecord1A6F41->recColor.wRed + iRtxLightEditStep1A6E79);
                    while (recKeyboardData2055C0.rgKeyState[2] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = (int16_t)(pvRtxLightRecord1A6F41->recColor.wRed + ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                }
                if (pvRtxLightRecord1A6F41->recColor.wRed > 255)
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = 255;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[3] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = (int16_t)(pvRtxLightRecord1A6F41->recColor.wRed - iRtxLightEditStep1A6E79);
                    while (recKeyboardData2055C0.rgKeyState[3] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = (int16_t)(pvRtxLightRecord1A6F41->recColor.wRed - ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                }
                if (pvRtxLightRecord1A6F41->recColor.wRed < -255)
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = -255;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[4] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = (int16_t)(pvRtxLightRecord1A6F41->recColor.wGreen + iRtxLightEditStep1A6E79);
                    while (recKeyboardData2055C0.rgKeyState[4] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = (int16_t)(pvRtxLightRecord1A6F41->recColor.wGreen + ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                }
                if (pvRtxLightRecord1A6F41->recColor.wGreen > 255)
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = 255;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[5] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = (int16_t)(pvRtxLightRecord1A6F41->recColor.wGreen - iRtxLightEditStep1A6E79);
                    while (recKeyboardData2055C0.rgKeyState[5] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = (int16_t)(pvRtxLightRecord1A6F41->recColor.wGreen - ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                }
                if (pvRtxLightRecord1A6F41->recColor.wGreen < -255)
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = -255;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[6] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = (int16_t)(pvRtxLightRecord1A6F41->recColor.wBlue + iRtxLightEditStep1A6E79);
                    while (recKeyboardData2055C0.rgKeyState[6] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = (int16_t)(pvRtxLightRecord1A6F41->recColor.wBlue + ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                }
                if (pvRtxLightRecord1A6F41->recColor.wBlue > 255)
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = 255;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[7] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = (int16_t)(pvRtxLightRecord1A6F41->recColor.wBlue - iRtxLightEditStep1A6E79);
                    while (recKeyboardData2055C0.rgKeyState[7] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = (int16_t)(pvRtxLightRecord1A6F41->recColor.wBlue - ((recFrameTimingState1EEBF4.iFrameStepPublished * iRtxLightEditStep1A6E79) >> 8));
                }
                if (pvRtxLightRecord1A6F41->recColor.wBlue < -255)
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = -255;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[8] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = -255;
                }
                else if (recKeyboardData2055C0.rgKeyState[56] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = 255;
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wRed = 0;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[9] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = -255;
                }
                else if (recKeyboardData2055C0.rgKeyState[56] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = 255;
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wGreen = 0;
                }
            }
            if (recKeyboardData2055C0.rgKeyState[10] != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = -255;
                }
                else if (recKeyboardData2055C0.rgKeyState[56] != 0)
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = 255;
                }
                else
                {
                    pvRtxLightRecord1A6F41->recColor.wBlue = 0;
                }
            }
        }
    }

    return 0;
}

// Address: 0x000B7640
void LightSystemB7640()
{
    LOG_INCOMPLETE_FUNCTION()

    MapGridRecord *pvGrid;
    MapLightRecord *pvLight;
    MapLightRecord *pvNewLight;
    MapLightRecord *pvChainTail;
    int iGridIndex;
    int iLightOffset;

    iLightOffset = 0;

    if (recKeyboardData2055C0.rgKeyState[44] != 0 || recKeyboardData2055C0.rgKeyState[30] != 0)
    {
SearchLightOffset:
        for (iGridIndex = 1; iGridIndex < iMapGridNextFree; iGridIndex++)
        {
            pvGrid = rgpvMapGridChain[iGridIndex];

            if (pvGrid != NULL)
            {
                pvLight = pvGrid->pvLightChainHead;

                if (pvLight != NULL)
                {
                    while (pvLight != NULL)
                    {
                        if ((pvPlayerObject->recPosition.iX >> 8) + iLightOffset == pvLight->recPosition.iX
                            && (pvPlayerObject->recPosition.iY >> 8) - 128 + iLightOffset == pvLight->recPosition.iY
                            && (pvPlayerObject->recPosition.iZ >> 8) - 64 + iLightOffset == pvLight->recPosition.iZ)
                        {
                            iLightOffset += 16;
                            goto SearchLightOffset;
                        }
                        pvLight = pvLight->pNext;
                    }
                }
            }
        }

        pvNewLight = AllocateMapLight((unsigned short)(pvPlayerObject->recPosition.iX >> 8), (unsigned short)(pvPlayerObject->recPosition.iZ >> 8));
        pvNewLight->recPosition.iX = (pvPlayerObject->recPosition.iX >> 8) + iLightOffset;
        pvNewLight->recPosition.iY = (pvPlayerObject->recPosition.iY >> 8) - 128 + iLightOffset;
        pvNewLight->recPosition.iZ = (pvPlayerObject->recPosition.iZ >> 8) - 64 + iLightOffset;

        if (recKeyboardData2055C0.rgKeyState[44] == 0 && pvRtxLightRecord1A6F41 != NULL)
        {
            pvNewLight->wRadius = pvRtxLightRecord1A6F41->wRadius;
            pvNewLight->recColor.wRed = pvRtxLightRecord1A6F41->recColor.wRed;
            pvNewLight->recColor.wGreen = pvRtxLightRecord1A6F41->recColor.wGreen;
            pvNewLight->recColor.wBlue = pvRtxLightRecord1A6F41->recColor.wBlue;
        }
        else
        {
            pvNewLight->wRadius = 1000;
            pvNewLight->recColor.wRed = 255;
            pvNewLight->recColor.wGreen = 255;
            pvNewLight->recColor.wBlue = 255;
        }

        recMapSystemState1A37AE.pvLightChainHead = NULL;
        pvChainTail = NULL;

        for (iGridIndex = 1; iGridIndex < iMapGridNextFree; iGridIndex++)
        {
            pvGrid = rgpvMapGridChain[iGridIndex];

            if (pvGrid != NULL)
            {
                pvLight = pvGrid->pvLightChainHead;

                if (pvLight != NULL)
                {
                    if (recMapSystemState1A37AE.pvLightChainHead != NULL)
                    {
                        if (pvChainTail != NULL)
                        {
                            pvChainTail->ptrLastChain = (intptr_t)pvLight;
                        }
                    }
                    else
                    {
                        recMapSystemState1A37AE.pvLightChainHead = pvLight;
                    }

                    while (pvLight->pNext != NULL)
                    {
                        pvLight = pvLight->pNext;
                    }

                    pvChainTail = pvLight;
                    pvLight->ptrLastChain = 0;
                }
            }
        }

        pvRtxLightRecord1A6F41 = pvNewLight;
        recMapSystemState1A37AE.iTotalLights++;

        while (recKeyboardData2055C0.rgKeyState[44] != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
        }
        while (recKeyboardData2055C0.rgKeyState[30] != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
        }
    }

    if (recKeyboardData2055C0.rgKeyState[45] != 0 && pvRtxLightRecord1A6F41 != NULL)
    {
        recMapSystemState1A37AE.iTotalLights--;

        for (iGridIndex = 1; iGridIndex < iMapGridNextFree; iGridIndex++)
        {
            pvGrid = rgpvMapGridChain[iGridIndex];

            if (pvGrid != NULL)
            {
                pvLight = pvGrid->pvLightChainHead;

                if (pvLight == pvRtxLightRecord1A6F41)
                {
                    pvGrid->pvLightChainHead = pvLight->pNext;
                    pvLight = pvGrid->pvLightChainHead;
                }

                while (pvLight != NULL)
                {
                    if (pvLight->pNext == pvRtxLightRecord1A6F41)
                    {
                        pvLight->pNext = pvRtxLightRecord1A6F41->pNext;
                        pvLight->ptrLastChain = pvRtxLightRecord1A6F41->ptrLastChain;
                    }
                    pvLight = pvLight->pNext;
                }
            }
        }

        FreeMemory(pvRtxLightRecord1A6F41);

        recMapSystemState1A37AE.pvLightChainHead = NULL;
        pvChainTail = NULL;

        for (iGridIndex = 1; iGridIndex < iMapGridNextFree; iGridIndex++)
        {
            pvGrid = rgpvMapGridChain[iGridIndex];

            if (pvGrid != NULL)
            {
                pvLight = pvGrid->pvLightChainHead;

                if (pvLight != NULL)
                {
                    if (recMapSystemState1A37AE.pvLightChainHead != NULL)
                    {
                        if (pvChainTail != NULL)
                        {
                            pvChainTail->ptrLastChain = (intptr_t)pvLight;
                        }
                    }
                    else
                    {
                        recMapSystemState1A37AE.pvLightChainHead = pvLight;
                    }

                    while (pvLight->pNext != NULL)
                    {
                        pvLight = pvLight->pNext;
                    }

                    pvChainTail = pvLight;
                    pvLight->ptrLastChain = 0;
                }
            }
        }

        pvRtxLightRecord1A6F41 = recMapSystemState1A37AE.pvLightChainHead;

        while (recKeyboardData2055C0.rgKeyState[45] != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
        }
    }
}

// Address: 0x000B8FE5
// Address: 0x000B8FE5
void LoadLightFileFromWorldNumber(int iWorldNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    SavedMapLightRecord recFileLight;
    int iGridIndex;
    MapGridRecord *pvGrid;
    MapLightRecord *pvChainTail;
    int iLightCount;
    MapLightRecord *pvLight;
    FILE *file;
    char strFileTag[4];
    char strWorldNumber[8];
    char strLightExtension[8];
    char strLightPath[12];
    char strFileName[20];
    char bOldFormat;

    bOldFormat = 0;

    strcpy(strLightPath, "maps\\world");
    strcpy(strLightExtension, ".lgt");

    for (iGridIndex = 1; iGridIndex < iMapGridNextFree; iGridIndex++)
    {
        pvGrid = rgpvMapGridChain[iGridIndex];

        if (pvGrid != NULL)
        {
            pvLight = pvGrid->pvLightChainHead;

            while (pvLight != NULL)
            {
                pvChainTail = pvLight;
                pvLight = pvLight->pNext;
                FreeMemory(pvChainTail);
                recMapSystemState1A37AE.iTotalLights--;
            }

            pvGrid->pvLightChainHead = NULL;
        }
    }

    recMapSystemState1A37AE.pvLightChainHead = NULL;

    strcpy(strFileName, strLightPath);
    _itoa(iWorldNumber, strWorldNumber, 10);
    strcat(strFileName, strWorldNumber);
    strcat(strFileName, strLightExtension);

    file = fopenRedguard(strFileName, "rb");

    if (file == NULL)
    {
        return;
    }

    fread(strFileTag, 4, 1, file);

    if (strcmp(strFileTag, "v10") != 0)
    {
        fseek(file, 0, 0);
        bOldFormat = 1;
    }

    fread(&recMapSystemState1A37AE.iTotalLights, 4, 1, file);

    for (iLightCount = recMapSystemState1A37AE.iTotalLights; iLightCount != 0; iLightCount--)
    {
        if (bOldFormat != 0)
        {
            fread(&recFileLight, 0x1E, 1, file);
        }
        else
        {
            fread(&recFileLight, sizeof(SavedMapLightRecord), 1, file);
        }

        pvLight = AllocateMapLight((unsigned short)recFileLight.recPosition.iX, (unsigned short)recFileLight.recPosition.iZ);
        pvLight->recPosition.iX = recFileLight.recPosition.iX;
        pvLight->recPosition.iY = recFileLight.recPosition.iY;
        pvLight->recPosition.iZ = recFileLight.recPosition.iZ;
        pvLight->wRadius = recFileLight.wRadius;
        pvLight->recColor.wRed = recFileLight.recColor.wRed;
        pvLight->recColor.wGreen = recFileLight.recColor.wGreen;
        pvLight->recColor.wBlue = recFileLight.recColor.wBlue;

        if (bOldFormat != 0)
        {
            pvLight->bUnknown1E = 0;
        }
        else
        {
            strcpy((char *)&pvLight->bUnknown1E, (char *)&recFileLight.bUnknown1E);
        }
    }

    pvChainTail = NULL;

    for (iGridIndex = 1; iGridIndex < iMapGridNextFree; iGridIndex++)
    {
        pvGrid = rgpvMapGridChain[iGridIndex];

        if (pvGrid != NULL)
        {
            pvLight = pvGrid->pvLightChainHead;

            if (pvLight != NULL)
            {
                if (recMapSystemState1A37AE.pvLightChainHead != NULL)
                {
                    if (pvChainTail != NULL)
                    {
                        pvChainTail->ptrLastChain = (intptr_t)pvLight;
                    }
                }
                else
                {
                    recMapSystemState1A37AE.pvLightChainHead = pvLight;
                }

                while (pvLight->pNext != NULL)
                {
                    pvLight = pvLight->pNext;
                }

                pvChainTail = pvLight;
                pvChainTail->ptrLastChain = 0;
            }
        }
    }

    CloseFile(file);
}
