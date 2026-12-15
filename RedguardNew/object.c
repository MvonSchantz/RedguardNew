
#include "redguard.h"
#include "object.h"

#include "3dlib.h"
#include "3dobjman.h"
#include "animate.h"
#include "camera.h"
#include "cheats.h"
#include "collide.h"
#include "collide2.h"
#include "combat.h"
#include "control.h"
#include "dialog.h"
#include "fileio.h"
#include "flatobj.h"
#include "gentask.h"
#include "hitask.h"
#include "item.h"
#include "lightobj.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "mapfam.h"
#include "memory.h"
#include "mnumain.h"
#include "node.h"
#include "obj_fman.h"
#include "obj_sys.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "shell.h"
#include "speed.h"
#include "spheres.h"
#include "surface.h"
#include "system.h"
#include "task.h"
#include "vector.h"
#include "weaponai.h"
#include "xngine.h"

#include <stdlib.h>
#include <string.h>

// Address: 0x001A3732
struct SphereRecord *pvDefaultSphereObject1A3732;

// Address: 0x001A3741
ObjectRecord *pvActiveObjectChain1A3741;

// Address: 0x001A3745
ObjectRecord **pvObjectPool1A3745;

// Address: 0x001A3749
int iObjectPoolCount1A3749;

// Address: 0x001A3755
void *pvObjectCopyBlock1A3755;

// Address: 0x001A3759
void *pvObjectCopyBlock1A3759;

// Address: 0x001A376D
int iUnknown1A376D;

// Address: 0x001A3771
int iUnknown1A3771;

// Address: 0x001DDF6C
int iSavedMoveState1DDF6C;

int iSavedUnknown24F1DDF70;
int iSavedUnknown2511DDF8C;

// Address: 0x001DDF98
struct AiAnimationRecord recSavedAiAnimationRecord1DDF98;

// Address: 0x001DDF90
int iUnknown1DDF90;

// Address: 0x001DDF94
int iUnknown1DDF94;

// Address: 0x001DE285
IntPoint recBoundingBoxCenterScratch1DE285;

// Address: 0x0003A689
void FreeObjectBlocks(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (pvObject->pvSphere != NULL)
    {
        FreeMemory(pvObject->pvSphere);
    }
    if (pvObject->pvVSphere != NULL)
    {
        FreeMemory(pvObject->pvVSphere);
    }
    if (pvObject->pvFamily != NULL)
    {
        FreeMemory(pvObject->pvFamily);
    }
    if (pvObject->pvAnimation != NULL)
    {
        FreeMemory(pvObject->pvAnimation);
    }
    if (pvObject->pvLight != NULL)
    {
        FreeMemory(pvObject->pvLight);
    }
    if (pvObject->pvFlat != NULL)
    {
        FreeMemory(pvObject->pvFlat);
    }
    if (bRaiSystemOpen1A640A == FALSE && pvObject->pvNameBlock != NULL)
    {
        FreeMemory(pvObject->pvNameBlock);
    }
    if (pvObject->pvPositionBlock != NULL)
    {
        FreeMemory(pvObject->pvPositionBlock);
    }
    if (pvObject->pvRuntimeLocalList != NULL)
    {
        FreeMemory(pvObject->pvRuntimeLocalList);
    }
    if (pvObject->pvLocation != NULL)
    {
        FreeMemory(pvObject->pvLocation);
    }
    if (pvObject->pvCombat != NULL)
    {
        FreeCombatBlocks(pvObject);
        FreeMemory(pvObject->pvCombat);
    }
    if (pvObject->pvAiAnimation != NULL)
    {
        for (i = 0; i < AI_ANIMATION_GROUP_COUNT; i++)
        {
            if (pvObject->pvAiAnimation->rgpAnimationGroup[i] != NULL)
            {
                FreeMemory(pvObject->pvAiAnimation->rgpAnimationGroup[i]);
            }
        }
        FreeMemory(pvObject->pvAiAnimation);
    }
}

// Address: 0x0003AA18
int ObjectPositionDiffersFromThirdPosition(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPositionDelta = (pvObject->recPosition.iX - pvObject->iPositionX3)
        | (pvObject->recPosition.iY - pvObject->iPositionY3)
        | (pvObject->recPosition.iZ - pvObject->iPositionZ3);

    return iPositionDelta != 0;
}

// Address: 0x0003AA8A
int ObjectAnimationAngleDiffersFromAppliedAngle(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recAngle;

    if (pvObject->pvAnimationBlock == NULL)
    {
        return FALSE;
    }

    recAngle.iX = (2048 - pvObject->recAngle.iX) & 0x7FF;
    recAngle.iY = (2048 - pvObject->recAngle.iY) & 0x7FF;
    recAngle.iZ = (2048 - pvObject->recAngle.iZ) & 0x7FF;

    return recAngle.iX != pvObject->recAppliedAngle.iX
        || recAngle.iY != pvObject->recAppliedAngle.iY
        || recAngle.iZ != pvObject->recAppliedAngle.iZ;
}

// Address: 0x0003AB45
int ObjectAnimationTurnDirection(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iAppliedAngle;

    if (pvObject->pvAnimationBlock == NULL)
    {
        return 0;
    }

    iAngle = (2048 - pvObject->recAngle.iY) & 0x7FF;
    iAppliedAngle = pvObject->recAppliedAngle.iY;

    if (abs(iAppliedAngle - iAngle) > 1024)
    {
        if (iAngle < iAppliedAngle)
        {
            return 1;
        }

        if (iAngle > iAppliedAngle)
        {
            return -1;
        }

        return 0;
    }

    if (iAngle > iAppliedAngle)
    {
        return 1;
    }

    if (iAngle < iAppliedAngle)
    {
        return -1;
    }

    return 0;
}

// Address: 0x0003A633
void CloseObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject != NULL)
    {
        FreeObjectBlocks(pvObject);
        FreeMemory(pvObject);

        recMapSystemState1A37AE.iTotalObjects--;
        recMapSystemState1A37AE.iTotalObjectBytes -= MAP_OBJECT_RECORD_SIZE;
    }
}

// Address: 0x00038944
// Address: 0x00038944
void CloseObjectSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    Log("GENERAL.LOG", "CloseObjectSystem() Closing the object system");
    if (pvObjectPool1A3745 != NULL)
    {
        for (i = 0; i < iObjectPoolCount1A3749; i++)
        {
            if (pvObjectPool1A3745[i] != NULL)
            {
                CloseObject(pvObjectPool1A3745[i]);
            }
        }
        FreeMemory(pvObjectPool1A3745);
        pvObjectPool1A3745 = NULL;
    }
    iObjectPoolCount1A3749 = 0;
    pvActiveObjectChain1A3741 = NULL;
    if (pvObjectCopyBlock1A3755 != NULL)
    {
        FreeMemory(pvObjectCopyBlock1A3755);
    }
    pvObjectCopyBlock1A3755 = NULL;
    if (pvObjectCopyBlock1A3759 != NULL)
    {
        FreeMemory(pvObjectCopyBlock1A3759);
    }
    pvObjectCopyBlock1A3759 = NULL;
    if (pvDefaultSphereObject1A3732 != NULL)
    {
        FreeMemory(pvDefaultSphereObject1A3732);
    }
    pvDefaultSphereObject1A3732 = NULL;
    recMapSystemState1A37AE.iTotalObjectBytes = 0;
    Log("GENERAL.LOG", "CloseObjectSystem() Finished");
}

// Address: 0x000386A3
void nop_386A3(void *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

}

// Address: 0x0003882D
void OpenObjectSystem(int iPoolCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    Log("GENERAL.LOG", "OpenObjectSystem(%d) Opening the active object system", iPoolCount);

    CloseObjectSystem();

    Log("GENERAL.LOG", "OpenObjectSystem(%d) Allocating %d bytes for the object pool", iPoolCount,
        (int)(sizeof(ObjectRecord *) * iPoolCount));

    pvObjectPool1A3745 = AllocateMemory(sizeof(ObjectRecord *) * iPoolCount);

    for (i = 0; i < iPoolCount; i++)
    {
        pvObjectPool1A3745[i] = AllocateMemory(sizeof(ObjectRecord));
        memset(pvObjectPool1A3745[i], 0, sizeof(ObjectRecord));
        recMapSystemState1A37AE.iTotalObjectBytes += sizeof(ObjectRecord);
    }

    iObjectPoolCount1A3749 = iPoolCount;
    recMapSystemState1A37AE.iTotalObjects = iPoolCount + OBJECT_POOL_RESERVED_OBJECTS;
    iCombatSerialCounter1A4E3D = 0;
    pvObjectCopyBlock1A3755 = BuildObjectCopyBlock(OBJECT_COPY_BLOCK_SLOTS);
    pvObjectCopyBlock1A3759 = BuildObjectCopyBlock(OBJECT_COPY_BLOCK_SLOTS);

    Log("GENERAL.LOG", "OpenObjectSystem(%d) Finished", iPoolCount);
}

// Address: 0x0003A099
ObjectRecord *OpenActiveObject()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;
    int iSlot;

    Log("GENERAL.LOG", "OpenActiveObject() Opening an active object");

    if (pvObjectPool1A3745 == NULL)
    {
        OpenObjectSystem(OBJECT_POOL_DEFAULT_COUNT);
    }

    for (iSlot = 0; ; iSlot++)
    {
        if (iSlot >= iObjectPoolCount1A3749)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "object.c");
            SysExit(66);
            return NULL;
        }
        if (pvObjectPool1A3745[iSlot] != NULL && pvObjectPool1A3745[iSlot]->bActive == FALSE)
        {
            break;
        }
    }

    pvObject = pvObjectPool1A3745[iSlot];

    memset(pvObject, 0, sizeof(ObjectRecord));
    pvObject->bActive = TRUE;
    pvObject->pNext = pvActiveObjectChain1A3741;
    pvObject->pLast = pvActiveObjectChain1A3741;
    pvActiveObjectChain1A3741 = pvObject;

    InitObjectRecord(pvObject);

    pvObject->iRecordStackOffset = -1;
    pvObject->iScriptStackOffset = -1;
    pvObject->iId = (int16_t)(iSlot + OBJECT_POOL_RESERVED_OBJECTS);
    pvActiveObjectChain1A3741 = pvObject;
    recMapSystemState1A37AE.iTotalObjects++;

    Log("GENERAL.LOG", "OpenActiveObject() Finished");

    return pvObject;
}

// Address: 0x0003A1FE
ObjectRecord *InitObjectRecord(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(&pvObject->recAnimation, 0, sizeof(pvObject->recAnimation));
    InitAnimationRecord(&pvObject->recAnimation);

    pvObject->wCharacterAnimationHandle = -1;
    pvObject->wUnknown253 = -1;
    pvObject->wUnknown255 = -1;
    pvObject->pvAnimationBlock = NULL;
    pvObject->pv3DArtFrame = NULL;
    pvObject->iDestinationNodeIndex = -1;
    pvObject->iNodeIndex = -1;
    pvObject->iNodeIndex1F9 = -1;
    pvObject->pvNodeMap = NULL;
    pvObject->iAiVariable1 = -1;
    pvObject->iAnimationGroup = 0;
    pvObject->pvLight = NULL;
    pvObject->pvFlat = NULL;
    pvObject->pvNameBlock = NULL;
    pvObject->iScriptStackOffset = -1;
    pvObject->iRecordStackOffset = pvObject->iScriptStackOffset;
    pvObject->pvLocation = NULL;

    return pvObject;
}

// Address: 0x00035D5B
void *BuildObjectCopyBlock(int iSlotCount)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvBlock;

    if (iSlotCount < OBJECT_COPY_BLOCK_MIN_SLOTS)
    {
        iSlotCount = OBJECT_COPY_BLOCK_MIN_SLOTS;
    }

    pvBlock = AllocateMemory(OBJECT_COPY_BLOCK_HEADER_SIZE + OBJECT_COPY_BLOCK_SLOT_SIZE * iSlotCount);
    memset(pvBlock, 0, OBJECT_COPY_BLOCK_HEADER_SIZE + OBJECT_COPY_BLOCK_SLOT_SIZE * iSlotCount);
    *((int16_t *)((char *)pvBlock + OBJECT_COPY_BLOCK_SLOT_COUNT_OFFSET)) = (int16_t)iSlotCount;

    return pvBlock;
}

// Address: 0x0003AFF8
void *CloneObjectCollideSphere3AFF8(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSourceSphere;
    int iSphereAxis;

    pvSourceSphere = GetCollideSphereOfObject(pvObject);
    iSphereAxis = pvObject->recSize.bSphereAxis;
    if (pvSourceSphere == NULL)
    {
        pvSourceSphere = pvDefaultSphereObject1A3732;
        iSphereAxis = pvPlayerObject->recSize.bSphereAxis;
    }
    if (iSphereAxis == 0)
    {
        memcpy(pvObjectCopyBlock1A3755, pvSourceSphere, GetMemoryBlockSize(pvSourceSphere));
        memcpy(pvObjectCopyBlock1A3759, pvSourceSphere, GetMemoryBlockSize(pvSourceSphere));
        ++*((int16_t *)((char *)pvObjectCopyBlock1A3759 + OBJECT_COPY_BLOCK_SLOT_COUNT_OFFSET));
        return pvObjectCopyBlock1A3759;
    }
    else
    {
        memcpy(pvObjectCopyBlock1A3755, pvSourceSphere, GetMemoryBlockSize(pvSourceSphere));
        memcpy(pvObjectCopyBlock1A3759, pvSourceSphere, GetMemoryBlockSize(pvSourceSphere));
        return pvObjectCopyBlock1A3759;
    }
}

// Address: 0x0003AC04
ObjectLocationRecord *AddObjectLocation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectLocationRecord *pvEntry;
    ObjectLocationList *pvNewList;
    int iCount;

    if (pvObject->pvLocation == NULL)
    {
        pvObject->pvLocation = AllocateMemory(sizeof(int) + OBJECT_LOCATION_RECORD_SIZE);
        pvObject->pvLocation->iCount = 1;
        pvEntry = &pvObject->pvLocation->rgLocation[0];
        recMapSystemState1A37AE.iTotalObjectBytes += sizeof(int);
    }
    else
    {
        iCount = pvObject->pvLocation->iCount;
        pvNewList = AllocateMemory(OBJECT_LOCATION_RECORD_SIZE * iCount + sizeof(int) + OBJECT_LOCATION_RECORD_SIZE);
        memcpy(pvNewList, pvObject->pvLocation, OBJECT_LOCATION_RECORD_SIZE * iCount + sizeof(int));
        pvNewList->iCount = iCount + 1;
        FreeMemory(pvObject->pvLocation);
        pvObject->pvLocation = pvNewList;
        pvEntry = &pvNewList->rgLocation[iCount];
    }

    memcpy(pvEntry, &pvObject->recLocation.iX, OBJECT_LOCATION_RECORD_SIZE);
    recMapSystemState1A37AE.iTotalObjectBytes += OBJECT_LOCATION_RECORD_SIZE;

    return pvEntry;
}

// Address: 0x0003A30F
int SetObjectStartAngles(ObjectRecord *pvObject, int *rgAngles)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->recAngle.iX = rgAngles[0] & 0x7FF;
    pvObject->recAngle.iY = rgAngles[1] & 0x7FF;
    pvObject->recAngle.iZ = rgAngles[2] & 0x7FF;
    memcpy(&pvObject->recAppliedAngle.iX, &pvObject->recAngle.iX, 3 * sizeof(int));
    memcpy(&pvObject->recStartAngle.iX, &pvObject->recAngle.iX, 3 * sizeof(int));

    SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
    RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iY) & 0x7FF);
    RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iX) & 0x7FF);
    return RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);
}

// Address: 0x00056920
void ReleaseGateRecord(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GateRecord *pvGateRecord;

    pvGateRecord = pvObject->pvGateRecord;
    if (pvGateRecord != NULL)
    {
        ReleaseGate(pvGateRecord);
    }
}

// Address: 0x0005680D
RopeRecord *FindRopeForGate(GateRecord *pvGateRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    GateRecord *pvGate;

    if (pvGateRecord == NULL)
    {
        return NULL;
    }

    for (pvRope = pvRopeChain1A41D3; pvRope != NULL; pvRope = pvRope->pNext)
    {
        for (pvGate = pvRope->pvGateChainHead; pvGate != NULL; pvGate = pvGate->pNext)
        {
            if (pvGate == pvGateRecord)
            {
                return pvRope;
            }
        }
    }

    return NULL;
}

// Address: 0x00045419
int AngleDifference(int iAngle, int iBaseAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDifference;

    iDifference = (iAngle & 0x7FF) - (iBaseAngle & 0x7FF);

    if (iDifference > 1024)
    {
        iDifference -= 2048;
    }
    else if (iDifference < -1024)
    {
        iDifference += 2048;
    }

    return iDifference;
}

// Address: 0x00056B50
void ReleaseGate(GateRecord *pvGateRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    ObjectRecord *pvObject;
    unsigned char bJumpDirection;
    int iGentleLimit;
    int iAngleStep;

    pvRope = FindRopeForGate(pvGateRecord);
    if (pvRope == NULL)
    {
        return;
    }

    if (pvGateRecord->pNext != NULL)
    {
        pvGateRecord->pNext->pPrev = pvGateRecord->pPrev;
    }
    if (pvGateRecord->pPrev != NULL)
    {
        pvGateRecord->pPrev->pNext = pvGateRecord->pNext;
    }
    if (pvRope->pvGateChainHead == pvGateRecord)
    {
        pvRope->pvGateChainHead = pvGateRecord->pNext;
        if (pvRope->pvGateChainHead != NULL)
        {
            pvRope->pvGateChainHead->pPrev = NULL;
        }
    }

    pvObject = pvGateRecord->pvObject;
    if (pvObject != NULL && (pvObject->pvGateRecord == pvGateRecord || pvObject->pvGateRecord == NULL))
    {
        iGentleLimit = (6144 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;

        if (pvRope->iRopeGateSpeed <= 5 && abs(pvGateRecord->iGateVelocity) < iGentleLimit)
        {
            pvObject->iVelocity = 0;
            if (pvObject == pvPlayerObject)
            {
                if (recControlKeys1AF260.iBackward != 0)
                {
                    pvPlayerObject->iVelocity = iGameRopeJumpAdd;
                }
                else if (recControlKeys1AF260.iForward != 0)
                {
                    pvPlayerObject->iVelocity = -iGameRopeJumpAdd;
                }
            }
        }
        else
        {
            bJumpDirection = pvRope->bRopeJumpDirection;
            if ((pvRope->bRopeFlag & 0x01) != 0)
            {
                iAngleStep = AngleDifference(pvObject->recAngle.iY, pvRope->iAngleY);
                if (abs(iAngleStep) > 16)
                {
                    bJumpDirection = (unsigned char)((bJumpDirection + 1) & 1);
                }
            }

            if (bJumpDirection == 1)
            {
                pvObject->iVelocity = (abs(pvGateRecord->iGateVelocity) << 8)
                    / recFrameTimingState1EEBF4.iFrameStepPublished + iGameRopeJumpAdd;
            }
            else
            {
                pvObject->iVelocity = -((abs(pvGateRecord->iGateVelocity) << 8)
                    / recFrameTimingState1EEBF4.iFrameStepPublished) - iGameRopeJumpAdd;
            }
        }

        pvObject->pvGateRecord = NULL;
        pvObject->recAngle.iX = 0;
        pvObject->bUnknown1B0 = 24;
    }

    FreeMemory(pvGateRecord);
}

// Address: 0x000565C0
GateRecord *OpenGate(RopeRecord *pvRope, ObjectRecord *pvObject, int iGateIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    GateRecord *pvGateRecord;

    pvGateRecord = pvObject->pvGateRecord;
    if (pvGateRecord != NULL)
    {
        ReleaseGate(pvGateRecord);
    }

    if (pvRope == NULL)
    {
        return NULL;
    }

    pvGateRecord = (GateRecord *)AllocateMemory(sizeof(GateRecord));
    pvGateRecord->pPrev = NULL;
    pvGateRecord->pNext = pvRope->pvGateChainHead;
    if (pvRope->pvGateChainHead != NULL)
    {
        pvRope->pvGateChainHead->pPrev = pvGateRecord;
    }

    pvRope->pvGateChainHead = pvGateRecord;
    pvGateRecord->pvObject = pvObject;
    pvObject->pvGateRecord = pvGateRecord;
    pvObject->bRopeId = pvRope->bRopeId;
    pvObject->bUnknown1B0 = 0;

    if (iGateIndex >= pvRope->iSegmentCount)
    {
        iGateIndex = pvRope->iSegmentCount - 1;
    }
    else if (iGateIndex < 0)
    {
        iGateIndex = 0;
    }

    pvGateRecord->iSegmentIndex = FindRopeSegmentForPosition(pvRope, pvObject, iGateIndex);

    if ((pvRope->bRopeFlag & 1) != 0)
    {
        pvObject->recAngle.iY = (pvObject->recAngle.iY + AngleToNearestRopeAxis(pvRope, pvObject)) & 0x7FF;
    }
    else
    {
        pvRope->iAngleY = pvObject->recAngle.iY;
    }

    if (pvObject->bJumpState > 1 || pvObject->bFallFlag > 1)
    {
        if (pvObject->bTravelDirection == 3 || pvObject->bTravelDirection == 7)
        {
            pvRope->iGatePhase = 0;
        }
        else
        {
            pvRope->iGatePhase = 0x40000;
        }

        pvRope->iRopeGateSpeed = (int)((double)pvRope->iSegmentCount
            / (double)pvGateRecord->iSegmentIndex
            * (Distance(pvObject->recPosition.iX - pvObject->iPositionX3, 0,
                        pvObject->recPosition.iZ - pvObject->iPositionZ3) / 1000));
        pvRope->iRopeGateSpeedBalance = 0;
    }

    pvObject->bJumpState = 0;
    pvObject->bFallFlag = pvObject->bJumpState;
    pvObject->bWeaponState = pvObject->bFallFlag;
    pvObject->bSlideFlag = pvObject->bWeaponState;

    if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_ROPE_GRAB)
    {
        SetAiAnimation(pvObject, ANIM_ROPE_GRAB, 0);
    }

    return pvGateRecord;
}

// Address: 0x00057C68
int AngleToNearestRopeAxis(RopeRecord *pvRope, ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRopeAngle;
    int iReverseAngle;

    if (pvRope == NULL || pvObject == NULL)
    {
        return 1024;
    }

    iRopeAngle = AngleDifference(pvRope->iAngleY, pvObject->recAngle.iY);
    iReverseAngle = AngleDifference((pvRope->iAngleY + 1024) & 0x7FF, pvObject->recAngle.iY);

    if (abs(iRopeAngle) < abs(iReverseAngle))
    {
        return iRopeAngle;
    }

    return iReverseAngle;
}

// Address: 0x00058432
int FindWorldHeightUnderObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHeight;
    int iScapeHeight;
    int iSlopeClass;
    int iListIndex;
    int iEntryIndex;
    int *piPositionBlock;
    CollisionList *pvList;
    IntPoint recRayStart;
    IntPoint recRayEnd;
    FloatPointXZ recPosition;
    double fScapeHeight;

    iHeight = 999999;
    piPositionBlock = GetMapPositionBlock(pvObject);
    recRayEnd.iY = (piPositionBlock[1] >> 8) + 2 * pvObject->recSize.recMax.iY;
    recRayStart.iY = (piPositionBlock[1] >> 8) - pvObject->recSize.recMin.iY;
    recRayEnd.iX = piPositionBlock[0] >> 8;
    recRayStart.iX = recRayEnd.iX;
    recRayEnd.iZ = piPositionBlock[2] >> 8;
    recRayStart.iZ = recRayEnd.iZ;
    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recRayStart.iX, &recRayEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                if ((iSlopeClass == 4 || iSlopeClass == 2)
                    && pvList->rgEntry[iEntryIndex].recPosition.iZ < iHeight)
                {
                    iHeight = pvList->rgEntry[iEntryIndex].recPosition.iZ;
                }
            }
        }
    }

    if (bWorldSystemOpen1A3671)
    {
        recPosition.fltZ = (float)(piPositionBlock[2] >> 8);
        recPosition.fltX = (float)(*piPositionBlock >> 8);
        fScapeHeight = ScapeHeightAtPoint(recPosition.fltX, recPosition.fltZ);
        iScapeHeight = (int)fScapeHeight;
        if (iScapeHeight < recRayEnd.iY && iScapeHeight > recRayStart.iY && iScapeHeight < iHeight)
        {
            iHeight = iScapeHeight;
        }
    }

    if (iHeight == 999999)
    {
        return (1000 << 8) + pvObject->recPosition.iY;
    }

    return iHeight << 8;
}

// Address: 0x00057CF7
int AttachPlayerToRopeGate(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRopeAngle;
    struct RopeRecord *pvRope;

    pvRope = pvRopeChain1A41D3;

    if (pvObject != pvPlayerObject || IsHoldingWeapon(pvObject) == 1)
    {
        return FALSE;
    }

    if (pvObject->pvGateRecord != NULL)
    {
        return TRUE;
    }

    if (pvObject->bFallFlag == 0 && pvObject->bJumpState == 0)
    {
        return FALSE;
    }

    if (pvObject->b3DArtObject == 0
        && (pvObject->pvAiAnimation == NULL
            || pvObject->pvAiAnimation->rgpAnimationGroup[ANIM_ROPE_PANIC] == NULL))
    {
        return FALSE;
    }

    if (pvObject->bUnknown1B0 != 0)
    {
        if ((unsigned int)pvObject->bUnknown1B0 > (unsigned int)recFrameRateState1A461C.iFrameStep)
        {
            pvObject->bUnknown1B0 -= (unsigned char)recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            pvObject->bRopeId = 0;
            pvObject->bUnknown1B0 = pvObject->bRopeId;
        }
    }

    ClearSpheres7918D();

    while (pvRope != NULL)
    {
        if ((pvObject->bUnknown1B0 != 0 && pvRope->bRopeId == pvObject->bRopeId)
            || (pvObject != pvPlayerObject && (pvRope->bRopeFlag & 0x04) != 0)
            || pvRope->iRopeBuildMarker == 0
            || pvRope->iSegmentCount <= 1
            || pvRope->pvSegmentTable == NULL)
        {
            pvRope = pvRope->pNext;
            continue;
        }

        if ((pvRope->bRopeFlag & 0x01) != 0)
        {
            iRopeAngle = AngleToNearestRopeAxis(pvRope, pvObject);
            if (abs(iRopeAngle) > iGameRopeAttachAngle)
            {
                pvRope = pvRope->pNext;
                continue;
            }

            if (RopeGateIsClear(pvObject, pvRope) == 0)
            {
                pvRope = pvRope->pNext;
                continue;
            }

            SetAiAnimation(pvObject, ANIM_ROPE_GRAB, 0);
            OpenGate(pvRope, pvObject, iGateIndex);
            if (pvObject == pvPlayerObject)
            {
                iPlayerState1A38A1 = 1;
                pvRope->bRopeFlag &= (unsigned char)~0x04;
            }
            return TRUE;
        }

        if (RopeGateIsClear(pvObject, pvRope) == 0)
        {
            pvRope = pvRope->pNext;
            continue;
        }

        SetAiAnimation(pvObject, ANIM_ROPE_GRAB, 0);
        OpenGate(pvRope, pvObject, iGateIndex);
        if (pvObject == pvPlayerObject)
        {
            iPlayerState1A38A1 = 1;
            pvRope->bRopeFlag &= (unsigned char)~0x04;
        }
        return TRUE;
    }

    return FALSE;
}

// Address: 0x00057F60
int FindRopeSegmentForPosition(RopeRecord *pvRope, ObjectRecord *pvObject, int iGateIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBestDistance;
    int iBestSegment;
    int iFloorHeight;
    int iAnchorHeight;
    int iSizeLimit;
    int iSegmentDistance;
    int iLoopStart;
    int iSegmentIndex;
    int iFrameParameter;
    IntPoint *precVertexPosition;

    iBestDistance = 999999;
    iBestSegment = -1;
    iFloorHeight = FindWorldHeightUnderObject(pvObject) >> 8;
    iFrameParameter = ReadAnimationGroupParameterPair(pvObject, ANIM_ROPE_PANIC);
    if (iFrameParameter == -1)
    {
        return iGateIndex;
    }

    precVertexPosition = GetCacheFrameVertexPosition(iFrameParameter >> 8, (unsigned char)iFrameParameter,
        pvObject->wVertexIndex);
    iAnchorHeight = (pvObject->recPosition.iY + precVertexPosition->iY) >> 8;
    iSizeLimit = (abs(precVertexPosition->iY) >> 8) + pvObject->recSize.recMax.iY;
    if (abs(iFloorHeight - iAnchorHeight) < iSizeLimit)
    {
        iAnchorHeight = iFloorHeight - iSizeLimit;
    }

    iLoopStart = iGateIndex - 8;
    if (iLoopStart < 0)
    {
        iLoopStart = 0;
    }

    for (iSegmentIndex = iLoopStart; iSegmentIndex < pvRope->iSegmentCount; iSegmentIndex++)
    {
        iSegmentDistance = abs((int)(pvRope->rgSegment[iSegmentIndex].recPosition.fltY
            - (double)iAnchorHeight));
        if (iSegmentDistance < iBestDistance
            && (double)iAnchorHeight >= pvRope->rgSegment[iSegmentIndex].recPosition.fltY)
        {
            iBestDistance = iSegmentDistance;
            iBestSegment = iSegmentIndex;
            iRopeSegmentHeight1EA9D8 = (int)(pvRope->rgSegment[iSegmentIndex].recPosition.fltY * 256.0f);
        }
    }

    if (iBestSegment < pvRope->iSegmentCount && iBestSegment >= 0)
    {
        return iBestSegment;
    }

    return iGateIndex;
}

// Address: 0x000580F5
int FindRopeSegmentForLiftedPosition(RopeRecord *pvRope, ObjectRecord *pvObject, int iGateIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBestDistance;
    int iBestSegment;
    int iFloorHeight;
    int iLiftedHeight;
    int iAnchorHeight;
    int iSizeLimit;
    int iSegmentDistance;
    int iLoopStart;
    int iSegmentIndex;
    int iFrameParameter;
    IntPoint *precVertexPosition;

    iBestDistance = 999999;
    iBestSegment = -1;
    iLiftedHeight = pvObject->recPosition.iY + 2 * pvRope->iRopeRadius - 1;
    iFloorHeight = FindWorldHeightUnderObject(pvObject) >> 8;
    iFrameParameter = ReadAnimationGroupParameterPair(pvObject, ANIM_ROPE_PANIC);
    if (iFrameParameter == -1)
    {
        return iGateIndex;
    }

    precVertexPosition = GetCacheFrameVertexPosition(iFrameParameter >> 8, (unsigned char)iFrameParameter,
        pvObject->wVertexIndex);
    iAnchorHeight = (iLiftedHeight + precVertexPosition->iY) >> 8;
    iSizeLimit = (abs(precVertexPosition->iY) >> 8) + pvObject->recSize.recMax.iY;
    if (abs(iFloorHeight - iAnchorHeight) < iSizeLimit)
    {
        iAnchorHeight = iFloorHeight - iSizeLimit;
    }

    iLoopStart = iGateIndex - 8;
    if (iLoopStart < 0)
    {
        iLoopStart = 0;
    }

    for (iSegmentIndex = iLoopStart; iSegmentIndex < pvRope->iSegmentCount; iSegmentIndex++)
    {
        iSegmentDistance = abs((int)(pvRope->rgSegment[iSegmentIndex].recPosition.fltY
            - (double)iAnchorHeight));
        if (iSegmentDistance < iBestDistance
            && (double)iAnchorHeight >= pvRope->rgSegment[iSegmentIndex].recPosition.fltY)
        {
            iBestDistance = iSegmentDistance;
            iBestSegment = iSegmentIndex;
            iRopeSegmentHeight1EA9D8 = (int)(pvRope->rgSegment[iSegmentIndex].recPosition.fltY * 256.0f);
        }
    }

    if (iBestSegment < pvRope->iSegmentCount && iBestSegment >= 0)
    {
        return iBestSegment;
    }

    return iGateIndex;
}

// Address: 0x00057B39
// Address: 0x00057B39
void OffsetObjectPositionByRopeAnimationVertex(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrameParameter;
    IntPoint *precVertexPosition;
    IntPoint recVertexOffset;

    SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
    RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iY & 0x7FF);
    RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iX & 0x7FF);
    RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iZ & 0x7FF);

    iFrameParameter = ReadAnimationGroupParameterPair(pvObject, ANIM_ROPE_PANIC);
    if (iFrameParameter == -1)
    {
        return;
    }

    precVertexPosition = GetCacheFrameVertexPosition(iFrameParameter >> 8, (unsigned char)iFrameParameter,
        pvObject->wVertexIndex);

    recVertexOffset.iX = 0;
    recVertexOffset.iY = -precVertexPosition->iY;
    recVertexOffset.iZ = -precVertexPosition->iZ;
    RotateVectorByMatrix(&recVertexOffset.iX, &recVertexOffset.iY, &recVertexOffset.iZ, pvObject->recAnimation.rgfltMatrix2C);

    pvObject->recPosition.iX += recVertexOffset.iX;

    if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_ROPE_GRAB
        || pvObject->pvAiAnimation->bFramesPlayed >= 3)
    {
        pvObject->recPosition.iY += recVertexOffset.iY;
    }

    pvObject->recPosition.iZ += recVertexOffset.iZ;
}

// Address: 0x00049AF2
void SetObjectFlag1(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags |= 1;
}

// Address: 0x00049B20
void ClearObjectFlag1(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags &= ~1;
}

// Address: 0x00049A3A
void SetObjectFlag2(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags |= 2;
}

// Address: 0x00049A68
void ClearObjectFlag2(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags &= ~2;
}

// Address: 0x00049B4E
void SetObjectFlag4(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags |= 4;
}

// Address: 0x00049B7C
void ClearObjectFlag4(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags &= ~4;
}

// Address: 0x00049BAA
void SetObjectFlag8(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags |= 8;
}

// Address: 0x00049BD8
void ClearObjectFlag8(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags &= ~8;
}

// Address: 0x00049A96
void SetObjectFlag0x10(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags |= 0x10;
}

// Address: 0x00049AC4
void ClearObjectFlag0x10(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bObjectFlags &= ~0x10;
}

// Address: 0x00039C6F
// Address: 0x00039C6F
void PostProcessObjects()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;
    ObjectRecord *pvNextObject;

    pvObject = recMapSystemState1A37AE.pvMapChainHead;
    Log("GENERAL.LOG", "PostProcessObjects() Entry");
    while (pvObject != NULL)
    {
        pvNextObject = pvObject->pLast;
        if (pvObject->iId == 0)
        {
            if (pvObject->bDead != 0)
            {
                UnmapObject(pvObject);
                RemoveObjectFromRemapQueue(pvObject);
                killme(pvObject);
                CloseObject(pvObject);
            }
        }
        pvObject = pvNextObject;
    }
    Log("GENERAL.LOG", "PostProcessObjects() Exit");
}

#if defined(PORTED)
static const float fltPortedArtFrameRadiusMax = 4096.0f;

static const int iPortedArtFrameRadiusCacheCount = 512;

struct PortedArtFrameRadiusRecord
{
    ObjectRecord *pvObject;
    ResourceSubBlock *pvArtFrame;
    float fltRadius;
};

enum PortedArtFrameRadiusSource
{
    PortedArtFrameRadiusCache = 0,
    PortedArtFrameRadiusSingleFrameSlot = 1,
    PortedArtFrameRadiusHandleChain = 2,
    PortedArtFrameRadiusAnimationBlock = 3,
    PortedArtFrameRadiusStandIn = 4,
};

static struct PortedArtFrameRadiusRecord rgPortedArtFrameRadiusCache[512];
static int iPortedArtFrameRadiusCacheSlot;

void CachePortedArtFrameRadius(ObjectRecord *pvObject, ResourceSubBlock *pvArtFrame)
{
    int i;

    for (i = 0; i < iPortedArtFrameRadiusCacheCount; i++)
    {
        if (rgPortedArtFrameRadiusCache[i].pvObject == pvObject)
        {
            rgPortedArtFrameRadiusCache[i].pvArtFrame = pvArtFrame;
            rgPortedArtFrameRadiusCache[i].fltRadius = pvArtFrame->fRadius;
            return;
        }
    }

    rgPortedArtFrameRadiusCache[iPortedArtFrameRadiusCacheSlot].pvObject = pvObject;
    rgPortedArtFrameRadiusCache[iPortedArtFrameRadiusCacheSlot].pvArtFrame = pvArtFrame;
    rgPortedArtFrameRadiusCache[iPortedArtFrameRadiusCacheSlot].fltRadius = pvArtFrame->fRadius;
    iPortedArtFrameRadiusCacheSlot = (iPortedArtFrameRadiusCacheSlot + 1) % iPortedArtFrameRadiusCacheCount;
}

float PortedArtFrameRadius(ObjectRecord *pvObject)
{
    ObjectInfo *pvPortedObjectInfo = NULL;
    Fman3DStr *pvPortedArtFrameObject = NULL;
    ResourceSubBlock *pvPortedAnimationSubBlock = NULL;
    ResourceSubBlock *pvPortedCachedArtFrame = NULL;
    float fPortedCachedArtFrameRadius = 0.0f;
    float fPortedArtFrameRadius = 200.0f;
    int iPortedRadiusSource = PortedArtFrameRadiusStandIn;
    int i;

    for (i = 0; i < iPortedArtFrameRadiusCacheCount; i++)
    {
        if (rgPortedArtFrameRadiusCache[i].pvObject == pvObject)
        {
            pvPortedCachedArtFrame = rgPortedArtFrameRadiusCache[i].pvArtFrame;
            fPortedCachedArtFrameRadius = rgPortedArtFrameRadiusCache[i].fltRadius;

            if (pvPortedCachedArtFrame == pvObject->pv3DArtFrame)
            {
                fPortedArtFrameRadius = fPortedCachedArtFrameRadius;
                iPortedRadiusSource = PortedArtFrameRadiusCache;
            }
        }
    }

    if (iPortedRadiusSource != PortedArtFrameRadiusCache)
    {
        if (pvObject->b3DArtObject != 0 && pvObject->pv3DArtFrame != NULL)
        {
            fPortedArtFrameRadius = pvObject->pv3DArtFrame->fRadius;
            iPortedRadiusSource = PortedArtFrameRadiusSingleFrameSlot;
        }
        else
        {
            if (ppObjectInfo1A3FB7 != NULL
                && pvObject->wCharacterAnimationHandle >= 1
                && pvObject->wCharacterAnimationHandle <= rec3DManagerSettings1A3FA7.iMaxObjects)
            {
                pvPortedObjectInfo = ppObjectInfo1A3FB7[pvObject->wCharacterAnimationHandle];

                if (pvPortedObjectInfo != NULL && pvPortedObjectInfo->iUserHandle >= 1
                    && pvPortedObjectInfo->iUserHandle <= dwObjectManagerMaxObjects)
                {
                    pvPortedArtFrameObject = rgpvFmanHandleTable331ED8[pvPortedObjectInfo->iUserHandle];
                }

                if (pvPortedArtFrameObject != NULL && pvPortedArtFrameObject->pData != NULL)
                {
                    fPortedArtFrameRadius = pvPortedArtFrameObject->pData->fltOffsetC;
                    iPortedRadiusSource = PortedArtFrameRadiusHandleChain;
                }
            }

            if (iPortedRadiusSource == PortedArtFrameRadiusStandIn && pvObject->pvAnimationBlock != NULL)
            {
                pvPortedAnimationSubBlock = pvObject->pvAnimationBlock->pvSubBlock;

                if (pvPortedAnimationSubBlock == pvPortedCachedArtFrame)
                {
                    fPortedArtFrameRadius = fPortedCachedArtFrameRadius;
                    iPortedRadiusSource = PortedArtFrameRadiusCache;
                }
                else if (pvPortedAnimationSubBlock != NULL)
                {
                    fPortedArtFrameRadius = pvPortedAnimationSubBlock->fRadius;
                    iPortedRadiusSource = PortedArtFrameRadiusAnimationBlock;
                }
            }
        }
    }

    if (fPortedArtFrameRadius < 0.0f || fPortedArtFrameRadius > fltPortedArtFrameRadiusMax)
    {
        fPortedArtFrameRadius = 200.0f;
        iPortedRadiusSource = PortedArtFrameRadiusStandIn;
    }

#if defined(_DEBUG)
    Log("GENERAL.LOG", "PreCollideRadiusChain( %s, handle %d, frame %d, maxObjects %d, objectInfo %p, userHandle %d, managerMax %d, fmanObject %p, data %p, animationSubBlock %p, subBlockRadius %.6f, radius %.6f, distance %d, source %d, cachedFrame %p, cachedRadius %.6f )",
        pvObject->pvNameBlock != NULL ? pvObject->pvNameBlock : "unnamed",
        pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        rec3DManagerSettings1A3FA7.iMaxObjects, pvPortedObjectInfo,
        pvPortedObjectInfo != NULL ? pvPortedObjectInfo->iUserHandle : -999,
        dwObjectManagerMaxObjects, pvPortedArtFrameObject,
        pvPortedArtFrameObject != NULL ? pvPortedArtFrameObject->pData : NULL,
        pvPortedAnimationSubBlock,
        pvPortedAnimationSubBlock == pvPortedCachedArtFrame ? fPortedCachedArtFrameRadius
            : (pvPortedAnimationSubBlock != NULL ? pvPortedAnimationSubBlock->fRadius : -1.0f),
        fPortedArtFrameRadius, (int)(fPortedArtFrameRadius * 2.0f), iPortedRadiusSource,
        pvPortedCachedArtFrame, fPortedCachedArtFrameRadius);
#endif

    return fPortedArtFrameRadius;
}
#endif

// Address: 0x00038A5B
void ObjectSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapObject = recMapSystemState1A37AE.pvMapChainHead;
    ObjectRecord *pLast;
    unsigned char bFlag01;
    unsigned char bSavedDeepWaterState = 0;
    unsigned short wAnimation;
    int iMoveAnimationFlag = 0;

    iUnknown1A36E2 = 0;

    if (bPlayerBActive1A3869 != 0)
    {
        pvPlayerObjectA->bHidden = TRUE;
        pvPlayerObjectB->bHidden = FALSE;
        pvPlayerObject = pvPlayerObjectB;
    }
    else
    {
        pvPlayerObjectA->bHidden = FALSE;
        pvPlayerObjectB->bHidden = TRUE;
        pvPlayerObject = pvPlayerObjectA;
    }

    Log("GENERAL.LOG", "ObjectSystem() Entry");

    if (perhaps_iRtxScriptLogRunOnce1A5B78 != 0)
    {
        iUnknown1A376D = 1;
    }

    CheckPlayerWeapon(pvPlayerObject);
    recPlayerHealth1DEA2C.iHealth = pvPlayerObject->pvFamily->Flags.bHealth;
    iUnknown1DDF90 = 0;

    if (dwCheatMoonraker1F29B8 != 0)
    {
        pvPlayerObject->pvFamily->Flags.bFlag01 &= 0xFE;
    }
    else
    {
        pvPlayerObject->pvFamily->Flags.bFlag01 |= 1;
    }

    Log("GENERAL.LOG", "ObjectSystem() Entering the process loop");

    while (pvMapObject != NULL)
    {
        if (pvMapObject->pvCombat != NULL && pvMapObject->pvCombat->iWeaponTimer != 0)
        {
            if (pvMapObject->pvCombat->iWeaponTimer > recFrameRateState1A461C.iFrameStep)
            {
                pvMapObject->pvCombat->iWeaponTimer -= recFrameRateState1A461C.iFrameStep;
            }
            else
            {
                pvMapObject->pvCombat->iWeaponTimer = 0;
            }
        }

        pLast = pvMapObject->pLast;

        if (iDebugDisableSlaves != 0 && IsSlave(pvMapObject) != 0 && IsMaster(pvMapObject) == 0)
        {
            pvMapObject->bDead = TRUE;
        }

        if (iDebugDisableMasterSlaves != 0 && IsSlave(pvMapObject) != 0 && IsMaster(pvMapObject) != 0)
        {
            pvMapObject->bDead = TRUE;
        }

        if (IsInactivePlayerObject(pvMapObject) == 0 && IsObjectScriptInRtxScriptBlockList(pvMapObject) == 0
            && pvMapObject->bDead == FALSE && (pvMapObject->bObjectFlags & 8) == 0)
        {
            if (pvMapObject->bTorchBurn != 0 && (iMainLoopFrame1E9F78 & 7) == 0
                && pvMapObject->bWeaponState != 34)
            {
                if (pvMapObject == pvPlayerObject && dwCheatGoldfinger1F29D4 != 0)
                {
                    pvMapObject->bTorchBurn = 100;
                }
                else if (IsInDeepWater(pvMapObject) != 0)
                {
                    pvMapObject->bTorchBurn = 0;
                }
                else if (IsInWater(pvMapObject) != 0
                    || ((unsigned int)pvMapObject->bTorchBurn >= (unsigned int)recFrameRateState1A461C.iFrameStep
                        ? (pvMapObject->bTorchBurn -= (unsigned char)recFrameRateState1A461C.iFrameStep)
                        : (pvMapObject->bTorchBurn = 0), pvMapObject->bTorchBurn == 0))
                {
                    UnlightTorch(pvMapObject);
                }
            }

            if (pvMapObject == pvDebugMonitorObject1A642A)
            {
                iUnknown1A1D16 = 1;
            }
            else
            {
                iUnknown1A1D16 = 0;
            }

            pvMapObject->iPositionX3 = pvMapObject->recPosition.iX;
            pvMapObject->iPositionY3 = pvMapObject->recPosition.iY;
            pvMapObject->iPositionZ3 = pvMapObject->recPosition.iZ;

            RemapPositionBlock(pvMapObject);

            pvMapObject->recAppliedAngle.iX = pvMapObject->recAngle.iX;
            pvMapObject->recAppliedAngle.iY = pvMapObject->recAngle.iY;
            pvMapObject->recAppliedAngle.iZ = pvMapObject->recAngle.iZ;

            pvMapObject->wUnknown255 = pvMapObject->wCharacterAnimationHandle;
            pvMapObject->wUnknown253 = pvMapObject->wCharacterAnimationFrame;

            iUnknown1A3771 = 0;
            bCharacterMovedLeft1A4DF9 = 0;
            bCharacterMovedRight1A4DFA = 0;
            bCharacterMovedForward1A4DFB = 0;
            bCharacterMovedBackward1A4DFC = 0;
            recCollide2MeasureState1A4D47.iMeasureGuard = 0;
            iMoveAnimationFlag = 0;
            iUnknown1A4D2B = 0;

            ReadSizeRecordOfObject(pvMapObject);
            SelectObjectAnimationGroup(pvMapObject);

            if (pvMapObject->bWeaponState == 18)
            {
                if (pvMapObject->pvAiAnimation->iCurrentAnimation == 90
                    || pvMapObject->pvAiAnimation->iCurrentAnimation == 86)
                {
                    pvMapObject->pvAiAnimation->iNextAnimation = -1;
                }
                else
                {
                    SetAiAnimation(pvMapObject, pvMapObject->iAnimationGroup, 0);
                    pvMapObject->bWeaponState = 0;
                }
            }

            pvMapObject->bUnknown0C2 = 0;

            if (pvMapObject->bWeaponStateNext != 0xFF && pvMapObject->bWeaponStateNext != 0)
            {
                if ((unsigned int)pvMapObject->bWeaponStateNext < (unsigned int)recFrameRateState1A461C.iFrameStep)
                {
                    pvMapObject->bWeaponStateNext = 0;
                }
                else
                {
                    pvMapObject->bWeaponStateNext -= (unsigned char)recFrameRateState1A461C.iFrameStep;
                }
            }

            pvMapObject->pvCollideObject1D4 = NULL;
            pvMapObject->pvCollideBlock1D8 = NULL;

            if (pvMapObject == pvPlayerObject)
            {
                iPlayerCollideObjectCount1EFC0C = 0;
                iPlayerCollideStaticCount1EFC14 = 0;

                if (iPlayerState1DE9EC != 0 && iPlayerState1DE9EC > recFrameRateState1A461C.iFrameStep)
                {
                    iPlayerState1DE9EC -= recFrameRateState1A461C.iFrameStep;
                }
                else
                {
                    iPlayerState1DE9EC = 0;
                }
            }

            CloneObjectCollideSphere3AFF8(pvMapObject);

            if (pvMapObject->bUnknown1BF != 0)
            {
                if ((pvMapObject->bWeaponState >= 0x0A || pvMapObject->bWeaponState <= 0x13)
                    && pvMapObject->bJumpState != 0 && pvMapObject->bFallFlag != 0
                    || (signed char)pvMapObject->bUnknown1BF >= 3)
                {
                    pvMapObject->bJumpState &= 0x7F;
                    pvMapObject->bFallFlag &= 0x7F;
                    pvMapObject->bUnknown1BF -= (unsigned char)recFrameRateState1A461C.iFrameStep;

                    if ((signed char)pvMapObject->bUnknown1BF < 0)
                    {
                        pvMapObject->bUnknown1BF = 0;
                    }
                }
                else
                {
                    pvMapObject->bUnknown1BF = 0;
                }
            }

            ClearSpheres7918D();
            pvMapObject->wCharacterAnimationHandle = -1;

            if (pvMapObject->bHidden == 0)
            {
                UpdateLightAnimation(pvMapObject);
                UpdateFlatAnimation(pvMapObject);
                StepAiAnimation(pvMapObject);
                PlayAnimation(pvMapObject, pvMapObject->iAnimationGroup, 0);
            }

            if (pvMapObject->b3DArtObject == 0)
            {
                if (pvMapObject->pvAiAnimation != NULL)
                {
                    iSavedMoveState1DDF6C = pvMapObject->bMoveState;
                    iSavedUnknown24F1DDF70 = pvMapObject->wCharacterAnimationFrame;
                    iSavedUnknown2511DDF8C = pvMapObject->wCharacterAnimationHandle;
                    memcpy(&recSavedAiAnimationRecord1DDF98, pvMapObject->pvAiAnimation, sizeof(AiAnimationRecord));

                    if (pvMapObject->pvAiAnimation->iCurrentAnimation == 0x43
                        || pvMapObject->pvAiAnimation->iCurrentAnimation == 0x44
                        || pvMapObject->pvAiAnimation->iCurrentAnimation == 0x45
                        || pvMapObject->pvAiAnimation->iCurrentAnimation == 0x46
                        || pvMapObject->pvAiAnimation->iCurrentAnimation == 0x82
                        || pvMapObject->pvAiAnimation->iCurrentAnimation == 0x83)
                    {
                        iMoveAnimationFlag = 1;
                        bSavedDeepWaterState = pvMapObject->bDeepWaterState;
                    }
                }
            }

            if (pvMapObject->bJumpState != 0)
            {
                RunMoveCommand(pvMapObject, pvMapObject->bJumpState);
            }
            else if (pvMapObject->bFallFlag != 0)
            {
                RunMoveCommand(pvMapObject, pvMapObject->bFallFlag);
            }

            if (pvMapObject->pvFamily->Flags.bFlag01 != 0)
            {
                if (pvMapObject->pv3DArtFrame != NULL)
                {
#if defined(PORTED)
                    BuildPreCollide(&pvMapObject->recPosition,
                                    (int)(PortedArtFrameRadius(pvMapObject) * 2.0f),
                                    pvMapObject->pvAnimationBlock);
#else
                    BuildPreCollide(&pvMapObject->recPosition,
                                    (int)(pvMapObject->pv3DArtFrame->fRadius * 2.0f),
                                    pvMapObject->pvAnimationBlock);
#endif
                }
                else
                {
                    BuildPreCollide(&pvMapObject->recPosition, 200, pvMapObject->pvAnimationBlock);
                }
            }

            RunObjectScriptPass(pvMapObject);

            if (pvMapObject == pvPlayerObject && pvMapObject->pvGateRecord != NULL
                && recControlKeys1AF260.iCommandKeyCState == 0)
            {
                if (recControlKeys1AF260.iForward != 0)
                {
                    PlayAnimation(pvMapObject, 83, 0);
                }
                else if (recControlKeys1AF260.iBackward != 0)
                {
                    PlayAnimation(pvMapObject, 82, 0);
                }
            }

            ApplyRunJumpMarkers(pvMapObject);

            if (pvMapObject->pvFamily->Flags.bFlag70 == 0
                && (pvMapObject->b3DArtObject != 0
                    || (IsOnEdge(pvMapObject) != 1 && pvMapObject->bWeaponState != 0)
                    || pvMapObject->bSlideFlag != 0
                    || pvMapObject->pvGateRecord != NULL))
            {
                goto ProcessObjectRecord;
            }

#if defined(PORTED)
            wAnimation = pvMapObject->pvAiAnimation != NULL ? pvMapObject->pvAiAnimation->iCurrentAnimation : 0;
#else
            wAnimation = pvMapObject->pvAiAnimation->iCurrentAnimation;
#endif

            switch (wAnimation)
            {
                case 0x12:
                case 0x1E:
                case 0x43:
                case 0x44:
                case 0x45:
                case 0x46:
                case 0x4B:
                case 0x4D:
                case 0x5C:
                case 0x6A:
                case 0x82:
                case 0x83:
                case 0x8E:
                    if (bCharacterMovedForward1A4DFB == 0)
                    {
                        RunMoveCommand(pvMapObject, 2);
                    }
                    break;

                case 0x13:
                case 0x4C:
                case 0x4E:
                case 0x5D:
                    if (bCharacterMovedBackward1A4DFC == 0)
                    {
                        RunMoveCommand(pvMapObject, 3);
                    }
                    break;

                case 0x18:
                case 0x19:
                case 0x1C:
                    if (bCharacterMovedLeft1A4DF9 == 0)
                    {
                        RunMoveCommand(pvMapObject, 4);
                    }
                    break;

                case 0x1A:
                case 0x1B:
                case 0x1D:
                    if (bCharacterMovedRight1A4DFA == 0)
                    {
                        RunMoveCommand(pvMapObject, 5);
                    }
                    break;

                case 0x14:
                case 0x15:
                case 0x1F:
                    if (bCharacterMovedForward1A4DFB == 0)
                    {
                        RunMoveCommand(pvMapObject, 6);
                    }
                    break;

                case 0x16:
                case 0x17:
                    if (bCharacterMovedBackward1A4DFC == 0)
                    {
                        RunMoveCommand(pvMapObject, 7);
                    }
                    break;

                case 0x5E:
                    if (bCharacterMovedLeft1A4DF9 == 0)
                    {
                        RunMoveCommand(pvMapObject, 25);
                    }
                    break;

                case 0x5F:
                    if (bCharacterMovedRight1A4DFA == 0)
                    {
                        RunMoveCommand(pvMapObject, 26);
                    }
                    break;

                default:
                    break;
            }

ProcessObjectRecord:
            if (pvMapObject->b3DArtObject == 1)
            {
                if (pvMapObject->pvFamily->Flags.bFlag59 != 0)
                {
                    SaveOrRestoreModelPosition(pvMapObject);
                }

                if (pvMapObject->pvFamily->Flags.bFlag6C != 0 && pvMapObject->pvFamily->Flags.bFlag6B == 0)
                {
                    if (pvMapObject->pv3DArtFrame != NULL)
                    {
                        BuildPreCollide(&pvMapObject->recPosition,
                                        (int)(pvMapObject->pv3DArtFrame->fRadius * 2.0f),
                                        pvMapObject->pvAnimationBlock);
                    }
                    else
                    {
                        BuildPreCollide(&pvMapObject->recPosition, 200, pvMapObject->pvAnimationBlock);
                    }

                    SurfaceUnder(pvMapObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight);
                    CollideUnder(pvMapObject);

                    if (pvMapObject->bFallFlag != 0)
                    {
                        RunPreCollideMeasures(pvMapObject);
                    }
                }

                goto RunObjectMeasures;
            }

            bFlag01 = pvMapObject->pvFamily->Flags.bFlag01;

            if (bFlag01 == 0 || AttachPlayerToRopeGate(pvMapObject) != 0)
            {
                goto RunObjectMeasures;
            }

            if ((pvMapObject != pvPlayerObject || dwCheatMoonraker1F29B8 == 0) && IsOnEdge(pvMapObject) == 0)
            {
                MeasureObjectLanding(pvMapObject);
            }

            if ((bFlag01 & 8) != 0)
            {
                RunPreCollideMeasures(pvMapObject);
            }

            if (pvMapObject->bFallFlag != 0)
            {
                if (recFrameTimingState1EEBF4.iFrameRatePublished >= 10)
                {
                    SurfaceUnder(pvMapObject,
                                 3 * (recSystemPostCollideHeights1A36F2.iPostCollideHeight >> 2));
                    goto RunLandingMeasures;
                }

                if (recFrameTimingState1EEBF4.iFrameRatePublished >= 16)
                {
                    SurfaceUnder(pvMapObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight >> 1);
                    goto RunLandingMeasures;
                }
            }

            SurfaceUnder(pvMapObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight);

RunLandingMeasures:
            if ((bFlag01 & 4) != 0)
            {
                if (IsOnEdge(pvMapObject) != 0)
                {
                    RunStandingEdgeMeasure(pvMapObject);
                }
                else if (pvMapObject->bWeaponState == 20 || pvMapObject->bWeaponState == 21)
                {
                    DrawSword(pvMapObject);
                }
                else
                {
                    CollideUnder(pvMapObject);
                }

                if (pvMapObject->bJumpState == 0 && pvMapObject->bFallFlag == 0
                    && pvMapObject->bSlideFlag == 0)
                {
                    pvMapObject->bUnknown107 = 1;
                    pvMapObject->recUnknown108.iX = pvMapObject->recPosition.iX;
                    pvMapObject->recUnknown108.iY = pvMapObject->recPosition.iY;
                    pvMapObject->recUnknown108.iZ = pvMapObject->recPosition.iZ;
                }
            }

            if ((bFlag01 & 1) != 0
                && (pvMapObject->bWeaponState == 0 || pvMapObject->bWeaponState == WEAPON_STATE_UNKNOWN_15
                    || IsBouncing(pvMapObject) != 0)
                && (pvMapObject != pvPlayerObject || dwCheatMoonraker1F29B8 == 0))
            {
                SurfaceAround(pvMapObject);
                PolyPushCharacter(pvMapObject);
            }

            if (iUnknown1EFC08 != 0 && pvMapObject->bSlideFlag != 0)
            {
                pvMapObject->bSlideFlag = 0;
            }

            pvMapObject->pvFamily->Flags.bFlag06 = pvMapObject->pvFamily->Flags.bFlag6Mirror;

            if (pvMapObject->pvFamily->Flags.bFlag59 != 0
                && (pvMapObject->bFallFlag != 0 || pvMapObject->bSlideFlag != 0))
            {
                goto RunPostMeasures;
            }

            if ((pvMapObject->bFallFlag != 0 || pvMapObject->bSlideFlag != 0
                 || bStandsOnLava1A6E0A != 0) && iMoveAnimationFlag != 0)
            {
                if (pvMapObject != pvPlayerObject)
                {
                    goto RunPostMeasures;
                }

                pvMapObject->recPosition.iX = pvMapObject->iPositionX3;
                pvMapObject->recPosition.iY = pvMapObject->iPositionY3;
                pvMapObject->recPosition.iZ = pvMapObject->iPositionZ3;
                pvMapObject->pvFamily->Flags.bFlag06 = 0;
                pvMapObject->bFallFlag = 0;
                pvMapObject->bSlideFlag = 0;
                pvMapObject->bMoveState = (unsigned char)iSavedMoveState1DDF6C;
                memcpy(pvMapObject->pvAiAnimation, &recSavedAiAnimationRecord1DDF98, sizeof(AiAnimationRecord));
                pvMapObject->wCharacterAnimationFrame = (int16_t)iSavedUnknown24F1DDF70;
                pvMapObject->wCharacterAnimationHandle = (int16_t)iSavedUnknown2511DDF8C;
                pvMapObject->bUnknown1CF |= 1;
                pvMapObject->bDeepWaterState = bSavedDeepWaterState;
            }

            RestoreInWaterObjectState(pvMapObject);
            goto RunObjectMeasures;

RunPostMeasures:
            RestorePresetObjectState(pvMapObject);
            RestoreInWaterObjectState(pvMapObject);

RunObjectMeasures:
            if (bCharacterMovedLeft1A4DF9 == 0)
            {
                pvMapObject->bMoveState &= 0xFC;
            }

            if (bCharacterMovedRight1A4DFA == 0)
            {
                pvMapObject->bMoveState &= 0xF3;
            }

            if (bCharacterMovedForward1A4DFB == 0)
            {
                pvMapObject->bMoveState &= 0xCF;
            }

            if (bCharacterMovedBackward1A4DFC == 0)
            {
                pvMapObject->bMoveState &= 0x3F;
            }

            MoveObjectWithAttachedObject(pvMapObject);
            RestoreObjectPositionAndAngle(pvMapObject);

            if (iUnknown1A3771 == 0 && pvMapObject != pvPlayerObject
                && (IsHoldingWeapon(pvMapObject) != 0
                    || (unsigned short)GetDialogWeaponDrawnFlag(pvMapObject) != 0))
            {
                RunObjectMoveMeasure(pvMapObject);
            }

            if (pvMapObject->bFallFlag != 0)
            {
                ++iUnknown1DDF90;
            }

            if (IsInWater(pvMapObject) == 0 || pvMapObject->bFallFlag != 0)
            {
                pvMapObject->recUnknown114.iX = pvMapObject->recPosition.iX;
                pvMapObject->recUnknown114.iY = pvMapObject->recPosition.iY;
                pvMapObject->recUnknown114.iZ = pvMapObject->recPosition.iZ;
            }
        }

        pvMapObject = pLast;
    }

    if (recControlKeys1AF260.iCommandKeyAState != 0)
    {
        pvPlayerObject->recUnknown108.iX = pvPlayerObject->recPosition.iX;
        pvPlayerObject->recUnknown108.iY = pvPlayerObject->recPosition.iY;
        pvPlayerObject->recUnknown108.iZ = pvPlayerObject->recPosition.iZ;
    }

    if (iUnknown1A376D != 0)
    {
        perhaps_iRtxScriptLogRunOnce1A5B78 = 0;
        iUnknown1A376D = 0;
    }

    Log("GENERAL.LOG", "ObjectSystem() Exit");
}


// Address: 0x0003AD63
void SelectObjectAnimationGroup(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnimationGroupBefore = pvObject->iAnimationGroup;

    if (pvObject == pvPlayerObject && perhaps_iPlayerDeathAnimationGroup1A38B5 != 0 && iPlayerFlag1A38B1 != 0)
    {
        pvObject->iAnimationGroup = (short)perhaps_iPlayerDeathAnimationGroup1A38B5;
        if (pvObject->pvAiAnimation->iCurrentAnimation == perhaps_iPlayerDeathAnimationGroup1A38B5)
        {
            pvObject->pvAiAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
            pvObject->pvAiAnimation->bAnimationRanOut = 0;
            pvObject->pvAiAnimation->bCommandCounter = 32;
        }
        else
        {
            SetAiAnimation(pvObject, perhaps_iPlayerDeathAnimationGroup1A38B5, 0);
        }

        return;
    }

    if (IsDead(pvObject) != 0)
    {
        if (pvObject->pvCombat != NULL)
        {
            SetObjectAnimationGroup(pvObject, GetDialogMapFlag(pvObject));
        }
        else if (AiAnimationGroupIsLoaded(pvObject, ANIM_DEATH_FIGHT_STAB_END) != 0)
        {
            SetObjectAnimationGroup(pvObject, ANIM_DEATH_FIGHT_STAB_END);
        }
        else
        {
            SetObjectAnimationGroup(pvObject, ANIM_DEATH_FIGHT_HARD_END);
        }
    }
    else if (pvObject == pvPlayerObject && IsInDeepWater(pvObject) != 0)
    {
        SetObjectAnimationGroup(pvObject, ANIM_SWIM_IDLE);
        HandOverWeapon(pvObject);
    }
    else if (pvObject->pvGateRecord != NULL)
    {
        pvObject->iAnimationGroup = ANIM_ROPE_PANIC;
    }
    else if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        pvObject->iAnimationGroup = ANIM_IDLE_LEDGE;
    }
    else if (IsSheathingSword(pvObject) != 0)
    {
        pvObject->iAnimationGroup = pvObject->pvFamily->Flags.bFlag2C;
    }
    else if (IsDrawingSword(pvObject) != 0)
    {
        pvObject->iAnimationGroup = ANIM_FIGHT_PANIC;
    }
    else if (IsHoldingWeapon(pvObject) != 0)
    {
        pvObject->iAnimationGroup = ANIM_FIGHT_PANIC;
    }
    else if (pvObject->bTorchBurn != 0)
    {
        pvObject->iAnimationGroup = ANIM_IDLE_TORCH;
    }
    else
    {
        pvObject->iAnimationGroup = pvObject->pvFamily->Flags.bFlag2C;
    }

    if (pvObject->pvAiAnimation != NULL
        && bShellOpen1A6448 == 0
        && pvObject->iAnimationGroup != iAnimationGroupBefore)
    {
        if (pvObject->pvAiAnimation->iCurrentAnimation == iAnimationGroupBefore
            && pvObject->pvAiAnimation->bAnimationRanOut == 0)
        {
            SetAiAnimation(pvObject, pvObject->iAnimationGroup, 0);
        }
        if (pvObject->pvAiAnimation->iNextAnimation == iAnimationGroupBefore)
        {
            PlayAnimation(pvObject, pvObject->iAnimationGroup, 0);
        }
    }
}

// Address: 0x0003B7C6
void SetObjectAnimationGroup(ObjectRecord *pvObject, int iAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->iAnimationGroup = (short)iAnimationGroup;
}

// Address: 0x0003B81A
IntPoint *GetObjectBoundingBoxCenter(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    recBoundingBoxCenterScratch1DE285.iX = (pvObject->recPosition.iX - (pvObject->recSize.recMax.iX << 8) + (pvObject->recSize.recMin.iX << 8)) / 2;
    recBoundingBoxCenterScratch1DE285.iY = (pvObject->recPosition.iY - (pvObject->recSize.recMax.iY << 8) + (pvObject->recSize.recMin.iY << 8)) / 2;
    recBoundingBoxCenterScratch1DE285.iZ = (pvObject->recPosition.iZ - (pvObject->recSize.recMax.iZ << 8) + (pvObject->recSize.recMin.iZ << 8)) / 2;

    return &recBoundingBoxCenterScratch1DE285;
}

// Address: 0x000367DF
// Address: 0x000367DF
struct SphereRecord *FillSphereBlockFromObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    struct SphereRecord *pvSphere = pvObject->pvSphere;

    if (pvObject == NULL || pvSphere == NULL)
    {
        return NULL;
    }

    pvSphere->recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
    pvSphere->recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
    pvSphere->recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);

    pvSphere->recAngle.iX = (2048 - pvObject->recAngle.iX) & 0x7FF;
    pvSphere->recAngle.iY = (2048 - pvObject->recAngle.iY) & 0x7FF;
    pvSphere->recAngle.iZ = (2048 - pvObject->recAngle.iZ) & 0x7FF;

    return pvSphere;
}

// Address: 0x00036AE7
// Address: 0x00036AE7
struct SphereRecord *PrepareVCollide(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    VcollideEntry *pvEntry = pvObject->pvVcollideEntries;
    IntPoint recVertex;
    IntPoint *precVertex;
    int iEntryIndex;

    Log("GENERAL.LOG", "PrepareVCollide( 0x%p ) Entry", pvObject);

    if (pvObject->pvAiAnimation != NULL && pvObject->wCharacterAnimationHandle == -1)
    {
        Log("GENERAL.LOG", "PrepareVCollide( 0x%p ) Exit, no current handle", pvObject);
        PopLogMode();
        return NULL;
    }

    for (iEntryIndex = 0; iEntryIndex < pvObject->iVSphereCount; ++iEntryIndex)
    {
        if (pvObject->pvAiAnimation != NULL)
        {
            precVertex = GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame, pvEntry->wVertexIndex);
            recVertex = *precVertex;
        }
        else
        {
#if defined(PORTED)
            int bPortedVertexIndexValid = pvObject->wCharacterAnimationHandle >= 1
                && pvObject->wCharacterAnimationHandle <= rec3DManagerSettings1A3FA7.iMaxObjects;

            if (bPortedVertexIndexValid != 0)
            {
                recVertex = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame, pvEntry->wVertexIndex);
            }
            else
            {
                recVertex.iX = 0;
                recVertex.iY = 0;
                recVertex.iZ = 0;
            }
#else
            precVertex = (IntPoint *)pvObject->pv3DArtFrame->pvVertexList;
            recVertex = precVertex[pvEntry->wVertexIndex];
#endif
        }

        Log("GENERAL.LOG", "PrepareVCollide( 0x%p ) Vertex (%d,%d,%d) offset(%d,%d,%d)", pvObject,
            recVertex.iX, recVertex.iY, recVertex.iZ, pvEntry->recSphereOffset.bX, pvEntry->recSphereOffset.bY, pvEntry->recSphereOffset.bZ);

        pvObject->pvVSphere->rgSphere[iEntryIndex].recCentre.fltX = (float)(pvEntry->recSphereOffset.bX + recVertex.iX / 256);
        pvObject->pvVSphere->rgSphere[iEntryIndex].recCentre.fltY = (float)(pvEntry->recSphereOffset.bY + recVertex.iY / 256);
        pvObject->pvVSphere->rgSphere[iEntryIndex].recCentre.fltZ = (float)(pvEntry->recSphereOffset.bZ + recVertex.iZ / 256);
        pvObject->pvVSphere->rgSphere[iEntryIndex].fSize = (float)pvEntry->iSize;

        Log("GENERAL.LOG", "PrepareVCollide( 0x%p ) Sphere %d at (%d,%d,%d), radius %d", pvObject, iEntryIndex,
            pvObject->pvVSphere->rgSphere[iEntryIndex].recCentre.fltX,
            pvObject->pvVSphere->rgSphere[iEntryIndex].recCentre.fltY,
            pvObject->pvVSphere->rgSphere[iEntryIndex].recCentre.fltZ,
            pvObject->pvVSphere->rgSphere[iEntryIndex].fSize);

        ++pvEntry;
    }

    pvObject->pvVSphere->recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
    pvObject->pvVSphere->recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
    pvObject->pvVSphere->recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
    pvObject->pvVSphere->recAngle.iX = (2048 - pvObject->recAngle.iX) & 0x7FF;
    pvObject->pvVSphere->recAngle.iY = (2048 - pvObject->recAngle.iY) & 0x7FF;
    pvObject->pvVSphere->recAngle.iZ = (2048 - pvObject->recAngle.iZ) & 0x7FF;

    Log("GENERAL.LOG", "PrepareVCollide( 0x%p ) Exit, vsphere object build", pvObject);

    return pvObject->pvVSphere;
}

// Address: 0x00036E58
// Address: 0x00036E58
int MeasureObjectPairCollision(ObjectRecord *pvObject, ObjectRecord *pvSecondObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereEntry rgFirstSpheres[SPHERE_MEASURE_MAX];
    SphereEntry rgSecondSpheres[SPHERE_MEASURE_MAX];
    SphereRecord recFirstBlock;
    SphereRecord recSecondBlock;
    SphereRecord *pvFirstBlock;
    SphereRecord *pvSecondBlock;
    int iFirstCount;
    int iSecondCount;
    IntPoint recFirstCenter;
    IntPoint recSecondCenter;
    int iIndex;
    int jIndex;
    int iRadiusSum;
    IntPoint recDifference;

    if (pvObject == pvSecondObject)
    {
        return 0;
    }

    memset(rgFirstSpheres, 0, sizeof(rgFirstSpheres));
    memset(rgSecondSpheres, 0, sizeof(rgSecondSpheres));

    if (pvObject->b3DArtObject != 0)
    {
        memset(&recFirstBlock, 0, sizeof(recFirstBlock));
        recFirstBlock.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
        recFirstBlock.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
        recFirstBlock.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
        recFirstBlock.iNumberOfSpheres = 1;
        recFirstBlock.rgSphere[0].fSize = pvObject->pv3DArtFrame->fRadius;
        pvFirstBlock = &recFirstBlock;
    }
    else if (pvObject->pvVcollideEntries != NULL)
    {
        pvFirstBlock = PrepareVCollide(pvObject);
    }
    else
    {
        pvFirstBlock = FillSphereBlockFromObject(pvObject);
    }

    if (pvSecondObject->b3DArtObject != 0)
    {
        memset(&recSecondBlock, 0, sizeof(recSecondBlock));
        recSecondBlock.recPosition.fltX = (float)(pvSecondObject->recPosition.iX >> 8);
        recSecondBlock.recPosition.fltY = (float)(pvSecondObject->recPosition.iY >> 8);
        recSecondBlock.recPosition.fltZ = (float)(pvSecondObject->recPosition.iZ >> 8);
        recSecondBlock.iNumberOfSpheres = 1;
        recSecondBlock.rgSphere[0].fSize = pvSecondObject->pv3DArtFrame->fRadius;
        pvSecondBlock = &recSecondBlock;
    }
    else if (pvSecondObject->pvVcollideEntries != NULL)
    {
        pvSecondBlock = PrepareVCollide(pvSecondObject);
    }
    else
    {
        pvSecondBlock = FillSphereBlockFromObject(pvSecondObject);
    }

    if (pvFirstBlock == NULL || pvSecondBlock == NULL)
    {
        return 0;
    }

    recFirstCenter.iX = (int)pvFirstBlock->recPosition.fltX;
    recFirstCenter.iY = (int)pvFirstBlock->recPosition.fltY;
    recFirstCenter.iZ = (int)pvFirstBlock->recPosition.fltZ;
    recSecondCenter.iX = (int)pvSecondBlock->recPosition.fltX;
    recSecondCenter.iY = (int)pvSecondBlock->recPosition.fltY;
    recSecondCenter.iZ = (int)pvSecondBlock->recPosition.fltZ;

    if (pvFirstBlock->iNumberOfSpheres > SPHERE_MEASURE_MAX)
    {
        iFirstCount = SPHERE_MEASURE_MAX;
    }
    else
    {
        iFirstCount = pvFirstBlock->iNumberOfSpheres;
    }

    if (pvSecondBlock->iNumberOfSpheres > SPHERE_MEASURE_MAX)
    {
        iSecondCount = SPHERE_MEASURE_MAX;
    }
    else
    {
        iSecondCount = pvSecondBlock->iNumberOfSpheres;
    }

    for (iIndex = 0; iIndex < iFirstCount; ++iIndex)
    {
        rgFirstSpheres[iIndex] = pvFirstBlock->rgSphere[iIndex];
        RotateFloatVectorByMatrix(&rgFirstSpheres[iIndex].recCentre.fltX, &rgFirstSpheres[iIndex].recCentre.fltY,
                                  &rgFirstSpheres[iIndex].recCentre.fltZ, pvObject->recAnimation.rgfltMatrix2C);
        rgFirstSpheres[iIndex].recCentre.fltX = (float)recFirstCenter.iX + rgFirstSpheres[iIndex].recCentre.fltX;
        rgFirstSpheres[iIndex].recCentre.fltY = (float)recFirstCenter.iY + rgFirstSpheres[iIndex].recCentre.fltY;
        rgFirstSpheres[iIndex].recCentre.fltZ = (float)recFirstCenter.iZ + rgFirstSpheres[iIndex].recCentre.fltZ;
    }

    for (iIndex = 0; iIndex < iSecondCount; ++iIndex)
    {
        rgSecondSpheres[iIndex] = pvSecondBlock->rgSphere[iIndex];
        RotateFloatVectorByMatrix(&rgSecondSpheres[iIndex].recCentre.fltX, &rgSecondSpheres[iIndex].recCentre.fltY,
                                  &rgSecondSpheres[iIndex].recCentre.fltZ, pvSecondObject->recAnimation.rgfltMatrix2C);
        rgSecondSpheres[iIndex].recCentre.fltX = (float)recSecondCenter.iX + rgSecondSpheres[iIndex].recCentre.fltX;
        rgSecondSpheres[iIndex].recCentre.fltY = (float)recSecondCenter.iY + rgSecondSpheres[iIndex].recCentre.fltY;
        rgSecondSpheres[iIndex].recCentre.fltZ = (float)recSecondCenter.iZ + rgSecondSpheres[iIndex].recCentre.fltZ;
    }

    for (iIndex = 0; iIndex < iFirstCount; ++iIndex)
    {
        for (jIndex = 0; jIndex < iSecondCount; ++jIndex)
        {
            iRadiusSum = (int)(rgFirstSpheres[iIndex].fSize + rgSecondSpheres[jIndex].fSize);
            recDifference.iZ = (int)(rgFirstSpheres[iIndex].recCentre.fltZ - rgSecondSpheres[jIndex].recCentre.fltZ);
            recDifference.iY = (int)(rgFirstSpheres[iIndex].recCentre.fltY - rgSecondSpheres[jIndex].recCentre.fltY);
            recDifference.iX = (int)(rgFirstSpheres[iIndex].recCentre.fltX - rgSecondSpheres[jIndex].recCentre.fltX);

            if (Distance(recDifference.iX, recDifference.iY, recDifference.iZ) < iRadiusSum)
            {
                recDifference.iZ = (int)(rgFirstSpheres[iIndex].recCentre.fltZ - rgSecondSpheres[jIndex].recCentre.fltZ);
                recDifference.iX = (int)(rgFirstSpheres[iIndex].recCentre.fltX - rgSecondSpheres[jIndex].recCentre.fltX);
                return iRadiusSum - Distance(recDifference.iX, 0, recDifference.iZ);
            }
        }
    }

    return 0;
}

// Address: 0x000373A8
// Address: 0x000373A8
int MeasureAnimationCollision(ObjectRecord *pvObject, AnimationRecord *pvAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereEntry rgFirstSpheres[SPHERE_MEASURE_MAX];
    SphereEntry rgSecondSpheres[SPHERE_MEASURE_MAX];
    SphereRecord recFirstBlock;
    SphereRecord recSecondBlock;
    SphereRecord *pvFirstBlock;
    SphereRecord *pvSecondBlock;
    int iFirstCount;
    int iSecondCount;
    IntPoint recFirstCenter;
    IntPoint recSecondCenter;
    int iIndex;
    int jIndex;
    int iRadiusSum;
    IntPoint recDifference;

    if (&pvObject->recAnimation == pvAnimation)
    {
        return 0;
    }

    memset(rgFirstSpheres, 0, sizeof(rgFirstSpheres));
    memset(rgSecondSpheres, 0, sizeof(rgSecondSpheres));

    if (pvObject->b3DArtObject != 0)
    {
        memset(&recFirstBlock, 0, sizeof(recFirstBlock));
        recFirstBlock.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
        recFirstBlock.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
        recFirstBlock.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
        recFirstBlock.iNumberOfSpheres = 1;
        recFirstBlock.rgSphere[0].fSize = pvObject->pv3DArtFrame->fRadius;
        pvFirstBlock = &recFirstBlock;
    }
    else
    {
        pvFirstBlock = GetCollideSphereOfObject(pvObject);
    }

    memset(&recSecondBlock, 0, sizeof(recSecondBlock));
    recSecondBlock.recPosition = pvAnimation->recPosition;
    recSecondBlock.iNumberOfSpheres = 1;
    recSecondBlock.rgSphere[0].fSize = pvAnimation->pvSubBlock->fRadius;
    pvSecondBlock = &recSecondBlock;

    if (pvFirstBlock == NULL || pvSecondBlock == NULL)
    {
        return 0;
    }

    recFirstCenter.iX = (int)pvFirstBlock->recPosition.fltX;
    recFirstCenter.iY = (int)pvFirstBlock->recPosition.fltY;
    recFirstCenter.iZ = (int)pvFirstBlock->recPosition.fltZ;
    recSecondCenter.iX = (int)pvSecondBlock->recPosition.fltX;
    recSecondCenter.iY = (int)pvSecondBlock->recPosition.fltY;
    recSecondCenter.iZ = (int)pvSecondBlock->recPosition.fltZ;

    if (pvFirstBlock->iNumberOfSpheres > SPHERE_MEASURE_MAX)
    {
        iFirstCount = SPHERE_MEASURE_MAX;
    }
    else
    {
        iFirstCount = pvFirstBlock->iNumberOfSpheres;
    }

    iSecondCount = 1;

    for (iIndex = 0; iIndex < iFirstCount; ++iIndex)
    {
        rgFirstSpheres[iIndex] = pvFirstBlock->rgSphere[iIndex];
        RotateFloatVectorByMatrix(&rgFirstSpheres[iIndex].recCentre.fltX, &rgFirstSpheres[iIndex].recCentre.fltY,
                                  &rgFirstSpheres[iIndex].recCentre.fltZ, pvObject->recAnimation.rgfltMatrix2C);
        rgFirstSpheres[iIndex].recCentre.fltX = (float)recFirstCenter.iX + rgFirstSpheres[iIndex].recCentre.fltX;
        rgFirstSpheres[iIndex].recCentre.fltY = (float)recFirstCenter.iY + rgFirstSpheres[iIndex].recCentre.fltY;
        rgFirstSpheres[iIndex].recCentre.fltZ = (float)recFirstCenter.iZ + rgFirstSpheres[iIndex].recCentre.fltZ;
    }

    rgSecondSpheres[0] = pvSecondBlock->rgSphere[0];
    rgSecondSpheres[0].recCentre.fltX = (float)recSecondCenter.iX;
    rgSecondSpheres[0].recCentre.fltY = (float)recSecondCenter.iY;
    rgSecondSpheres[0].recCentre.fltZ = (float)recSecondCenter.iZ;

    for (iIndex = 0; iIndex < iFirstCount; ++iIndex)
    {
        for (jIndex = 0; jIndex < iSecondCount; ++jIndex)
        {
            iRadiusSum = (int)rgSecondSpheres[jIndex].fSize + (int)rgFirstSpheres[iIndex].fSize;
            recDifference.iZ = (int)(rgFirstSpheres[iIndex].recCentre.fltZ - rgSecondSpheres[jIndex].recCentre.fltZ);
            recDifference.iY = (int)(rgFirstSpheres[iIndex].recCentre.fltY - rgSecondSpheres[jIndex].recCentre.fltY);
            recDifference.iX = (int)(rgFirstSpheres[iIndex].recCentre.fltX - rgSecondSpheres[jIndex].recCentre.fltX);

            if (Distance(recDifference.iX, recDifference.iY, recDifference.iZ) < iRadiusSum)
            {
                recDifference.iZ = (int)(rgFirstSpheres[iIndex].recCentre.fltZ - rgSecondSpheres[jIndex].recCentre.fltZ);
                recDifference.iX = (int)(rgFirstSpheres[iIndex].recCentre.fltX - rgSecondSpheres[jIndex].recCentre.fltX);
                return iRadiusSum - Distance(recDifference.iX, 0, recDifference.iZ);
            }
        }
    }

    return 0;
}

// Address: 0x00037A0A
void RunPreCollideMeasures(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int bMeasured;
    int iSelfWeight;
    int iSecondWeight;
    int iMeasure;
    int iTotalWeight;
    int iWeightScale;
    int iDistance;
    int iSecondDistance;
    int iAngle;
    IntPointXZ recDelta;
    int iBounceHeight;
    int iListIndex;
    ObjectRecord *pvSecondObject;

    bMeasured = 0;

    if (IsSlave(pvObject) == 0)
    {
        if (pvObject == pvPlayerObject
            && (iPerhapsPlayerLineupResult1A38C5 != 0 || perhaps_wPlayerLoadFlag1A391E != 0))
        {
            iSelfWeight = 0;
        }
        else
        {
            iSelfWeight = 256 - (pvObject->pvFamily->Flags.bFlag06 & 0xFF);
            if (iSelfWeight == 256)
            {
                iSelfWeight = 0;
            }
        }

        for (iListIndex = 0;
             iListIndex < rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX];
             iListIndex++)
        {
            if (rgpvPreCollideSecondObject1DDA98[iListIndex] == NULL
                && rgpvPreCollideSecondAnimation1DDBD8[iListIndex] != NULL)
            {
                iMeasure = MeasureAnimationCollision(pvObject,
                                                                            rgpvPreCollideSecondAnimation1DDBD8[iListIndex]);
                if (iMeasure == 0)
                {
                    continue;
                }

                if (iSelfWeight == 0)
                {
                    if (pvObject != pvPlayerObject || iPerhapsPlayerLineupResult1A38C5 == 0)
                    {
                        pvObject->recPosition.iX = pvObject->iPositionX3;
                        pvObject->recPosition.iY = pvObject->iPositionY3;
                        pvObject->recPosition.iZ = pvObject->iPositionZ3;
                    }
                    continue;
                }

                if (iSelfWeight == 0)
                {
                    iTotalWeight = 256;
                }
                else
                {
                    iTotalWeight = iSelfWeight;
                }

                iWeightScale = 131072 / iTotalWeight;
                iDistance = (((iWeightScale * iSelfWeight) * iMeasure) >> 9) + 255;
                recDelta.iZ = (int)(rgpvPreCollideSecondAnimation1DDBD8[iListIndex]->recPosition.fltZ
                                - (float)(pvObject->recPosition.iZ >> 8));
                recDelta.iX = (int)(rgpvPreCollideSecondAnimation1DDBD8[iListIndex]->recPosition.fltX
                                - (float)(pvObject->recPosition.iX >> 8));
                iAngle = (1024 - AngleFromPositionDelta(recDelta.iX, recDelta.iZ)) & 0x7FF;
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
                pvObject->bMoveFlag1CE |= 0x04;
                pvObject->wUnknown1D2 = 0;
                bMeasured = 1;
                continue;
            }

            pvSecondObject = rgpvPreCollideSecondObject1DDA98[iListIndex];
            if (pvSecondObject == NULL || pvSecondObject == pvObject)
            {
                continue;
            }

            if (IsSlave(pvSecondObject) != 0)
            {
                continue;
            }

            iMeasure = MeasureObjectPairCollision(pvObject, pvSecondObject);
            if (iMeasure == 0)
            {
                continue;
            }

            if ((pvSecondObject->pvFamily->Flags.bFlag01 & 0x08) != 0)
            {
                pvSecondObject->bMoveFlag1CE |= 0x04;
            }

            if (iMeasure <= 2)
            {
                pvSecondObject->bMoveFlag1CE |= 0x04;
                pvSecondObject->wUnknown1D2 = pvObject->iId;
                pvObject->bMoveFlag1CE |= 0x04;
                pvObject->wUnknown1D2 = pvSecondObject->iId;
                return;
            }

            if (pvObject->bFallFlag == 0 && IsBouncing(pvObject) != 0
                && pvSecondObject == pvObject->pvUnknown0C)
            {
                continue;
            }

            if (pvObject->bFallFlag != 0 && pvSecondObject->pvFamily->Flags.bFlag62 != 0)
            {
                iBounceHeight = (pvObject->recSize.recMax.iY << 8) + pvObject->recPosition.iY;
                if (abs(pvObject->recPosition.iY - pvObject->iJumpTargetY1C2)
                    >= recGameFallSlideHurt1A4D2F.iFallBounceHeight && iBounceHeight > pvObject->recPosition.iY)
                {
                    BeginBounceAction(pvObject, pvSecondObject);
                    pvObject->bMoveFlag1CE |= 0x80;
                    return;
                }
            }

            if (pvSecondObject == pvPlayerObject
                && (iPerhapsPlayerLineupResult1A38C5 != 0 || perhaps_wPlayerLoadFlag1A391E != 0))
            {
                iSecondWeight = 0;
            }
            else
            {
                iSecondWeight = 256 - (pvSecondObject->pvFamily->Flags.bFlag06 & 0xFF);
                if (iSecondWeight == 256)
                {
                    iSecondWeight = 0;
                }
            }

            if (iSecondWeight == 0 && iSelfWeight == 0)
            {
                if (pvObject != pvPlayerObject || iPerhapsPlayerLineupResult1A38C5 == 0)
                {
                    pvObject->recPosition.iX = pvObject->iPositionX3;
                    pvObject->recPosition.iY = pvObject->iPositionY3;
                    pvObject->recPosition.iZ = pvObject->iPositionZ3;
                }
                continue;
            }

            if (iSelfWeight == 0)
            {
                iTotalWeight = iSecondWeight + 256;
            }
            else if (iSecondWeight == 0)
            {
                iTotalWeight = iSelfWeight + 256;
            }
            else
            {
                iTotalWeight = iSelfWeight + iSecondWeight;
            }

            iWeightScale = 131072 / iTotalWeight;
            iDistance = (((iWeightScale * iSelfWeight) * iMeasure) >> 9) + 255;
            iSecondDistance = (((iWeightScale * iSecondWeight) * iMeasure) >> 9) + 255;
            iAngle = (1024 - AngleFromPositionDelta(pvSecondObject->recPosition.iX - pvObject->recPosition.iX,
                                                    pvSecondObject->recPosition.iZ - pvObject->recPosition.iZ))
                     & 0x7FF;

            if (iSelfWeight != 0)
            {
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
            }

            if (iSecondWeight != 0)
            {
                OffsetPositionByAngle(&pvSecondObject->recPosition.iX, &pvSecondObject->recPosition.iZ,
                                      (iAngle + 1024) & 0x7FF, iSecondDistance);
            }

            pvObject->bMoveFlag1CE |= 0x04;
            pvObject->wUnknown1D2 = pvSecondObject->iId;

            if (pvObject->pvFamily->Flags.bFlag6C != 0 && pvObject->bFallFlag != 0)
            {
                if (pvSecondObject == pvPlayerObject)
                {
                    perhaps_iPlayerDeathAnimationGroup1A38B5 = 74;
                }

                zapobject(pvSecondObject, -(pvObject->pvFamily->Flags.bFlag6C & 0xFF));
            }

            bMeasured = 1;
        }

        if (bMeasured != 0)
        {
            MeasureObjectLanding(pvObject);
        }
    }
}

// Address: 0x000399E7
void RestorePresetObjectState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSavedPosition;
    int bSavedKnockDown;
    int iFamilyAngleSpread;
    int iRandomAngleStep;

    if (pvObject->bUnknown107 == 0)
    {
        return;
    }
    if (StepForwardOntoWorld(pvObject) == 1)
    {
        return;
    }

    recSavedPosition = pvObject->recPosition;
    pvObject->recPosition = pvObject->recUnknown108;
    pvObject->pvFamily->Flags.bFlag06 = 0;
    bSavedKnockDown = pvObject->bFallFlag;
    pvObject->bFallFlag = 0;
    pvObject->bSlideFlag = 0;
    pvObject->bMoveState = (unsigned char)iSavedMoveState1DDF6C;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimationRecord1DDF98, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = (int16_t)iSavedUnknown24F1DDF70;
    pvObject->wCharacterAnimationHandle = (int16_t)iSavedUnknown2511DDF8C;
    pvObject->bUnknown1CF |= 1;

    if (pvObject == pvPlayerObject)
    {
        if (SurfaceUnder(pvObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight) == 0xF8000000)
        {
            pvObject->recPosition = recSavedPosition;
            pvObject->bUnknown107 = 0;
            pvObject->bFallFlag = (unsigned char)bSavedKnockDown;
        }
    }
    else
    {
        if (pvObject->bUnknown1D1 < 0x10)
        {
            pvObject->recPosition = pvObject->recUnknown108;
        }

        iFamilyAngleSpread = pvObject->pvFamily->Flags.bTurnSpeed;
        iRandomAngleStep = GetLimitedRandomNumber(iFamilyAngleSpread << 2) - (iFamilyAngleSpread << 1);
        pvObject->recAngle.iY = (iRandomAngleStep + pvObject->recAngle.iY) & 0x7FF;

        if (pvObject->bUnknown1D1 > 0x10)
        {
            PushCharacterOffWalkableSlopes(pvObject);
        }

        iUnknown1A3771 = 1;
    }
}

// Address: 0x00039B93
void RestoreInWaterObjectState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == pvPlayerObject)
    {
        return;
    }
    if (pvObject->bFallFlag != 0)
    {
        return;
    }
    if (pvObject->bJumpState != 0)
    {
        return;
    }
    if (IsInWater(pvObject) == 0)
    {
        return;
    }

    pvObject->recPosition = pvObject->recUnknown114;
    pvObject->pvFamily->Flags.bFlag06 = 0;
    pvObject->bMoveState = (unsigned char)iSavedMoveState1DDF6C;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimationRecord1DDF98, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = (int16_t)iSavedUnknown24F1DDF70;
    pvObject->wCharacterAnimationHandle = (int16_t)iSavedUnknown2511DDF8C;
    pvObject->bUnknown1CF |= 1;
    iUnknown1A3771 = 1;
}

// Address: 0x00039D05
void RunObjectScriptPass(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char strScriptFilterName[128];
    char *strScriptName;
    void *pvSavedScriptStack;

    pvSavedScriptStack = pvTaskScriptStack1A2107;

    if (iUnknown1A376D != 0)
    {
        if (pvObject->pvScript != NULL)
        {
            strScriptName = GetScriptName(pvObject->pvScript);
            if (strScriptName != NULL)
            {
                if (*strScriptName != '\0')
                {
                    if (FindStringInFileBlocks("SCRIPT.LOG", strScriptName,
                                                                 (int)strlen(strScriptName)) == 0)
                    {
                        PushLogMode(1);
                        Log("SCRIPT.LOG", "Object 0x%p, using script %s", pvObject,
                            GetScriptName(pvObject->pvScript));
                        PopLogMode();
                    }
                }
            }
        }
    }

    if (*strRtxScriptNameFilter1A5B86 != '\0')
    {
        strScriptName = GetScriptName(pvObject->pvScript);
        if (strScriptName != NULL && *strScriptName != '\0')
        {
            strcpy(strScriptFilterName, GetUppercaseFileName(strScriptName));
            if (stricmp(strScriptFilterName, strRtxScriptNameFilter1A5B86) == 0)
            {
                return;
            }
        }
    }

    if (IsObjectScriptInRtxScriptBlockList(pvObject) != 0)
    {
        return;
    }

    iUnknown1DDF94 = 0;

    if (pvObject != pvPlayerObject && pvObject != pvCameraObject1A3839 && dwCheatDrno1F29D0 != 0)
    {
        return;
    }

    if (pvObject->pvRuntimeLocalList != NULL)
    {
        pvTaskScriptStack1A2107 = pvObject->pvRuntimeLocalList;
    }

    if (recSystemTaskAnimation1F29BC.iTaskSystem == 1)
    {
        if (HasFreeScriptStringBlock(pvObject) == 0)
        {
            if (pvObject->pvAiHookBlock != NULL && (pvObject->bObjectFlags & 2) == 0)
            {
                RunScriptFunction(pvObject, (unsigned char *)pvObject->pvAiHookBlock);
            }
            if (bShellOpen1A6448 == 0 && pvObject->pvCombat != NULL)
            {
                RunObjectCombat(pvObject);
            }
        }

        if ((pvObject->bObjectFlags & 1) == 0)
        {
            if ((pvObject->bObjectFlags & 4) != 0)
            {
                RunFlaggedObjectScript(pvObject);
            }
            else
            {
                RunObjectScript(pvObject);
            }
        }
    }
    else if (pvObject->pvAiHookBlock != NULL && (pvObject->bObjectFlags & 2) == 0)
    {
        RunScriptFunction(pvObject, (unsigned char *)pvObject->pvAiHookBlock);
    }

    if (pvObject->iMoveFlags1CD != 0)
    {
        if (pvObject->bUnknown1D1 < 0xC8)
        {
            pvObject->bUnknown1D1 += (unsigned char)recFrameRateState1A461C.iFrameStep;
        }
    }
    else
    {
        pvObject->bUnknown1D1 = 0;
    }

    pvObject->iMoveFlags1CD = 0;
    pvObject->wUnknown1D2 = 0;
    pvTaskScriptStack1A2107 = pvSavedScriptStack;
}

// Address: 0x00039F75
void RestoreObjectPositionAndAngle(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsSlave(pvObject) != 0)
    {
        return;
    }

    if (pvObject->pvFamily->Flags.bFlag28 != 0)
    {
        pvObject->recPosition.iX = pvObject->iPositionX3;
    }
    if (pvObject->pvFamily->Flags.bFlag29 != 0)
    {
        pvObject->recPosition.iY = pvObject->iPositionY3;
    }
    if (pvObject->pvFamily->Flags.bFlag2A != 0)
    {
        pvObject->recPosition.iZ = pvObject->iPositionZ3;
    }
    if (pvObject->pvFamily->Flags.bFlag26 != 0)
    {
        pvObject->recAngle.iX = pvObject->recAppliedAngle.iX;
    }
    if (pvObject->pvFamily->Flags.bFlag25 != 0)
    {
        pvObject->recAngle.iY = pvObject->recAppliedAngle.iY;
    }
    if (pvObject->pvFamily->Flags.bFlag27 != 0)
    {
        pvObject->recAngle.iZ = pvObject->recAppliedAngle.iZ;
    }
}

// Address: 0x0003B0C3
void MoveObjectWithAttachedObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];
    int *piMapPositionBlock;
    int *piMapTargetPositionBlock;
    ObjectRecord *pvAttachedObject;
    IntPoint recSourcePosition;
    IntPoint recTargetPosition;
    IntPoint recSourceAngle;
    IntPoint recAppliedAngle;
    IntPoint recSourceOffset;
    IntPoint recEdgeOffset;
    IntPoint recStepPosition;
    IntPoint recAngleDelta;

    if (IsOnEdge(pvObject) != 0)
    {
        pvAttachedObject = pvObject->pvUnknown0C;
    }
    else
    {
        pvAttachedObject = pvObject->pvCollideObject1D4;
    }

    if (pvAttachedObject == NULL || pvAttachedObject->pvFamily->Flags.bFlag18 == 0)
    {
        return;
    }

    if (IsSlave(pvAttachedObject) != 0)
    {
        if (iFamilyFrameCount1F64A4 < 3)
        {
            return;
        }

        recSourcePosition.iX = pvAttachedObject->iPositionX2;
        recSourcePosition.iY = pvAttachedObject->iPositionY2;
        recSourcePosition.iZ = pvAttachedObject->iPositionZ2;
        recTargetPosition = pvAttachedObject->recTargetPosition;
        recSourceAngle = pvAttachedObject->recAngle2;
        recAppliedAngle = pvAttachedObject->recAngle3;
    }
    else
    {
        piMapPositionBlock = GetMapPositionBlock(pvAttachedObject);
        recSourcePosition.iX = piMapPositionBlock[0];
        recSourcePosition.iY = piMapPositionBlock[1];
        recSourcePosition.iZ = piMapPositionBlock[2];

        piMapTargetPositionBlock = GetMapTargetPositionBlock(pvAttachedObject);
        recTargetPosition.iX = piMapTargetPositionBlock[0];
        recTargetPosition.iY = piMapTargetPositionBlock[1];
        recTargetPosition.iZ = piMapTargetPositionBlock[2];

        recSourceAngle = pvAttachedObject->recAngle;
        recAppliedAngle = pvAttachedObject->recAppliedAngle;
    }

    pvObject->recPosition.iX += recSourcePosition.iX - recTargetPosition.iX;
    pvObject->recPosition.iY += recSourcePosition.iY - recTargetPosition.iY;
    pvObject->recPosition.iZ += recSourcePosition.iZ - recTargetPosition.iZ;

    if (IsOnEdge(pvObject) != 0)
    {
        pvObject->recUnknown168.iX += recSourcePosition.iX - recTargetPosition.iX;
        pvObject->recUnknown168.iY += recSourcePosition.iY - recTargetPosition.iY;
        pvObject->recUnknown168.iZ += recSourcePosition.iZ - recTargetPosition.iZ;
    }

    recAngleDelta.iX = (recSourceAngle.iX - recAppliedAngle.iX) & 0x7FF;
    recAngleDelta.iY = (recSourceAngle.iY - recAppliedAngle.iY) & 0x7FF;
    recAngleDelta.iZ = (recSourceAngle.iZ - recAppliedAngle.iZ) & 0x7FF;

    pvObject->recAngle.iY = (pvObject->recAngle.iY + recAngleDelta.iY) & 0x7FF;

    if (IsOnEdge(pvObject) != 0)
    {
        pvObject->iAngle160 = (pvObject->iAngle160 + recAngleDelta.iY) & 0x7FF;
    }

    SetIdentityMatrix(rgfMatrix);
    RotateMatrixY(rgfMatrix, (-recAppliedAngle.iY) & 0x7FF);
    RotateMatrixX(rgfMatrix, (-recAppliedAngle.iX) & 0x7FF);
    RotateMatrixZ(rgfMatrix, (-recAppliedAngle.iZ) & 0x7FF);

    recSourceOffset.iX = pvObject->recPosition.iX - recSourcePosition.iX;
    recSourceOffset.iY = pvObject->recPosition.iY - recSourcePosition.iY;
    recSourceOffset.iZ = pvObject->recPosition.iZ - recSourcePosition.iZ;
    RotatePositionByMatrix(&recSourceOffset.iX, &recSourceOffset.iY, &recSourceOffset.iZ, rgfMatrix);

    if (IsOnEdge(pvObject) != 0)
    {
        recEdgeOffset.iX = pvObject->recUnknown168.iX - recSourcePosition.iX;
        recEdgeOffset.iY = pvObject->recUnknown168.iY - recSourcePosition.iY;
        recEdgeOffset.iZ = pvObject->recUnknown168.iZ - recSourcePosition.iZ;
        RotatePositionByMatrix(&recEdgeOffset.iX, &recEdgeOffset.iY, &recEdgeOffset.iZ, rgfMatrix);
    }

    SetIdentityMatrix(rgfMatrix);
    RotateMatrixY(rgfMatrix, (-recSourceAngle.iY) & 0x7FF);
    RotateMatrixX(rgfMatrix, (-recSourceAngle.iX) & 0x7FF);
    RotateMatrixZ(rgfMatrix, (-recSourceAngle.iZ) & 0x7FF);

    RotateVectorByMatrix(&recSourceOffset.iX, &recSourceOffset.iY, &recSourceOffset.iZ, rgfMatrix);

    if (IsOnEdge(pvObject) != 0)
    {
        RotateVectorByMatrix(&recEdgeOffset.iX, &recEdgeOffset.iY, &recEdgeOffset.iZ, rgfMatrix);
    }

    if (pvObject == pvPlayerObject && IsOnEdge(pvObject) == 0
        && (pvObject->pvFamily->Flags.bFlag01 & 1) != 0)
    {
#if defined(PORTED)
        BuildPreCollide(&pvObject->recPosition,
                        (int)(PortedArtFrameRadius(pvObject) * 2.0f),
                        pvObject->pvAnimationBlock);
#else
        if (pvObject->pv3DArtFrame != NULL)
        {
            BuildPreCollide(&pvObject->recPosition,
                            (int)(pvObject->pv3DArtFrame->fRadius * 2.0f),
                            pvObject->pvAnimationBlock);
        }
        else
        {
            BuildPreCollide(&pvObject->recPosition, 200, pvObject->pvAnimationBlock);
        }
#endif

        recStepPosition.iX = recSourceOffset.iX + recSourcePosition.iX;
        recStepPosition.iY = recSourceOffset.iY + recSourcePosition.iY;
        recStepPosition.iZ = recSourceOffset.iZ + recSourcePosition.iZ;

        if (StepSphereIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ) == 0)
        {
            return;
        }

        if (IsSegmentClear(&pvObject->iPositionX3, &recStepPosition.iX) == 0)
        {
            return;
        }
    }

    pvObject->recPosition.iX = recSourceOffset.iX + recSourcePosition.iX;
    pvObject->recPosition.iY = recSourceOffset.iY + recSourcePosition.iY;
    pvObject->recPosition.iZ = recSourceOffset.iZ + recSourcePosition.iZ;

    if (IsOnEdge(pvObject) != 0)
    {
        pvObject->recUnknown168.iX = recEdgeOffset.iX + recSourcePosition.iX;
        pvObject->recUnknown168.iY = recEdgeOffset.iY + recSourcePosition.iY;
        pvObject->recUnknown168.iZ = recEdgeOffset.iZ + recSourcePosition.iZ;
    }

    AddObjectToMapRemapQueue(pvObject);
}

// Address: 0x00037F8A
int IsObjectAboveWorldScape(struct ObjectRecord *pvObject, int iMargin)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPointXZ recPosition;
    int iScapeHeight;
    int iMarginAbs;

    if (bWorldSystemOpen1A3671 == 0)
    {
        return FALSE;
    }

    recPosition.fltZ = (float)(pvObject->recPosition.iZ / 256);
    recPosition.fltX = (float)(pvObject->recPosition.iX / 256);
    iScapeHeight = (int)(ScapeHeightAtPoint(recPosition.fltX, recPosition.fltZ) * 256.0f);

    if (iMargin < 0)
    {
        iMarginAbs = -iMargin;
    }
    else
    {
        iMarginAbs = iMargin;
    }

    if (iMarginAbs + pvObject->recPosition.iY > iScapeHeight)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x00080D5E
int DistanceBetweenObjects(struct ObjectRecord *pvObjectA, struct ObjectRecord *pvObjectB)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObjectA != NULL && pvObjectB != NULL)
    {
        return Distance(pvObjectA->recPosition.iX - pvObjectB->recPosition.iX,
            pvObjectA->recPosition.iY - pvObjectB->recPosition.iY,
            pvObjectA->recPosition.iZ - pvObjectB->recPosition.iZ);
    }

    return 0;
}
