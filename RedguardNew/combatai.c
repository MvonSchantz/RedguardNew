
#include "redguard.h"
#include "combatai.h"

#include "3dobjman.h"
#include "animate.h"
#include "collide.h"
#include "combat.h"
#include "dialog.h"
#include "gentask.h"
#include "main.h"
#include "map.h"
#include "message.h"
#include "node.h"
#include "object.h"
#include "player.h"
#include "speed.h"
#include "task.h"
#include "vector.h"
#include "WatcomEmulation.h"

#include <stdlib.h>

// Address: 0x001F7354
int iCombatPassTimerTick1F7354;

// Address: 0x001F7358
int iCombatPassTargetDistance1F7358;

// Address: 0x001F735C
int iCombatPassFrameStep1F735C;

// Address: 0x0009F9E2
int GetCombatantAngleAtTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, ObjectRecord *pvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recTargetToObject;
    IntPoint recTargetToAttacker;
    int iObjectAngle;

    if (pvAttacker == NULL)
    {
        return COMBAT_SPACING_NO_ATTACKER_ANGLE;
    }

    SubtractVectors(&recTargetToObject.iX, &pvTarget->recPosition.iX, &pvObject->recPosition.iX);
    SubtractVectors(&recTargetToAttacker.iX, &pvTarget->recPosition.iX, &pvAttacker->recPosition.iX);
    ScaleVectorByPowerOfTwo(&recTargetToObject.iX, -8);
    ScaleVectorByPowerOfTwo(&recTargetToAttacker.iX, -8);

    iObjectAngle = GetAngleTripleFromDirection(&recTargetToObject)->iY;

    return AngleDifference(iObjectAngle, GetAngleTripleFromDirection(&recTargetToAttacker)->iY);
}

// Address: 0x0009FA96
int RunCombatAttackerSpacingMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;
    ObjectRecord *pvNearestAttacker;
    ObjectRecord *pvSecondNearestAttacker;
    int iNearestDistance;
    int iDistance;
    int iNearestAngle;
    int iSecondNearestAngle;

    pvNearestAttacker = NULL;
    pvSecondNearestAttacker = NULL;
    iNearestDistance = 0xFFFF;

    for (pvAttacker = FindCombatAttackerOfObject(pvObject->pvCombat->pvTargetObject);
         pvAttacker != NULL;
         pvAttacker = FindEngagedAttackerInChainFrom(pvObject->pvCombat->pvTargetObject, pvAttacker))
    {
        if (pvAttacker == pvObject)
        {
            continue;
        }

        iDistance = GetMapPlanDistanceBetweenObjects(pvObject, pvAttacker);
        if (iDistance < iNearestDistance)
        {
            iNearestDistance = iDistance;
            pvSecondNearestAttacker = pvNearestAttacker;
            pvNearestAttacker = pvAttacker;
        }
    }

    if (pvNearestAttacker != NULL)
    {
        iNearestAngle = GetCombatantAngleAtTarget(pvObject, pvObject->pvCombat->pvTargetObject, pvNearestAttacker);
    }
    else
    {
        iNearestAngle = COMBAT_SPACING_NO_ATTACKER_ANGLE;
    }

    if (pvSecondNearestAttacker != NULL)
    {
        iSecondNearestAngle = GetCombatantAngleAtTarget(pvObject, pvObject->pvCombat->pvTargetObject, pvSecondNearestAttacker);
    }
    else
    {
        iSecondNearestAngle = COMBAT_SPACING_NO_ATTACKER_ANGLE;
    }

    if (abs(iNearestAngle) >= iNonEngagedSpacing)
    {
        if (abs(iSecondNearestAngle) < iNonEngagedSpacing
            && iNonEngagedSpacing / 2 < abs(iNearestAngle))
        {
            if (iSecondNearestAngle < 0)
            {
                MoveRight(pvObject, 1);
            }
            else
            {
                MoveLeft(pvObject, 1);
            }
            return TRUE;
        }
    }
    else
    {
        if (iNonEngagedSpacing / 3 < abs(iSecondNearestAngle))
        {
            if (iNearestAngle < 0)
            {
                MoveRight(pvObject, 1);
            }
            else
            {
                MoveLeft(pvObject, 1);
            }
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x0009FE19
int IsTargetDistanceInsideAttackSlotRange(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDistance = GetMapDistanceBetweenObjects(pvObject, pvTarget);

    return iAttackSlot != -1
        && iDistance < pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iMaxRange
        && iDistance > pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iMinRange;
}

// Address: 0x0009FEA2
int PickRandomObjectAttackSlot(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAttackSlot = 0;
    int iRandomSlot = COMBAT_AI_RANDOM_ATTACK_SLOT_COUNT * rand_() / 0x7FFF;

    if (pvObject->pvCombat->rgpAttack[iRandomSlot] != NULL
        && IsTargetDistanceInsideAttackSlotRange(pvObject, pvObject->pvCombat->pvTargetObject, iRandomSlot) == 1)
    {
        iAttackSlot = iRandomSlot;
    }

    return iAttackSlot;
}

// Address: 0x000A0045
int PickFastestCollidingObjectAttackSlot(ObjectRecord *pvObject, int *piAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAttackSlot;
    int iBestCollideFrame = COMBAT_AI_NO_COLLIDE_FRAME;
    int iPickedAttackSlot = -1;

    for (iAttackSlot = 0; iAttackSlot < COMBAT_AI_ATTACK_SLOT_COUNT; iAttackSlot++)
    {
        if (pvObject->pvCombat->rgpAttack[iAttackSlot] != NULL
            && IsTargetDistanceInsideAttackSlotRange(pvObject, pvObject->pvCombat->pvTargetObject, iAttackSlot) == 1
            && pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iFirstCollideFrame < iBestCollideFrame)
        {
            iBestCollideFrame = pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iFirstCollideFrame;
            iPickedAttackSlot = iAttackSlot;
        }
    }

    if (iPickedAttackSlot == 6 || iPickedAttackSlot == 7 || iPickedAttackSlot == 8)
    {
        iPickedAttackSlot = COMBAT_AI_ATTACK_SLOT_FALLBACK;
    }

    if (iPickedAttackSlot == -1)
    {
        return FALSE;
    }

    *piAttackSlot = iPickedAttackSlot;
    return TRUE;
}

// Address: 0x0009FF21
int PickFastestCollidingObjectAttackSlotForDefendingTarget(ObjectRecord *pvObject, int *piAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAttackSlot;
    int iBestCollideFrame = COMBAT_AI_NO_COLLIDE_FRAME;
    int iPickedAttackSlot = -1;

    for (iAttackSlot = 0; iAttackSlot < COMBAT_AI_ATTACK_SLOT_COUNT; iAttackSlot++)
    {
        if (pvObject->pvCombat->rgpAttack[iAttackSlot] != NULL
            && IsTargetDistanceInsideAttackSlotRange(pvObject, pvObject->pvCombat->pvTargetObject, iAttackSlot) == 1
            && GetAttackDataDefenseIndexOfCurrentAttackIfCombatField038IsValid(pvObject)
                != pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iDefense - 1
            && pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iFirstCollideFrame < iBestCollideFrame)
        {
            iBestCollideFrame = pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[0]->iFirstCollideFrame;
            iPickedAttackSlot = iAttackSlot;
        }
    }

    if (iPickedAttackSlot == 6 || iPickedAttackSlot == 7 || iPickedAttackSlot == 8)
    {
        iPickedAttackSlot = COMBAT_AI_ATTACK_SLOT_FALLBACK;
    }

    if (iPickedAttackSlot == -1)
    {
        return FALSE;
    }

    *piAttackSlot = iPickedAttackSlot;
    return TRUE;
}

// Address: 0x000A0140
int PickObjectAttackSlot(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    int iAttackSlot = PickRandomObjectAttackSlot(pvObject);
    int iSlot;
    int iBestCollideFrame = COMBAT_AI_NO_COLLIDE_FRAME;
    int iBestDamage = 0;

    for (iSlot = 0; iSlot < COMBAT_AI_RANDOM_ATTACK_SLOT_COUNT; iSlot++)
    {
        if (pvCombat->rgpAttack[iSlot] != NULL
            && IsTargetDistanceInsideAttackSlotRange(pvObject, pvCombat->pvTargetObject, iSlot) == 1
            && IsAttackSlotArcCoveringTarget(pvObject, pvCombat->pvTargetObject, iSlot) == 1
            && TestAttackElevationAgainstTarget(pvObject, pvCombat->pvTargetObject, iSlot, NULL) == 1)
        {
            if (AreObjectAndCombatTargetFacingSameDirection(pvObject) != 1 && IsObjectCombatTargetArmed(pvObject) != FALSE)
            {
                pvCombat->iAggression = 129 - pvObject->pvFamily->Flags.bUnknown3A;
                if (pvCombat->rgpAttack[iSlot]->rgpAttackData[0]->iFirstCollideFrame < iBestCollideFrame
                    && (GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iAttackSkill == 0)
                {
                    iBestCollideFrame = pvCombat->rgpAttack[iSlot]->rgpAttackData[0]->iFirstCollideFrame;
                }
            }
            else if (pvCombat->rgpAttack[iSlot]->iTotalDamage > iBestDamage
                     && (GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iAttackSkill == 0)
            {
                iBestDamage = pvCombat->rgpAttack[iSlot]->iTotalDamage;
                iAttackSlot = iSlot;
            }
        }
    }

    return iAttackSlot;
}

// Address: 0x000A031A
int IsObjectCombatTargetArmed(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return IsHoldingWeapon(pvObject->pvCombat->pvTargetObject) != FALSE
        || GetDialogWeaponDrawnFlag(pvObject->pvCombat->pvTargetObject) != FALSE;
}

// Address: 0x000A0372
int IsObjectFacingTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDirection;
    IntPoint *precTriple;
    int iAngleDifference;

    recDirection.iX = (pvTarget->recPosition.iX - pvObject->recPosition.iX) >> 8;
    recDirection.iY = (pvTarget->recPosition.iY - pvObject->recPosition.iY) >> 8;
    recDirection.iZ = (pvTarget->recPosition.iZ - pvObject->recPosition.iZ) >> 8;

    precTriple = GetAngleTripleFromDirection(&recDirection);
    iAngleDifference = AngleDifference(pvObject->recAngle.iY, (1024 - precTriple->iY) & 0x7FF);

    return abs(iAngleDifference) < 256;
}

// Address: 0x000A0426
int AreObjectAndCombatTargetFacingEachOther(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDirection;
    ObjectRecord *pvTarget;
    int iAngleDifference;

    pvTarget = pvObject->pvCombat->pvTargetObject;

    recDirection.iX = pvObject->recPosition.iX - pvTarget->recPosition.iX;
    recDirection.iY = pvObject->recPosition.iY - pvTarget->recPosition.iY;
    recDirection.iZ = pvObject->recPosition.iZ - pvTarget->recPosition.iZ;

    GetAngleTripleFromDirection(&recDirection);

    iAngleDifference = AngleDifference(pvObject->recAngle.iY, pvTarget->recAngle.iY);

    return abs(iAngleDifference) > COMBAT_AI_TARGET_FACING_ANGLE_GATE;
}

// Address: 0x000A04FB
int AreObjectAndCombatTargetFacingSameDirection(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDirection;
    ObjectRecord *pvTarget;
    int iAngleDifference;

    pvTarget = pvObject->pvCombat->pvTargetObject;

    recDirection.iX = pvObject->recPosition.iX - pvTarget->recPosition.iX;
    recDirection.iY = pvObject->recPosition.iX - pvTarget->recPosition.iX;
    recDirection.iZ = pvObject->recPosition.iX - pvTarget->recPosition.iX;

    GetAngleTripleFromDirection(&recDirection);

    iAngleDifference = AngleDifference(pvObject->recAngle.iY, pvTarget->recAngle.iY);

    return abs(iAngleDifference) < COMBAT_AI_TARGET_SAME_DIRECTION_ANGLE_GATE;
}

// Address: 0x000A06DD
int MoveObjectTowardCombatTarget(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

    iResult = (int)turntopos(pvObject, pvObject->pvCombat->recLastGoodPos28.iX, pvObject->pvCombat->recLastGoodPos28.iZ);
    if (iResult == 0)
    {
        iResult = (int)atpos(pvObject,
                                   pvObject->pvCombat->recLastGoodPos28.iX,
                                   pvObject->pvCombat->recLastGoodPos28.iY,
                                   pvObject->pvCombat->recLastGoodPos28.iZ);
        if (iResult == 0)
        {
            if (iCombatPassTargetDistance1F7358 <= COMBAT_AI_TARGET_DISTANCE_WALK)
            {
                return (int)MoveForward(pvObject, 1);
            }
            return (int)WalkForward(pvObject, 1);
        }
    }
    return iResult;
}

// Address: 0x000A067B
int IsAnyObjectDefendEntryInUse(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;

    for (iIndex = 0; iIndex < DEFEND_SLOT_COUNT; iIndex++)
    {
        if (pvObject->pvCombat->rgpDefend[iIndex]->bInUse == TRUE)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Address: 0x000A0773
void RunObjectCombatDefendMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    ObjectRecord *pvTarget;
    DefendEntry *pvDefendEntry;
    unsigned char bAnimationFlags;
    int iCollideFrameDelta;
    int iDefendFrameDelta;
    int iDefenseIndex;
    int iDefendStartFrame;
    int iDefendEndFrame;
    int iRandomFrames;

    if (IsHoldingWeapon(pvObject) != FALSE)
    {
        pvTarget = pvCombat->pvTargetObject;
        if (iCombatPassTargetDistance1F7358 > pvTarget->pvCombat->iAttackMinRange
            && iCombatPassTargetDistance1F7358 < pvTarget->pvCombat->iAttackMaxRange
            && AreObjectAndCombatTargetFacingEachOther(pvObject) == TRUE)
        {
            if (GetCombatField038(pvTarget) != COMBAT_MODE_NONE
                && GetCombatField038(pvTarget) != COMBAT_MODE_DEFEND
                && GetCombatField038(pvObject) == COMBAT_MODE_NONE
                && IsAnyObjectDefendEntryInUse(pvObject) != FALSE
                && (pvTarget->pvCombat->bDialogFlags & DIALOG_STATE_FLAG_DRAWING) == 0)
            {
                iCollideFrameDelta = GetAttackDataFirstCollideFrameOfCurrentAttack(pvTarget) - GetAiAnimationProgramCounter(pvTarget);
                iDefendFrameDelta = GetAttackDataFirstDefendFrameOfCurrentAttack(pvTarget) - GetAiAnimationProgramCounter(pvTarget);
                iDefenseIndex = GetAttackDataDefenseIndexOfCurrentAttackIfCombatField038IsValid(pvTarget);
                pvDefendEntry = pvCombat->rgpDefend[iDefenseIndex];
                iDefendStartFrame = pvDefendEntry->iFirstCollideFrame;
                iDefendEndFrame = pvDefendEntry->iFirstCollideFrame + pvDefendEntry->iCollideDuration;

                if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iDefenseSkill > 1)
                {
                    iRandomFrames = 5 * ((rand_() * pvCombat->iDefenseSkill) / 0x7FFF) / pvCombat->iDefenseSkill;
                    if (iDefendStartFrame + iRandomFrames < iCollideFrameDelta)
                    {
                        iRandomFrames = 5 * ((rand_() * pvCombat->iDefenseSkill) / 0x7FFF) / pvCombat->iDefenseSkill;
                        if (iCollideFrameDelta + iRandomFrames < iDefendEndFrame)
                        {
                            bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                            pvCombat->bDialogFlags &= (unsigned char)~0x03;
                            pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | DIALOG_STATE_FLAG_DEFEND_ANIMATION);
                            SetCombatDefendIndex(pvObject, iDefenseIndex);
                            StartCombatMode9(pvObject);
                            pvTarget->pvCombat->bDialogFlags |= DIALOG_STATE_FLAG_DRAWING;
                        }
                    }
                }
                else if (iDefendStartFrame >= iDefendFrameDelta && iDefendFrameDelta > 0
                         || iDefendEndFrame <= iDefendFrameDelta
                         || iDefendStartFrame >= iCollideFrameDelta
                         || iDefendEndFrame <= iCollideFrameDelta)
                {
                    if (GetCombatField048(pvTarget) == 4 || GetCombatField048(pvTarget) == 3)
                    {
                        if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % 2 != 0)
                        {
                            MoveLeft(pvObject, 1);
                        }
                        else
                        {
                            MoveRight(pvObject, 1);
                        }
                    }
                    else
                    {
                        MoveBackward(pvObject, 1);
                    }
                }
                else
                {
                    bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                    pvCombat->bDialogFlags &= (unsigned char)~0x03;
                    pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | DIALOG_STATE_FLAG_DEFEND_ANIMATION);
                    SetCombatDefendIndex(pvObject, iDefenseIndex);
                    StartCombatMode9(pvObject);
                    pvTarget->pvCombat->bDialogFlags |= DIALOG_STATE_FLAG_DRAWING;
                }
            }
        }
    }
}

// Address: 0x000A0B15
void RunObjectCombatAttackMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    unsigned char bAnimationFlags;
    int iAttackSlot;
    int iCollideFrame;
    int iCollideEndFrame;

    if (IsHoldingWeapon(pvObject) != FALSE && iPlayerFlag1A38B1 == 0)
    {
        if (GetCombatField038(pvObject) == COMBAT_MODE_NONE)
        {
            if (IsObjectFacingTarget(pvObject, pvObject->pvCombat->pvTargetObject) != 0
                && iCombatPassTargetDistance1F7358 < pvCombat->iAttackMaxRange)
            {
                if (AreObjectAndCombatTargetFacingSameDirection(pvObject) == 1 || IsObjectCombatTargetArmed(pvObject) == FALSE)
                {
                    pvCombat->iAggression = 1;
                }
                else
                {
                    pvCombat->iAggression = 129 - pvObject->pvFamily->Flags.bUnknown3A;
                }

                if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iAttackSkill == 0)
                {
                    if (GetCombatField038(pvObject->pvCombat->pvTargetObject) != COMBAT_MODE_NONE
                        && GetCombatField038(pvObject->pvCombat->pvTargetObject) != COMBAT_MODE_DEFEND)
                    {
                        iCollideFrame = GetAttackDataFirstCollideFrameOfCurrentAttack(pvObject->pvCombat->pvTargetObject);
                        iCollideEndFrame = GetAttackDataCollideDurationOfCurrentAttack(pvObject->pvCombat->pvTargetObject) + iCollideFrame;
                        if (GetAiAnimationProgramCounter(pvObject->pvCombat->pvTargetObject) > iCollideEndFrame)
                        {
                            bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                            pvCombat->bDialogFlags &= (unsigned char)~0x03;
                            pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | DIALOG_STATE_FLAG_ATTACK_ANIMATION);
                            if (PickFastestCollidingObjectAttackSlot(pvObject, &iAttackSlot) != 0)
                            {
                                if (TestAttackElevationAgainstTarget(pvObject, pvObject->pvCombat->pvTargetObject, iAttackSlot, NULL) != 0)
                                {
                                    StartObjectCombatMode(pvObject, iAttackSlot, iAttackSlot, 0);
                                }
                            }
                        }
                    }
                    else if (GetCombatField038(pvObject->pvCombat->pvTargetObject) == COMBAT_MODE_DEFEND)
                    {
                        if (PickFastestCollidingObjectAttackSlotForDefendingTarget(pvObject, &iAttackSlot) != 0)
                        {
                            if (TestAttackElevationAgainstTarget(pvObject, pvObject->pvCombat->pvTargetObject, iAttackSlot, NULL) != 0)
                            {
                                StartObjectCombatMode(pvObject, iAttackSlot, iAttackSlot, 0);
                            }
                        }
                    }
                }

                if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iAggression == 0)
                {
                    bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                    pvCombat->bDialogFlags &= (unsigned char)~0x03;
                    pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | DIALOG_STATE_FLAG_ATTACK_ANIMATION);
                    iAttackSlot = PickObjectAttackSlot(pvObject);
                    if (TestAttackElevationAgainstTarget(pvObject, pvObject->pvCombat->pvTargetObject, iAttackSlot, NULL) != 0)
                    {
                        StartObjectCombatMode(pvObject, iAttackSlot, iAttackSlot, 0);
                    }
                }
            }
        }
        else
        {
            if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iAggression == 0)
            {
                if (GetCombatField048(pvObject) == 0)
                {
                    bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                    pvCombat->bDialogFlags &= (unsigned char)~0x03;
                    pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | DIALOG_STATE_FLAG_ATTACK_ANIMATION);
                    StartObjectCombatMode(pvObject, 1, (intptr_t)pvCombat, 0);
                }
                else if (GetCombatField048(pvObject) == 1)
                {
                    bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                    pvCombat->bDialogFlags &= (unsigned char)~0x03;
                    pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | DIALOG_STATE_FLAG_ATTACK_ANIMATION);
                    StartObjectCombatMode(pvObject, 2, (intptr_t)pvCombat, 0);
                }
            }
        }
    }
}

// Address: 0x000A11B6
void RunObjectCombatRangeMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMinRange;
    int iMaxRange;
    int iMidRange;
    int iStepDivisor;
    int iRandomPercent;
    int iRandomStep;

    if (GetCombatField038(pvObject) != COMBAT_MODE_NONE)
    {
        return;
    }

    iMinRange = pvObject->pvCombat->iAttackMinRange;
    iMaxRange = pvObject->pvCombat->iAttackMaxRange;
    iMidRange = pvObject->pvCombat->iIdealRange;
    iStepDivisor = pvObject->pvCombat->iTwitchiness;

    if (GetCombatField145(pvObject) == FALSE)
    {
        iMinRange = 30000;
        iMaxRange *= 3;
        iRandomPercent = 100 * rand_() / 0x7FFF;
        iMidRange = iRandomPercent * GetCombatSerial(pvObject) + 3 * iMidRange;
        iRandomPercent = 10 * rand_() / 0x7FFF;
        iStepDivisor = iRandomPercent * GetCombatSerial(pvObject) + 2 * iStepDivisor;
    }

    if (abs(TurnObjectToFaceObject(pvObject, pvObject->pvCombat->pvTargetObject)) >= COMBAT_AI_RANGE_ANGLE_GATE)
    {
        return;
    }

    if (iCombatPassTargetDistance1F7358 < iMinRange)
    {
        if (IsBackStepClear(pvObject) == 1)
        {
            MoveBackward(pvObject, 1);
        }
        else if (IsRightStepClear(pvObject) == 1)
        {
            MoveRight(pvObject, 1);
        }
        else if (IsLeftStepClear(pvObject) == 1)
        {
            MoveLeft(pvObject, 1);
        }
    }
    else if (3 * iMaxRange < iCombatPassTargetDistance1F7358)
    {
        if (AiAnimationGroupIsLoaded(pvObject, ANIM_FIGHT_RUN) != 0)
        {
            WalkForward(pvObject, 1);
        }
    }
    else if (iMidRange + (iMaxRange - iMidRange) / 2 < iCombatPassTargetDistance1F7358)
    {
        if (AiAnimationGroupIsLoaded(pvObject, ANIM_FIGHT_FORW) != 0
            && iCombatPassTargetDistance1F7358 - RunCombatMoveForwardMeasure(pvObject, 1) >= iMidRange)
        {
            MoveForward(pvObject, 1);
            GetMapPlanDistanceBetweenObjects(pvObject, pvObject->pvCombat->pvTargetObject);
        }
    }
    else if (RunCombatAttackerSpacingMeasure(pvObject) == FALSE
             && (GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % iStepDivisor == 1)
    {
        iRandomStep = 20 * rand_() / 0x7FFF;
        if (iRandomStep < 16)
        {
            if (IsBackStepClear(pvObject) == 1)
            {
                MoveBackward(pvObject, 1);
            }
        }
        else if (iRandomStep < 18)
        {
            if (IsRightStepClear(pvObject) == 1)
            {
                MoveRight(pvObject, 1);
            }
        }
        else
        {
            if (IsLeftStepClear(pvObject) == 1)
            {
                MoveLeft(pvObject, 1);
            }
        }
    }

    AddObjectToMapRemapQueue(pvObject);
}

// Address: 0x000A145F
void RunObjectCombatAiMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    ObjectRecord *pvAttacker;
    ObjectRecord *pvEngagedAttacker;
    ObjectRecord *pvArmedAttacker;
    int iRandomPercent;

    iCombatPassTimerTick1F7354 = recFrameTimingState1EEBF4.iTimerTick;
    iCombatPassFrameStep1F735C = recFrameRateState1A461C.iFrameStep;

    if (pvObject->bAiType == 6 && IsDead(pvObject) == FALSE)
    {
        pvCombat = pvObject->pvCombat;
        if (pvCombat != NULL)
        {
            if (IsObjectEngagedInCombat(pvCombat->pvTargetObject) == FALSE)
            {
                pvCombat->pvTargetObject = GetCombatTargetPlayerObject();
                pvCombat->recLastGoodPos28 = pvCombat->pvTargetObject->recPosition;
            }

            iCombatPassTargetDistance1F7358 = GetMapDistanceBetweenObjects(pvObject, pvCombat->pvTargetObject);
            if (iCombatPassTargetDistance1F7358 >= COMBAT_AI_TARGET_DISTANCE_CLEAR)
            {
                pvCombat->iCombatTargetHitCount = 0;
            }
            else
            {
                pvCombat->iCombatTargetHitCount++;
            }

            if (IsObjectCombatTargetInSight(pvObject) == TRUE)
            {
                pvCombat->recLastGoodPos28 = pvCombat->pvTargetObject->recPosition;
                if (RunObjectCombatPass(pvObject, -1) == 0)
                {
                    if (FollowUpObjectDefendState(pvObject, -1) == 0)
                    {
                        if (GetCombatField145(pvObject) == TRUE)
                        {
                            if (GetCombatField139(pvObject) < 0)
                            {
                                if (FindArmedAttackerInChainAroundObject(pvObject, &pvAttacker) == TRUE)
                                {
                                    if (GetMapDistanceBetweenObjects(pvAttacker, pvPlayerObject) < 3 * pvAttacker->pvCombat->iAttackMaxRange)
                                    {
                                        sendmessage(pvObject, pvAttacker, 0xd002);
                                        RunObjectTauntOfType(pvObject, TAUNT_TYPE_ASK_FOR_HELP);
                                        SetCombatField145(pvObject, 0);
                                    }
                                }
                            }
                            RunObjectCombatRangeMeasure(pvObject);
                            RunObjectCombatDefendMeasure(pvObject);
                            RunObjectCombatAttackMeasure(pvObject);
                            iRandomPercent = 100 * rand_() / 0x7FFF;
                            if (iRandomPercent < 2)
                            {
                                RunObjectTauntOfType(pvObject, TAUNT_TYPE_DEMAND_SURRENDER);
                            }
                        }
                        else
                        {
                            if (FindEngagedCombatAttackerInMapChain(pvCombat->pvTargetObject, &pvEngagedAttacker) != 0)
                            {
                                if (pvCombat->iCombatTargetHitCount > COMBAT_AI_TARGET_HIT_COUNT_TAUNT_LIMIT)
                                {
                                    sendmessage(pvObject, pvEngagedAttacker, 0xd003);
                                    RunObjectTauntOfType(pvObject, TAUNT_TYPE_CLAIM_TARGET);
                                }
                            }
                            else
                            {
                                SetCombatField145(pvObject, 1);
                            }
                            RunObjectCombatRangeMeasure(pvObject);
                            iRandomPercent = 100 * rand_() / 0x7FFF;
                            if (iRandomPercent < 2)
                            {
                                if (((iMainLoopFrame1E9F78 + GetCombatSerial(pvObject)) & 0x01) != 0)
                                {
                                    RunObjectTauntOfType(pvObject, TAUNT_TYPE_CLAIM_TARGET);
                                }
                                else
                                {
                                    RunObjectTauntOfType(pvObject, TAUNT_TYPE_DEMAND_SURRENDER);
                                }
                            }
                        }
                    }
                }
            }
            else
            {
                if (GetCombatField145(pvObject) == TRUE)
                {
                    if (FindArmedAttackerInChainAroundObject(pvObject, &pvArmedAttacker) == TRUE)
                    {
                        sendmessage(pvObject, pvArmedAttacker, 0xd002);
                    }
                    SetCombatField145(pvObject, 0);
                }
                MoveObjectTowardCombatTarget(pvObject);
            }
        }
    }
}

// Address: 0x000A174F
int IsObjectCombatTargetInSight(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvFamily->Flags.bFlag79 != 0)
    {
        return TRUE;
    }
    if (pvObject->pvFamily->Flags.bUnknown7B != 0)
    {
        return ObjectInSightRange(pvObject, pvObject->pvCombat->pvTargetObject, COMBAT_AI_TARGET_SIGHT_RANGE);
    }
    return ObjectInCombatSightRange(pvObject, pvObject->pvCombat->pvTargetObject);
}

// Address: 0x000A1B32
void RunObjectCombatCollidePass(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    CollisionList *pvSegment;
    int bSegmentHit;
    int iListIndex;
    int iRateOffset;

    pvCombat = pvObject->pvCombat;
    if (pvCombat == NULL)
    {
        return;
    }
    if (GetCombatField038(pvObject) == COMBAT_MODE_NONE || GetCombatField038(pvObject) == COMBAT_MODE_DEFEND)
    {
        return;
    }
    if (GetAiAnimationReversePlayFlag(pvObject) != 0)
    {
        return;
    }
    if (((pvCombat->bDialogFlags & 0x03) & DIALOG_STATE_FLAG_ATTACK_ANIMATION) == 0)
    {
        return;
    }
    if (IsObjectInCurrentAttackCollideFrame(pvObject) == FALSE)
    {
        if (IsObjectCurrentAttackCollideWindowPassed(pvObject) == FALSE)
        {
            return;
        }
    }

    SetCombatDialogFlagBit20(pvObject, TRUE);

    for (iListIndex = 0; iListIndex < rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]; iListIndex++)
    {
        if (rgpvPreCollideSecondObject1DDA98[iListIndex] == NULL)
        {
            continue;
        }

        if (rgpvPreCollideSecondObject1DDA98[iListIndex]->pvCombat != NULL)
        {
            if (IsObjectBlockingObjectAttack(rgpvPreCollideSecondObject1DDA98[iListIndex], pvObject) == FALSE
                && RunCurrentAttackDataCollisionTest(pvObject, rgpvPreCollideSecondObject1DDA98[iListIndex]) != FALSE)
            {
                ClearCombatDialogAnimationFlags(pvObject);
                sendmessage(pvObject, rgpvPreCollideSecondObject1DDA98[iListIndex], 0xd001);
                RunObjectTauntOfType(pvObject, TAUNT_TYPE_LANDED_HIT);
                return;
            }
            continue;
        }

        if (RunCurrentAttackDataCollisionTest(pvObject, rgpvPreCollideSecondObject1DDA98[iListIndex]) == FALSE
            || IsDead(rgpvPreCollideSecondObject1DDA98[iListIndex]) != FALSE)
        {
            continue;
        }

        if (pvObject->pvFamily->Flags.bFlag61 != 0
            && IsHoldingWeapon(pvObject) == FALSE
            && GetDialogWeaponDrawnFlag(pvObject) == FALSE)
        {
            return;
        }

        iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
        StartPannedSoundEffect(GetMapPositionBlock(pvObject), pvObject->pvFamily->Flags.bFlag56, 0, iRateOffset);
        if (rgpvPreCollideSecondObject1DDA98[iListIndex]->pvFamily->Flags.bHealth != 0)
        {
            adjusthealth(rgpvPreCollideSecondObject1DDA98[iListIndex], -GetAttackDataDamageOfCurrentAttack(pvObject), 0);
            if (health(rgpvPreCollideSecondObject1DDA98[iListIndex]) <= 0)
            {
                RunAiDeathAnimation(rgpvPreCollideSecondObject1DDA98[iListIndex], 0);
            }
        }
        ClearCombatDialogAnimationFlags(pvObject);
        return;
    }

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvSegment = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                                              &pvCombat->recLineTop10.iX,
                                              &pvCombat->recLineBot1C.iX,
                                              0);
        if (pvSegment != NULL && pvSegment != (CollisionList *)-1)
        {
            bSegmentHit = TRUE;
        }
        else
        {
            bSegmentHit = FALSE;
        }

        if (bSegmentHit != FALSE && rgpvPreCollideFirstObject1DD998[iListIndex] == NULL)
        {
            iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
            StartPannedSoundEffect(GetMapPositionBlock(pvObject), recCombatSwordClanks1F057C.iSwordClank1, 0, iRateOffset);
            if (rgbPreCollideFirstSlave1DDB98[iListIndex] == 1)
            {
                iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
                StartPannedSoundEffect(GetMapPositionBlock(pvObject), recCombatSwordClanks1F057C.iSwordClank1, 0, iRateOffset);
            }
            continue;
        }

        if (rgpvPreCollideFirstObject1DD998[iListIndex] == NULL)
        {
            continue;
        }
        if (RunCurrentAttackDataCollisionTest(pvObject, rgpvPreCollideFirstObject1DD998[iListIndex]) == FALSE)
        {
            continue;
        }
        if (IsDead(rgpvPreCollideFirstObject1DD998[iListIndex]) != FALSE)
        {
            continue;
        }
        if (pvObject->pvFamily->Flags.bFlag61 != 0
            && IsHoldingWeapon(pvObject) == FALSE
            && GetDialogWeaponDrawnFlag(pvObject) == FALSE)
        {
            continue;
        }

        iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
        StartPannedSoundEffect(GetMapPositionBlock(pvObject), pvObject->pvFamily->Flags.bFlag56, 0, iRateOffset);
        if (rgpvPreCollideFirstObject1DD998[iListIndex]->pvFamily->Flags.bHealth != 0)
        {
            adjusthealth(rgpvPreCollideFirstObject1DD998[iListIndex], -GetAttackDataDamageOfCurrentAttack(pvObject), 0);
            if (health(rgpvPreCollideFirstObject1DD998[iListIndex]) <= 0)
            {
                RunAiDeathAnimation(rgpvPreCollideFirstObject1DD998[iListIndex], 0);
            }
        }
    }
}

// Address: 0x000A1ACA
int IsObjectCurrentAttackCollideWindowPassed(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (GetAttackDataCollideDurationOfCurrentAttack(pvObject) != 0)
    {
        if (GetAiAnimationProgramCounter(pvObject) >= GetAttackDataFirstCollideFrameOfCurrentAttack(pvObject) + GetAttackDataCollideDurationOfCurrentAttack(pvObject)
            && GetCombatDialogFlagBit20(pvObject) == FALSE)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Address: 0x000A1FBD
int IsObjectBlockingObjectAttack(ObjectRecord *pvDefender, ObjectRecord *pvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    unsigned char bSheathingBit;
    int iRateOffset;

    pvCombat = pvDefender->pvCombat;
    if (pvAttacker->pvCombat == NULL)
    {
        return FALSE;
    }
    if (GetCombatField038(pvAttacker) == COMBAT_MODE_NONE || GetCombatField038(pvAttacker) == COMBAT_MODE_DEFEND)
    {
        return FALSE;
    }
    if (GetCombatDefendIndex(pvDefender) != GetAttackDataDefenseIndexOfCurrentAttackIfCombatField038IsValid(pvAttacker)
        || IsObjectInCurrentAttackDefendFrame(pvAttacker) == FALSE
        || ((pvCombat->bDialogFlags & 0x03) & DIALOG_STATE_FLAG_DEFEND_ANIMATION) == 0)
    {
        return FALSE;
    }
    if (RunCurrentAttackDataCollisionTest(pvAttacker, pvDefender) == FALSE)
    {
        pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_SHEATHING;
        return FALSE;
    }

    SetAiAnimationReversePlayFlag(pvAttacker, TRUE);
    if ((iMainLoopFrame1E9F78 & 0x01) != 0)
    {
        iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
        StartPannedSoundEffect(GetMapPositionBlock(pvDefender), recCombatSwordClanks1F057C.iSwordClank2, 0, iRateOffset);
    }
    else
    {
        iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
        StartPannedSoundEffect(GetMapPositionBlock(pvDefender), recCombatSwordClanks1F057C.iSwordClank1, 0, iRateOffset);
    }
    sendmessage(pvDefender, pvAttacker, 0xd000);
    RunObjectTauntOfType(pvDefender, TAUNT_TYPE_BLOCKED_ATTACK);
    ClearCombatDialogAnimationFlags(pvDefender);
    ClearCombatDialogAnimationFlags(pvAttacker);

    // Address: 0x000A2109
    bSheathingBit = (unsigned char)((((unsigned char)(pvCombat->bDialogFlags << 4)) >> 7) + 1) & 1;
    pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_SHEATHING;
    pvCombat->bDialogFlags |= (unsigned char)(DIALOG_STATE_FLAG_SHEATHING * bSheathingBit);
    return TRUE;
}
