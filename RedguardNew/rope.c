
#include "redguard.h"
#include "rope.h"

#include "memory.h"

#include "object.h"

#include "3dlib.h"

#include "log.h"
#include "mprintf.h"

#include "collide.h"

#include "speed.h"

#include "tables.h"

#include "physics.h"

#include "animate.h"

#include "map.h"

#include "vector.h"

#include "xngine.h"

#include "camera.h"

#include "player.h"
#include "control.h"

#include "andyvid.h"

#include <stdlib.h>

#include "task.h"

#include <string.h>

// Address: 0x001A41DF
int iGameRopeJumpAdd = 12800;

// Address: 0x001A41E3
int iGameRopeAttachAngle = 256;

// Address: 0x001A41D3
RopeRecord *pvRopeChain1A41D3;

// Address: 0x001A41D7
RopeRecord *pvMapRopeChain1A41D7;

// Address: 0x001A41CF
struct ResourceSubBlock *pvRopeLinkData1A41CF;

// Address: 0x001A41DB
int iRopeIdCounter1A41DB = 1;

// Address: 0x0017FE6C
static char rgstrRopeLogName[2][66] = { 0 };

// Address: 0x001A41E7
char *strRopeLogStatName1A41E7 = rgstrRopeLogName[0];

// Address: 0x001A41EB
char *strRopeLogLinkName1A41EB = rgstrRopeLogName[1];

// Address: 0x00055FAA
// Address: 0x00055FAA
void OpenRopeSystem(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseRopeSystem();

    pvRopeLinkData1A41CF = GetResourceSubBlockByName(strFileName);
}

// Address: 0x00055FD6
void CloseRopeSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRecord;
    RopeRecord *pvNext;

    pvRecord = pvRopeChain1A41D3;
    while (pvRecord != NULL)
    {
        pvNext = pvRecord->pNext;
        CloseRope(pvRecord);
        pvRecord = pvNext;
    }
    pvMapRopeChain1A41D7 = NULL;
    pvRopeChain1A41D3 = NULL;
    pvRopeLinkData1A41CF = NULL;
    iRopeIdCounter1A41DB = 1;
}

// Address: 0x0005603C
void CloseRope(RopeRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    GateRecord *pvLink;
    GateRecord *pvNextLink;

    if (pvRecord != NULL)
    {
        if (pvRopeChain1A41D3 == pvRecord)
        {
            pvRopeChain1A41D3 = pvRecord->pNext;
            if (pvRopeChain1A41D3 != NULL)
            {
                pvRopeChain1A41D3->pPrev = NULL;
            }
        }
        else if (pvRecord->pPrev != NULL)
        {
            pvRecord->pPrev->pNext = pvRecord->pNext;
        }
        if (pvRecord->pNext != NULL)
        {
            pvRecord->pNext->pPrev = pvRecord->pPrev;
        }

        pvLink = pvRecord->pvGateChainHead;
        while (pvLink != NULL)
        {
            pvNextLink = pvLink->pNext;
            if (pvLink->pvObject != NULL)
            {
                pvLink->pvObject->pvGateRecord = NULL;
            }
            FreeMemory(pvLink);
            pvLink = pvNextLink;
        }

        if (pvRecord->pvSegmentTable != NULL)
        {
            FreeMemory(pvRecord->pvSegmentTable);
        }
        if (pvRecord->pvAnimation != NULL)
        {
            FreeMemory(pvRecord->pvAnimation);
        }
        FreeMemory(pvRecord);
    }
}

// Address: 0x0005612C
// Address: 0x0005612C
void BuildMapRopeChainNearCamera()
{
    LOG_INCOMPLETE_FUNCTION()

    pvMapRopeChain1A41D7 = NULL;

    for (RopeRecord *pvRope = pvRopeChain1A41D3; pvRope != NULL; pvRope = pvRope->pNext)
    {
        int iDistance = abs(recCameraState1DE95C.recSceneState.recPosition.iX - pvRope->recPosition.iX)
            + abs(recCameraState1DE95C.recSceneState.recPosition.iY - pvRope->recPosition.iY)
            + abs(recCameraState1DE95C.recSceneState.recPosition.iZ - pvRope->recPosition.iZ);

        if (iDistance < ROPE_MAP_CHAIN_DISTANCE_LIMIT)
        {
            pvRope->pvMapChainNext = pvMapRopeChain1A41D7;
            pvMapRopeChain1A41D7 = pvRope;
        }
    }
}

// Address: 0x000561B6
// Address: 0x000561B6
RopeRecord *CreateRope(char *strRopeName, char *strLinkName, int *pvPosition, int iSegmentCount, int iRopeData, int iRopeLength, int iRopeFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    AnimationRecord *pvAnimation;
    struct ResourceSubBlock *pvFrame;
    int iRecordSize;
    int i;

    iRecordSize = (int)(sizeof(RopeRecord) + sizeof(AnimationRecord) * (size_t)(iSegmentCount - 1));

    if (iDebugEnableLogs != 0)
    {
        if (strRopeName != NULL)
        {
            strcpy(strRopeLogStatName1A41E7, FormattedString("\"%s\"", strRopeName));
        }
        else
        {
            strcpy(strRopeLogStatName1A41E7, "NULL");
        }
        if (strLinkName != NULL)
        {
            strcpy(strLinkName, FormattedString("\"%s\"", strLinkName));
        }
        else
        {
            strcpy(strRopeLogLinkName1A41EB, "NULL");
        }
        Log("GENERAL.LOG", "CreateRope( %s, %s, %p, %d, %d, %d, %d )", (const char *)strRopeLogStatName1A41E7,
            (const char *)strRopeLogLinkName1A41EB, pvPosition, iSegmentCount, iRopeData, iRopeLength, iRopeFlags);
    }

    if (iRopeIdCounter1A41DB >= 0x100)
    {
        SysExit(0xA4);
    }

    pvRope = (RopeRecord *)AllocateMemory((size_t)iRecordSize);
    memset(pvRope, 0, (size_t)iRecordSize);

    for (i = 0; i < iSegmentCount; i++)
    {
        InitAnimationRecord(&pvRope->rgSegment[i]);
    }

    pvRope->pNext = pvRopeChain1A41D3;
    pvRope->pPrev = NULL;
    if (pvRopeChain1A41D3 != NULL)
    {
        pvRopeChain1A41D3->pPrev = pvRope;
    }
    pvRopeChain1A41D3 = pvRope;

    if (strRopeName != NULL)
    {
        pvFrame = GetResourceSubBlockByName(strRopeName);
    }
    else
    {
        pvFrame = pvRopeLinkData1A41CF;
    }

    if (strLinkName != NULL)
    {
        pvAnimation = (AnimationRecord *)AllocateMemory(sizeof(AnimationRecord));
        pvRope->pvAnimation = pvAnimation;
        memset(pvAnimation, 0, sizeof(AnimationRecord));
        InitAnimationRecord(pvAnimation);
        pvAnimation->pvSubBlock = GetResourceSubBlockByName(strLinkName);
        pvRope->recFrameMax.iY = ScanObjectSize((struct FmanBuildRecord *)pvFrame)->recMax.iY;
        iRopeFlags |= 0x10;
    }
    else
    {
        pvRope->pvAnimation = NULL;
    }

    pvRope->recPosition.iX = pvPosition[0];
    pvRope->recPosition.iY = pvPosition[1];
    pvRope->recPosition.iZ = pvPosition[2];
    pvRope->iSegmentCount = iSegmentCount;
    pvRope->iRopeData = iRopeData;
    pvRope->pvSegmentTable = NULL;
    pvRope->pvGateChainHead = NULL;
    pvRope->iRopeBuildMarker = 1;
    pvRope->bRopeId = (unsigned char)iRopeIdCounter1A41DB++;
    pvRope->bRopeFlag = (unsigned char)iRopeFlags;
    if (iRopeLength > 0)
    {
        pvRope->iRopeSpeed = iRopeLength;
    }
    else
    {
        pvRope->iRopeSpeed = 199;
    }
    pvRope->iGatePhaseRate = pvRope->iRopeSpeed;
    if ((pvRope->bRopeFlag & 0x20) != 0)
    {
        pvRope->iRopeGateSpeed = iRopeData;
    }

    InitializeRopeSegments(pvRope, pvFrame);

    return pvRope;
}

// Address: 0x00056540
// Address: 0x00056540
void InitializeRopeSegments(RopeRecord *pvRope, struct ResourceSubBlock *pvFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    struct ObjectSizeRecord *pvSizeRecord;
    int i;

    if (pvRope != NULL)
    {
        for (i = 0; i < pvRope->iSegmentCount; i++)
        {
            pvRope->rgSegment[i].pvSubBlock = pvFrame;
        }
    }

    pvSizeRecord = ScanObjectSize((struct FmanBuildRecord *)pvFrame);
    pvRope->iRopeRadius = pvSizeRecord->recRadius.iY << 8;
    pvRope->recFrameMax.iX = pvSizeRecord->recMax.iX;

    BuildRopeSegmentTable(pvRope);
}

// Address: 0x0005644C
// Address: 0x0005644C
void BuildRopeSegmentTable(RopeRecord *pvRope)
{
    LOG_INCOMPLETE_FUNCTION()

    struct RopeSegmentEntryRecord *pvEntry;
    int iHeight;
    int iHalfRadius;
    int i;

    iHeight = pvRope->iRopeRadius >> 8;

    if (pvRope->pvSegmentTable != NULL)
    {
        FreeMemory(pvRope->pvSegmentTable);
    }
    pvRope->pvSegmentTable = NULL;

    if (pvRope->iSegmentCount == 0)
    {
        return;
    }

    iHalfRadius = pvRope->iRopeRadius >> 1;
    pvRope->pvSegmentTable = (struct RopeSegmentEntryRecord *)AllocateMemory(
        sizeof(RopeSegmentEntryRecord) * (size_t)pvRope->iSegmentCount);
    pvEntry = pvRope->pvSegmentTable;
    for (i = 0; i < pvRope->iSegmentCount; i++)
    {
        pvEntry->bState = 2;
        pvEntry->bUnknown02 = 0;
        pvEntry->bUnknown01 = pvEntry->bUnknown02;
        pvEntry->wSegmentZ = 0;
        pvEntry->wSegmentX = pvEntry->wSegmentZ;
        pvEntry->wSegmentHeight = (int16_t)(iHalfRadius >> 8);
        iHalfRadius += pvRope->iRopeRadius;
        pvEntry->wRopeRadius = (int16_t)iHeight;
        pvEntry++;
    }
}
// Address: 0x0005699A
void MeasureRopeSwingSpeed5699A()
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    GateRecord *pvGateRecord;
    int iRopeJumpDirection;

    pvGateRecord = pvPlayerObject->pvGateRecord;
    if (pvGateRecord == NULL)
    {
        return;
    }

    pvRope = FindRopeForGate(pvGateRecord);
    if ((pvRope->bRopeFlag & 8) != 0)
    {
        return;
    }

    if (recControlKeys1AF260.iLeft != 0 || recControlKeys1AF260.iRight != 0)
    {
        if (pvRope->iRopeGateSpeed == 0 && (recControlKeys1AF260.iLeft != 0 || recControlKeys1AF260.iRight != 0))
        {
            pvRope->iRopeGateSpeedBalance += 3;
            pvRope->iRopeGateSpeed = 2;

            if (abs(AngleDifference(pvPlayerObject->recAngle.iY, pvRope->iAngleY)) < 16)
            {
                if (recControlKeys1AF260.iLeft != 0)
                {
                    pvRope->iGatePhase = 0x40000;
                }
                else if (recControlKeys1AF260.iRight != 0)
                {
                    pvRope->iGatePhase = 0;
                }
            }
            else
            {
                if (recControlKeys1AF260.iRight != 0)
                {
                    pvRope->iGatePhase = 0x40000;
                }
                else if (recControlKeys1AF260.iLeft != 0)
                {
                    pvRope->iGatePhase = 0;
                }
            }
        }
        else
        {
            iRopeJumpDirection = pvRope->bRopeJumpDirection;

            if ((pvRope->bRopeFlag & 1) != 0)
            {
                if (abs(AngleDifference(pvPlayerObject->recAngle.iY, pvRope->iAngleY)) > 16)
                {
                    iRopeJumpDirection = (iRopeJumpDirection + 1) & 1;
                }
            }

            if (iRopeJumpDirection == 1)
            {
                if (recControlKeys1AF260.iLeft != 0)
                {
                    pvRope->iRopeGateSpeedBalance += 3;
                }
                else if (recControlKeys1AF260.iRight != 0 && pvRope->iRopeGateSpeed > 2)
                {
                    pvRope->iRopeGateSpeedBalance -= 3;
                }
            }
            else
            {
                if (recControlKeys1AF260.iRight != 0)
                {
                    pvRope->iRopeGateSpeedBalance += 3;
                }
                else if (recControlKeys1AF260.iLeft != 0 && pvRope->iRopeGateSpeed > 2)
                {
                    pvRope->iRopeGateSpeedBalance -= 3;
                }
            }
        }
    }
    else
    {
        pvRope->iRopeGateSpeedBalance = 0;
    }
}

// Address: 0x00056D5E
// Address: 0x00056D5E
void RopeSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    GateRecord *pvGate;
    int iFrameRateStep;

    for (pvRope = pvMapRopeChain1A41D7; pvRope != NULL; pvRope = pvRope->pvMapChainNext)
    {
        if (pvRope->iRopeBuildMarker == 1)
        {
            if (pvRope->bSwingTime != 0)
            {
                SwingRope(pvRope);
            }

            if ((pvRope->bRopeFlag & 0xC) != 0)
            {
                pvRope->iRopeGateSpeed = pvRope->iRopeData;
                pvRope->iGatePhase += (recFrameTimingState1EEBF4.iFrameStepPublished * (pvRope->iGatePhaseRate << 6)) >> 8;
                pvRope->iGateOffset = (pvRope->iRopeGateSpeed * rgaiSinTable[SIN_ANGLE_COUNT]) >> 9;
            }
            else
            {
                if (pvRope->iRopeGateSpeed < 0)
                {
                    pvRope->iRopeGateSpeed = 0;
                }
                else if (pvRope->iRopeGateSpeed > pvRope->iRopeData)
                {
                    pvRope->iRopeGateSpeed = pvRope->iRopeData;
                }

                if (pvRope->iRopeGateSpeed != 0)
                {
                    pvRope->iGatePhase += (recFrameTimingState1EEBF4.iFrameStepPublished * (pvRope->iGatePhaseRate << 6)) >> 8;
                    pvRope->iGateOffset = (pvRope->iRopeGateSpeed
                        * rgaiSinTable[(pvRope->iGatePhase >> 8) & 0x7FF]) >> 9;
                }
                else
                {
                    pvRope->iGateOffset = 0;
                }
            }
        }

        iFrameRateStep = recFrameRateState1A461C.iFrameStep;

        for (pvGate = pvRope->pvGateChainHead; pvGate != NULL; pvGate = pvGate->pNext)
        {
            if (pvGate->pvObject->pvAiAnimation->iCurrentAnimation == ANIM_ROPE_UP)
            {
                if (iFrameRateStep != 0)
                {
                    pvGate->iSegmentIndex--;

                    if (pvRope->iRopeGateSpeed == 0 && pvRope->iRopeGateSpeedBalance == 0)
                    {
                        pvRope->iGatePhase = 0;
                        pvRope->iRopeGateSpeed = 2;
                    }
                }
            }

            if (pvGate->pvObject->pvAiAnimation->iCurrentAnimation == ANIM_ROPE_DOWN)
            {
                if (iFrameRateStep != 0)
                {
                    if (FindRopeSegmentForLiftedPosition(pvRope, pvGate->pvObject, pvGate->iSegmentIndex + 1)
                        > pvGate->iSegmentIndex)
                    {
                        pvGate->iSegmentIndex++;

                        if (pvRope->iRopeGateSpeed == 0 && pvRope->iRopeGateSpeedBalance == 0)
                        {
                            pvRope->iGatePhase = 0;
                            pvRope->iRopeGateSpeed = 2;
                        }
                    }
                }
            }
        }
    }
}

// Address: 0x00058299
int RunRopePassBackward58299(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvGateRecord == NULL)
    {
        return 0;
    }

    if (FindRopeForGate(pvObject->pvGateRecord) == NULL)
    {
        return 0;
    }

    if (pvObject->pvGateRecord->iSegmentIndex - 1 <= 0)
    {
        return 0;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation == 82)
    {
        if (pvObject->pvAiAnimation->bAnimationRanOut == 0)
        {
            PlayAnimation(pvObject, 82, 0);
        }

        return pvObject->pvAiAnimation->bUnknownB != 0;
    }

    PlayAnimation(pvObject, 82, 0);
    return 1;
}

// Address: 0x00058363
int RunRopePassForward58363(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    GateRecord *pvGateRecord;
    int iAnimationGroupChanged;

    pvGateRecord = pvObject->pvGateRecord;
    if (pvGateRecord == NULL)
    {
        return 0;
    }

    pvRope = FindRopeForGate(pvGateRecord);
    if (pvRope == NULL)
    {
        return 0;
    }

    if (FindRopeSegmentForLiftedPosition(pvRope, pvObject, pvGateRecord->iSegmentIndex + 1) <= pvGateRecord->iSegmentIndex)
    {
        return 0;
    }

    iAnimationGroupChanged = 0;
    if (pvObject->pvAiAnimation->iCurrentAnimation != 83)
    {
        iAnimationGroupChanged = 1;
    }

    PlayAnimation(pvObject, 83, 0);

    if (iAnimationGroupChanged != 0)
    {
        return 1;
    }

    return pvObject->pvAiAnimation->bUnknownB != 0;
}

// Address: 0x00058751
// Address: 0x00058751
void SwingRope(RopeRecord *pvRope)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvAnimation = pvRope->pvAnimation;
    AnimationRecord *pvSegment;
    int iBlockedSegmentCount;
    int iSwingHeightStart;
    int iFrameHeightRaw;
    int iFrameHeight;
    IntPointXY recSegmentPosition;
    int iClearanceHeight;
    int iAngle;
    int iAngleStep;
    IntPoint recLinkVector;
    int i;

    iBlockedSegmentCount = 0;
    iSwingHeightStart = pvRope->iSwingHeight;

    if (pvRope->bSwingTime > 0)
    {
        int iSwingRampOffset = 70 * rgaiSwingRamp1A4BDA[pvRope->bSwingTime];

        pvRope->bSwingTime = (signed char)((unsigned char)pvRope->bSwingTime
            - (unsigned char)(iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4));
        pvRope->iSwingHeight = pvRope->iSwingBaseHeight - iSwingRampOffset;
    }
    else
    {
        pvRope->bSwingTime = -1;
        pvRope->iSwingHeight += (iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4 + 2) * 70 * rgaiSwingRamp1A4BDA[0];
    }

    iFrameHeightRaw = pvRope->iSwingHeight - iSwingHeightStart;
    iFrameHeight = iFrameHeightRaw >> 8;

    for (i = (int)pvRope->bSwingStartSegment; i < pvRope->iSegmentCount; i++)
    {
        pvSegment = &pvRope->rgSegment[i];

        recSegmentPosition.iX = (int)(pvSegment->recPosition.fltX * 256.0f);
        recSegmentPosition.iY = (int)(pvSegment->recPosition.fltY * 256.0f);

        iClearanceHeight = FindRopeClearanceForAnimation(pvRope, pvSegment, pvRope->recFrameMax.iX, iFrameHeight);

        if (iClearanceHeight == ROPE_CLEARANCE_NONE)
        {
            iBlockedSegmentCount++;
            pvSegment->recPosition.fltY = (float)((iFrameHeightRaw + recSegmentPosition.iY) >> 8);
        }
        else if (pvSegment->recAngle.iX != ROPE_SEGMENT_VERTICAL_ANGLE)
        {
            pvSegment->recAngle.iX = ROPE_SEGMENT_VERTICAL_ANGLE;
            pvSegment->recPosition.fltY = (float)(iClearanceHeight >> 8);
            SetIdentityMatrix(pvSegment->rgfltMatrix2C);
            RotateMatrixY(pvSegment->rgfltMatrix2C, pvSegment->recAngle.iY);
            RotateMatrixX(pvSegment->rgfltMatrix2C, pvSegment->recAngle.iX);
            RotateMatrixZ(pvSegment->rgfltMatrix2C, 0);
        }
    }

    if ((pvRope->bRopeFlag & 0x10) != 0 && pvAnimation != NULL)
    {
        recLinkVector.iX = (int)(pvAnimation->recPosition.fltX * 256.0f);
        recLinkVector.iY = (int)(pvAnimation->recPosition.fltY * 256.0f);
        recLinkVector.iZ = (int)(pvAnimation->recPosition.fltZ * 256.0f);

        iClearanceHeight = FindRopeClearanceForAnimation(pvRope, pvAnimation, pvRope->recFrameMax.iY, iFrameHeight);

        if (iClearanceHeight == ROPE_CLEARANCE_NONE)
        {
            iBlockedSegmentCount++;
            recLinkVector.iY = (iFrameHeightRaw + recLinkVector.iY) >> 8;
        }
        else
        {
            recLinkVector.iY = iClearanceHeight >> 8;
        }

        pvAnimation->recPosition.fltY = (float)recLinkVector.iY;
        pvAnimation->recPosition.fltX = (float)(recLinkVector.iX >> 8);
        pvAnimation->recPosition.fltZ = (float)(recLinkVector.iZ >> 8);

        iAngleStep = (recFrameTimingState1EEBF4.iFrameStepPublished << 5) >> 8;
        iAngle = pvAnimation->recAngle.iX;

        if (iAngle > SIN_ANGLE_COUNT)
        {
            iAngle = (iAngle + iAngleStep) & 0x7FF;

            if (iAngle < SIN_ANGLE_COUNT)
            {
                iAngle = 0;
            }
        }

        if (iAngle > 0)
        {
            iAngle = (iAngle - iAngleStep) & 0x7FF;

            if (iAngle > SIN_ANGLE_COUNT)
            {
                iAngle = 0;
            }
        }

        pvAnimation->recAngle.iX = iAngle;

        SetIdentityMatrix(pvAnimation->rgfltMatrix2C);
        RotateMatrixY(pvAnimation->rgfltMatrix2C, pvAnimation->recAngle.iY);
        RotateMatrixX(pvAnimation->rgfltMatrix2C, iAngle & 0x7FF);
        RotateMatrixZ(pvAnimation->rgfltMatrix2C, 0);
    }

    if (iBlockedSegmentCount == 0)
    {
        for (i = (int)pvRope->bSwingStartSegment; i < pvRope->iSegmentCount; i++)
        {
            BuildMapStaticFromAnimation(&pvRope->rgSegment[i]);
        }

        if ((pvRope->bRopeFlag & 0x10) != 0 && pvAnimation != NULL)
        {
            SetIdentityMatrix(pvAnimation->rgfltMatrix2C);
            RotateMatrixY(pvAnimation->rgfltMatrix2C, pvAnimation->recAngle.iY);
            RotateMatrixX(pvAnimation->rgfltMatrix2C, 0);
            RotateMatrixZ(pvAnimation->rgfltMatrix2C, 0);
            BuildMapStaticFromAnimation(pvAnimation);
            pvRope->pvAnimation = NULL;
            pvRope->bRopeFlag &= (unsigned char)~0x10;
        }

        pvRope->iSegmentCount = (int)pvRope->bSwingStartSegment;
        pvRope->bSwingStartSegment = 0;
        pvRope->bSwingTime = 0;
        pwMapGridRemapActiveCell1A3796 = NULL;
    }
}

// Address: 0x00058C36
void DrawRopeSwingSegmentFrames(RopeRecord *pvRope)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSegment;

    for (iSegment = (int)pvRope->bSwingStartSegment; iSegment < pvRope->iSegmentCount; iSegment++)
    {
        DrawAnimationFrame(&pvRope->rgSegment[iSegment], 0);
    }

    if ((pvRope->bRopeFlag & 0x10) != 0 && pvRope->pvAnimation != NULL)
    {
        DrawAnimationFrame(pvRope->pvAnimation, 0);
    }
}

// Address: 0x00058CB3
// Address: 0x00058CB3
int FindRopeClearanceForAnimation(RopeRecord *pvRope, AnimationRecord *pvAnimation, int iHeightReference, int iHeightDelta)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recRayStart;
    IntPoint recRayEnd;
    int iHeightBest;
    int iClearanceHeight;
    int iWorldShellHeight;
    int iHitDistance;
    double dWorldShellHeight;
    float fltRayStartHeight;
    CollisionList *pvHitList;
    int iSlopeClass;
    int i;
    int j;

    iHeightBest = (int)pvAnimation->recPosition.fltY;
    iClearanceHeight = CLEARANCE_DISTANCE_NONE;

    recRayStart.iX = (int)pvAnimation->recPosition.fltX;
    recRayEnd.iX = (int)pvAnimation->recPosition.fltX;
    recRayStart.iY = (int)((double)iHeightReference + pvAnimation->recPosition.fltY - (double)iHeightDelta);
    recRayEnd.iY = (int)((double)iHeightReference + pvAnimation->recPosition.fltY + (double)iHeightDelta);
    recRayStart.iZ = (int)pvAnimation->recPosition.fltZ;
    recRayEnd.iZ = (int)pvAnimation->recPosition.fltZ;

    if (bWorldSystemOpen1A3671 != 0)
    {
        dWorldShellHeight = ScapeHeightAtPoint(pvAnimation->recPosition.fltX, pvAnimation->recPosition.fltZ);
        iWorldShellHeight = (int)dWorldShellHeight;
        fltRayStartHeight = (float)((double)iHeightReference + pvAnimation->recPosition.fltY);

        if (fltRayStartHeight + WORLD_SHELL_CLEARANCE_MARGIN > (double)iWorldShellHeight)
        {
            return (iWorldShellHeight - iHeightReference) << 8;
        }

        if (iWorldShellHeight > recRayStart.iY && iWorldShellHeight < recRayEnd.iY)
        {
            iClearanceHeight = (iWorldShellHeight - recRayStart.iY) * (CLEARANCE_DISTANCE_NONE / (2 * iHeightDelta));
            iHeightBest = iWorldShellHeight;
        }
    }

    for (i = 0; i < iCollisionListCount1DDEE0; i++)
    {
        if (rgptrCollisionListIndex1DDCD8[i] != (intptr_t)pvRope->pvAnimation
            && (AnimationRecord *)rgptrCollisionListIndex1DDCD8[i] != pvAnimation)
        {
            pvHitList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[i],
                &recRayStart.iX, &recRayEnd.iX, 0);

            if (pvHitList != NULL)
            {
                if (pvHitList != (CollisionList *)-1)
                {
                    for (j = 0; j < pvHitList->iHitCount; j++)
                    {
                        iSlopeClass = ClassifyScapeSlope(&pvHitList->rgEntry[j].recNormal);

                        if (iSlopeClass == 4 || iSlopeClass == 2)
                        {
                            iHitDistance = (int)pvHitList->rgEntry[j].dwDistance;

                            if (iHitDistance < iClearanceHeight)
                            {
                                iClearanceHeight = iHitDistance;
                                iHeightBest = pvHitList->rgEntry[j].recPosition.iY;
                                recRopeClearanceSource1A36FA.bClearanceFromWorldShell = FALSE;
                                recRopeClearanceSource1A36FA.bClearanceFromCollisionBlock = TRUE;
                            }
                        }
                    }
                }
            }
        }
    }

    if (iClearanceHeight == CLEARANCE_DISTANCE_NONE)
    {
        return ROPE_CLEARANCE_NONE;
    }

    return (iHeightBest - iHeightReference) << 8;
}


// Address: 0x00056F5B
void RunRopeScenePass(RopeRecord *pvRope, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeSegmentEntryRecord *pvSegmentEntry;
    GateRecord *pvGateRecord;
    GateRecord *pvGateNext;
    ObjectRecord *pvObject;
    IntPoint recPosition;
    IntPoint recSegmentPosition;
    IntPoint recOffsetPosition;
    int iSegmentLimit;
    int iSegment;
    int iAngleAccumulator;

    if (pvRope != NULL && pvRope->iRopeBuildMarker != 0 && pvRope->iSegmentCount != 0)
    {
        pvSegmentEntry = pvRope->pvSegmentTable;

        pvGateRecord = pvRope->pvGateChainHead;
        while (pvGateRecord != NULL)
        {
            pvGateNext = pvGateRecord->pNext;

            if (pvGateRecord->iSegmentIndex >= pvRope->iSegmentCount)
            {
                pvGateRecord->iSegmentIndex = pvRope->iSegmentCount - 1;
            }
            else if (pvGateRecord->iSegmentIndex < 1)
            {
                pvGateRecord->iSegmentIndex = 1;
            }
            else if (pvGateRecord->pvObject->pvGateRecord == NULL || pvGateRecord->pvObject->pvGateRecord != pvGateRecord)
            {
                ReleaseGate(pvGateRecord);
            }

            pvGateRecord = pvGateNext;
        }

        if ((pvRope->bRopeFlag & 0xC) != 0)
        {
            pvRope->iRopeGateSpeed = pvRope->iRopeData;
            pvRope->iGatePhase += (recFrameTimingState1EEBF4.iFrameStepPublished * (pvRope->iGatePhaseRate << 6)) >> 8;

            pvRope->iGateOffset = (pvRope->iRopeGateSpeed * rgaiSinTable[SIN_ANGLE_COUNT]) >> 9;
        }

        SetIdentityMatrix(pvRope->rgSegment[0].rgfltMatrix2C);
        RotateMatrixY(pvRope->rgSegment[0].rgfltMatrix2C, (-pvRope->iAngleY) & 0x7FF);
        RotateMatrixX(pvRope->rgSegment[0].rgfltMatrix2C, (-(pvRope->iRopeGateSpeed >> 8)) & 0x7FF);
        RotateMatrixZ(pvRope->rgSegment[0].rgfltMatrix2C, 0);

        recPosition = pvRope->recPosition;
        pvRope->rgSegment[0].recPosition.fltX = (float)(recPosition.iX >> 8);
        pvRope->rgSegment[0].recPosition.fltY = (float)(recPosition.iY >> 8);
        pvRope->rgSegment[0].recPosition.fltZ = (float)(recPosition.iZ >> 8);
        DrawAnimationFrame(&pvRope->rgSegment[0], 0);

        if (pvSegmentEntry != NULL)
        {
            pvSegmentEntry->wSegmentX = (int)(pvRope->rgSegment[0].recPosition.fltX - (float)(pvRope->recPosition.iX >> 8));
            pvSegmentEntry->wSegmentHeight = (int)(pvRope->rgSegment[0].recPosition.fltY - (float)(pvRope->recPosition.iY >> 8));
            pvSegmentEntry->wSegmentZ = (int)(pvRope->rgSegment[0].recPosition.fltZ - (float)(pvRope->recPosition.iZ >> 8));
            pvSegmentEntry++;
        }

        iAngleAccumulator = 0;

        if (pvRope->bSwingTime != 0)
        {
            iSegmentLimit = (int)pvRope->bSwingStartSegment;
        }
        else
        {
            iSegmentLimit = pvRope->iSegmentCount;
        }

        for (iSegment = 1; iSegment < iSegmentLimit; iSegment++)
        {
            recSegmentPosition.iX = (int)pvRope->rgSegment[iSegment].recPosition.fltX;
            recSegmentPosition.iY = (int)pvRope->rgSegment[iSegment].recPosition.fltY;
            recSegmentPosition.iZ = (int)pvRope->rgSegment[iSegment].recPosition.fltZ;

            recOffsetPosition.iZ = 0;
            recOffsetPosition.iX = 0;
            recOffsetPosition.iY = pvRope->iRopeRadius;
            RotateVectorByMatrix(&recOffsetPosition.iX, &recOffsetPosition.iY, &recOffsetPosition.iZ, pvRope->rgSegment[iSegment - 1].rgfltMatrix2C);
            recPosition.iX += recOffsetPosition.iX;
            recPosition.iY += recOffsetPosition.iY;
            recPosition.iZ += recOffsetPosition.iZ;

            pvRope->rgSegment[iSegment].recPosition.fltX = (float)(recPosition.iX >> 8);
            pvRope->rgSegment[iSegment].recPosition.fltY = (float)(recPosition.iY >> 8);
            pvRope->rgSegment[iSegment].recPosition.fltZ = (float)(recPosition.iZ >> 8);

            if (pvSegmentEntry != NULL)
            {
                pvSegmentEntry->wSegmentX = (int)(pvRope->rgSegment[iSegment].recPosition.fltX - (float)(pvRope->recPosition.iX >> 8));
                pvSegmentEntry->wSegmentHeight = (int)(pvRope->rgSegment[iSegment].recPosition.fltY - (float)(pvRope->recPosition.iY >> 8));
                pvSegmentEntry->wSegmentZ = (int)(pvRope->rgSegment[iSegment].recPosition.fltZ - (float)(pvRope->recPosition.iZ >> 8));
                pvSegmentEntry++;
            }

            for (pvGateRecord = pvRope->pvGateChainHead; pvGateRecord != NULL; pvGateRecord = pvGateRecord->pNext)
            {
                if (pvGateRecord->iSegmentIndex == iSegment)
                {
                    pvObject = pvGateRecord->pvObject;

                    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_ROPE_GRAB && (unsigned char)pvObject->pvAiAnimation->bFramesPlayed < 3)
                    {
                        pvObject->recPosition.iX = recPosition.iX;
                        pvObject->recPosition.iZ = recPosition.iZ;
                    }
                    else
                    {
                        pvObject->recPosition = recPosition;

                        if (abs(pvObject->recAngle.iY - pvRope->iAngleY) < 16)
                        {
                            pvObject->recAngle.iX = (iAngleAccumulator >> 8) & 0x7FF;
                        }
                        else
                        {
                            pvObject->recAngle.iX = (-(iAngleAccumulator >> 8)) & 0x7FF;
                        }
                    }

                    pvObject->recAngle.iZ = 0;

                    if ((pvRope->bRopeFlag & 1) != 0)
                    {
                        if (iPlayerState1DE9CC == 0)
                        {
                            pvObject->recAngle.iY = (pvObject->recAngle.iY + AngleToNearestRopeAxis(pvRope, pvObject)) & 0x7FF;
                        }
                    }
                    else
                    {
                        pvRope->iAngleY = pvObject->recAngle.iY;
                    }

                    if ((pvObject->pvAiAnimation->iNextAnimation == AI_ANIMATION_GROUP_NONE || pvObject->pvAiAnimation->iNextAnimation == ANIM_ROPE_PANIC)
                        && pvObject == pvPlayerObject
                        && recControlKeys1AF260.iBackward == 0
                        && recControlKeys1AF260.iForward == 0)
                    {
                        if (pvRope->bRopeJumpDirection != 0)
                        {
                            PlayAnimation(pvObject, 80, 0);
                        }
                        else if (pvObject->recAngle.iX != 0)
                        {
                            PlayAnimation(pvObject, 81, 0);
                        }
                    }

                    OffsetObjectPositionByRopeAnimationVertex(pvObject);

                    pvGateRecord->iGateVelocity = Distance((recSegmentPosition.iX << 8) - recPosition.iX,
                                                           (recSegmentPosition.iY << 8) - recPosition.iY,
                                                           (recSegmentPosition.iZ << 8) - recPosition.iZ);
                    if (pvRope->bRopeJumpDirection == 0)
                    {
                        pvGateRecord->iGateVelocity = -pvGateRecord->iGateVelocity;
                    }
                }
            }

            pvRope->rgSegment[iSegment].recAngle.iY = (-pvRope->iAngleY) & 0x7FF;
            pvRope->rgSegment[iSegment].recAngle.iX = (-(iAngleAccumulator >> 8)) & 0x7FF;

            SetIdentityMatrix(pvRope->rgSegment[iSegment].rgfltMatrix2C);
            RotateMatrixY(pvRope->rgSegment[iSegment].rgfltMatrix2C, pvRope->rgSegment[iSegment].recAngle.iY);
            RotateMatrixX(pvRope->rgSegment[iSegment].rgfltMatrix2C, pvRope->rgSegment[iSegment].recAngle.iX);
            RotateMatrixZ(pvRope->rgSegment[iSegment].rgfltMatrix2C, 0);

            DrawAnimationFrame(&pvRope->rgSegment[iSegment], 0);

            iAngleAccumulator += pvRope->iGateOffset;
        }

        if (pvRope->bSwingTime != 0)
        {
            DrawRopeSwingSegmentFrames(pvRope);
        }
        else
        {
            if (pvRope->wLinkTextureIndex != 0
                || ((pvRope->bRopeFlag & 0x10) != 0 && pvRope->pvAnimation != NULL))
            {
                recOffsetPosition.iZ = 0;
                recOffsetPosition.iX = 0;
                recOffsetPosition.iY = pvRope->iRopeRadius;
                RotateVectorByMatrix(&recOffsetPosition.iX, &recOffsetPosition.iY, &recOffsetPosition.iZ, pvRope->rgSegment[iSegment - 1].rgfltMatrix2C);
                recPosition.iX += recOffsetPosition.iX;
                recPosition.iY += recOffsetPosition.iY;
                recPosition.iZ += recOffsetPosition.iZ;
            }

            if (pvRope->wLinkTextureIndex != 0)
            {
                ShowMarkerB829A(recPosition.iX >> 8, recPosition.iY >> 8, pvRope->wLinkTextureIndex, recPosition.iZ >> 8, -1, 1, 256);
            }

            if ((pvRope->bRopeFlag & 0x10) != 0 && pvRope->pvAnimation != NULL)
            {
                pvRope->pvAnimation->recPosition.fltX = (float)(recPosition.iX >> 8);
                pvRope->pvAnimation->recPosition.fltY = (float)(recPosition.iY >> 8);
                pvRope->pvAnimation->recPosition.fltZ = (float)(recPosition.iZ >> 8);
                pvRope->pvAnimation->recAngle.iY = (-pvRope->iAngleY) & 0x7FF;
                pvRope->pvAnimation->recAngle.iX = (-(iAngleAccumulator >> 8)) & 0x7FF;
                pvRope->pvAnimation->recAngle.iZ = 0;

                SetIdentityMatrix(pvRope->pvAnimation->rgfltMatrix2C);
                RotateMatrixY(pvRope->pvAnimation->rgfltMatrix2C, pvRope->pvAnimation->recAngle.iY);
                RotateMatrixX(pvRope->pvAnimation->rgfltMatrix2C, pvRope->pvAnimation->recAngle.iX);
                RotateMatrixZ(pvRope->pvAnimation->rgfltMatrix2C, 0);

                DrawAnimationFrame(pvRope->pvAnimation, 0);
            }
        }

        if (pvRope->pvGateChainHead == NULL)
        {
            pvRope->iRopeGateSpeedBalance = 0;
        }

        if (iMode == 0)
        {
            MeasureRopeGate(pvRope, iAngleAccumulator);
        }
    }
}


// Address: 0x000577FB
void MeasureRopeGate(RopeRecord *pvRope, int iGateAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRopeDataThird;
    int iSwingMeasureTerm;
    int iGateRampStep;

    iRopeDataThird = pvRope->iRopeData / 3;
    (void)iRopeDataThird;

    if ((iGateAngle >= 0 && pvRope->iRunningRopeAngle < 0)
        || (iGateAngle < 0 && pvRope->iRunningRopeAngle >= 0)
        || (iGateAngle == 0 && pvRope->iRunningRopeAngle == 0))
    {
        if (pvRope->pvGateChainHead != NULL)
        {
            iSwingMeasureTerm = pvRope->iRopeData / 4;
            if (iSwingMeasureTerm > 2)
            {
                if (3 * iSwingMeasureTerm <= pvRope->iRopeGateSpeed
                    && pvRope->iRopeSoundEffectFast != 0)
                {
                    StartPannedSoundEffect(&pvRope->recPosition.iX, pvRope->iRopeSoundEffectFast, 0, 0);
                }
                else if (2 * iSwingMeasureTerm <= pvRope->iRopeGateSpeed
                         && pvRope->iRopeSoundEffectMedium != 0)
                {
                    StartPannedSoundEffect(&pvRope->recPosition.iX, pvRope->iRopeSoundEffectMedium, 0, 0);
                }
                else if (pvRope->iRopeGateSpeed >= iSwingMeasureTerm
                         && pvRope->iRopeSoundEffectSlow != 0)
                {
                    StartPannedSoundEffect(&pvRope->recPosition.iX, pvRope->iRopeSoundEffectSlow, 0, 0);
                }
            }
        }

        iGateRampStep = pvRope->iRopeData / 5;
        if (pvRope->iRopeGateSpeedBalance <= 0)
        {
            if (pvRope->iRopeGateSpeedBalance >= 0)
            {
                if (iGateAngle != 0 || pvRope->iRunningRopeAngle != 0)
                {
                    if (4 * iGateRampStep >= pvRope->iRopeGateSpeed)
                    {
                        if (3 * iGateRampStep >= pvRope->iRopeGateSpeed)
                        {
                            if (2 * iGateRampStep >= pvRope->iRopeGateSpeed)
                            {
                                if (pvRope->iRopeGateSpeed != 0)
                                {
                                    pvRope->iRopeGateSpeed -= 1;
                                }
                            }
                            else
                            {
                                pvRope->iRopeGateSpeed -= 2;
                            }
                        }
                        else
                        {
                            pvRope->iRopeGateSpeed -= 4;
                        }
                    }
                    else
                    {
                        pvRope->iRopeGateSpeed -= 5;
                    }
                }
            }
            else if (-4 * iGateRampStep <= pvRope->iRopeGateSpeedBalance)
            {
                if (-3 * iGateRampStep <= pvRope->iRopeGateSpeedBalance)
                {
                    if (pvRope->iRopeGateSpeedBalance >= -2
                        && -2 * iGateRampStep > pvRope->iRopeGateSpeedBalance)
                    {
                        pvRope->iRopeGateSpeed -= 2;
                        pvRope->iRopeGateSpeedBalance += 2;
                    }
                    else
                    {
                        pvRope->iRopeGateSpeed -= 1;
                        pvRope->iRopeGateSpeedBalance += 1;
                    }
                }
                else
                {
                    pvRope->iRopeGateSpeed -= 4;
                    pvRope->iRopeGateSpeedBalance += 4;
                }
            }
            else
            {
                pvRope->iRopeGateSpeed -= 5;
                pvRope->iRopeGateSpeedBalance += 5;
            }
        }
        else if (pvRope->iRopeGateSpeedBalance >= 5 && 4 * iGateRampStep < pvRope->iRopeGateSpeedBalance)
        {
            pvRope->iRopeGateSpeed += 5;
            pvRope->iRopeGateSpeedBalance -= 5;
        }
        else if (pvRope->iRopeGateSpeedBalance >= 4 && 3 * iGateRampStep < pvRope->iRopeGateSpeedBalance)
        {
            pvRope->iRopeGateSpeed += 4;
            pvRope->iRopeGateSpeedBalance -= 4;
        }
        else if (pvRope->iRopeGateSpeedBalance >= 2 && 2 * iGateRampStep < pvRope->iRopeGateSpeedBalance)
        {
            pvRope->iRopeGateSpeed += 2;
            pvRope->iRopeGateSpeedBalance -= 2;
        }
        else
        {
            pvRope->iRopeGateSpeed += 1;
            pvRope->iRopeGateSpeedBalance -= 1;
        }
    }

    pvRope->bRopeJumpDirection = (iGateAngle >= 0 || pvRope->iRunningRopeAngle >= iGateAngle)
                              && (iGateAngle <= 0 || pvRope->iRunningRopeAngle >= iGateAngle);
    pvRope->bRopeJumpDirectionCopy = pvRope->bRopeJumpDirection;
    pvRope->iRunningRopeAngle = iGateAngle;
}

