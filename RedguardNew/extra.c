
#include "redguard.h"
#include "extra.h"

#include "system.h"

#include "3dlib.h"
#include "andyvid.h"
#include "gentask.h"
#include "mapfam.h"
#include "object.h"
#include "task.h"
#include "vector.h"
#include "weaponai.h"

// Address: 0x000B4D33
intptr_t offset(ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvScriptObject;
    int *piMapPosition;
    IntPoint recOffset;

    pvScriptObject = pvScriptObject16001D;
    piMapPosition = GetMapPositionBlock(pvObject);

    if (IsSlave(pvScriptObject) != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "extra.c");
        SysExit(137);
    }

    if (pvScriptObject->pvPositionBlock != NULL && pvScriptObject->pvPositionBlock->pvOwner != NULL)
    {
        if (pvScriptObject->pvPositionBlock->pvOwner == pvObject)
        {
            return (intptr_t)pvObject;
        }

        unoffset(pvScriptObject);
    }

    EnsureObjectPositionBlock(pvScriptObject);

    recOffset.iX = pvScriptObject->recPosition.iX - piMapPosition[0] + iOffsetX;
    recOffset.iY = pvScriptObject->recPosition.iY - piMapPosition[1] + iOffsetY;
    recOffset.iZ = pvScriptObject->recPosition.iZ - piMapPosition[2] + iOffsetZ;
    RotatePositionByMatrix(&recOffset.iX, &recOffset.iY, &recOffset.iZ, pvObject->recAnimation.rgfltMatrix2C);

    pvScriptObject->pvPositionBlock->pvOwner = pvObject;
    pvScriptObject->pvPositionBlock->recOffset = recOffset;

    pvScriptObject->recPosition.iX = 0;
    pvScriptObject->recPosition.iY = 0;
    pvScriptObject->recPosition.iZ = 0;

    return (intptr_t)pvScriptObject;
}

// Address: 0x000B4F62
void unoffset(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvOwnerObject;
    IntPoint recOffset;
    IntPoint recMapPosition;
    int *piMapPosition;

    if (pvObject->pvPositionBlock == NULL)
    {
        return;
    }

    pvOwnerObject = pvObject->pvPositionBlock->pvOwner;

    if (pvOwnerObject == NULL)
    {
        return;
    }

    recOffset = pvObject->pvPositionBlock->recOffset;

    piMapPosition = GetMapPositionBlock(pvOwnerObject);
    recMapPosition.iX = piMapPosition[0];
    recMapPosition.iY = piMapPosition[1];
    recMapPosition.iZ = piMapPosition[2];

    RotateVectorByMatrix(&recOffset.iX, &recOffset.iY, &recOffset.iZ, pvOwnerObject->recAnimation.rgfltMatrix2C);

    recOffset.iX += pvObject->recPosition.iX + recMapPosition.iX;
    recOffset.iY += pvObject->recPosition.iY + recMapPosition.iY;
    recOffset.iZ += pvObject->recPosition.iZ + recMapPosition.iZ;

    pvObject->recAnimation.recPosition.fltX = (float)(recOffset.iX >> 8);
    pvObject->recAnimation.recPosition.fltY = (float)(recOffset.iY >> 8);
    pvObject->recAnimation.recPosition.fltZ = (float)(recOffset.iZ >> 8);

    pvObject->recPosition = recOffset;

    pvObject->pvPositionBlock->pvOwner = NULL;
}
