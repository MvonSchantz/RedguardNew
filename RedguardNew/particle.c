
#include "redguard.h"
#include "particle.h"

#include "memory.h"

#include "andyvid.h"

#include "fxlights.h"

#include "fxtex.h"

#include "system.h"

#include "3dlib.h"
#include "vector.h"

#include "WatcomEmulation.h"
#include "main.h"

#include "speed.h"

#include "object.h"

#include "gentask.h"

// Address: 0x00200C98
IncompleteParticleRecord *pvParticleArray200C98;

// Address: 0x00200C9C
int iParticleCount200C9C;

// Address: 0x001A6F9F
int bParticleSystemOpen1A6F9F;

// Address: 0x000BEEB1
void OpenParticleEffectsSystem(int iParticleCount)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseParticleEffectsSystem();

    if (iParticleCount > 0)
    {
        pvParticleArray200C98 = (IncompleteParticleRecord *)AllocateMemory(PARTICLE_RECORD_SIZE * iParticleCount);
        memset(pvParticleArray200C98, 0, PARTICLE_RECORD_SIZE * iParticleCount);
        iParticleCount200C9C = iParticleCount;
        bParticleSystemOpen1A6F9F = TRUE;
    }
}

// Address: 0x000BEF06
void CloseParticleEffectsSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bParticleSystemOpen1A6F9F == TRUE && pvParticleArray200C98 != NULL)
    {
        FreeMemory(pvParticleArray200C98);
    }
    pvParticleArray200C98 = NULL;
    iParticleCount200C9C = 0;
    bParticleSystemOpen1A6F9F = FALSE;
}

// Address: 0x000BEF57
// Address: 0x000BEF57
void DrawParticleSceneBEF57()
{
    LOG_INCOMPLETE_FUNCTION()

    IncompleteParticleRecord *pvParticle;
    IntPoint recParticlePosition;
    int iParticleIndex;

    if (bParticleSystemOpen1A6F9F != 0)
    {
        pvParticle = pvParticleArray200C98;

        if (pvParticle != NULL)
        {
            for (iParticleIndex = 0; iParticleIndex < iParticleCount200C9C; iParticleIndex++)
            {
                if (pvParticle->iFlags != 0)
                {
                    recParticlePosition.iX = pvParticle->recPosition.iX >> 8;
                    recParticlePosition.iY = pvParticle->recPosition.iY >> 8;
                    recParticlePosition.iZ = pvParticle->recPosition.iZ >> 8;

                    if ((pvParticle->iFlags & 1) != 0)
                    {
                        DrawParticleFlatB85CC(pvParticle, recParticlePosition.iX, recParticlePosition.iY, recParticlePosition.iZ);
                    }

                    if ((pvParticle->iFlags & 2) != 0)
                    {
                        recEffectDrawLight2009F8.recPosition.iX = recParticlePosition.iX;
                        recEffectDrawLight2009F8.recPosition.iY = recParticlePosition.iY;
                        recEffectDrawLight2009F8.recPosition.iZ = recParticlePosition.iZ;
                        recEffectDrawLight2009F8.wRadius = pvParticle->wRadius;
                        recEffectDrawLight2009F8.wIntensity = pvParticle->wIntensity;
                        PushLightRecord(&recEffectDrawLight2009F8, FALSE);
                    }
                }

                pvParticle++;
            }
        }
    }
}

// Address: 0x000BF077
// Address: 0x000BF077
void StepParticles()
{
    LOG_INCOMPLETE_FUNCTION()

    IncompleteParticleRecord *pvParticle;
    int iParticleIndex;

    if (bParticleSystemOpen1A6F9F == FALSE)
    {
        return;
    }

    pvParticle = pvParticleArray200C98;

    if (pvParticle == NULL)
    {
        return;
    }

    for (iParticleIndex = 0; iParticleIndex < iParticleCount200C9C; iParticleIndex++)
    {
        if (pvParticle->iFlags != 0)
        {
            StepParticleRecord(pvParticle);
        }

        pvParticle++;
    }
}

// Address: 0x000BF0DC
// Address: 0x000BF0DC
void StepParticleRecord(IncompleteParticleRecord *pvParticle)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;

    pvParticle->iTimeToLive -= recFrameRateState1A461C.iFrameStep;

    if (pvParticle->iTimeToLive < 0)
    {
        pvParticle->iFlags = 0;
        return;
    }

    recOldPosition.iX = pvParticle->recPosition.iX;
    recOldPosition.iY = pvParticle->recPosition.iY;
    recOldPosition.iZ = pvParticle->recPosition.iZ;

    pvParticle->recPosition.iX += pvParticle->recVelocity.iX;
    pvParticle->recPosition.iY += pvParticle->recVelocity.iY;
    pvParticle->recPosition.iZ += pvParticle->recVelocity.iZ;

    if (pvParticle->iVelocityScale != 0)
    {
        pvParticle->recVelocity.iX = (pvParticle->recVelocity.iX * pvParticle->iVelocityScale) / 256;
        pvParticle->recVelocity.iY = (pvParticle->recVelocity.iY * pvParticle->iVelocityScale) / 256;
        pvParticle->recVelocity.iZ = (pvParticle->recVelocity.iZ * pvParticle->iVelocityScale) / 256;
        pvParticle->iVelocityScale += pvParticle->iVelocityScaleStep;

        if (pvParticle->iVelocityScaleStep < 0 && pvParticle->iVelocityScale < 0)
        {
            pvParticle->iVelocityScale = 0;
            pvParticle->iVelocityScaleStep = 0;
        }
    }

    if (pvParticle->iVerticalAcceleration != 0)
    {
        pvParticle->recVelocity.iY += pvParticle->iVerticalAcceleration;
    }
    pvParticle->iVerticalAcceleration += pvParticle->iVerticalAccelerationStep;

    if (pvParticle->recPosition.iX == recOldPosition.iX && pvParticle->recPosition.iY == recOldPosition.iY && pvParticle->recPosition.iZ == recOldPosition.iZ)
    {
        pvParticle->iFlags = 0;
    }
}

// Address: 0x000BF248
// Address: 0x000BF248
IncompleteParticleRecord *FindFreeParticleRecord()
{
    LOG_INCOMPLETE_FUNCTION()

    IncompleteParticleRecord *pvParticle;
    int iParticleIndex;

    if (bParticleSystemOpen1A6F9F == FALSE)
    {
        return NULL;
    }

    pvParticle = pvParticleArray200C98;

    if (pvParticle == NULL)
    {
        return NULL;
    }

    for (iParticleIndex = 0; iParticleIndex < iParticleCount200C9C; iParticleIndex++)
    {
        if (pvParticle->iFlags == 0)
        {
            memset(pvParticle, 0, PARTICLE_RECORD_SIZE);
            return pvParticle;
        }

        pvParticle++;
    }

    return NULL;
}

// Address: 0x000BF2CD
// Address: 0x000BF2CD
int EmitParticles(int iCount, int *piPosition, int iFlags, int iVerticalAccelerationStep, int iSpreadMode, int iVelocity, int iFlatColor, int iTimeToLive)
{
    LOG_INCOMPLETE_FUNCTION()

    IncompleteParticleRecord *pvParticle;
    int iParticleIndex;
    int iTextureIndex;

    if (bParticleSystemOpen1A6F9F == FALSE)
    {
        return iCount;
    }

    iTextureIndex = LoadFlatPaletteTexture(iFlatColor);

    if (iTextureIndex == -1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "particle.c");
        SysExit(36);
    }

    for (iParticleIndex = 0; iParticleIndex < iCount; iParticleIndex++)
    {
        pvParticle = FindFreeParticleRecord();

        if (pvParticle == NULL)
        {
            return 0;
        }

        pvParticle->iFlags = iFlags;
        pvParticle->wFlatColor = (int16_t)iTextureIndex;
        pvParticle->recPosition.iX = piPosition[0];
        pvParticle->recPosition.iY = piPosition[1];
        pvParticle->recPosition.iZ = piPosition[2];
        pvParticle->iVerticalAcceleration = 0;
        pvParticle->iVerticalAccelerationStep = iVerticalAccelerationStep;
        SetParticleVelocity(pvParticle, iSpreadMode, iVelocity);
        pvParticle->iVelocityScale = 256;
        pvParticle->iVelocityScaleStep = -1;
        pvParticle->iTimeToLive = iTimeToLive;
    }

    return iParticleIndex;
}

// Address: 0x000BF3CF
// Address: 0x000BF3CF
intptr_t scriptparticles(ObjectRecord *pvObject, int iVerticalOffset, int iParticleCount, int iFlags, int iVerticalAccelerationStep, int iSpreadMode, int iVelocity, int iFlatColor, int iTimeToLive)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPosition;

    piMapPosition = GetMapPositionBlock(pvObject);
    piMapPosition[1] += iVerticalOffset;

    return EmitParticles(iParticleCount, piMapPosition, iFlags, iVerticalAccelerationStep, iSpreadMode, iVelocity, iFlatColor, iTimeToLive);
}

// Address: 0x000BF423
// Address: 0x000BF423
void SetParticleVelocity(IncompleteParticleRecord *pvParticle, int iSpreadMode, int iVelocity)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];
    int iMinAngle;
    int iMaxAngle;
    int iAngleOffset;
    int iAngle;

    switch (iSpreadMode)
    {
        case 0:
            iMinAngle = 0;
            iMaxAngle = 2047;
            iAngleOffset = 0;
            break;
        case 1:
            iMinAngle = 512;
            iMaxAngle = 1536;
            iAngleOffset = 0;
            break;
        case 2:
            iMinAngle = 512;
            iMaxAngle = 1536;
            iAngleOffset = -512;
            break;
        case 3:
            iMinAngle = 512;
            iMaxAngle = 1536;
            iAngleOffset = 1536;
            break;
        case 4:
            iMinAngle = 512;
            iMaxAngle = 1536;
            iAngleOffset = -512;
            break;
        case 5:
            iMinAngle = 768;
            iMaxAngle = 1280;
            iAngleOffset = 1536;
            break;
        case 6:
            iMinAngle = 768;
            iMaxAngle = 1280;
            iAngleOffset = -512;
            break;
        case 7:
            iMinAngle = 768;
            iMaxAngle = 1280;
            iAngleOffset = 0;
            break;
        case 8:
            iMinAngle = 768;
            iMaxAngle = 1280;
            iAngleOffset = -512;
            break;
        default:
            iMinAngle = 0;
            iMaxAngle = 2047;
            iAngleOffset = 0;
            break;
    }

    pvParticle->recVelocity.iX = 0;
    pvParticle->recVelocity.iY = 0;
    pvParticle->recVelocity.iZ = iVelocity;

    SetIdentityMatrix(rgfMatrix);
    RotateMatrixY(rgfMatrix, (-(rand_() & 0x7FF)) & 0x7FF);
    iAngle = (GetLimitedRandomNumber(iMaxAngle - iMinAngle) + iMinAngle + iAngleOffset) & 0x7FF;
    RotateMatrixX(rgfMatrix, (-iAngle) & 0x7FF);
    RotateMatrixZ(rgfMatrix, 0);
    RotateVectorByMatrix(&pvParticle->recVelocity.iX, &pvParticle->recVelocity.iY, &pvParticle->recVelocity.iZ, rgfMatrix);
}
