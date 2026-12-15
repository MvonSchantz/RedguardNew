
#include "redguard.h"
#include "weaponai.h"

#include <string.h>

#include "object.h"

#include "gentask.h"

#include "vector.h"

#include "memory.h"

#include "task.h"
#include "camera.h"

// Address: 0x000B4B21
int HasPositionBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject != NULL && pvObject->pvPositionBlock != NULL && pvObject->pvPositionBlock->pvOwner != NULL;
}

// Address: 0x000B4B6A
int SetAnimationPositionFromPositionBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvOwner;
    int *piOwnerPosition;
    IntPoint recBlockOffset;

    if (HasPositionBlock(pvObject) == FALSE)
    {
        return FALSE;
    }

    pvOwner = pvObject->pvPositionBlock->pvOwner;
    recBlockOffset = pvObject->pvPositionBlock->recOffset;
    piOwnerPosition = GetMapPositionBlock(pvOwner);

    RotateVectorByMatrix(&recBlockOffset.iX, &recBlockOffset.iY, &recBlockOffset.iZ,
                         pvOwner->recAnimation.rgfltMatrix2C);

    recBlockOffset.iX += piOwnerPosition[0] + pvObject->recPosition.iX;
    recBlockOffset.iY += piOwnerPosition[1] + pvObject->recPosition.iY;
    recBlockOffset.iZ += piOwnerPosition[2] + pvObject->recPosition.iZ;

    pvObject->recAnimation.recPosition.fltX = (float)(recBlockOffset.iX >> 8);
    pvObject->recAnimation.recPosition.fltY = (float)(recBlockOffset.iY >> 8);
    pvObject->recAnimation.recPosition.fltZ = (float)(recBlockOffset.iZ >> 8);

    return TRUE;
}

// Address: 0x000B505D
void EnsureObjectPositionBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject != NULL)
    {
        if (pvObject->pvPositionBlock == NULL)
        {
            pvObject->pvPositionBlock = (PositionBlock *)AllocateMemory(sizeof(PositionBlock));
            memset(pvObject->pvPositionBlock, 0, sizeof(PositionBlock));
            pvObject->pvPositionBlock->pvOwner = NULL;
        }
    }
}

// Address: 0x000B50B8
void RestorePositionBlockScriptRunState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    PositionBlock *pvPositionBlock;

    if (pvObject != NULL)
    {
        EnsureObjectPositionBlock(pvObject);
        pvPositionBlock = pvObject->pvPositionBlock;

        ptrScriptRunHandle16000C = pvPositionBlock->ptrScriptRunHandle;
        iScriptRunState160010 = pvPositionBlock->iScriptRunState2C;
        iScriptRunState160014 = pvPositionBlock->iScriptRunState30;
        wScriptRunState160018 = pvPositionBlock->wScriptRunState34;
        bScriptRunState16001A = pvPositionBlock->bScriptRunState36;
        bScriptRunState16001B = pvPositionBlock->bScriptRunState37;
        iScriptRunFramesElapsed = pvPositionBlock->iScriptRunFramesElapsed;
    }
}

// Address: 0x000B5138
void SavePositionBlockScriptRunState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    PositionBlock *pvPositionBlock;

    if (pvObject != NULL)
    {
        pvPositionBlock = pvObject->pvPositionBlock;

        if (pvPositionBlock != NULL)
        {
            pvPositionBlock->ptrScriptRunHandle = ptrScriptRunHandle16000C;
            pvPositionBlock->iScriptRunState2C = iScriptRunState160010;
            pvPositionBlock->iScriptRunState30 = iScriptRunState160014;
            pvPositionBlock->wScriptRunState34 = wScriptRunState160018;
            pvPositionBlock->bScriptRunState36 = bScriptRunState16001A;
            pvPositionBlock->bScriptRunState37 = bScriptRunState16001B;
            pvPositionBlock->iScriptRunFramesElapsed = iScriptRunFramesElapsed;
        }
    }
}

// Address: 0x000B51BF
void ClearPositionBlockScriptRunState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    PositionBlock *pvPositionBlock;

    if (pvObject != NULL)
    {
        EnsureObjectPositionBlock(pvObject);
        pvPositionBlock = pvObject->pvPositionBlock;

        pvPositionBlock->iScriptRunState30 = 0;
        pvPositionBlock->iScriptRunState2C = pvPositionBlock->iScriptRunState30;
        pvPositionBlock->ptrScriptRunHandle = pvPositionBlock->iScriptRunState2C;

        pvPositionBlock->wScriptRunState34 = 0;
        pvPositionBlock->bScriptRunState37 = 0;
        pvPositionBlock->bScriptRunState36 = pvPositionBlock->bScriptRunState37;

        pvPositionBlock->iScriptRunFramesElapsed = 0;
    }
}
