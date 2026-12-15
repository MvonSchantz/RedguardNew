
#include "redguard.h"
#include "sky.h"

#include <stdlib.h>
#include <string.h>

#include "3dfx.h"
#include "andyvid.h"
#include "fxtex.h"
#include "log.h"
#include "main.h"
#include "rai.h"
#include "world.h"
#include "xngine.h"

#include "WatcomEmulation.h"

// Address: 0x001A6E8A
int iSkyTextureRecord1A6E8A;

// Address: 0x001A6F09
int iSunImageTextureRecord1A6F09;

// Address: 0x001A6F21
float fltSkyScale1A6F21 = 7.0f;

// Address: 0x001A6F19
float fltSkyLevel1A6F19 = -3800.0f;

// Address: 0x001A6F1D
float fltSkySpeed1A6F1D = 1.0f;

// Address: 0x001A6F25
float fltSkyTilt1A6F25 = 24.0f;

// Address: 0x00200A3A
SkyRotation200A3A recSkyRotation200A3A;

// Address: 0x000B898A
// Address: 0x000B898A
void CloseSkySystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "CloseSkySystem() Closing the sky system");

    if (iSkyTextureRecord1A6E8A != 0)
    {
        ReleaseTexture(iSkyTextureRecord1A6E8A);
    }

    iSkyTextureRecord1A6E8A = 0;
    dwSkyMode1A6E8E = 0;
    iSunImageTextureRecord1A6F09 = -1;

    Log("GENERAL.LOG", "CloseSkySystem() Finished");
}

// Address: 0x000B9B3F
// Address: 0x000B9B3F
void OpenSkySystem(char *strSkyName)
{
    LOG_INCOMPLETE_FUNCTION()

    char strPath[132];
    char *strPoint;

    strcpy(strPath, strPathFXART);
    Log("GENERAL.LOG", "OpenSkySystem( %s ) Opening the sky system", strSkyName);
    CloseSkySystem();
    if (recXngineSkyMoveDisable1A6E92.iSkyDisable != 1)
    {
        if (strSkyName == NULL)
        {
            SetSkyParameters(0);
        }
        else
        {
            SetTextScale(1, 1);
            iTextureListValid1A8144 = 0;
            iSkyTextureRecord1A6E8A = LoadTexture(strSkyName, 0);
            iTextureListValid1A8144 = 1;
            SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);
            strcat(strPath, strSkyName);
            strPoint = strstr(strPath, ".");
            if (strPoint != NULL)
            {
                *strPoint = 0;
                strcat(strPath, ".col");
            }
            else
            {
                strPath[0] = 0;
            }
            if (iSkyTextureRecord1A6E8A == -1)
            {
                SetSkyParameters(0);
            }
            else
            {
                SetSkyParameters(1);
                SetSkyTexture(iSkyTextureRecord1A6E8A, 0);
                SetTextureChainWeight(iSkyTextureRecord1A6E8A, 1);
                SetSkyHeight(fltSkyLevel1A6F19);
                SetSkyFar(65000.0f);
                SetSkyExtent(fltSkyScale1A6F21);
                SetSkyTilt((int)fltSkyTilt1A6F25);
                recSkyRotation200A3A.wRotationIndex = (int16_t)((rand_() >> 8) & 7);
                SetSkyRotation(recSkyRotation200A3A.wRotationIndex, fltSkySpeed1A6F1D);
                LoadColorTable(strPath, 0, 3);
                OpenSunImage();
                dwSkyMode1A6E8E = dw3dfxSkyMode2BF9CC;
            }
        }
        Log("GENERAL.LOG", "OpenSkySystem( %s ) Finished", strSkyName);
    }
}

// Address: 0x000B940B
// Address: 0x000B940B
void OpenSunImage(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strSunImage[0] != 0)
    {
        iTextureListValid1A8144 = 0;
        iSunImageTextureRecord1A6F09 = LoadTexture(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strSunImage, 0);
        iTextureListValid1A8144 = 1;
    }
    else
    {
        iSunImageTextureRecord1A6F09 = -1;
    }

    if (iSunImageTextureRecord1A6F09 != -1)
    {
        SetTextureChainWeight(iSunImageTextureRecord1A6F09, 1);
        SetTextureFormat(iSunImageTextureRecord1A6F09, 2);
        BindTextures();
    }
}
// Address: 0x000B7ECF
void RenderSky(int iX, int iY)
{
    LOG_INCOMPLETE_FUNCTION()
}

