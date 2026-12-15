
#include "redguard.h"
#include "hitask.h"
#include "object.h"
#include "task.h"
#include "3dlib.h"
#include "animate.h"
#include "camera.h"
#include "collide.h"
#include "combat.h"
#include "debug.h"
#include "dialog.h"
#include "findedge.h"
#include "gentask.h"
#include "main.h"
#include "mapfam.h"
#include "node.h"
#include "player.h"
#include "speed.h"
#include "system.h"
#include "vector.h"
#include <stdlib.h>

// Address: 0x001A4DF9
char bCharacterMovedLeft1A4DF9;

// Address: 0x001A4DFA
char bCharacterMovedRight1A4DFA;

// Address: 0x001A4DFB
char bCharacterMovedForward1A4DFB;

// Address: 0x001A4DFC
char bCharacterMovedBackward1A4DFC;

// Address: 0x0006A25B
void RunMoveCommand(struct ObjectRecord *pvObject, int iCommand)
{
    int iAngle;
    int iDistance;
    int iRunCounter;
    int iTurnAngle;

    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvGateRecord != NULL)
    {
        return;
    }

    iCommand &= 0x7F;

    switch (iCommand)
    {
    case 0:
    case 1:
    default:
        return;

    case 2:
    case 22:
        if (pvObject->bJumpState == 0 && pvObject->bFallFlag == 0
            && ((pvObject->bMoveState >> 4) & 3) < 3 && IsForwardStepClear(pvObject) == 0)
        {
            return;
        }

        pvObject->bTravelDirection = 2;
        if (CanMoveForwardThroughDeepWater(pvObject) == 0 && IsInDeepWater(pvObject) != 0)
        {
            return;
        }

        bCharacterMovedForward1A4DFB = 1;
        iAngle = pvObject->recAngle.iY & 0x7FF;

        if ((pvObject->bJumpState & 0x7F) == 2 || (pvObject->bFallFlag & 0x7F) == 2)
        {
            if (pvObject->iMoveDistance1C7 >= 0x10000)
            {
                iDistance = 0;
            }
            else
            {
                iDistance = ((46080 / pvObject->pvFamily->Flags.bJumpTime)
                             * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
                if (pvObject->iMoveDistance1C7 + iDistance > 0x10000)
                {
                    iDistance = 0x10000 - pvObject->iMoveDistance1C7;
                }
            }

            pvObject->bMoveState |= 0x30;
            if (pvObject->pvAiAnimation->bUnknownB == 0)
            {
                pvObject->iMoveDistance1C7 += iDistance;
                if (iDistance > 0)
                {
                    OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
                }
            }
            return;
        }

        if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
        {
            iDistance = pvObject->pvFamily->Flags.bDrawnMoveSpeed << 8;
        }
        else
        {
            if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SLIDE
                || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SLIDE_FORWARD_TORCH)
            {
                iDistance = (int)pvObject->pvFamily->Flags.bMoveSpeed << 7;
            }
            else
            {
                iDistance = pvObject->pvFamily->Flags.bMoveSpeed << 8;
            }
        }

        iRunCounter = (pvObject->bMoveState >> 4) & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0xCF;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)((iRunCounter + 1) << 4);
        }
        break;

    case 3:
        if ((IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
            && IsObjectPushoutNeeded(pvObject, 30) != 0)
        {
            return;
        }

        pvObject->bTravelDirection = 3;
        if (CanMoveForwardThroughDeepWater(pvObject) == 0 && IsInDeepWater(pvObject) != 0)
        {
            return;
        }

        bCharacterMovedBackward1A4DFC = 1;

        if (pvObject->bJumpState == 3)
        {
            iAngle = (pvObject->recUnknown168.iY + 1024) & 0x7FF;
        }
        else
        {
            iAngle = (pvObject->recAngle.iY + 1024) & 0x7FF;
        }

        if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
        {
            iDistance = pvObject->pvFamily->Flags.bBackwardWalkSpeed << 8;
        }
        else
        {
            if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SLIDE_BACKWARD
                || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SLIDE_BACKWARD_TORCH)
            {
                iDistance = (int)pvObject->pvFamily->Flags.bMoveSpeed << 7;
            }
            else
            {
                iDistance = pvObject->pvFamily->Flags.bBackwardSpeed << 8;
            }
        }

        iRunCounter = (pvObject->bMoveState >> 6) & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0x3F;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)((iRunCounter + 1) << 6);
        }
        break;

    case 4:
        pvObject->bTravelDirection = 4;
        if (CanMoveForwardThroughDeepWater(pvObject) == 0 && IsInDeepWater(pvObject) != 0)
        {
            return;
        }

        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            if (IsHangableEdgeLeftOfObject(pvObject) == 0)
            {
                return;
            }
        }
        else if (IsLeftStepClear(pvObject) == 0)
        {
            return;
        }

        bCharacterMovedLeft1A4DF9 = 1;
        iAngle = (pvObject->recAngle.iY + 512) & 0x7FF;
        iDistance = pvObject->pvFamily->Flags.bStrafeSpeed << 8;

        iRunCounter = pvObject->bMoveState & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0xFC;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)(iRunCounter + 1);
        }
        break;

    case 5:
        pvObject->bTravelDirection = 5;
        if (CanMoveForwardThroughDeepWater(pvObject) == 0 && IsInDeepWater(pvObject) != 0)
        {
            return;
        }

        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            if (IsHangableEdgeRightOfObject(pvObject) == 0)
            {
                return;
            }
        }
        else if (IsRightStepClear(pvObject) == 0)
        {
            return;
        }

        bCharacterMovedRight1A4DFA = 1;
        iAngle = (pvObject->recAngle.iY - 512) & 0x7FF;
        iDistance = pvObject->pvFamily->Flags.bStrafeSpeed << 8;

        iRunCounter = (pvObject->bMoveState >> 2) & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0xF3;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)((iRunCounter + 1) << 2);
        }
        break;

    case 6:
        if (CanMoveForwardThroughDeepWater(pvObject) == 0 && IsInDeepWater(pvObject) != 0)
        {
            return;
        }

        pvObject->bTravelDirection = 6;
        if (IsWalkStepClear(pvObject) == 0)
        {
            return;
        }

        bCharacterMovedForward1A4DFB = 1;
        iAngle = pvObject->recAngle.iY & 0x7FF;

        if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
        {
            iDistance = pvObject->pvFamily->Flags.bDrawnWalkSpeed << 8;
        }
        else
        {
            iDistance = pvObject->pvFamily->Flags.bWalkSpeed << 8;
        }

        if (iDistance == 0)
        {
            iDistance = (int)pvObject->pvFamily->Flags.bMoveSpeed >> 1;
        }

        iRunCounter = (pvObject->bMoveState >> 4) & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0xCF;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)((iRunCounter + 1) << 4);
        }
        break;

    case 7:
        if (CanMoveForwardThroughDeepWater(pvObject) == 0 && IsInDeepWater(pvObject) != 0)
        {
            return;
        }

        pvObject->bTravelDirection = 7;
        if (IsBackStepClear(pvObject) == 0)
        {
            return;
        }

        bCharacterMovedBackward1A4DFC = 1;
        iAngle = (pvObject->recAngle.iY + 1024) & 0x7FF;

        if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
        {
            iDistance = pvObject->pvFamily->Flags.bDrawnBackwardSpeed << 8;
        }
        else
        {
            iDistance = pvObject->pvFamily->Flags.bBackwardSpeed << 8;
        }

        if (iDistance == 0)
        {
            iDistance = (int)pvObject->pvFamily->Flags.bBackwardRunSpeed >> 1;
        }

        iRunCounter = (pvObject->bMoveState >> 6) & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0x3F;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)((iRunCounter + 1) << 6);
        }
        break;

    case 8:
    case 9:
        pvObject->bTravelDirection = 2;
        bCharacterMovedForward1A4DFB = 1;
        iAngle = pvObject->recAngle.iY & 0x7FF;

        if (pvObject->iMoveDistance1C7 >= 0x18000)
        {
            iDistance = 0;
        }
        else
        {
            iDistance = ((65536 / pvObject->pvFamily->Flags.bJumpTime)
                         * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
            if (pvObject->iMoveDistance1C7 + iDistance > 0x18000)
            {
                iDistance = 0x18000 - pvObject->iMoveDistance1C7;
            }
        }

        pvObject->bMoveState |= 0x30;
        if (pvObject->pvAiAnimation->bUnknownB == 0)
        {
            pvObject->iMoveDistance1C7 += iDistance;
            if (iDistance > 0)
            {
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
            }
        }
        return;

    case 24:
        if (pvObject->iVelocity >= 0)
        {
            pvObject->bTravelDirection = 2;
            bCharacterMovedForward1A4DFB = 1;
            iAngle = pvObject->recAngle.iY & 0x7FF;
            iDistance = (pvObject->iVelocity * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
            pvObject->bMoveState |= 0x30;
        }
        else
        {
            pvObject->bTravelDirection = 3;
            bCharacterMovedBackward1A4DFC = 1;
            iAngle = (pvObject->recAngle.iY + 1024) & 0x7FF;
            iDistance = (abs(pvObject->iVelocity) * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
            pvObject->bMoveState |= 0xC0;
        }

        if (pvObject->pvAiAnimation->bUnknownB == 0 && iDistance > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
        }
        return;

    case 25:
        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            if (IsHangableEdgeLeftOfObject(pvObject) == 0)
            {
                return;
            }
        }
        else if (IsLeftStepClear(pvObject) == 0)
        {
            return;
        }

        pvObject->bTravelDirection = 25;
        bCharacterMovedLeft1A4DF9 = 1;
        iDistance = pvObject->pvFamily->Flags.bDrawnStrafeSpeed << 8;

        iTurnAngle = (pvObject->pvFamily->Flags.bDrawnStrafeTurnSpeed * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
        pvObject->recAngle.iY = (pvObject->recAngle.iY - iTurnAngle) & 0x7FF;
        iAngle = (pvObject->recAngle.iY + 512) & 0x7FF;

        iRunCounter = pvObject->bMoveState & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0xFC;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)(iRunCounter + 1);
        }
        break;

    case 26:
        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            if (IsHangableEdgeRightOfObject(pvObject) == 0)
            {
                return;
            }
        }
        else if (IsRightStepClear(pvObject) == 0)
        {
            return;
        }

        pvObject->bTravelDirection = 5;
        bCharacterMovedRight1A4DFA = 1;
        iDistance = pvObject->pvFamily->Flags.bDrawnStrafeSpeed << 8;

        iTurnAngle = (pvObject->pvFamily->Flags.bDrawnStrafeTurnSpeed * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
        pvObject->recAngle.iY = (pvObject->recAngle.iY + iTurnAngle) & 0x7FF;
        iAngle = (pvObject->recAngle.iY - 512) & 0x7FF;

        iRunCounter = (pvObject->bMoveState >> 2) & 3;
        if (iRunCounter < 3)
        {
            pvObject->bMoveState &= (char)0xF3;
            iDistance = ScaleSpeedByFamilyType(pvObject, iDistance, iRunCounter);
            pvObject->bMoveState |= (char)((iRunCounter + 1) << 2);
        }
        break;
    }

    if (IsInDeepWater(pvObject) != 0 && iCommand != 3 && iCommand != 7)
    {
        iDistance >>= 1;
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iDistance = (recFrameTimingState1EEBF4.iFrameStepPublished * iDistance) >> 8;
        if (iDistance > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
        }
    }
}

// Address: 0x0006BA06
// Address: 0x0006BA06
intptr_t playerlineup(ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer = pvPlayerObject;
    int *piPlayerPositionBlock;
    int *piTargetPositionBlock;
    int iResult;

    DebugPrint5E89E("PLAYERLINEUP");
    pvScriptObject16001D = pvTargetObject;

#if defined(PORTED)
    BuildPreCollide(&pvPlayer->recPosition, (int)(PortedArtFrameRadius(pvPlayer) * 2.0f), pvPlayer->pvAnimationBlock);
#else
    if (pvPlayer->pv3DArtFrame != NULL)
    {
        BuildPreCollide(&pvPlayer->recPosition, (int)(pvPlayer->pv3DArtFrame->fRadius * 2.0f), pvPlayer->pvAnimationBlock);
    }
    else
    {
        BuildPreCollide(&pvPlayer->recPosition, 200, pvPlayer->pvAnimationBlock);
    }
#endif

    if (bScriptRunState16001A == FALSE)
    {
        bScriptRunState16001A = TRUE;
        piPlayerPositionBlock = GetMapPositionBlock(pvPlayerObject);
        piTargetPositionBlock = GetMapPositionBlock(pvTargetObject);
        wScriptRunState160018 = Distance(piPlayerPositionBlock[0] - piTargetPositionBlock[0],
                                         piPlayerPositionBlock[1] - piTargetPositionBlock[1],
                                         piPlayerPositionBlock[2] - piTargetPositionBlock[2]) > iGameLineupDistance;
    }

    if (wScriptRunState160018 != 0)
    {
        iResult = PerformPlayerLineup(pvTargetObject, iAngle, iOffsetX, iOffsetZ);
    }
    else
    {
        iResult = (int)lineup(pvPlayer, iAngle, iOffsetX, iOffsetZ);
    }

    iPerhapsPlayerLineupResult1A38C5 = iResult;
    RebuildPreCollide();

    return iResult;
}

// Address: 0x0006BB66
// Address: 0x0006BB66
intptr_t playersnap(ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSnapAngle;
    IntPointXZ recPosition;

    iSnapAngle = (pvObject->recAngle.iY + iAngle) & 0x7FF;
    recPosition.iX = iOffsetX;
    recPosition.iZ = iOffsetZ;

    RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->recAngle.iY + iAngle) & 0x7FF);
    recPosition.iX += pvObject->recPosition.iX;
    recPosition.iZ += pvObject->recPosition.iZ;
    pvPlayerObject->recPosition.iX = pvObject->recPosition.iX;
    pvPlayerObject->recPosition.iZ = pvObject->recPosition.iZ;

    return 0;
}

// Address: 0x0006BC16
// Address: 0x0006BC16
int PerformPlayerLineup(ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer = pvPlayerObject;
    int iLineupAngle;
    int iFaceAngle;
    IntPointXZ recPosition;

    if (iScriptRunState160014 == 1 || (pvPlayer->wMoveFlags1CD & 0x1E2) != 0)
    {
        if (turntopos(pvPlayer, pvTargetObject->recPosition.iX, pvTargetObject->recPosition.iZ))
        {
            return TRUE;
        }

        bScriptRunState16001C = 6;
        pvPlayer->bObjectFlags &= ~2;
        return FALSE;
    }

    StepTiltAngleTowardsFlat(pvPlayer);
    pvPlayer->bObjectFlags |= 2;

    if (IsSlave(pvPlayer))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    if (IsSlave(pvTargetObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    iLineupAngle = (pvTargetObject->recAngle.iY + iAngle) & 0x7FF;
    recPosition.iX = iOffsetX;
    recPosition.iZ = iOffsetZ;

    RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvTargetObject->recAngle.iY + iAngle) & 0x7FF);

    recPosition.iX += pvTargetObject->recPosition.iX;
    recPosition.iZ += pvTargetObject->recPosition.iZ;

    if (MoveObjectToPositionWithinFrameMovementStep(pvPlayer, recPosition.iX, recPosition.iZ) == 1)
    {
        iFaceAngle = (iLineupAngle + 1024) & 0x7FF;

        if (turntoangle(pvPlayer, iFaceAngle))
        {
            return TRUE;
        }

        if (EnsureAiAnimationGroup(pvPlayer))
        {
            pvPlayer->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    if (turntopos(pvPlayer, recPosition.iX, recPosition.iZ) == FALSE)
    {
        if (movepos(pvPlayer, recPosition.iX, 0, recPosition.iZ) == 1
            && StepCharacterForwardTowardsPosition(pvPlayer, recPosition.iX, recPosition.iZ) == FALSE)
        {
            iScriptRunState160014 = 1;
        }

        if ((pvPlayer->wMoveFlags1CD & 0x1E2) != 0 && pvPlayer->bUnknown1D1 > 8)
        {
            iScriptRunState160014 = 1;
        }
    }

    return TRUE;
}

// Address: 0x0006BE3F
// Address: 0x0006BE3F
intptr_t lineup(ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvTargetObject;
    int iLineupAngle;
    int iFaceAngle;
    IntPointXZ recPosition;
    int iTargetAngle;
    int iAngleDelta;

    if (ptrScriptRunHandle16000C == 0)
    {
        ptrScriptRunHandle16000C = (intptr_t)pvScriptObject16001D;
    }

    pvTargetObject = (ObjectRecord *)ptrScriptRunHandle16000C;

    if (iScriptRunState160014 == 1)
    {
        iLineupAngle = (pvTargetObject->recAngle.iY + iAngle) & 0x7FF;

        if (turntoangle(pvObject, (iLineupAngle + 1024) & 0x7FF))
        {
            return TRUE;
        }

        if (EnsureAiAnimationGroup(pvObject))
        {
            bScriptRunState16001C = 6;
            pvObject->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    if (pvTargetObject == pvObject)
    {
        pvObjectAddress = pvObject;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(156);
    }

    StepTiltAngleTowardsFlat(pvObject);
    pvObject->bObjectFlags |= 2;

    if (IsSlave(pvObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    if (IsSlave(pvTargetObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    iLineupAngle = (pvTargetObject->recAngle.iY + iAngle) & 0x7FF;
    recPosition.iX = iOffsetX;
    recPosition.iZ = iOffsetZ;
    RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, iLineupAngle);
    recPosition.iX += pvTargetObject->recPosition.iX;
    recPosition.iZ += pvTargetObject->recPosition.iZ;

    if (MoveObjectToPositionWithinFrameMovementStep(pvObject, recPosition.iX, recPosition.iZ) == 1)
    {
        if (turntoangle(pvObject, (iLineupAngle + 1024) & 0x7FF))
        {
            return TRUE;
        }

        if (EnsureAiAnimationGroup(pvObject))
        {
            pvObject->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    iFaceAngle = (iLineupAngle + 1024) & 0x7FF;

    if (turntoangle(pvObject, iFaceAngle))
    {
        return TRUE;
    }

    iTargetAngle = -AngleFromPositionDelta(recPosition.iX - pvObject->recPosition.iX, recPosition.iZ - pvObject->recPosition.iZ) & 0x7FF;
    iAngleDelta = (pvObject->recAngle.iY - iTargetAngle) & 0x7FF;

    if (iAngleDelta <= 1792 && iAngleDelta > 256)
    {
        if (iAngleDelta > 768)
        {
            if (iAngleDelta > 1280)
            {
                if (movepos(pvObject, recPosition.iX, 0, recPosition.iZ) && StepCharacterLeftTowardsPosition(pvObject, recPosition.iX, recPosition.iZ) == FALSE)
                {
                    iScriptRunState160014 = 1;
                }
            }
            else if (movepos(pvObject, recPosition.iX, 0, recPosition.iZ) && StepCharacterBackwardTowardsPosition(pvObject, recPosition.iX, recPosition.iZ) == FALSE)
            {
                iScriptRunState160014 = 1;
            }
        }
        else if (movepos(pvObject, recPosition.iX, 0, recPosition.iZ) && StepCharacterRightTowardsPosition(pvObject, recPosition.iX, recPosition.iZ) == FALSE)
        {
            iScriptRunState160014 = 1;
        }
    }
    else if (movepos(pvObject, recPosition.iX, 0, recPosition.iZ) && StepCharacterForwardTowardsPosition(pvObject, recPosition.iX, recPosition.iZ) == FALSE)
    {
        iScriptRunState160014 = 1;
    }

    if ((pvObject->wMoveFlags1CD & 0x1E2) != 0)
    {
        iScriptRunState160014 = 1;
    }

    return TRUE;
}

// Address: 0x0006C1C3
// Address: 0x0006C1C3
intptr_t waitlineup(ObjectRecord *pvObject, ObjectRecord *pvTargetObject)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;

    return (pvTargetObject->bObjectFlags & 2) != 0;
}

// Address: 0x0006C1FD
// Address: 0x0006C1FD
int StepTiltAngleTowardsFlat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->recAngle.iZ > 1024)
    {
        if ((unsigned int)(pvObject->recAngle.iZ + 2048) < (unsigned int)recFrameRateState1A461C.iFrameStep)
        {
            pvObject->recAngle.iZ = 0;
            return TRUE;
        }

        pvObject->recAngle.iZ = (pvObject->recAngle.iZ + recFrameRateState1A461C.iFrameStep) & 0x7FF;
        return FALSE;
    }

    if (pvObject->recAngle.iZ <= 0)
    {
        return TRUE;
    }

    if ((unsigned int)pvObject->recAngle.iZ < (unsigned int)recFrameRateState1A461C.iFrameStep)
    {
        pvObject->recAngle.iZ = 0;
        return TRUE;
    }

    pvObject->recAngle.iZ = (pvObject->recAngle.iZ - recFrameRateState1A461C.iFrameStep) & 0x7FF;
    return FALSE;
}

// Address: 0x0006C2DF
// Address: 0x0006C2DF
intptr_t playerfaceobj(ObjectRecord *pvTargetObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer = pvPlayerObject;

    if (pvPlayer->iMoveFlags1CD != 0 && pvPlayer->bUnknown1D1 > 8)
    {
        bScriptRunState16001C = 6;
        pvPlayer->bObjectFlags &= ~2;
        return FALSE;
    }

    StepTiltAngleTowardsFlat(pvPlayer);

    if (TurnObjectToFaceObject(pvPlayer, pvTargetObject))
    {
        pvPlayer->bObjectFlags |= 2;
        return TRUE;
    }

    pvPlayer->bObjectFlags &= ~2;

    return FALSE;
}

// Address: 0x0006C476
// Address: 0x0006C476
intptr_t objectlineup(ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvTargetObject = pvScriptObject16001D;
    int iLineupAngle;
    int iFaceAngle;
    IntPointXZ recPosition;

    if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
    {
        bScriptRunState16001C = 6;
        pvObject->bObjectFlags &= ~2;
        return FALSE;
    }

    StepTiltAngleTowardsFlat(pvObject);
    pvObject->bObjectFlags |= 2;

    if (IsSlave(pvObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    if (IsSlave(pvTargetObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    iLineupAngle = (pvTargetObject->recAngle.iY + iAngle) & 0x7FF;
    recPosition.iX = iOffsetX;
    recPosition.iZ = iOffsetZ;

    RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvTargetObject->recAngle.iY + iAngle) & 0x7FF);

    recPosition.iX += pvTargetObject->recPosition.iX;
    recPosition.iZ += pvTargetObject->recPosition.iZ;

    if (MoveObjectToPositionWithinFrameMovementStep(pvObject, recPosition.iX, recPosition.iZ) == 1)
    {
        iFaceAngle = (iLineupAngle + 1024) & 0x7FF;

        if (turntoangle(pvObject, iFaceAngle))
        {
            return TRUE;
        }

        if (EnsureAiAnimationGroup(pvObject) == FALSE)
        {
            return TRUE;
        }

        pvObject->bObjectFlags &= ~2;
        return FALSE;
    }

    if (turntopos(pvObject, recPosition.iX, recPosition.iZ))
    {
        return TRUE;
    }

    if (movepos(pvObject, recPosition.iX, 0, recPosition.iZ) != 1 || StepCharacterForwardTowardsPosition(pvObject, recPosition.iX, recPosition.iZ))
    {
        if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
        {
            bScriptRunState16001C = 6;
            pvObject->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    iFaceAngle = (iLineupAngle + 1024) & 0x7FF;

    if (turntoangle(pvObject, iFaceAngle))
    {
        return TRUE;
    }

    if (EnsureAiAnimationGroup(pvObject) == FALSE)
    {
        return TRUE;
    }

    pvObject->bObjectFlags &= ~2;
    return FALSE;
}

// Address: 0x0006C6D0
// Address: 0x0006C6D0
intptr_t playerparallellineup(ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer = pvPlayerObject;
    int *piTargetPositionBlock = GetMapPositionBlock(pvTargetObject);
    IntPoint *precTargetAngles = GetAngleTripleOfObject(pvTargetObject);
    int iResult;

#if defined(PORTED)
    BuildPreCollide(&pvPlayer->recPosition, (int)(PortedArtFrameRadius(pvPlayer) * 2.0f), pvPlayer->pvAnimationBlock);
#else
    if (pvPlayer->pv3DArtFrame != NULL)
    {
        BuildPreCollide(&pvPlayer->recPosition, (int)(pvPlayer->pv3DArtFrame->fRadius * 2.0f), pvPlayer->pvAnimationBlock);
    }
    else
    {
        BuildPreCollide(&pvPlayer->recPosition, 200, pvPlayer->pvAnimationBlock);
    }
#endif

    iResult = PerformParallelLineup(pvPlayer, (precTargetAngles->iY + iAngle) & 0x7FF,
                                    iOffsetX + piTargetPositionBlock[0], piTargetPositionBlock[1],
                                    iOffsetZ + piTargetPositionBlock[2]);
    RebuildPreCollide();

    return iResult;
}

// Address: 0x0006C7A7
// Address: 0x0006C7A7
intptr_t playerpickuplineup(ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer = pvPlayerObject;
    int *piTargetPositionBlock = GetMapPositionBlock(pvTargetObject);
    IntPoint *precTargetAngles = GetAngleTripleOfObject(pvTargetObject);
    int iResult;

#if defined(PORTED)
    BuildPreCollide(&pvPlayer->recPosition, (int)(PortedArtFrameRadius(pvPlayer) * 2.0f), pvPlayer->pvAnimationBlock);
#else
    if (pvPlayer->pv3DArtFrame != NULL)
    {
        BuildPreCollide(&pvPlayer->recPosition, (int)(pvPlayer->pv3DArtFrame->fRadius * 2.0f), pvPlayer->pvAnimationBlock);
    }
    else
    {
        BuildPreCollide(&pvPlayer->recPosition, 200, pvPlayer->pvAnimationBlock);
    }
#endif

    iResult = PerformPickupLineup(pvPlayer, (precTargetAngles->iY + iAngle) & 0x7FF,
                                  iOffsetX + piTargetPositionBlock[0], piTargetPositionBlock[1],
                                  iOffsetZ + piTargetPositionBlock[2]);
    RebuildPreCollide();

    return iResult;
}

// Address: 0x0006C87E
// Address: 0x0006C87E
intptr_t objectparallellineup(ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvBasisObject = pvScriptObject16001D;
    int *piPositionBlock = GetMapPositionBlock(pvBasisObject);
    IntPoint *precAngles = GetAngleTripleOfObject(pvBasisObject);

    return PerformParallelLineup(pvObject, (precAngles->iY + iAngle) & 0x7FF,
                                 iOffsetX + piPositionBlock[0], piPositionBlock[1],
                                 iOffsetZ + piPositionBlock[2]);
}

// Address: 0x0006C8F4
// Address: 0x0006C8F4
intptr_t objectpickuplineup(ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvBasisObject = pvScriptObject16001D;
    int *piPositionBlock = GetMapPositionBlock(pvBasisObject);
    IntPoint *precAngles = GetAngleTripleOfObject(pvBasisObject);

    return PerformPickupLineup(pvObject, (precAngles->iY + iAngle) & 0x7FF,
                               iOffsetX + piPositionBlock[0], piPositionBlock[1],
                               iOffsetZ + piPositionBlock[2]);
}

// Address: 0x0006C96A
// Address: 0x0006C96A
int PerformParallelLineup(ObjectRecord *pvObject, int iBaseAngle, int iX, int iUnused, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFaceAngle;
    int iTargetAngle;
    int iAngleDelta;

    (void)iUnused;

    if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
    {
        bScriptRunState16001C = 6;
        return FALSE;
    }

    StepTiltAngleTowardsFlat(pvObject);

    if (IsSlave(pvObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    iFaceAngle = ((iBaseAngle & 0x7FF) + 1024) & 0x7FF;

    if (abs(AngleDifference(pvObject->recAngle.iY, iFaceAngle)) <= 768)
    {
        if (turntoangle(pvObject, iFaceAngle))
        {
            return TRUE;
        }

        if (MoveObjectToPositionWithinFrameMovementStep(pvObject, iX, iZ) == 1)
        {
            bCharacterMovedLeft1A4DF9 = TRUE;
            bCharacterMovedRight1A4DFA = TRUE;
            bCharacterMovedForward1A4DFB = TRUE;
            bCharacterMovedBackward1A4DFC = TRUE;

            if (EnsureAiAnimationGroup(pvObject) == TRUE)
            {
                return FALSE;
            }

            return TRUE;
        }

        iTargetAngle = -AngleFromPositionDelta(iX - pvObject->recPosition.iX, iZ - pvObject->recPosition.iZ) & 0x7FF;
        iAngleDelta = (pvObject->recAngle.iY - iTargetAngle) & 0x7FF;

        if ((unsigned int)iAngleDelta <= 1792 && iAngleDelta > 256)
        {
            if (iAngleDelta > 768)
            {
                if (iAngleDelta > 1280)
                {
                    if (movepos(pvObject, iX, 0, iZ))
                    {
                        StepCharacterLeftTowardsPosition(pvObject, iX, iZ);
                    }
                }
                else if (movepos(pvObject, iX, 0, iZ))
                {
                    StepCharacterBackwardTowardsPosition(pvObject, iX, iZ);
                }
            }
            else if (movepos(pvObject, iX, 0, iZ))
            {
                StepCharacterRightTowardsPosition(pvObject, iX, iZ);
            }
        }
        else if (movepos(pvObject, iX, 0, iZ))
        {
            StepCharacterForwardTowardsPosition(pvObject, iX, iZ);
        }

        if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
        {
            bScriptRunState16001C = 6;
            pvObject->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    turntoangle(pvObject, (iFaceAngle + 1024) & 0x7FF);

    if (movepos(pvObject, iX, 0, iZ) == FALSE || StepCharacterBackwardTowardsPosition(pvObject, iX, iZ))
    {
        if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
        {
            bScriptRunState16001C = 6;
            pvObject->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    if (turntoangle(pvObject, iFaceAngle))
    {
        return TRUE;
    }

    bCharacterMovedLeft1A4DF9 = TRUE;
    bCharacterMovedRight1A4DFA = TRUE;
    bCharacterMovedForward1A4DFB = TRUE;
    bCharacterMovedBackward1A4DFC = TRUE;

    if (EnsureAiAnimationGroup(pvObject) == TRUE)
    {
        return FALSE;
    }

    return TRUE;
}

// Address: 0x0006CC9D
// Address: 0x0006CC9D
intptr_t playerfacetalk(ObjectRecord *pvTargetObject, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer;
    IntPoint recPosition;
    int iBaseAngle;
    int iTargetAngle;
    int iAngleDelta;

    pvPlayer = pvPlayerObject;
    recPosition.iX = 0;
    recPosition.iY = 0;
    recPosition.iZ = iDistance;

    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvTargetObject->recAnimation.rgfltMatrix2C);
    recPosition.iX += pvTargetObject->recPosition.iX;
    recPosition.iZ += pvTargetObject->recPosition.iZ;

    StepTiltAngleTowardsFlat(pvPlayer);

    if (IsSlave(pvPlayer))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    iBaseAngle = ((pvTargetObject->recAngle.iY & 0x7FF) + 1024) & 0x7FF;

    if (MoveObjectToPositionWithinFrameMovementStep(pvPlayer, recPosition.iX, recPosition.iZ) == TRUE)
    {
        if (turntoangle(pvPlayer, iBaseAngle))
        {
            return TRUE;
        }

        bCharacterMovedLeft1A4DF9 = TRUE;
        bCharacterMovedRight1A4DFA = TRUE;
        bCharacterMovedForward1A4DFB = TRUE;
        bCharacterMovedBackward1A4DFC = TRUE;

        if (EnsureAiAnimationGroup(pvPlayer) == FALSE)
        {
            return TRUE;
        }

        pvPlayer->bObjectFlags &= ~2;
        return FALSE;
    }

    if (turntoangle(pvPlayer, iBaseAngle))
    {
        return TRUE;
    }

    if (pvPlayer->iMoveFlags1CD != 0 && pvPlayer->bUnknown1D1 > 8)
    {
        bScriptRunState16001C = 6;
        pvPlayer->bObjectFlags &= ~2;
        return FALSE;
    }

    iTargetAngle = -AngleFromPositionDelta(recPosition.iX - pvPlayer->recPosition.iX,
        recPosition.iZ - pvPlayer->recPosition.iZ) & 0x7FF;
    iAngleDelta = (pvPlayer->recAngle.iY - iTargetAngle) & 0x7FF;

    if (iAngleDelta > 1792 || iAngleDelta <= 256)
    {
        if (movepos(pvPlayer, recPosition.iX, 0, recPosition.iZ)
            && StepCharacterForwardTowardsPosition(pvPlayer, recPosition.iX, recPosition.iZ) == FALSE)
        {
            if (turntoangle(pvPlayer, iBaseAngle))
            {
                return TRUE;
            }

            if (EnsureAiAnimationGroup(pvPlayer) == FALSE)
            {
                return TRUE;
            }

            pvPlayer->bObjectFlags &= ~2;
            return FALSE;
        }

        return TRUE;
    }

    if (iAngleDelta <= 768)
    {
        if (movepos(pvPlayer, recPosition.iX, 0, recPosition.iZ) == FALSE
            || StepCharacterRightTowardsPosition(pvPlayer, recPosition.iX, recPosition.iZ))
        {
            return TRUE;
        }

        if (turntoangle(pvPlayer, iBaseAngle))
        {
            return TRUE;
        }

        if (EnsureAiAnimationGroup(pvPlayer) == FALSE)
        {
            return TRUE;
        }

        pvPlayer->bObjectFlags &= ~2;
        return FALSE;
    }

    if (iAngleDelta <= 1280)
    {
        if (movepos(pvPlayer, recPosition.iX, 0, recPosition.iZ) == FALSE
            || StepCharacterBackwardTowardsPosition(pvPlayer, recPosition.iX, recPosition.iZ))
        {
            return TRUE;
        }

        if (turntoangle(pvPlayer, iBaseAngle))
        {
            return TRUE;
        }

        if (EnsureAiAnimationGroup(pvPlayer) == FALSE)
        {
            return TRUE;
        }

        pvPlayer->bObjectFlags &= ~2;
        return FALSE;
    }

    if (movepos(pvPlayer, recPosition.iX, 0, recPosition.iZ) == FALSE
        || StepCharacterLeftTowardsPosition(pvPlayer, recPosition.iX, recPosition.iZ))
    {
        return TRUE;
    }

    if (turntoangle(pvPlayer, iBaseAngle))
    {
        return TRUE;
    }

    if (EnsureAiAnimationGroup(pvPlayer) == FALSE)
    {
        return TRUE;
    }

    pvPlayer->bObjectFlags &= ~2;
    return FALSE;
}

// Address: 0x0006D060
// Address: 0x0006D060
intptr_t playerforcetalk(ObjectRecord *pvTargetObject, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPlayer;
    IntPoint recPosition;

    pvPlayer = pvPlayerObject;
    recPosition.iX = 0;
    recPosition.iY = 0;
    recPosition.iZ = iDistance;
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvTargetObject->recAnimation.rgfltMatrix2C);
    recPosition.iX += pvTargetObject->recPosition.iX;
    recPosition.iZ += pvTargetObject->recPosition.iZ;
    pvPlayer->recPosition.iX = recPosition.iX;
    pvPlayer->recPosition.iZ = recPosition.iZ;

    return FALSE;
}

// Address: 0x0006D0E5
// Address: 0x0006D0E5
int PerformPickupLineup(ObjectRecord *pvObject, int iBaseAngle, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iScriptRunFramesElapsed == 0 && ptrScriptRunHandle16000C == 0)
    {
        if (IsPositionInObjectSight(pvObject, iX, iY, iZ) == 0)
        {
            ptrScriptRunHandle16000C = TRUE;
        }
    }

    if (ptrScriptRunHandle16000C != 0)
    {
        return PerformParallelLineup(pvObject, iBaseAngle, iX, iY, iZ);
    }

    if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
    {
        bScriptRunState16001C = 6;
        return FALSE;
    }

    StepTiltAngleTowardsFlat(pvObject);

    if (IsSlave(pvObject))
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "hitask.c");
        SysExit(137);
    }

    if (turntopos(pvObject, iX, iZ))
    {
        return TRUE;
    }

    if (MoveObjectToPositionWithinFrameMovementStep(pvObject, iX, iZ) == 1)
    {
        bCharacterMovedLeft1A4DF9 = FALSE;
        bCharacterMovedRight1A4DFA = FALSE;
        bCharacterMovedForward1A4DFB = FALSE;
        bCharacterMovedBackward1A4DFC = FALSE;

        if (EnsureAiAnimationGroup(pvObject) == TRUE)
        {
            return FALSE;
        }

        return TRUE;
    }

    if (movepos(pvObject, iX, 0, iZ) && StepCharacterForwardTowardsPosition(pvObject, iX, iZ) == FALSE)
    {
        bCharacterMovedLeft1A4DF9 = FALSE;
        bCharacterMovedRight1A4DFA = FALSE;
        bCharacterMovedForward1A4DFB = FALSE;
        bCharacterMovedBackward1A4DFC = FALSE;

        if (EnsureAiAnimationGroup(pvObject) == TRUE)
        {
            return FALSE;
        }

        return TRUE;
    }

    if (pvObject->iMoveFlags1CD != 0 && pvObject->bUnknown1D1 > 8)
    {
        bScriptRunState16001C = 6;
        pvObject->bObjectFlags &= ~2;
        return FALSE;
    }

    return TRUE;
}

// Address: 0x0006D8FD
// Address: 0x0006D8FD
int StepCharacterLeftTowardsPosition(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    AiAnimationRecord recSavedAiAnimation;
    int iDistance;
    int iTargetAngle;
    int iAngleDelta;

    iDistance = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);
    (void)iDistance;

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;
    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));
    MoveLeft(pvObject, 1);

    iTargetAngle = -AngleFromPositionDelta(iX - pvObject->recPosition.iX, iZ - pvObject->recPosition.iZ) & 0x7FF;
    iAngleDelta = (pvObject->recAngle.iY - iTargetAngle) & 0x7FF;

    if (iAngleDelta < 1792 && iAngleDelta > 1280)
    {
        return TRUE;
    }

    bCharacterMovedLeft1A4DF9 = FALSE;
    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    return FALSE;
}

// Address: 0x0006DA6E
// Address: 0x0006DA6E
int StepCharacterRightTowardsPosition(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    AiAnimationRecord recSavedAiAnimation;
    int iDistance;
    int iTargetAngle;
    int iAngleDelta;

    iDistance = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);
    (void)iDistance;

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;
    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));
    MoveRight(pvObject, 1);

    iTargetAngle = -AngleFromPositionDelta(iX - pvObject->recPosition.iX, iZ - pvObject->recPosition.iZ) & 0x7FF;
    iAngleDelta = (pvObject->recAngle.iY - iTargetAngle) & 0x7FF;

    if (iAngleDelta > 256 && iAngleDelta < 768)
    {
        return TRUE;
    }

    bCharacterMovedRight1A4DFA = FALSE;
    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    return FALSE;
}

// Address: 0x0006DBDF
// Address: 0x0006DBDF
int StepCharacterForwardTowardsPosition(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    AiAnimationRecord recSavedAiAnimation;
    int iTargetAngle;
    int iAngleDelta;

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;
    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));
    WalkForward(pvObject, 1);

    iTargetAngle = -AngleFromPositionDelta(iX - pvObject->recPosition.iX, iZ - pvObject->recPosition.iZ) & 0x7FF;
    iAngleDelta = (pvObject->recAngle.iY - iTargetAngle) & 0x7FF;

    if (iAngleDelta > 1792 || iAngleDelta < 256)
    {
        return TRUE;
    }

    bCharacterMovedForward1A4DFB = FALSE;
    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    return FALSE;
}

// Address: 0x0006DD33
// Address: 0x0006DD33
int StepCharacterBackwardTowardsPosition(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    AiAnimationRecord recSavedAiAnimation;
    int iOldDistance;

    iOldDistance = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;
    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));
    WalkBackward(pvObject, 1);

    if (Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ) <= iOldDistance)
    {
        return TRUE;
    }

    bCharacterMovedBackward1A4DFC = FALSE;
    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    return FALSE;
}

// Address: 0x0006E6B2
void SaveOrRestoreModelPosition(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsModelStepClear(pvObject) != 0)
    {
        pvObject->recUnknown108 = pvObject->recPosition;
    }
    else
    {
        pvObject->recPosition = pvObject->recUnknown108;
    }
}

// Address: 0x0006E704
// Address: 0x0006E704
int MoveCharacterForward(ObjectRecord *pvObject, int iSpeed, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iRunCounter;

    if (pvObject->bWeaponState != 0
        || pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15
        || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0
        || pvObject->bSlideFlag != 0
        || pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (((pvObject->bMoveState >> 4) & 3) < 3 && IsForwardStepClear(pvObject) == 0)
    {
        return 0;
    }

    pvObject->bTravelDirection = 2;
    bCharacterMovedForward1A4DFB = 1;
    iAngle = pvObject->recAngle.iY;
    iRunCounter = (pvObject->bMoveState >> 4) & 3;

    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0xCF;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 4);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}
