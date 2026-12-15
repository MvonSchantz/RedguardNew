
#include "redguard.h"
#include "combat.h"

#include "WatcomEmulation.h"
#include "3dobjman.h"
#include "animate.h"
#include "cheats.h"
#include "collide.h"
#include "combatai.h"
#include "debug.h"
#include "dialog.h"
#include "gentask.h"
#include "hitask.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnumain.h"
#include "message.h"
#include "node.h"
#include "object.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rtx.h"
#include "shell.h"
#include "spheres.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "vector.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Address: 0x001F0474
static char strAttackName[COMBAT_NAME_SIZE];

// Address: 0x001F0374
static char strDefendName[COMBAT_NAME_SIZE];

// Address: 0x001F0274
static char strTauntName[COMBAT_NAME_SIZE];

// Address: 0x001F0174
char strCombatText1F0174[COMBAT_NAME_SIZE];

// Address: 0x001A4E31
CombatTables1A4E31 recCombatTables1A4E31;

// Address: 0x001A4E2D
CombatRecord *pvCombatChainHead1A4E2D;

// Address: 0x001A4E3D
int iCombatSerialCounter1A4E3D;

// Address: 0x001F0588
int iAttackCount;

// Address: 0x001F0578
int iDefendCount;

// Address: 0x001F0574
int iTauntCount;

// Address: 0x001F057C
CombatSwordClanks1F057C recCombatSwordClanks1F057C;

// Address: 0x001F0584
int iCombatChainCount1F0584;

// Address: 0x001F058C
int iNonEngagedSpacing;

// Address: 0x001F0590
int iFirstTauntIndex1F0590;

// Address: 0x001F0594
int iInCombatThreshold;

// Address: 0x00074AA5
void FreeCombatBlocks(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvCombat->pvFightSphere != NULL)
    {
        FreeMemory(pvCombat->pvFightSphere);
    }
    pvCombat->pvFightSphere = NULL;

    if (pvCombat->pvDefendSphere != NULL)
    {
        FreeMemory(pvCombat->pvDefendSphere);
    }
    pvCombat->pvDefendSphere = NULL;

    if (pvCombat->pvTauntList != NULL)
    {
        FreeMemory(pvCombat->pvTauntList);
        pvCombat->pvTauntList = NULL;
    }
}

// Address: 0x000A1A06
// Address: 0x000A1A06
int CombatSphereCollisionTest(ObjectRecord *pvAttacker, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recVertexPosition = *GetAttackVertexWorldPosition(pvAttacker, GetAttackDataColVertexOfCurrentAttack(pvAttacker));
    int iDistance;

    if (pvAttacker == pvPlayerObject)
    {
        DebugPrint5E89E("Attack vertex (%d,%d,%d) size %d, cur size %d",
                        recVertexPosition.iX >> 8, recVertexPosition.iY >> 8, recVertexPosition.iZ >> 8,
                        pvAttacker->pvCombat->iCombatSphereSize, GetAttackDataColSphereSizeOfCurrentAttack(pvAttacker));
    }

    iDistance = Distance(recVertexPosition.iX - pvTarget->recPosition.iX,
                         recVertexPosition.iY - pvTarget->recPosition.iY,
                         recVertexPosition.iZ - pvTarget->recPosition.iZ);

    return iDistance < GetAttackDataColSphereSizeOfCurrentAttack(pvAttacker);
}

// Address: 0x0009FC9C
// Address: 0x0009FC9C
int CombatArcCollisionTest(ObjectRecord *pvAttacker, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDirectionVector;
    IntPoint *precDirection;
    int iAngleDifference;

    recDirectionVector.iX = (pvTarget->recPosition.iX - pvAttacker->recPosition.iX) >> 8;
    recDirectionVector.iY = (pvTarget->recPosition.iY - pvAttacker->recPosition.iY) >> 8;
    recDirectionVector.iZ = (pvTarget->recPosition.iZ - pvAttacker->recPosition.iZ) >> 8;

    precDirection = GetAngleTripleFromDirection(&recDirectionVector);

    iAngleDifference = abs(AngleDifference(pvAttacker->recAngle.iY, (1024 - precDirection->iY) & 0x7FF));

    return GetAttackDataArcCenterOfCurrentAttack(pvAttacker) + GetAttackDataArcOfCurrentAttack(pvAttacker) > iAngleDifference;
}

// Address: 0x000A17C8
// Address: 0x000A17C8
int CombatVertexCollisionTest(ObjectRecord *pvAttacker, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord recScratchTarget;
    IntPoint recVertexPosition;
    int iDistance;

    if (pvTarget->pvCombat != NULL && pvTarget->pvCombat->iCombatSphereSize != 0)
    {
        if (pvTarget->pvFamily->Flags.bFlag7E != 0)
        {
            recVertexPosition = *GetAttackVertexWorldPosition(pvTarget, pvTarget->pvCombat->wAttackVertexIndex);

            return SphereSegmentCollisionTest(recVertexPosition.iX >> 8, recVertexPosition.iY >> 8, recVertexPosition.iZ >> 8,
                                              pvTarget->pvCombat->iCombatSphereSize >> 8,
                                              &pvAttacker->pvCombat->recLineTop10,
                                              &pvAttacker->pvCombat->recLineTop10);
        }

        recScratchTarget.recPosition = *GetAttackVertexWorldPosition(pvTarget, pvTarget->pvCombat->wAttackVertexIndex);

        if (CombatArcCollisionTest(pvAttacker, &recScratchTarget) != 0)
        {
            iDistance = GetMapPlanDistanceBetweenObjects(pvAttacker, pvTarget);

            if (pvTarget == pvDebugMonitorObject1A642A)
            {
                DebugPrint5E89E("Monitor Combat: dist %d, vsize %d, max %d, min %d",
                                 iDistance,
                                 pvTarget->pvCombat->iCombatSphereSize,
                                 pvAttacker->pvCombat->rgpAttack[GetCombatField048(pvAttacker)]->rgpAttackData[0]->iMaxRange,
                                 pvAttacker->pvCombat->rgpAttack[GetCombatField048(pvAttacker)]->rgpAttackData[0]->iMinRange);
            }

            if (iDistance < pvAttacker->pvCombat->rgpAttack[GetCombatField048(pvAttacker)]->rgpAttackData[0]->iMaxRange
                && pvAttacker->pvCombat->rgpAttack[GetCombatField048(pvAttacker)]->rgpAttackData[0]->iMinRange < iDistance
                && iDistance < pvTarget->pvCombat->iCombatSphereSize)
            {
                DebugPrint5E89E("COLLIDE!");
                return TRUE;
            }
        }

        return FALSE;
    }

    if (CombatArcCollisionTest(pvAttacker, pvTarget) == 0)
    {
        return FALSE;
    }

    if (IsTargetDistanceInsideAttackSlotRange(pvAttacker, pvTarget, GetCombatField048(pvAttacker)) == 0)
    {
        return FALSE;
    }

    return TestAttackElevationAgainstTarget(pvAttacker, pvTarget, GetCombatField048(pvAttacker), pvAttacker) == 1;
}

// Address: 0x000A0E77
// Address: 0x000A0E77
void RunObjectTauntOfType(ObjectRecord *pvObject, int iTauntType)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    TauntEntry *pvEntry;
    int iTry;

    char bTauntType = iTauntType;
    int iEntryIndex = -1;

    if (bTauntType == TAUNT_TYPE_ASK_FOR_HELP && (pvCombat->bDialogFlags & 0x40) != 0)
    {
        return;
    }

    if (IsDead(pvObject) != 0)
    {
        return;
    }

    if (pvCombat->iTauntCount <= 0)
    {
        return;
    }

    if (bTauntType != TAUNT_TYPE_ENTER_COMBAT && bTauntType != TAUNT_TYPE_TOOK_HIT && bTauntType != TAUNT_TYPE_DYING
        && pvCombat->pvTargetObject != NULL
        && GetMapDistanceBetweenObjects(pvObject, pvCombat->pvTargetObject) >= 0x40000)
    {
        return;
    }

    if (pvCombat->pvDialogRtxEntry != NULL
        && pvCombat->pvDialogRtxEntry->wSoundHandle != -1
        && (bTauntType == TAUNT_TYPE_DECLINE_UNARMED_TARGET || bTauntType == TAUNT_TYPE_DECLINE_UNARMED_FEMALE_TARGET))
    {
        return;
    }

    if (bTauntType == TAUNT_TYPE_ENTER_COMBAT || bTauntType == TAUNT_TYPE_TOOK_HIT || bTauntType == TAUNT_TYPE_DYING || bTauntType == TAUNT_TYPE_DECLINE_UNARMED_TARGET || bTauntType == TAUNT_TYPE_DECLINE_UNARMED_FEMALE_TARGET)
    {
        for (;;)
        {
            for (int iEntry = 0; iEntry < pvCombat->iTauntCount; iEntry++)
            {
                pvEntry = pvCombat->pvTauntList[iEntry];
                if (pvEntry->bType == bTauntType && pvEntry->iRtxLabel != 0)
                {
                    iEntryIndex = iEntry;
                    if (4 * rand_() / 0x7FFF == 1)
                    {
                        break;
                    }
                }
            }

            if (iEntryIndex != -1 || bTauntType != TAUNT_TYPE_DYING)
            {
                break;
            }

            bTauntType = TAUNT_TYPE_TOOK_HIT;
        }

        if (iEntryIndex != -1)
        {
            pvEntry = pvCombat->pvTauntList[iEntryIndex];
            ShowObjectDialog(pvObject, pvEntry->iRtxLabel, pvEntry->iAnimation);
        }

        return;
    }

    for (iTry = 0; iTry < 15; iTry++)
    {
        int iRandomIndex = pvCombat->iTauntCount * rand_() / 0x7FFF;

        pvEntry = pvCombat->pvTauntList[iRandomIndex];
        if (pvEntry->bType == bTauntType && pvEntry->iRtxLabel != 0)
        {
            if (iEntryIndex == -1)
            {
                iEntryIndex = iRandomIndex;
            }
            else if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % 2 == 0)
            {
                iEntryIndex = iRandomIndex;
            }
        }
    }

    if (iEntryIndex == -1)
    {
        return;
    }

    if ((GetCombatSerial(pvObject) + iCombatPassTimerTick1F7354) % pvCombat->iChattiness != 0)
    {
        return;
    }

    pvEntry = pvCombat->pvTauntList[iEntryIndex];
    ShowObjectDialog(pvObject, pvEntry->iRtxLabel, pvEntry->iAnimation);

    if (bTauntType == TAUNT_TYPE_ASK_FOR_HELP)
    {
        pvCombat->bDialogFlags |= 0x40;
    }
}

// Address: 0x000AAA76
// Address: 0x000AAA76
int IsCharacterKnockedDown(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvAiAnimation->iCurrentAnimation >= ANIM_LAND
        && pvObject->pvAiAnimation->iCurrentAnimation <= ANIM_STEP_RIGHT_TORCH)
    {
        return TRUE;
    }
    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_FIGHT_LAND
        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_FIGHT_LAND_ATTACK)
    {
        return TRUE;
    }
    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_FIGHT_LAND_RIGHT
        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_FIGHT_LAND_LEFT)
    {
        return TRUE;
    }
    if (pvObject->bFallFlag != 0)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x00072A9E
void RunObjectCombat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    int iRunningCombatMode;

    if (pvObject == pvPlayerObject && iPerhapsPlayerLineupResult1A38C5 != 0)
    {
        return;
    }

    if (pvObject->pvFamily->Flags.bFlag74 == 0 && CombatNodeMoveMeasure(pvObject) != 0)
    {
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: Combat Node move exit");
        }
        return;
    }

    if (pvObject != pvPlayerObject && pvObject->bAiType == 8)
    {
        return;
    }

    pvCombat = pvObject->pvCombat;
    if (pvCombat == NULL)
    {
        return;
    }

    pvObject->pvFamily->Flags.bFlag01 = pvObject->pvFamily->Flags.bFlag1Mirror;
    RunObjectCombatMessagePass(pvObject);

    if (pvObject == pvPlayerObject)
    {
        if (pvCombat->iCombatAnimationState == 0 && pvCombat->iCombatMode != 0)
        {
            pvCombat->iCombatMode = -1;
            pvCombat->iDefendIndex = -1;
            pvCombat->iCurrentAttackSlot = -1;
        }
        RunObjectCombatPass(pvObject, -1);
        FollowUpObjectDefendState(pvObject, -1);
    }
    else
    {
        RunObjectCombatAiMeasure(pvObject);
    }

    if (IsDrawingOrSheathing(pvPlayerObject) == 0)
    {
        if (pvCombat->iCombatDelay != 0)
        {
            if (pvCombat->iCombatDelay > recFrameRateState1A461C.iFrameStep)
            {
                pvCombat->iCombatDelay -= recFrameRateState1A461C.iFrameStep;
            }
            else
            {
                pvCombat->iCombatDelay = 0;
            }
        }
        else if (GetCombatField038(pvObject) != COMBAT_MODE_NONE)
        {
            iRunningCombatMode = GetCombatField038(pvObject);
            if (iRunningCombatMode < 8)
            {
                if (iRunningCombatMode <= 6)
                {
                    RunObjectCombatCollidePass(pvObject);
                }
                else
                {
                    SetCombatField038(pvObject, COMBAT_MODE_NONE);
                }
            }
            else
            {
                SetCombatField038(pvObject, COMBAT_MODE_NONE);
            }
        }
    }
}

// Address: 0x0007265E
void RunObjectCombatMessagePass(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSender;
    ObjectRecord *pvAttacker;
    ObjectRecord *pvCombatTarget;
    int iMessageId;
    int iRateOffset;

    if (pvObject->pvCombat == NULL)
    {
        return;
    }

    if (ismessagewaiting(pvObject) == 0)
    {
        return;
    }

    iMessageId = (int)receivemessage(pvObject);
    if (iMessageId == 0)
    {
        return;
    }

    pvSender = getmessagesender(pvObject);
    deletemessage(pvObject);

    switch (iMessageId)
    {
    case 0xd000:
        ClearCombatDialogAnimationFlags(pvObject);
        ClearCombatDialogAnimationFlags(pvSender);
        StepObjectTowardTarget(pvSender, pvObject);
        if (GetCombatField145(pvObject) == 0 && pvObject != pvPlayerObject && IsDead(pvObject) == 0)
        {
            if (FindEngagedCombatAttackerInMapChain(pvSender, &pvAttacker) == 1)
            {
                sendmessage(pvObject, pvAttacker, 0xd003);
            }
            else
            {
                SetCombatField145(pvObject, 1);
            }
        }
        break;

    case 0xd001:
        ClearCombatDialogAnimationFlags(pvObject);
        ClearCombatDialogAnimationFlags(pvSender);
        if (pvObject->pvFamily->Flags.bFlag61 == 0
            || IsHoldingWeapon(pvObject) != 0
            || GetDialogWeaponDrawnFlag(pvObject) != 0)
        {
            iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
            StartPannedSoundEffectAndAnswerHandle(GetMapPositionBlock(pvObject),
                                                  pvObject->pvFamily->Flags.bFlag56, 0, iRateOffset);
            RunObjectTauntOfType(pvObject, TAUNT_TYPE_TOOK_HIT);
            if (GetCombatField048(pvSender) == ATTACK_SLOT_DISARM)
            {
                disarm(pvObject);
            }
            RunCombatWeaponAttackPass(pvObject, pvSender);
            if (GetCombatField038(pvObject) != COMBAT_MODE_NONE && GetCombatField038(pvObject) != COMBAT_MODE_DEFEND)
            {
                SetCombatField038(pvSender, COMBAT_MODE_NONE);
            }
            else if (GetCombatField038(pvObject) == COMBAT_MODE_DEFEND)
            {
            }
            if (GetCombatField145(pvObject) == 0 && pvObject != pvPlayerObject && IsDead(pvObject) == 0)
            {
                if (FindEngagedCombatAttackerInMapChain(pvSender, &pvAttacker) == 1)
                {
                    sendmessage(pvObject, pvAttacker, 0xd003);
                }
                else
                {
                    SetCombatField145(pvObject, 1);
                }
            }
        }
        break;

    case 0xd002:
        pvCombatTarget = pvObject->pvCombat->pvTargetObject;
        for (pvAttacker = FindCombatAttackerOfObject(pvCombatTarget);
             pvAttacker != NULL;
             pvAttacker = FindEngagedAttackerInChainFrom(pvCombatTarget, pvAttacker))
        {
            SetCombatField145(pvAttacker, 0);
        }
        SetCombatField145(pvObject, 1);
        SetCombatField139(pvObject, 50);
        break;

    case 0xd003:
        pvCombatTarget = pvSender->pvCombat->pvTargetObject;
        for (pvAttacker = FindCombatAttackerOfObject(pvCombatTarget);
             pvAttacker != NULL;
             pvAttacker = FindEngagedAttackerInChainFrom(pvCombatTarget, pvAttacker))
        {
            SetCombatField145(pvAttacker, 0);
        }
        SetCombatField145(pvSender, 1);
        SetCombatField139(pvSender, 50);
        break;

    case 0xd004:
        break;

    case 0xd005:
        if (pvObject == pvPlayerObject && pvPlayerObject->bTorchItemKey == 0x33
            && IsObjectFacingTarget(pvObject, pvSender) == 1)
        {
            bScriptRunState16001C = 1;
        }
        else
        {
            iRateOffset = 16 * GetLimitedRandomNumber(128) - 1024;
            StartPannedSoundEffectAndAnswerHandle(GetMapPositionBlock(pvObject),
                                                  pvObject->pvFamily->Flags.bFlag56, 0, iRateOffset);
            RunObjectTauntOfType(pvObject, TAUNT_TYPE_TOOK_HIT);
            RunCombatBareHandAttackPass(pvObject, pvSender);
            if (GetCombatField145(pvObject) == 0 && pvObject != pvPlayerObject)
            {
                if (FindEngagedCombatAttackerInMapChain(pvSender, &pvAttacker) == 1)
                {
                    sendmessage(pvObject, pvAttacker, 0xd003);
                }
                else
                {
                    SetCombatField145(pvObject, 1);
                }
            }
        }
        break;
    }
}

// Address: 0x00075E6C
void disarm(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvWeaponObject;
    ResourceSubBlock *pvHandModelBlock;
    IntPoint recSpawnAngles;

    if (pvObject == NULL)
    {
        return;
    }

    if (IsHoldingWeapon(pvObject) == 0 && GetDialogWeaponDrawnFlag(pvObject) == 0)
    {
        return;
    }

    if (IsCombatCapable(pvObject) != 0)
    {
        pvHandModelBlock = GetWeaponHandModelBlock(pvObject);
        if (pvHandModelBlock != NULL)
        {
            memcpy(&recSpawnAngles.iX, &pvObject->recSpawnAngles20D.iX, 3 * sizeof(int));
            recSpawnAngles.iX = 0;

            pvWeaponObject = SpawnObjectFromScriptFile("soup386\\sword.ai", 0, (int *)&pvObject->recSpawnPosition201, &recSpawnAngles.iX);
            pvWeaponObject->b3DArtObject = TRUE;
            pvWeaponObject->pv3DArtFrame = pvHandModelBlock;
            RemoveItem(pvObject, pvObject->pvFamily->Flags.bWeaponItemKey);
        }
    }

    ClearObjectCombatState(pvObject);

    if (pvObject->bWeaponDrawn != 0)
    {
        SheathSword(pvObject);
    }

    pvObject->bWeaponDrawn = FALSE;
}

// Address: 0x00077893
int CombatNodeMoveMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    ObjectRecord *pvTarget;
    ObjectRecord *pvAttacker;
    int *piPositionBlock;
    IntPoint recObjectPosition;
    IntPoint recTargetPosition;

    if (pvObject == NULL || pvObject == pvPlayerObject)
    {
        return FALSE;
    }

    pvCombat = pvObject->pvCombat;
    if (pvCombat == NULL)
    {
        return FALSE;
    }

    if (pvObject->bAiType == 8 || (pvCombat->bDialogFlags & 0x04) == 0 || pvCombat->pvTargetObject == NULL)
    {
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: CombatNodeMove exit 1");
        }
        return FALSE;
    }

    if (pvObject->pvNodeMap == NULL && FindFreeNodeNearObject(pvObject) == -1)
    {
        return FALSE;
    }

    pvTarget = pvCombat->pvTargetObject;
    piPositionBlock = GetMapPositionBlock(pvTarget);
    recTargetPosition = *(IntPoint *)piPositionBlock;
    piPositionBlock = GetMapPositionBlock(pvObject);
    recObjectPosition = *(IntPoint *)piPositionBlock;
    (void)recObjectPosition;

    if (ObjectInSightRange(pvObject, pvTarget, 2 * pvCombat->iAttackMaxRange) != FALSE)
    {
        pvCombat->iInSightCounter = 0;
        if (pvCombat->iCombatInsightMode != 0)
        {
            pvObject->bAiType = 6;
            pvCombat->iCombatInsightMode = 0;
            ClearNodeTags(pvObject);
            SetCombatField145(pvObject, 1);
            ClearNodeMapTags7E764();
        }
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: CombatNodeMove exit 4");
        }
        return FALSE;
    }

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        DebugPrint5E89E("Monitor object: combat insight fail, count %d, mode %d", pvCombat->iInSightCounter, pvCombat->iCombatInsightMode);
    }

    if (pvCombat->iInSightCounter <= iMiscNodeTimer)
    {
        pvCombat->iInSightCounter += recFrameRateState1A461C.iFrameStep;
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: CombatNodeMove exit 3");
        }
        return FALSE;
    }

    if (pvCombat->iCombatInsightMode == 0 && FindArmedAttackerInChainAroundObject(pvObject, &pvAttacker) == TRUE)
    {
        sendmessage(pvObject, pvAttacker, 0xd002);
        SetCombatField145(pvObject, 0);
    }

    pvCombat->iCombatInsightMode = 1;
    MoveNodePositionWithScriptState(pvObject, recTargetPosition.iX, recTargetPosition.iY, recTargetPosition.iZ, 0);

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        DebugPrint5E89E("Monitor object: CombatNodeMove exit 2");
    }

    return TRUE;
}

// Address: 0x00073078
static char *FirstAttackName(int *piIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strAttackName, "%s%.2d", "attack", 0);
    *piIndex = 0;

    return strAttackName;
}

// Address: 0x000730C1
static char *NextAttackName(int *piIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex = *piIndex + 1;

    sprintf(strAttackName, "%s%.2d", "attack", iIndex);
    *piIndex = iIndex;

    return strAttackName;
}

// Address: 0x0007301D
static int IsAttackSection(char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    return ReadIniFileString("combat.ini", strSection, "damage") != 0
        || ReadIniFileString("combat.ini", strSection, "type") != 0;
}

// Address: 0x00073335
static int CountAttackSections(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;
    char *strSection;
    int bMoreSections = TRUE;

    strSection = FirstAttackName(&iIndex);
    while (bMoreSections == TRUE)
    {
        if (IsAttackSection(strSection) == 0)
        {
            bMoreSections = FALSE;
        }
        else
        {
            strSection = NextAttackName(&iIndex);
        }
    }

    return iIndex;
}

// Address: 0x00072CB1
int perhaps_RunAttackSlotArcTargetTaunt(ObjectRecord *pvObject, int iAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvEntry;

    if (perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, iAttackSlot) != 0)
    {
        return FALSE;
    }

    for (pvEntry = recMapSystemState1A37AE.pvMapChainHead; pvEntry != NULL; pvEntry = pvEntry->pLast)
    {
        if (pvEntry->bAiType != 6 && pvEntry->bAiType != 8
            && pvEntry->pvFamily->Flags.bFlag61 != 0
            && IsTargetDistanceInsideAttackSlotRange(pvObject, pvEntry, iAttackSlot) != 0
            && ((iAttackSlot == 3 && IsAttackSlotScaledArcCoveringTarget(pvObject, pvEntry, iAttackSlot, 6.0f) != 0)
                || (iAttackSlot != 3 && IsAttackSlotArcCoveringTarget(pvObject, pvEntry, iAttackSlot) != 0)))
        {
            break;
        }
    }

    if (pvEntry == NULL)
    {
        return FALSE;
    }

    if (pvEntry->pvFamily->Flags.bFlag76 != 0)
    {
        RunObjectTauntOfType(pvObject, TAUNT_TYPE_DECLINE_UNARMED_FEMALE_TARGET);
    }
    else
    {
        RunObjectTauntOfType(pvObject, TAUNT_TYPE_DECLINE_UNARMED_TARGET);
    }

    return TRUE;
}

// Address: 0x00072DC6
int perhaps_IsAnyAttackSlotArcTargetUnengaged(ObjectRecord *pvObject, int iAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvEntry;

    for (pvEntry = recMapSystemState1A37AE.pvMapChainHead; pvEntry != NULL; pvEntry = pvEntry->pLast)
    {
        if (pvEntry->pvCombat != NULL
            && IsAttackSlotArcCoveringTarget(pvObject, pvEntry, iAttackSlot) != 0
            && IsTargetDistanceInsideAttackSlotRange(pvObject, pvEntry, iAttackSlot) != 0)
        {
            if (pvEntry->pvFamily->Flags.bFlag61 == 0)
            {
                return TRUE;
            }

            if (pvEntry->bAiType == 6)
            {
                return TRUE;
            }
        }
    }

    return FALSE;
}

// Address: 0x00073119
static AttackData *ParseAttackData(AttackData *pvAttackData, char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    pvAttackData->iType = atoi_(ReadIniFileString("combat.ini", strSection, "type"));
    pvAttackData->iArc = atoi_(ReadIniFileString("combat.ini", strSection, "arc"));
    pvAttackData->iArcCenter = atoi_(ReadIniFileString("combat.ini", strSection, "arc_center"));
    pvAttackData->iMinRange = atoi_(ReadIniFileString("combat.ini", strSection, "min_range"));
    pvAttackData->iMaxRange = atoi_(ReadIniFileString("combat.ini", strSection, "max_range"));
    pvAttackData->iFirstCollideFrame = atoi_(ReadIniFileString("combat.ini", strSection, "first_collide_frame"));
    pvAttackData->iCollideDuration = atoi_(ReadIniFileString("combat.ini", strSection, "collide_duration"));
    pvAttackData->iFirstDefendFrame = atoi_(ReadIniFileString("combat.ini", strSection, "first_defend_frame"));
    pvAttackData->iDefendDuration = atoi_(ReadIniFileString("combat.ini", strSection, "defend_duration"));
    pvAttackData->iDamage = atoi_(ReadIniFileString("combat.ini", strSection, "damage"));
    pvAttackData->iForce = atoi_(ReadIniFileString("combat.ini", strSection, "force"));
    pvAttackData->iDefense = atoi_(ReadIniFileString("combat.ini", strSection, "defense"));
    pvAttackData->iColVertex = atoi_(ReadIniFileString("combat.ini", strSection, "col_vertex"));
    pvAttackData->iColSphereSize = atoi_(ReadIniFileString("combat.ini", strSection, "col_sphere_size"));
    pvAttackData->iAnimation = atoi_(ReadIniFileString("combat.ini", strSection, "animation"));
    pvAttackData->iAnimation += ATTACK_ANIMATION_BASE;
    pvAttackData->bElevation = (char)atoi_(ReadIniFileString("combat.ini", strSection, "elevation"));

    if (pvAttackData->iColSphereSize != 0)
    {
        pvAttackData->pvCollisionTest = CombatSphereCollisionTest;
    }
    else
    {
        pvAttackData->pvCollisionTest = CombatVertexCollisionTest;
    }

    pvAttackData->bInUse = 1;

    return pvAttackData;
}

// Address: 0x0007338E
static void OpenAttackData(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char strPartName[COMBAT_NAME_SIZE];
    int iEntry;
    int iSlot;
    int iSectionIndex;
    int iType;
    int iPartCount;
    int iPartNumber;
    int iMinRange;
    int iMaxRange;
    int bMoreSections;
    char *strSection;
    AttackEntry *pvEntry;
    AttackData *pvAttackData;

    iAttackCount = CountAttackSections();
    if (iAttackCount > 0)
    {
        recCombatTables1A4E31.pvAttack = AllocateMemory(sizeof(AttackEntry) * (size_t)iAttackCount);
        if (recCombatTables1A4E31.pvAttack != 0)
        {
            memset(recCombatTables1A4E31.pvAttack, 0, sizeof(AttackEntry) * (size_t)iAttackCount);

            for (iEntry = 0; iEntry < iAttackCount; iEntry++)
            {
                for (iSlot = 0; iSlot < ATTACK_DATA_SLOTS; iSlot++)
                {
                    pvAttackData = AllocateMemory(sizeof(AttackData));
                    recCombatTables1A4E31.pvAttack[iEntry].rgpAttackData[iSlot] = pvAttackData;
                    memset(pvAttackData, 0, sizeof(AttackData));
                }
            }

            bMoreSections = TRUE;
            strSection = FirstAttackName(&iSectionIndex);
            do
            {
                if (IsAttackSection(strSection) != 0)
                {
                    pvEntry = &recCombatTables1A4E31.pvAttack[iSectionIndex];
                    iType = atoi_(ReadIniFileString("combat.ini", strSection, "type"));
                    if (iType == 2)
                    {
                        iPartCount = atoi_(ReadIniFileString("combat.ini", strSection, "num_attacks"));
                        if (iPartCount != 0)
                        {
                            iMinRange = ATTACK_ENTRY_MIN_RANGE_START;
                            iMaxRange = ATTACK_ENTRY_MAX_RANGE_START;
                            for (iSlot = 0; iSlot < iPartCount; iSlot++)
                            {
                                sprintf(strPartName, "%s%.2d", "attack", iSlot);
                                iPartNumber = atoi_(ReadIniFileString("combat.ini", strSection, strPartName));
                                sprintf(strPartName, "%s%.2d", "attack", iPartNumber);
                                pvAttackData = pvEntry->rgpAttackData[iSlot];
                                ParseAttackData(pvAttackData, strPartName);
                                if (pvAttackData->iMinRange < iMinRange)
                                {
                                    iMinRange = pvAttackData->iMinRange;
                                }

                                if (pvAttackData->iMaxRange > iMaxRange)
                                {
                                    iMaxRange = pvAttackData->iMaxRange;
                                }

                                pvEntry->iAnimationFrames += pvAttackData->iAnimationFrames;
                                pvEntry->iTotalDamage += pvAttackData->iDamage;
                            }

                            pvEntry->iMinRange = iMinRange;
                            pvEntry->iMaxRange = iMaxRange;
                            pvEntry->iType = iType;
                            pvEntry->iAttackCount = iPartCount;
                        }
                    }
                    else
                    {
                        pvAttackData = pvEntry->rgpAttackData[0];
                        ParseAttackData(pvAttackData, strSection);
                        pvEntry->iMinRange = pvAttackData->iMinRange;
                        pvEntry->iMaxRange = pvAttackData->iMaxRange;
                        pvEntry->iAnimationFrames += pvAttackData->iAnimationFrames;
                        pvEntry->iTotalDamage += pvAttackData->iDamage;
                        pvEntry->iType = iType;
                        pvEntry->iAttackCount = 1;
                    }

                    if (iSectionIndex >= iAttackCount)
                    {
                        bMoreSections = FALSE;
                    }

                    strSection = NextAttackName(&iSectionIndex);
                }
                else
                {
                    bMoreSections = FALSE;
                }
            } while (bMoreSections == TRUE);
        }
    }
}

// Address: 0x000737C9
static char *FirstDefendName(int *piIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strDefendName, "%s%.2d", "defend", 0);
    *piIndex = 0;

    return strDefendName;
}

// Address: 0x00073812
static char *NextDefendName(int *piIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex = *piIndex + 1;

    sprintf(strDefendName, "%s%.2d", "defend", iIndex);
    *piIndex = iIndex;

    return strDefendName;
}

// Address: 0x00073781
static int IsDefendSection(char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    return atoi_(ReadIniFileString("combat.ini", strSection, "max_range")) != 0;
}

// Address: 0x0007386A
static int CountDefendSections(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;
    char *strSection;
    int bMoreSections = TRUE;

    strSection = FirstDefendName(&iIndex);
    while (bMoreSections == TRUE)
    {
        if (IsDefendSection(strSection) == 0)
        {
            bMoreSections = FALSE;
        }
        else
        {
            strSection = NextDefendName(&iIndex);
        }
    }

    return iIndex;
}

// Address: 0x000738C3
static void OpenDefendData(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iEntry;
    int bMoreSections;
    char *strSection;
    DefendEntry *pvEntry;

    iDefendCount = CountDefendSections();
    if (iDefendCount > 0)
    {
        recCombatTables1A4E31.pvDefend = AllocateMemory(sizeof(DefendEntry) * (size_t)iDefendCount);
        if (recCombatTables1A4E31.pvDefend != 0)
        {
            memset(recCombatTables1A4E31.pvDefend, 0, sizeof(DefendEntry) * (size_t)iDefendCount);

            bMoreSections = TRUE;
            strSection = FirstDefendName(&iEntry);
            do
            {
                if (IsDefendSection(strSection) == 0)
                {
                    bMoreSections = FALSE;
                }
                else
                {
                    pvEntry = &recCombatTables1A4E31.pvDefend[iEntry];
                    pvEntry->iMinRange = atoi_(ReadIniFileString("combat.ini", strSection, "min_range"));
                    pvEntry->iMaxRange = atoi_(ReadIniFileString("combat.ini", strSection, "max_range"));
                    pvEntry->iFirstCollideFrame = atoi_(ReadIniFileString("combat.ini", strSection, "first_collide_frame"));
                    pvEntry->iCollideDuration = atoi_(ReadIniFileString("combat.ini", strSection, "collide_duration"));
                    pvEntry->iArc = atoi_(ReadIniFileString("combat.ini", strSection, "arc"));
                    pvEntry->iAnimation = atoi_(ReadIniFileString("combat.ini", strSection, "animation"));
                    pvEntry->iAnimation += ATTACK_ANIMATION_BASE;
                    strSection = NextDefendName(&iEntry);
                }
            } while (bMoreSections == TRUE);
        }
    }
}

// Address: 0x00073AB8
static char *FirstTauntName(int *piIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    *piIndex = 0;
    sprintf(strTauntName, "%s%.2d", "taunt", *piIndex);

    return strTauntName;
}

// Address: 0x00073B04
static char *NextTauntName(int *piIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex = *piIndex + 1;

    sprintf(strTauntName, "%s%.2d", "taunt", iIndex);
    *piIndex = iIndex;

    return strTauntName;
}

// Address: 0x00073A75
static int IsTauntSection(char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    return ReadIniFileString("combat.ini", strSection, "rtx_label") != 0;
}

// Address: 0x00073B5C
static void OpenTauntData(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMaxTaunts = ReadIniFileInt("combat.ini", "misc", "max_taunts");
    int iTaunt;
    char *strSection;
    char *strLabel;
    TauntEntry *pvEntry;

    recCombatTables1A4E31.pvTaunt = AllocateMemory(sizeof(TauntEntry) * (size_t)(iMaxTaunts + 1));
    if (recCombatTables1A4E31.pvTaunt != 0)
    {
        memset(&recCombatTables1A4E31.pvTaunt[0].iRtxLabel, 0, sizeof(int32_t));

        iTaunt = 0;
        strSection = FirstTauntName(&iTaunt);
        while (iTaunt < iMaxTaunts)
        {
            pvEntry = &recCombatTables1A4E31.pvTaunt[iTaunt];
            if (IsTauntSection(strSection) != 0)
            {
                pvEntry->bType = (char)atoi_(ReadIniFileString("combat.ini", strSection, "type"));
                pvEntry->iAnimation = atoi_(ReadIniFileString("combat.ini", strSection, "animation"));
                if (pvEntry->iAnimation != 0)
                {
                    pvEntry->iAnimation += TAUNT_ANIMATION_BASE;
                }

                strLabel = ReadIniFileString("combat.ini", strSection, "rtx_label");
                memcpy(&pvEntry->iRtxLabel, strLabel, TAUNT_RTX_LABEL_SIZE);
            }
            else
            {
                pvEntry->bType = 0;
                pvEntry->iAnimation = 0;
                pvEntry->iRtxLabel = 0;
            }

            strSection = NextTauntName(&iTaunt);
        }

        pvEntry = &recCombatTables1A4E31.pvTaunt[iMaxTaunts];
        pvEntry->bType = 0;
        pvEntry->iAnimation = 0;
        pvEntry->iRtxLabel = 0;

        iTauntCount = iMaxTaunts;
    }
}

// Address: 0x00073D19
void OpenCombatSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recCombatTables1A4E31.pvAttack == 0)
    {
        OpenAttackData();
        OpenDefendData();
        OpenTauntData();

        recCombatSwordClanks1F057C.iSwordClank1 = atoi_(ReadIniFileString("combat.ini", "misc", "sword_clank_1"));
        recCombatSwordClanks1F057C.iSwordClank2 = atoi_(ReadIniFileString("combat.ini", "misc", "sword_clank_2"));
        iNonEngagedSpacing = atoi_(ReadIniFileString("combat.ini", "misc", "non_engaged_spacing"));
        iInCombatThreshold = atoi_(ReadIniFileString("combat.ini", "misc", "in_combat_threshold")) << 8;
    }
}

// Address: 0x00073DC5
void DeinitializeCombatSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iEntry;
    int iSlot;
    int iDefend;
    AttackData *pvAttackData;

    if (recCombatTables1A4E31.pvAttack != 0)
    {
        for (iEntry = 0; iEntry < iAttackCount; iEntry++)
        {
            for (iSlot = 0; iSlot < ATTACK_DATA_SLOTS; iSlot++)
            {
                pvAttackData = recCombatTables1A4E31.pvAttack[iEntry].rgpAttackData[iSlot];
                if (pvAttackData != 0)
                {
                    FreeMemory(pvAttackData);
                    recCombatTables1A4E31.pvAttack[iEntry].rgpAttackData[iSlot] = 0;
                }
            }
        }

        FreeMemory(recCombatTables1A4E31.pvAttack);
        recCombatTables1A4E31.pvAttack = 0;
    }

    for (iDefend = 0; iDefend < iDefendCount; iDefend++)
    {
        if (recCombatTables1A4E31.pvDefend != 0)
        {
            FreeMemory(recCombatTables1A4E31.pvDefend);
            recCombatTables1A4E31.pvDefend = 0;
        }
    }

    if (recCombatTables1A4E31.pvTaunt != 0)
    {
        FreeMemory(recCombatTables1A4E31.pvTaunt);
        recCombatTables1A4E31.pvTaunt = 0;
    }
}

// Address: 0x000AA36F
intptr_t IsOnEdge(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject != NULL
        && pvObject->bWeaponState >= WEAPON_STATE_ON_EDGE_FIRST
        && pvObject->bWeaponState <= WEAPON_STATE_ON_EDGE_LAST;
}

// Address: 0x000AA739
intptr_t IsInAir(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    if (pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0 || pvObject->bJumpState != 0)
    {
        return TRUE;
    }

    return pvObject->bWeaponState == WEAPON_STATE_BOUNCING_START
        || pvObject->bWeaponState == WEAPON_STATE_BOUNCING_ARC
        || pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FALL;
}

// Address: 0x000AA7D6
intptr_t IsBouncing(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->bWeaponState >= WEAPON_STATE_BOUNCING_FIRST
        && pvObject->bWeaponState <= WEAPON_STATE_BOUNCING_LAST;
}

// Address: 0x000AA864
intptr_t IsInDeepWater(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->bDeepWaterState == 4
        || pvObject->bDeepWaterState == 2;
}

// Address: 0x000AA81D
intptr_t IsInWater(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->bDeepWaterState >= 1
        && pvObject->bDeepWaterState <= 4;
}

// Address: 0x000AA8A9
intptr_t IsInLava(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->bDeepWaterState == 5;
}

// Address: 0x000AA8E2
int IsInWaterOrLava(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsInWater(pvObject) != FALSE)
    {
        return TRUE;
    }

    if (IsInLava(pvObject) != FALSE)
    {
        return TRUE;
    }

    return pvObject->bDeepWaterState == 11;
}

// Address: 0x000AA945
intptr_t IsLightingTorch(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return FALSE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    return pvObject->bWeaponState == WEAPON_STATE_LIGHTING_TORCH
        || pvAnimation->iCurrentAnimation == ANIM_LIGHT_TORCH;
}

// Address: 0x000AA9BF
intptr_t IsUnlightingTorch(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return FALSE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    return pvObject->bWeaponState == WEAPON_STATE_UNLIGHTING_TORCH
        || pvAnimation->iCurrentAnimation == ANIM_UNLIGHT_TORCH;
}

// Address: 0x000AAA39
intptr_t IsLightingOrUnlighting(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsLightingTorch(pvObject) != 0)
    {
        return TRUE;
    }

    return IsUnlightingTorch(pvObject);
}

// Address: 0x000AABEB
int IsObjectHitOrJumping(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return (pvObject->iAction & 3) != 0
        || (pvObject->iActionFlag & 3) != 0
        || pvObject->bJumpState != 0;
}

// Address: 0x000AAC45
int IsObjectWalking(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (pvObject == NULL || pvObject->pvAiAnimation == NULL)
    {
        return FALSE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation->iCurrentAnimation == pvObject->iAnimationGroup
        || pvAnimation->iCurrentAnimation == ANIM_WALK
        || pvAnimation->iCurrentAnimation == ANIM_WALK_BACKWARD
        || pvAnimation->iCurrentAnimation == ANIM_WALK_FORWARD_TORCH
        || pvAnimation->iCurrentAnimation == ANIM_WALK_BACKWARD_TORCH)
    {
        return TRUE;
    }

    return pvAnimation->iCurrentAnimation == ANIM_STEP_RIGHT
        || pvAnimation->iCurrentAnimation == ANIM_STEP_LEFT
        || pvAnimation->iCurrentAnimation == ANIM_STEP_RIGHT_TORCH
        || pvAnimation->iCurrentAnimation == ANIM_STEP_LEFT_TORCH;
}

// Address: 0x000AA47D
intptr_t IsSheathingSword(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return FALSE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    return pvObject->bWeaponState == WEAPON_STATE_SHEATHING
        || pvAnimation->iCurrentAnimation == ANIM_SHEATH_SWORD;
}

// Address: 0x000AA4F7
intptr_t IsDrawingSword(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return FALSE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    return pvObject->bWeaponState == WEAPON_STATE_DRAWING
        || pvAnimation->iCurrentAnimation == ANIM_DRAW_SWORD;
}

// Address: 0x000AA570
intptr_t IsDrawingOrSheathing(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsSheathingSword(pvObject) != 0)
    {
        return TRUE;
    }

    return IsDrawingSword(pvObject);
}

// Address: 0x000AA5AD
// Address: 0x000AA5AD
intptr_t iscarryingweapon(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyRecord *pvFamily;
    ItemRecord *pvItem;
    int iItemKey;

    pvFamily = pvObject->pvFamily;
    if (pvFamily->Flags.bCombatCapable != 0)
    {
        return TRUE;
    }

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL || pvObject->pvAiAnimation == NULL
        || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    iItemKey = pvFamily->Flags.bWeaponItemKey;
    if (iItemKey == 0)
    {
        return FALSE;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        return FALSE;
    }

    return pvItem->iType == 1;
}

// Address: 0x000AA66F
intptr_t IsCombatCapable(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyRecord *pvFamily;
    AiAnimationRecord *pvAnimation;

    pvFamily = pvObject->pvFamily;
    if (pvFamily->Flags.bCombatCapable != 0)
    {
        return TRUE;
    }

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return FALSE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL || bShellOpen1A6448 != FALSE)
    {
        return FALSE;
    }

    return pvObject->pvCombat != NULL;
}

// Address: 0x000AA6F1
// Address: 0x000AA6F1
intptr_t isshellscript(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bShellSystemEnabled1A6444 != FALSE && pvShellChain1A643C != NULL && pvObject != NULL)
    {
        return bShellOpen1A6448;
    }

    return FALSE;
}

// Address: 0x000AA3C5
intptr_t IsHoldingWeapon(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyRecord *pvFamily;
    AiAnimationRecord *pvAnimation;

    if (pvObject == NULL)
    {
        return FALSE;
    }

    pvFamily = pvObject->pvFamily;
    if (pvFamily->Flags.bCombatCapable != 0)
    {
#if defined(_DEBUG)
        if (pvObject == pvPlayerObject)
        {
            Log("GENERAL.LOG", "ISHOLDING player: answer=1 by family flag 0x6E=%d",
                (int)pvFamily->Flags.bCombatCapable);
        }
#endif
        return TRUE;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL || pvAnimation == NULL || bShellOpen1A6448 != FALSE)
    {
#if defined(_DEBUG)
        if (pvObject == pvPlayerObject)
        {
            Log("GENERAL.LOG", "ISHOLDING player: answer=0 by gates: itemOpen=%d animation=%p shellOpen=%d",
                bItemSystemOpen1A420D, pvAnimation, bShellOpen1A6448);
        }
#endif
        return FALSE;
    }

    if (IsCombatCapable(pvObject) == 0)
    {
#if defined(_DEBUG)
        if (pvObject == pvPlayerObject)
        {
            Log("GENERAL.LOG", "ISHOLDING player: answer=0 by combat capability");
        }
#endif
        return FALSE;
    }

#if defined(_DEBUG)
    if (pvObject == pvPlayerObject)
    {
        Log("GENERAL.LOG",
            "ISHOLDING player: familyFlag6E=%d animation=%p itemOpen=%d shellOpen=%d combatCapable=%d drawn=%d sheathing=%d answer=%d",
            (int)pvFamily->Flags.bCombatCapable, pvAnimation, bItemSystemOpen1A420D, bShellOpen1A6448,
            (int)IsCombatCapable(pvObject), (int)pvObject->bWeaponDrawn, (int)IsSheathingSword(pvObject),
            (pvObject->bWeaponDrawn != 0 && IsSheathingSword(pvObject) == 0));
    }
#endif

    return pvObject->bWeaponDrawn != 0 && IsSheathingSword(pvObject) == 0;
}


// Address: 0x0007513F
// Address: 0x0007513F
int GetCombatField038(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvCombat == NULL)
    {
        return -1;
    }

    return pvCombat->iCombatMode;
}

// Address: 0x00075180
void SetCombatField038(ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iCombatMode = iValue;
}

// Address: 0x00075C93
// Address: 0x00075C93
int ShowObjectDialog(ObjectRecord *pvObject, int iLabel, int iAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL)
    {
        return 0;
    }

    if (iLabel != 0)
    {
        ClearObjectDialogEntry(pvObject);

        if ((dwDialogFlags >> 16) != 0
            && pvObject->pvCombat->iDialogLineIndex != -1
            && pvDialogLines[pvObject->pvCombat->iDialogLineIndex].bInUse == 1)
        {
            ClearDialogLine(pvObject->pvCombat->iDialogLineIndex);
        }

        pvObject->pvCombat->pvDialogRtxEntry = GetRtxEntryAndStopItsSound(iLabel);

        if (pvObject->pvCombat->pvDialogRtxEntry != NULL)
        {
            if ((uint16_t)dwDialogFlags == 1)
            {
                GetRtxEntryWithSound(iLabel);
            }

            if ((dwDialogFlags >> 16) != 0)
            {
                pvObject->pvCombat->iDialogLineIndex = OpenDialogLineForSpeaker(pvObject, pvObject->pvCombat->pvDialogRtxEntry);
            }
        }

        if (iAnimationGroup != 0)
        {
            PlayAnimation(pvObject, iAnimationGroup, 0);
        }
    }

    if ((dwDialogFlags >> 16) == 0)
    {
        return 0;
    }

    pvObject->pvCombat->bDialogLineInUse = GetDialogLineInUseFlag(pvObject->pvCombat->iDialogLineIndex);

    return pvObject->pvCombat->bDialogLineInUse;
}

// Address: 0x00075DF1
void ClearObjectDialogEntry(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvCombat != NULL)
    {
        if (pvCombat->pvDialogRtxEntry != NULL)
        {
            if (pvCombat->pvDialogRtxEntry->wSoundHandle != -1)
            {
                RtxResetEntry(pvCombat->pvDialogRtxEntry);
            }
            pvCombat->pvDialogRtxEntry = NULL;
        }
    }
}

// Address: 0x00076CAD
int GetCombatField048(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iCurrentAttackSlot;
}

// Address: 0x00077531
int GetCombatDefendIndex(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iDefendIndex;
}

// Address: 0x0007755D
void SetCombatDefendIndex(ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iDefendIndex = iValue;
}

// Address: 0x00077587
int GetCombatField145(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iAttackedByArmedAttacker;
}

// Address: 0x000775B6
void SetCombatField145(ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iCombatTargetHitCount = 0;
    pvObject->pvCombat->iAttackedByArmedAttacker = iValue;
}

// Address: 0x00077622
int GetCombatField139(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iStamina;
}

// Address: 0x00077651
void SetCombatField139(ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iStamina = iValue;
}

// Address: 0x00077822
int GetCombatDialogFlagBit20(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    return (pvCombat->bDialogFlags & 0x20) >> 5;
}

// Address: 0x00077859
void SetCombatDialogFlagBit20(ObjectRecord *pvObject, char bValue)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    pvCombat->bDialogFlags &= (unsigned char)~0x20;
    pvCombat->bDialogFlags |= (unsigned char)((bValue & 1) << 5);
}

// Address: 0x000775F6
int GetCombatSerial(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iSerial;
}

// Address: 0x00076B1E
int GetAttackDataAnimation(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iAnimation;
}

// Address: 0x00076BF9
int GetAttackDataFrameCount(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iAnimationFrames;
}

// Address: 0x00076D52
int GetAttackDataCollideDuration(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iCollideDuration;
}

// Address: 0x00076D99
int GetAttackDataFirstCollideFrame(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iFirstCollideFrame;
}

// Address: 0x00076B65
int GetAttackDataDamage(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iAttackSlot < 0)
    {
        return 0;
    }

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iDamage;
}

// Address: 0x00076BBB
int GetAttackDataDamageOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataDamage(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076CD9
int GetAttackDataAnimationOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataAnimation(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076DE0
int GetAttackDataFirstCollideFrameOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataFirstCollideFrame(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076E1E
int GetAttackDataCollideDurationOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataCollideDuration(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076C7E
int GetCombatCurrentAttackDataIndex(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iCurrentAttackDataIndex;
}

// Address: 0x000770EC
int IsObjectInCurrentAttackCollideFrame(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (GetAiAnimationProgramCounter(pvObject) < GetAttackDataFirstCollideFrameOfCurrentAttack(pvObject))
    {
        return FALSE;
    }
    if (GetAiAnimationProgramCounter(pvObject) < GetAttackDataFirstCollideFrameOfCurrentAttack(pvObject) + GetAttackDataCollideDurationOfCurrentAttack(pvObject))
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x0007767E
int RunAttackDataCollisionTest(ObjectRecord *pvObject, void *pvTarget, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->pvCollisionTest(pvObject, pvTarget);
}

// Address: 0x000776CC
int RunCurrentAttackDataCollisionTest(ObjectRecord *pvObject, void *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    return RunAttackDataCollisionTest(pvObject, pvTarget, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076AD7
int GetAttackDataType(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iType;
}

// Address: 0x00076ED8
int GetAttackDataFirstDefendFrame(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iFirstDefendFrame;
}

// Address: 0x00076F1F
int GetAttackDataDefendDuration(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iDefendDuration;
}

// Address: 0x00077151
int GetAttackDataArc(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iArc;
}

// Address: 0x000771D6
int GetAttackDataArcCenter(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iArcCenter;
}

// Address: 0x00076C40
int GetAttackDataTypeOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataType(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00077070
int GetAttackDataFirstDefendFrameOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataFirstDefendFrame(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x000770AE
int GetAttackDataDefendDurationOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataDefendDuration(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076E88
int GetAttackDataDefenseIndexOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[GetCombatField048(pvObject)]->rgpAttackData[GetCombatCurrentAttackDataIndex(pvObject)]->iDefense - 1;
}

// Address: 0x000774BC
int GetAttackDataDefenseIndexOfCurrentAttackIfCombatField038IsValid(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (GetCombatField038(pvObject) == COMBAT_MODE_DEFEND || GetCombatField038(pvObject) == COMBAT_MODE_NONE)
    {
        return 0;
    }

    return pvObject->pvCombat->rgpAttack[GetCombatField048(pvObject)]->rgpAttackData[GetCombatCurrentAttackDataIndex(pvObject)]->iDefense - 1;
}

// Address: 0x00077457
int IsObjectInCurrentAttackDefendFrame(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (GetAiAnimationProgramCounter(pvObject) < GetAttackDataFirstDefendFrameOfCurrentAttack(pvObject))
    {
        return FALSE;
    }
    if (GetAiAnimationProgramCounter(pvObject) < GetAttackDataFirstDefendFrameOfCurrentAttack(pvObject) + GetAttackDataDefendDurationOfCurrentAttack(pvObject))
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x00076F66
int GetAttackDataColVertex(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iColVertex;
}

// Address: 0x00076FAD
int GetAttackDataColSphereSize(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->iColSphereSize;
}

// Address: 0x00076FF4
int GetAttackDataColVertexOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataColVertex(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00077032
int GetAttackDataColSphereSizeOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataColSphereSize(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00077198
int GetAttackDataArcOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataArc(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x0007721D
int GetAttackDataArcCenterOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataArcCenter(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x0007725B
int GetAttackDataElevationIfValid(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iAttackSlot < 0 && iAttackSlot >= ATTACK_SLOT_COUNT)
    {
        return 0;
    }
    if (iAttackDataIndex < 0 && iAttackDataIndex > ATTACK_DATA_SLOTS - 1)
    {
        return 0;
    }
    if (pvObject == NULL || pvObject->pvCombat == NULL || pvObject->pvCombat->rgpAttack == NULL || pvObject->pvCombat->rgpAttack[iAttackSlot] == NULL)
    {
        return 0;
    }
    if (pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData == NULL)
    {
        return 0;
    }
    if (pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex] == NULL)
    {
        return 0;
    }

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->rgpAttackData[iAttackDataIndex]->bElevation;
}

// Address: 0x0007736B
int GetAttackDataElevationOfCurrentAttack(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return GetAttackDataElevationIfValid(pvObject, GetCombatField048(pvObject), GetCombatCurrentAttackDataIndex(pvObject));
}

// Address: 0x00076729
int TestAttackElevationAgainstTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot, void *pvCombatDebugValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iElevation = GetAttackDataElevationIfValid(pvObject, iAttackSlot, 0);
    int iCenterY = GetObjectBoundingBoxCenter(pvObject)->iY;
    int iTargetCenterY = GetObjectBoundingBoxCenter(pvTarget)->iY;
    int iDelta = iTargetCenterY - iCenterY;
    int iHeight = (pvObject->recSize.recMin.iX << 8) + (pvObject->recSize.recMax.iX << 8);
    int iHalfHeight = iHeight / 2;

    sprintf(strCombatText1F0174, "i %d ae %d de %d p y %d op y %d ms %d ps %d h %d",
            iAttackSlot, iElevation, iDelta, iCenterY, iTargetCenterY,
            pvObject->recSize.recMin.iY, pvObject->recSize.recMax.iY, iHeight);

    if (-iHalfHeight > iDelta && -(iHalfHeight + iHeight) < iDelta)
    {
        return iElevation == 1;
    }

    if (iDelta <= iHalfHeight || iHalfHeight + iHeight <= iDelta)
    {
        return iElevation == 0;
    }

    return iElevation == 2;
}

// Address: 0x00076879
int IsAttackSlotArcCoveringTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDirection;
    IntPoint *precTriple;
    int iAngleDifference;

    recDirection.iX = (pvTarget->recPosition.iZ - pvObject->recPosition.iZ) >> 8;
    recDirection.iY = (pvTarget->recPosition.iY - pvObject->recPosition.iY) >> 8;
    recDirection.iZ = (pvTarget->recPosition.iX - pvObject->recPosition.iX) >> 8;

    precTriple = GetAngleTripleFromDirection(&recDirection);
    iAngleDifference = AngleDifference(pvObject->recAngle.iY, precTriple->iY);

    return abs(iAngleDifference) < GetAttackDataArcCenter(pvObject, iAttackSlot, 0) + ATTACK_ARC_CENTER_QUARTER_TURN + GetAttackDataArc(pvObject, iAttackSlot, 0)
        && GetAttackDataArcCenter(pvObject, iAttackSlot, 0) + ATTACK_ARC_CENTER_QUARTER_TURN - GetAttackDataArc(pvObject, iAttackSlot, 0) < abs(iAngleDifference);
}

// Address: 0x00076997
int IsAttackSlotScaledArcCoveringTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot, float fltArcScale)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDirection;
    IntPoint *precTriple;
    int iAngleDifference;

    recDirection.iX = pvTarget->recPosition.iZ - pvObject->recPosition.iZ;
    recDirection.iY = pvTarget->recPosition.iY - pvObject->recPosition.iY;
    recDirection.iZ = pvTarget->recPosition.iX - pvObject->recPosition.iX;

    precTriple = GetAngleTripleFromDirection(&recDirection);
    iAngleDifference = AngleDifference(pvObject->recAngle.iY, precTriple->iY);

    return (float)abs(iAngleDifference) < (float)(GetAttackDataArcCenter(pvObject, iAttackSlot, 0) + ATTACK_ARC_CENTER_QUARTER_TURN) + (float)GetAttackDataArc(pvObject, iAttackSlot, 0) * fltArcScale
        && (float)(GetAttackDataArcCenter(pvObject, iAttackSlot, 0) + ATTACK_ARC_CENTER_QUARTER_TURN) - (float)GetAttackDataArc(pvObject, iAttackSlot, 0) * fltArcScale < (float)abs(iAngleDifference);
}

// Address: 0x00074BCD
// Address: 0x00074BCD
int FollowUpObjectDefendState(ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvCombat->iCombatAnimationState != 0)
    {
        if (GetCombatDefendIndex(pvObject) != -1)
        {
            if (GetAiAnimationGroup(pvObject) != pvCombat->rgpDefend[GetCombatDefendIndex(pvObject)]->iAnimation)
            {
                pvCombat->iCombatAnimationState = 0;
                if (GetCombatField038(pvObject) == COMBAT_MODE_DEFEND)
                {
                    SetCombatField038(pvObject, COMBAT_MODE_NONE);
                }
                SetCombatDefendIndex(pvObject, -1);
            }
        }
    }
    else if (iValue != -1)
    {
        if (GetAiAnimationGroup(pvObject) != pvCombat->rgpDefend[GetCombatDefendIndex(pvObject)]->iAnimation)
        {
            SetAiAnimation(pvObject, pvCombat->rgpDefend[GetCombatDefendIndex(pvObject)]->iAnimation, 0);
            pvObject->pvAiAnimation->bCommandCounter = 1;
            pvObject->pvAiAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
            pvCombat->iCombatAnimationState = 2;
            pvCombat->iStamina -= 10;
        }
    }

    return pvCombat->iCombatAnimationState != 0 && GetCombatDefendIndex(pvObject) != -1;
}

// Address: 0x00074E57
int RunObjectCombatPass(ObjectRecord *pvObject, int iCombatStartRequest)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    unsigned char bAnimationFlags;

    if (pvCombat->iCombatAnimationState != 0)
    {
        if (pvCombat->iCurrentAttackSlot != -1)
        {
            sprintf(strCombatText1F0174, "curAttack %d curA %d curAct %d anim %d",
                    GetCombatField048(pvObject), GetAiAnimationGroup(pvObject),
                    GetCombatCurrentAttackDataIndex(pvObject), GetAttackDataAnimationOfCurrentAttack(pvObject));

            if (GetAiAnimationGroup(pvObject) != GetAttackDataAnimationOfCurrentAttack(pvObject))
            {
                if (GetCombatCurrentAttackDataIndex(pvObject) + 1 < ATTACK_DATA_SLOTS
                    && pvCombat->rgpAttack[GetCombatField048(pvObject)]->rgpAttackData[GetCombatCurrentAttackDataIndex(pvObject) + 1]->bInUse == 1)
                {
                    pvCombat->iCurrentAttackDataIndex++;
                    if ((pvCombat->bDialogFlags & DIALOG_STATE_FLAG_DRAWING) != 0
                        && (GetAttackDataAnimationOfCurrentAttack(pvObject) == 107 || GetAttackDataAnimationOfCurrentAttack(pvObject) == 108))
                    {
                        pvCombat->iCombatAnimationState = 0;
                        pvCombat->iCurrentAttackSlot = -1;
                        if (GetCombatField038(pvObject) != COMBAT_MODE_DEFEND)
                        {
                            SetCombatField038(pvObject, COMBAT_MODE_NONE);
                        }
                    }
                    else
                    {
                        SetAiAnimation(pvObject, GetAttackDataAnimationOfCurrentAttack(pvObject), 0);
                        pvObject->pvAiAnimation->bCommandCounter = 1;
                        pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_DRAWING;
                        bAnimationFlags = pvCombat->bDialogFlags & 0x03;
                        pvCombat->bDialogFlags &= (unsigned char)~0x03;
                        pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | 0x01);
                        pvCombat->iStamina -= 10;
                        SetCombatDialogFlagBit20(pvObject, 0);
                    }
                }
                else
                {
                    if (GetAiNextAnimationGroup(pvObject) != GetAttackDataAnimationOfCurrentAttack(pvObject))
                    {
                        pvCombat->iCombatAnimationState = 0;
                        pvCombat->iCurrentAttackSlot = -1;
                        if (GetCombatField038(pvObject) != COMBAT_MODE_DEFEND)
                        {
                            SetCombatField038(pvObject, COMBAT_MODE_NONE);
                        }
                    }
                }
            }
        }
    }
    else if (iCombatStartRequest != -1)
    {
        pvCombat->iCurrentAttackDataIndex = 0;
        if (GetAiAnimationGroup(pvObject) != GetAttackDataAnimationOfCurrentAttack(pvObject))
        {
            SetAiAnimation(pvObject, GetAttackDataAnimationOfCurrentAttack(pvObject), 0);
            pvObject->pvAiAnimation->bCommandCounter = 1;
            pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_DRAWING;
            pvCombat->iCombatAnimationState = 1;
            bAnimationFlags = pvCombat->bDialogFlags & 0x03;
            pvCombat->bDialogFlags &= (unsigned char)~0x03;
            pvCombat->bDialogFlags |= (unsigned char)(bAnimationFlags | 0x01);
            SetCombatDialogFlagBit20(pvObject, 0);
            pvCombat->iStamina -= 10;
            RunObjectTauntOfType(pvObject, TAUNT_TYPE_START_ATTACK);
        }
    }

    return pvCombat->iCombatAnimationState != 0 && GetCombatField048(pvObject) != -1 && GetCombatField038(pvObject) != COMBAT_MODE_DEFEND;
}

// Address: 0x00074D15
intptr_t StartObjectCombatMode(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    intptr_t ptrAnswer = (intptr_t)pvObject;

    switch (iCombatMode)
    {
        case 0:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[0] != NULL)
            {
                ptrAnswer = StartCombatMode0(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 1:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[1] != NULL)
            {
                ptrAnswer = StartCombatMode1(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 2:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[2] != NULL)
            {
                ptrAnswer = StartCombatMode2(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 3:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[3] != NULL)
            {
                ptrAnswer = StartCombatMode3(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 4:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[4] != NULL)
            {
                ptrAnswer = StartCombatMode4(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 5:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[5] != NULL)
            {
                ptrAnswer = StartCombatMode5(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 6:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[6] != NULL)
            {
                ptrAnswer = StartCombatMode6(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        case 8:
            pvCombat = pvObject->pvCombat;
            ptrAnswer = (intptr_t)pvCombat;
            if (pvCombat->rgpAttack[8] != NULL)
            {
                ptrAnswer = StartCombatMode8(pvObject, iCombatMode, ptrCombatDebugValue1, iCombatDebugValue2);
            }
            break;

        default:
            break;
    }

    return ptrAnswer;
}

// Address: 0x0007540E
intptr_t StartCombatMode0(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    int iCombatState = GetCombatField038(pvObject);

    if (iCombatState == -1)
    {
        pvCombat->iCurrentAttackSlot = 0;
        SetCombatField038(pvObject, 0);
        return RunObjectCombatPass(pvObject, 0);
    }

    return iCombatState;
}

// Address: 0x0007545F
intptr_t StartCombatMode1(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvObject != pvPlayerObject || GetCombatField038(pvObject) == 0)
    {
        pvCombat->iCurrentAttackSlot = 1;
        SetCombatField038(pvObject, 1);
        return RunObjectCombatPass(pvObject, 0);
    }

    return GetCombatField038(pvObject);
}

// Address: 0x000754F6
intptr_t StartCombatMode2(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvObject != pvPlayerObject || GetCombatField038(pvObject) == 1)
    {
        pvCombat->iCurrentAttackSlot = 2;
        SetCombatField038(pvObject, 2);
        return RunObjectCombatPass(pvObject, 0);
    }

    return GetCombatField038(pvObject);
}

// Address: 0x000755E2
intptr_t StartCombatMode4(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    intptr_t ptrAnswer = (intptr_t)pvCombat;
    IntPoint recVector = {0, 0, 0};
    IntPoint recAngles;
    IntPoint recResult;

    if (pvCombat->iCombatDelay == 0)
    {
        ptrAnswer = IsDrawingSword(pvObject);
        if (ptrAnswer == FALSE)
        {
            ptrAnswer = IsSheathingSword(pvObject);
            if (ptrAnswer == FALSE)
            {
                ptrAnswer = GetCombatField038(pvObject);
                if (ptrAnswer == -1)
                {
                    if (pvObject == pvPlayerObject)
                    {
                        recVector.iZ = 25600;
                        recAngles.iX = pvObject->recAngle.iX & 0x7FF;
                        recAngles.iY = pvObject->recAngle.iY & 0x7FF;
                        recAngles.iZ = pvObject->recAngle.iZ & 0x7FF;
                        RotateVectorByAngles((int *)&recVector, (int *)&recAngles);
                        AddVectors((int *)&recResult, (int *)&pvObject->recPosition, (int *)&recVector);
                        ptrCombatDebugValue1 = 1;
                        MoveCharacterForward(pvObject, pvObject->pvFamily->Flags.bSidestepSpeed << 8, 1);
                    }

                    pvCombat->iCurrentAttackSlot = 4;
                    SetCombatField038(pvObject, 4);
                    return RunObjectCombatPass(pvObject, 0);
                }
            }
        }
    }

    return ptrAnswer;
}

// Address: 0x00075708
intptr_t StartCombatMode3(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    int iCombatState = GetCombatField038(pvObject);

    if (iCombatState == -1)
    {
        pvCombat->iCurrentAttackSlot = 3;
        SetCombatField038(pvObject, 3);
        return RunObjectCombatPass(pvObject, 0);
    }

    return iCombatState;
}

// Address: 0x000757D8
intptr_t StartCombatMode5(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    intptr_t ptrAnswer = (intptr_t)pvObject;

    if (pvObject != NULL)
    {
        pvCombat = pvObject->pvCombat;
        ptrAnswer = GetCombatField038(pvObject);
        if (ptrAnswer == -1)
        {
            pvCombat->iCurrentAttackSlot = 5;
            SetCombatField038(pvObject, 5);
            return (int)RunObjectCombatPass(pvObject, 0);
        }
    }

    return ptrAnswer;
}

// Address: 0x0007558E
intptr_t StartCombatMode6(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    int iCombatState = GetCombatField038(pvObject);

    if (iCombatState == -1)
    {
        pvCombat->iCurrentAttackSlot = 6;
        SetCombatField038(pvObject, 6);
        return RunObjectCombatPass(pvObject, 0);
    }

    return iCombatState;
}

// Address: 0x0007575C
intptr_t StartCombatMode8(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    intptr_t ptrAnswer = (intptr_t)pvCombat;

    if (pvCombat->iCombatDelay == 0)
    {
        ptrAnswer = IsDrawingSword(pvObject);
        if (ptrAnswer == FALSE)
        {
            ptrAnswer = IsSheathingSword(pvObject);
            if (ptrAnswer == FALSE)
            {
                ptrAnswer = GetCombatField038(pvObject);
                if (ptrAnswer == -1)
                {
                    pvCombat->iCurrentAttackSlot = 8;
                    SetCombatField038(pvObject, 8);
                    return RunObjectCombatPass(pvObject, 0);
                }
            }
        }
    }

    return ptrAnswer;
}

// Address: 0x000751AA
void StartCombatMode9(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;

    if (IsDrawingOrSheathing(pvObject) != FALSE)
    {
        return;
    }

    if (GetCombatField038(pvObject) != COMBAT_MODE_NONE)
    {
        return;
    }

    if (pvObject == pvPlayerObject)
    {
        SetCombatDefendIndex(pvObject, 0);
        if (FindCombatAttackerInMapChain(pvObject, &pvAttacker) == TRUE)
        {
            if (IsObjectFacingTarget(pvObject, pvAttacker) == TRUE)
            {
                if (pvAttacker->pvCombat->iCombatAnimationState == COMBAT_ANIMATION_STATE_ATTACK)
                {
                    SetCombatDefendIndex(pvObject, GetAttackDataDefenseIndexOfCurrentAttack(pvAttacker));
                }
            }
        }
    }

    SetCombatField038(pvObject, 9);
    FollowUpObjectDefendState(pvObject, 0);
}

// Address: 0x00075279
int perhaps_RunPlayerAutoDefend()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;
    DefendEntry *pvDefendEntry;
    int iDefendIndex;
    int iFirstCollideFrame;
    int iCollideFrameDelta;
    int iDefendFrameDelta;

    if (FindCombatAttackerInMapChain(pvPlayerObject, &pvAttacker) == FALSE)
    {
        return FALSE;
    }

    while (1)
    {
        if (IsObjectFacingTarget(pvPlayerObject, pvAttacker) != 0)
        {
            if ((pvAttacker->pvCombat->bDialogFlags & (DIALOG_STATE_FLAG_ATTACK_ANIMATION | DIALOG_STATE_FLAG_DEFEND_ANIMATION)) != 0
                && pvAttacker->pvCombat->iCombatAnimationState == COMBAT_ANIMATION_STATE_ATTACK)
            {
                iCollideFrameDelta = GetAttackDataFirstCollideFrameOfCurrentAttack(pvAttacker) - GetAiAnimationProgramCounter(pvAttacker);
                iDefendFrameDelta = GetAttackDataFirstDefendFrameOfCurrentAttack(pvAttacker) - GetAiAnimationProgramCounter(pvAttacker);
                iDefendIndex = GetAttackDataDefenseIndexOfCurrentAttackIfCombatField038IsValid(pvAttacker);

                pvDefendEntry = pvPlayerObject->pvCombat->rgpDefend[iDefendIndex];
                iFirstCollideFrame = pvDefendEntry->iFirstCollideFrame;

                if ((iFirstCollideFrame < iDefendFrameDelta || iDefendFrameDelta <= 0)
                    && iFirstCollideFrame + pvDefendEntry->iCollideDuration > iDefendFrameDelta
                    && iFirstCollideFrame < iCollideFrameDelta
                    && iFirstCollideFrame + pvDefendEntry->iCollideDuration > iCollideFrameDelta)
                {
                    break;
                }
            }
        }

        pvAttacker = FindEngagedAttackerInChainFrom(pvAttacker, pvAttacker);
        if (pvAttacker == NULL)
        {
            return FALSE;
        }
    }

    StartCombatMode9(pvPlayerObject);

    return TRUE;
}

// Address: 0x00076D17
int GetAttackEntryType(ObjectRecord *pvObject, int iAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->rgpAttack[iAttackSlot]->iType;
}

// Address: 0x00073EDE
int SetAttackEntryAnimationFrames(ObjectRecord *pvObject, int iAttackSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    AttackEntry *pvEntry = pvObject->pvCombat->rgpAttack[iAttackSlot];
    int iTotalFrames = 0;
    int iAttackData;

    if (GetAttackEntryType(pvObject, iAttackSlot) == 2)
    {
        for (iAttackData = 0; iAttackData < pvEntry->iAttackCount; iAttackData++)
        {
            pvEntry->rgpAttackData[iAttackData]->iAnimationFrames = GetAiAnimationGroupFrameCount(pvObject, GetAttackDataAnimation(pvObject, iAttackSlot, iAttackData));
            iTotalFrames += pvEntry->rgpAttackData[iAttackData]->iAnimationFrames;
        }
    }
    else
    {
        pvEntry->rgpAttackData[0]->iAnimationFrames = GetAiAnimationGroupFrameCount(pvObject, GetAttackDataAnimation(pvObject, iAttackSlot, 0));
        iTotalFrames = pvEntry->rgpAttackData[0]->iAnimationFrames;
    }

    pvEntry->iAnimationFrames = iTotalFrames;

    return iTotalFrames;
}

// Address: 0x00074026
void BuildCombatTauntList(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;
    RaiScriptRecord *pvRaiRecord = FindRaiRecordByScriptStart(pvObject->pvScript);
    RaiExtraRecord recExtra;
    TauntEntry **pvTauntList;
    int iTauntIndex;
    int iTaunt;

    memset(&recExtra, 0, sizeof(RaiExtraRecord));
    if (pvRaiRecord != NULL && pvRaiRecord->pvExtra != NULL)
    {
        memcpy(&recExtra, pvRaiRecord->pvExtra, sizeof(RaiExtraRecord));
    }

    iFirstTauntIndex1F0590 = recExtra.wFirstTauntIndex;
    pvCombat->wAttackVertexIndex = recExtra.wAttackVertexIndex;
    pvCombat->iCombatSphereSize = recExtra.wCombatSphereSize;
    pvCombat->iCombatSphereSize <<= 8;
    if (recExtra.wAttackMinRange != 0)
    {
        pvCombat->iAttackMinRange = recExtra.wAttackMinRange << 8;
    }
    if (recExtra.wAttackMaxRange != 0)
    {
        pvCombat->iAttackMaxRange = recExtra.wAttackMaxRange << 8;
    }
    if (recExtra.wAttackMidRange != 0)
    {
        pvCombat->iIdealRange = recExtra.wAttackMidRange << 8;
    }

    pvCombat->iTauntCount = pvObject->pvFamily->Flags.bFlag55;
    pvCombat->pvTauntList = NULL;
    if (pvCombat->iTauntCount > 0)
    {
        pvTauntList = (TauntEntry **)AllocateMemory(sizeof(TauntEntry *) * pvCombat->iTauntCount);
        pvCombat->pvTauntList = pvTauntList;
        if (pvCombat->pvTauntList != NULL)
        {
            iTauntIndex = iFirstTauntIndex1F0590;
            OpenTrackRecord(pvCombat->pvTauntList, "0x%p: combat taunts", pvObject);
            for (iTaunt = 0; iTaunt < pvCombat->iTauntCount; iTaunt++)
            {
                pvCombat->pvTauntList[iTaunt] = &recCombatTables1A4E31.pvTaunt[iTauntIndex];
                sprintf(strCombatText1F0174, "index %d taunt %d type %d", iTaunt, iTauntIndex, (unsigned char)recCombatTables1A4E31.pvTaunt[iTauntIndex].bType);
                iTauntIndex++;
            }
        }
    }
}

// Address: 0x00074234
struct CombatRecord *BuildCombatRecord(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    ObjectSizeRecord recObjectSize;
    ObjectSizeRecord recDefendSize;
    ObjectSizeRecord recFightSize;
    struct SphereRecord *pvFightSphere;
    struct SphereRecord *pvDefendSphere;
    int iSerial;
    int iAttackSlot;
    int iDefendSlot;
    int iDefendIndex;
    int iAttack;
    int iMinRange;
    int iMaxRange;
    int iMidRangeSum;
    int iRangeCount;
    int bRangeFound;

    if (pvObject->pvCombat != NULL)
    {
        CloseTrackRecord(pvObject->pvCombat->pvTauntList, "0x%p: combat taunts", pvObject);
        if (pvObject->pvCombat->pvTauntList != NULL)
        {
            FreeMemory(pvObject->pvCombat->pvTauntList);
        }

        pvCombat = pvObject->pvCombat;
        iSerial = pvCombat->iSerial;
        memcpy(&recObjectSize, &pvCombat->recObjectSize, OBJECT_SIZE_RECORD_SIZE);
        memcpy(&recDefendSize, &pvCombat->recDefendSize, OBJECT_SIZE_RECORD_SIZE);
        memcpy(&recFightSize, &pvCombat->recFightSize, OBJECT_SIZE_RECORD_SIZE);
        pvFightSphere = pvCombat->pvFightSphere;
        pvDefendSphere = pvCombat->pvDefendSphere;
        memset(pvCombat, 0, sizeof(CombatRecord));
        pvCombat->iSerial = iSerial;
        memcpy(&pvCombat->recObjectSize, &recObjectSize, OBJECT_SIZE_RECORD_SIZE);
        memcpy(&pvCombat->recDefendSize, &recDefendSize, OBJECT_SIZE_RECORD_SIZE);
        memcpy(&pvCombat->recFightSize, &recFightSize, OBJECT_SIZE_RECORD_SIZE);
        pvCombat->pvFightSphere = pvFightSphere;
        pvCombat->pvDefendSphere = pvDefendSphere;
    }
    else
    {
        pvObject->pvCombat = (CombatRecord *)AllocateMemory(sizeof(CombatRecord));
        pvCombat = pvObject->pvCombat;
        OpenTrackRecord(pvCombat, "0x%p: combat", pvObject);
        recMapSystemState1A37AE.iTotalObjectBytes += sizeof(CombatRecord);
        memset(pvCombat, 0, sizeof(CombatRecord));
        pvCombat->iSerial = iCombatSerialCounter1A4E3D++;
    }

    pvCombat->iAttackSkill = 129 - pvObject->pvFamily->Flags.bUnknown3E;
    pvCombat->iAggression = 129 - pvObject->pvFamily->Flags.bUnknown3A;
    pvCombat->iChattiness = 129 - pvObject->pvFamily->Flags.bUnknown57;
    pvCombat->iTwitchiness = 129 - pvObject->pvFamily->Flags.bUnknown58;
    pvCombat->iDefenseSkill = 129 - pvObject->pvFamily->Flags.bUnknown3F;
    pvCombat->iDefensiveness = 129 - pvObject->pvFamily->Flags.bUnknown3B;
    pvCombat->iAllied = pvObject->pvFamily->Flags.bUnknown40;
    pvCombat->iAlignment = pvObject->pvFamily->Flags.bUnknown41;
    pvCombat->iCombatGroup = pvObject->pvFamily->Flags.bUnknown42;
    pvCombat->iStrength = pvObject->pvFamily->Flags.bUnknown02;
    pvCombat->iArmor = pvObject->pvFamily->Flags.bUnknown04;
    pvCombat->iDefendIndex = -1;
    pvCombat->iCurrentAttackSlot = -1;
    pvCombat->pvTargetObject = NULL;
    pvCombat->pvObject = pvObject;
    pvCombat->pNext = NULL;
    pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_SHEATHING;
    pvCombat->iStamina = 50;
    pvCombat->iAttackedByArmedAttacker = 0;
    pvCombat->iCombatTargetHitCount = 0;
    pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_DRAWING;
    SetCombatField038(pvObject, COMBAT_MODE_NONE);
    SetCombatDialogFlagBit20(pvObject, 0);
    memset(pvCombat->rgpAttack, 0, sizeof(pvCombat->rgpAttack));
    memset(pvCombat->rgpDefend, 0, sizeof(pvCombat->rgpDefend));
    BuildCombatTauntList(pvObject);

    for (iAttackSlot = 0; iAttackSlot < ATTACK_SLOT_COUNT; iAttackSlot++)
    {
        if (pvObject->pvFamily->Flags.rgAttackIndex[iAttackSlot] != 0)
        {
            pvCombat->rgpAttack[iAttackSlot] = &recCombatTables1A4E31.pvAttack[pvObject->pvFamily->Flags.rgAttackIndex[iAttackSlot]];
            SetAttackEntryAnimationFrames(pvObject, iAttackSlot);
            if (GetAttackDataFirstCollideFrame(pvObject, iAttackSlot, 0) >= GetAttackDataFrameCount(pvObject, iAttackSlot, 0)
                || GetAttackDataCollideDuration(pvObject, iAttackSlot, 0) + GetAttackDataFirstCollideFrame(pvObject, iAttackSlot, 0) > GetAttackDataFrameCount(pvObject, iAttackSlot, 0))
            {
                ErrorLog("attack%.2d is invalid", pvObject->pvFamily->Flags.rgAttackIndex[iAttackSlot]);
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "combat.c");
                SysExit(165);
            }
        }
        else
        {
            pvCombat->rgpAttack[iAttackSlot] = NULL;
        }
    }

    iDefendIndex = 0;
    for (iDefendSlot = 0; iDefendSlot < DEFEND_SLOT_COUNT; iDefendSlot++)
    {
        if (pvObject->pvFamily->Flags.rgDefendIndex[iDefendIndex] != 0)
        {
            sprintf(strCombatText1F0174, "ci defend %d is defend %d", iDefendSlot, (unsigned char)pvObject->pvFamily->Flags.rgDefendIndex[iDefendIndex]);
            pvCombat->rgpDefend[iDefendSlot] = &recCombatTables1A4E31.pvDefend[pvObject->pvFamily->Flags.rgDefendIndex[iDefendIndex++]];
            pvCombat->rgpDefend[iDefendSlot]->iAnimationFrames = GetAiAnimationGroupFrameCount(pvObject, pvCombat->rgpDefend[iDefendSlot]->iAnimation);
            pvCombat->rgpDefend[iDefendSlot]->bInUse = TRUE;
        }
    }

    iMinRange = 0x7FFFFFFF;
    iMaxRange = 0;
    iMidRangeSum = 0;
    iRangeCount = 0;
    bRangeFound = FALSE;
    for (iAttack = 0; iAttack < ATTACK_SLOT_COUNT; iAttack++)
    {
        if (pvCombat->rgpAttack[iAttack] != NULL)
        {
            iRangeCount++;
            if (pvCombat->rgpAttack[iAttack]->rgpAttackData[0]->bInUse == 1)
            {
                if (pvCombat->rgpAttack[iAttack]->iMinRange < iMinRange)
                {
                    iMinRange = pvCombat->rgpAttack[iAttack]->iMinRange;
                }
                if (pvCombat->rgpAttack[iAttack]->rgpAttackData[0]->iMaxRange > iMaxRange)
                {
                    iMaxRange = pvCombat->rgpAttack[iAttack]->iMaxRange;
                }
                iMidRangeSum += (pvCombat->rgpAttack[iAttack]->iMaxRange - pvCombat->rgpAttack[iAttack]->iMinRange) / 2 + pvCombat->rgpAttack[iAttack]->iMinRange;
                bRangeFound = TRUE;
            }
        }
    }

    if (bRangeFound == FALSE)
    {
        iMinRange = 10000;
        iMaxRange = 30000;
        iMidRangeSum = 20000;
        iRangeCount = 1;
    }

    pvCombat->iAttackMinRange = iMinRange;
    pvCombat->iAttackMaxRange = iMaxRange;
    pvCombat->iIdealRange = iMidRangeSum / iRangeCount;

    return pvCombat;
}

// Address: 0x000777F8
void ClearCombatDialogAnimationFlags(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->bDialogFlags &= (unsigned char)~0x03;
}

// Address: 0x000A05D0
int IsObjectEngagedInCombat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL)
    {
        return FALSE;
    }
    if (pvObject->bAiType == 8 && pvObject->bDead != 0)
    {
        return FALSE;
    }
    if (pvObject->pvCombat == NULL)
    {
        return FALSE;
    }
    if (pvObject->pvCombat->pvTargetObject == pvObject)
    {
        return FALSE;
    }

    return TRUE;
}

// Address: 0x000A0638
ObjectRecord *GetCombatTargetPlayerObject()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvTarget;

    pvTarget = pvPlayerObject;
    if (IsObjectEngagedInCombat(pvPlayerObject) == TRUE)
    {
        return pvTarget;
    }

    return pvPlayerObject;
}

// Address: 0x00076033
int FindCombatAttackerInMapChain(ObjectRecord *pvTarget, ObjectRecord **ppvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;

    if (pvTarget == NULL)
    {
        return FALSE;
    }

    for (pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
    {
        if (pvObject != pvTarget && pvObject->pvCombat != NULL
            && pvObject->pvCombat->pvTargetObject == pvTarget
            && GetCombatField145(pvObject) == 1
            && IsDead(pvObject) == 0)
        {
            *ppvAttacker = pvObject;
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x00075F4F
ObjectRecord *FindCombatAttackerOfObject(ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;

    if (pvTarget == NULL)
    {
        return NULL;
    }
    if (FindCombatAttackerInMapChain(pvTarget, &pvAttacker) == TRUE)
    {
        return pvAttacker;
    }

    return NULL;
}

// Address: 0x00075C3F
RtxEntry *GetRtxEntryAndStopItsSound(int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvEntry;

    pvEntry = GetRtx(iLabel);
    if (pvEntry == NULL)
    {
        return NULL;
    }

    StopSoundHandle(pvEntry->wSoundHandle);
    pvEntry->wSoundHandle = -1;

    return pvEntry;
}

// Address: 0x00072F3F
void ClearObjectCombatState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->bAiType == 8)
    {
        ClearNodeTags(pvObject);
        SetDialogWeaponDrawnFlag(pvObject, 0);
        SetCombatField145(pvObject, 0);
    }
    else
    {
        if (pvObject->bAiType != 1)
        {
            pvObject->bAiType = 1;
            pvObject->bAiMode = 0;
        }
        if (pvObject->bDead != 0)
        {
            ClearObjectFlag2(pvObject);
        }
        SetDialogWeaponDrawnFlag(pvObject, 0);
        SetCombatField145(pvObject, 0);
    }
}

// Address: 0x00075953
int StepObjectTowardTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recVector;
    IntPoint *precTriple;
    int iAngle;

    if (pvObject == NULL || pvTarget == NULL)
    {
        return FALSE;
    }

    SubtractVectors(&recVector.iX, &pvTarget->recPosition.iX, &pvObject->recPosition.iX);
    ScaleVectorByPowerOfTwo(&recVector.iX, -8);
    precTriple = GetAngleTripleFromDirection(&recVector);
    iAngle = precTriple->iY;
    iAngle = -AngleFromPositionDelta(pvObject->recPosition.iX - pvTarget->recPosition.iX,
                                     pvObject->recPosition.iZ - pvTarget->recPosition.iZ) & 0x7FF;
    OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, 3000);

    return FALSE;
}

// Address: 0x00075A20
void RunObjectDeath(ObjectRecord *pvObject, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;

    if (pvObject == NULL)
    {
        return;
    }

    if (pvObject == pvPlayerObject && (dwCheatDrevil1F29CC != 0 || iPlayerFlag1A38B1 != 0))
    {
        return;
    }

    if (pvObject->pvFamily->Flags.bFlag45 == 0)
    {
        if (bFlag == 0 && AiAnimationGroupIsLoaded(pvObject, ANIM_DEATH_FIGHT_HARD) != 0)
        {
            if (pvObject == pvPlayerObject)
            {
                if (perhaps_iPlayerDeathAnimationGroup1A38B5 == 0)
                {
                    perhaps_iPlayerDeathAnimationGroup1A38B5 = ANIM_DEATH_FIGHT_HARD;
                }
            }
            else
            {
                SetAiAnimation(pvObject, ANIM_DEATH_FIGHT_HARD, 0);
                SetDialogMapFlag(pvObject, 124);
            }
        }
        else
        {
            if (pvObject == pvPlayerObject)
            {
                if (perhaps_iPlayerDeathAnimationGroup1A38B5 == 0)
                {
                    perhaps_iPlayerDeathAnimationGroup1A38B5 = ANIM_DEATH_FIGHT_STAB;
                }
            }
            else
            {
                SetAiAnimation(pvObject, ANIM_DEATH_FIGHT_STAB, 0);
                SetDialogMapFlag(pvObject, 123);
            }
        }

        if (pvObject != pvPlayerObject)
        {
            if (FindArmedAttackerInChainAroundObject(pvObject, &pvAttacker) == TRUE)
            {
                sendmessage(pvObject, pvAttacker, 53250);
            }

            SetCombatField145(pvObject, 0);
        }
    }

    SetCombatField038(pvObject, COMBAT_MODE_NONE);
    ClearObjectCombatState(pvObject);
    pvObject->bAiType = 8;
    SetDialogWeaponDrawnFlag(pvObject, 0);
    SetCombatField145(pvObject, 0);

    if (pvObject == pvPlayerObject)
    {
        zapplayer(NULL, -256);
    }
}

// Address: 0x00075B92
void RunAiDeathAnimation(ObjectRecord *pvObject, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL)
    {
        return;
    }

    if (bFlag == 0 && AiAnimationGroupIsLoaded(pvObject, ANIM_DEATH_FIGHT_HARD) != 0)
    {
        SetAiAnimation(pvObject, ANIM_DEATH_FIGHT_HARD, 0);
        if (pvObject->pvCombat != NULL)
        {
            SetDialogMapFlag(pvObject, 124);
        }
    }
    else if (AiAnimationGroupIsLoaded(pvObject, ANIM_DEATH_FIGHT_STAB) != 0)
    {
        SetAiAnimation(pvObject, ANIM_DEATH_FIGHT_STAB, 0);
        if (pvObject->pvCombat != NULL)
        {
            SetDialogMapFlag(pvObject, 123);
        }
    }

    pvObject->bAiType = 8;
}

// Address: 0x00075F9B
ObjectRecord *FindEngagedAttackerInChainFrom(ObjectRecord *pvTarget, ObjectRecord *pvFromAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;

    if (pvTarget == NULL)
    {
        return NULL;
    }

    for (pvObject = pvFromAttacker->pLast; pvObject != NULL; pvObject = pvObject->pLast)
    {
        if (pvObject != pvTarget && pvObject->pvCombat != NULL
            && pvObject->pvCombat->pvTargetObject == pvTarget
            && GetCombatField145(pvObject) == 1
            && IsDead(pvObject) == 0)
        {
            return pvObject;
        }
    }

    return NULL;
}

// Address: 0x000760D3
int16_t FindNearestEngagedAttackerOfObject(ObjectRecord *pvTarget, ObjectRecord **ppvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;
    ObjectRecord *pvNearestAttacker;
    int iDistance;
    int iNearestDistance;

    pvNearestAttacker = NULL;
    iNearestDistance = 0xFFFF;

    if (pvTarget == NULL)
    {
        return 0;
    }

    pvAttacker = FindCombatAttackerOfObject(pvTarget);
    if (pvAttacker != NULL)
    {
        while (pvAttacker != NULL)
        {
            iDistance = GetMapDistanceBetweenObjects(pvTarget, pvAttacker);
            if (iDistance < iNearestDistance)
            {
                iNearestDistance = iDistance;
                pvNearestAttacker = pvAttacker;
            }

            pvAttacker = FindEngagedAttackerInChainFrom(pvTarget, pvAttacker);
        }
    }

    *ppvAttacker = pvNearestAttacker;

    return pvNearestAttacker != NULL;
}

// Address: 0x0007617C
void RunCombatWeaponAttackPass(ObjectRecord *pvVictim, ObjectRecord *pvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvVictim != pvPlayerObject && pvVictim->pvFamily->Flags.bFlag66 != 0
        && pvAttacker->pvFamily->Flags.bWeaponItemKey != pvVictim->pvFamily->Flags.bFlag66)
    {
        return;
    }

    StepObjectTowardTarget(pvVictim, pvAttacker);
    RunHitVictimCombatPass(pvVictim);

    if (pvVictim != pvPlayerObject)
    {
        PlayAnimation(pvVictim, ANIM_FIGHT_HURT_1, 0);
    }
    else if (iPlayerFlag1A38B1 == 0)
    {
        if (IsHoldingWeapon(pvVictim) != 0 || GetDialogWeaponDrawnFlag(pvVictim) != 0)
        {
            if ((iMainLoopFrame1E9F78 & 1) != 0)
            {
                PlayAnimation(pvVictim, ANIM_FIGHT_HURT_2, 0);
            }
            else
            {
                PlayAnimation(pvVictim, ANIM_FIGHT_HURT_1, 0);
            }
        }
        else if (AiAnimationGroupIsLoaded(pvVictim, ANIM_FIGHT_HURT_FRONT) != 0)
        {
            if (IsObjectFacingTarget(pvVictim, pvAttacker) != 0)
            {
                PlayAnimation(pvVictim, ANIM_FIGHT_HURT_FRONT, 0);
            }
            else
            {
                PlayAnimation(pvVictim, ANIM_FIGHT_HURT_BACK, 0);
            }
        }
        else if ((iMainLoopFrame1E9F78 & 1) != 0)
        {
            PlayAnimation(pvVictim, ANIM_EXPLORE_HURT_2, 0);
        }
        else
        {
            PlayAnimation(pvVictim, ANIM_EXPLORE_HURT_1, 0);
        }
    }
    else
    {
        return;
    }

    if (pvVictim->pvFamily->Flags.bFlag66 == 0
        || pvAttacker->pvFamily->Flags.bWeaponItemKey == pvVictim->pvFamily->Flags.bFlag66)
    {
        ApplyAttackDamageToVictim(pvVictim, pvAttacker);

        if (IsWeaponCharged(pvAttacker) != FALSE)
        {
            chargeweapon(pvAttacker, 0);
        }
    }
}

// Address: 0x00076313
void RunCombatBareHandAttackPass(ObjectRecord *pvVictim, ObjectRecord *pvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    StepObjectTowardTarget(pvVictim, pvAttacker);

    if (pvVictim != pvPlayerObject)
    {
        PlayAnimation(pvVictim, ANIM_FIGHT_HURT_1, 0);
    }
    else if (iPlayerFlag1A38B1 == 0)
    {
        if (IsHoldingWeapon(pvVictim) == 0 && GetDialogWeaponDrawnFlag(pvVictim) == 0)
        {
            if ((iMainLoopFrame1E9F78 & 1) != 0)
            {
                PlayAnimation(pvVictim, ANIM_EXPLORE_HURT_2, 0);
            }
            else
            {
                PlayAnimation(pvVictim, ANIM_EXPLORE_HURT_1, 0);
            }
        }
        else if ((iMainLoopFrame1E9F78 & 1) != 0)
        {
            PlayAnimation(pvVictim, ANIM_FIGHT_HURT_2, 0);
        }
        else
        {
            PlayAnimation(pvVictim, ANIM_FIGHT_HURT_1, 0);
        }
    }
    else
    {
        return;
    }

    if (dwCheatDrevil1F29CC == 0 || pvVictim != pvPlayerObject)
    {
        adjusthealth(pvVictim, -(int)pvAttacker->pvFamily->Flags.bFlag60, 0);

        if (health(pvVictim) <= 0)
        {
            if (pvVictim != pvPlayerObject)
            {
                RunObjectTauntOfType(pvVictim, TAUNT_TYPE_DYING);
            }

            RunObjectDeath(pvVictim, 0);
        }
    }
}

// Address: 0x000764C1
void ApplyAttackDamageToVictim(ObjectRecord *pvVictim, ObjectRecord *pvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAttackDamage;

    if (dwCheatDrevil1F29CC != 0 && pvVictim == pvPlayerObject)
    {
        return;
    }

    iAttackDamage = GetAttackDataDamageOfCurrentAttack(pvAttacker)
                    * ((int)strength(pvAttacker) + 100) / 100;
    adjusthealth(pvVictim, iAttackDamage * (int)armor(pvVictim) / 100 - iAttackDamage, 0);

    if (health(pvVictim) <= 0)
    {
        RunObjectTauntOfType(pvVictim, TAUNT_TYPE_DYING);
        RunObjectTauntOfType(pvAttacker, TAUNT_TYPE_KILLED_TARGET);

        if (GetAttackDataTypeOfCurrentAttack(pvAttacker) != 0)
        {
            RunObjectDeath(pvVictim, 1);
        }
        else
        {
            RunObjectDeath(pvVictim, 0);
        }
    }
}

// Address: 0x00076595
int FindEngagedCombatAttackerInMapChain(ObjectRecord *pvObject, ObjectRecord **ppvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvFound;

    for (pvFound = recMapSystemState1A37AE.pvMapChainHead; pvFound != NULL; pvFound = pvFound->pLast)
    {
        if (pvFound != pvObject && pvFound->pvCombat != NULL && pvFound->pvCombat->pvTargetObject != NULL
            && pvFound->bAiType != 8 && GetCombatField145(pvFound) == 1)
        {
            if (ppvAttacker != NULL)
            {
                *ppvAttacker = pvFound;
            }

            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x00076626
int AreObjectsAttackingSameTarget(ObjectRecord *pvObject, ObjectRecord *pvOther)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvOther != pvObject && pvOther->pvCombat != NULL
        && pvOther->pvCombat->pvTargetObject == pvObject->pvCombat->pvTargetObject;
}

// Address: 0x00076682
int FindArmedAttackerInChainAroundObject(ObjectRecord *pvObject, ObjectRecord **ppvAttacker)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvFound;

    pvFound = pvObject->pLast;

    do
    {
        if (AreObjectsAttackingSameTarget(pvObject, pvFound) == TRUE && pvFound->bAiType != 8
            && (IsHoldingWeapon(pvFound) != 0 || GetDialogWeaponDrawnFlag(pvFound) != 0)
            && pvFound != pvPlayerObject)
        {
            *ppvAttacker = pvFound;
            return TRUE;
        }

        pvFound = pvFound->pLast;
        if (pvFound == NULL)
        {
            pvFound = recMapSystemState1A37AE.pvMapChainHead;
        }
    } while (pvFound != pvObject);

    return FALSE;
}

// Address: 0x000BF3B5
void RunHitVictimCombatPass(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;
}

// Address: 0x000B4563
intptr_t swordai(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *precVector;
    IntPoint recVector;
    int piAngles[4];
    int iSwingHeight;
    FloatPointXZ recPosition;

    precVector = ScapeRayFromPoint(pvObject->recPosition.iX >> 8, pvObject->recPosition.iZ >> 8);
    piAngles[3] = (int)(intptr_t)GetAngleTripleFromDirection(precVector);
    recVector.iX = -1500;
    recVector.iY = 0;
    recVector.iZ = 0;
    piAngles[0] = 0;
    piAngles[1] = pvObject->recAngle.iY;
    piAngles[2] = 0;
    RotateVectorByAngles((int *)&recVector, piAngles);
    pvObject->recPosition.iX += recVector.iX;
    pvObject->recPosition.iZ += recVector.iZ;

    iSwingHeight = 70;
    if (ptrScriptRunHandle16000C != 0)
    {
        if (pvObject->bJumpTimer1C6 > 0)
        {
            iSwingHeight = -(iSwingHeight * rgaiSwingRamp1A4BDA[pvObject->bJumpTimer1C6]) + pvObject->iJumpTargetY1C2;
            pvObject->recPosition.iY = iSwingHeight;
            pvObject->bJumpTimer1C6 = (signed char)((unsigned char)pvObject->bJumpTimer1C6
                - (unsigned char)(iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4));
        }
        else
        {
            pvObject->recPosition.iY += GetJumpRiseHeight(pvObject);
        }
    }
    else
    {
        iSwingHeight = -(iSwingHeight * rgaiSwingRamp1A4BDA[pvObject->bJumpTimer1C6]) + pvObject->iJumpTargetY1C2;
        pvObject->recPosition.iY = iSwingHeight;
        pvObject->bJumpTimer1C6 = (signed char)((unsigned char)pvObject->bJumpTimer1C6
            + (unsigned char)(iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4));
        if (rgaiSwingRamp1A4BDA[pvObject->bJumpTimer1C6] >= 256)
        {
            ptrScriptRunHandle16000C = 1;
        }
    }

    recPosition.fltZ = (float)(pvObject->recPosition.iZ / 256);
    recPosition.fltX = (float)(pvObject->recPosition.iX / 256);
    iSwingHeight = (int)(ScapeHeightAtPoint(recPosition.fltX, recPosition.fltZ) * 256.0f);
    if (pvObject->recPosition.iY - 60 > iSwingHeight)
    {
        pvObject->recPosition.iY = iSwingHeight - 60;
        SetObjectFlag1(pvObject);
    }

    return 1;
}

// Address: 0x000B4793
intptr_t projectileai(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recVector;
    IntPoint recAngles;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    CollisionList *pvCollisionList;
    struct ObjectRecord *pvSecondObject;
    unsigned int dwBestDistance;
    int iDistance;
    IntPoint recRestored;
    int iBlockHitFound;
    int iFirstIndex;
    int iHitIndex;

    dwBestDistance = 0x7FFF;
    recVector.iX = 0;
    recVector.iY = 0;
    recVector.iZ = (int)pvObject->pvFamily->Flags.bMoveSpeed << 8;
    iDistance = recVector.iZ;
    recVector.iZ = (recFrameTimingState1EEBF4.iFrameStepPublished * iDistance) >> 8;
    recAngles.iX = pvObject->recAngle.iX;
    recAngles.iY = pvObject->recAngle.iY & 0x7FF;
    recAngles.iZ = pvObject->recAngle.iZ;
    recRestored.iX = pvObject->recPosition.iX;
    recRestored.iY = pvObject->recPosition.iY;
    recRestored.iZ = pvObject->recPosition.iZ;
    RotateVectorByAngles((int *)&recVector, (int *)&recAngles);
    pvObject->recPosition.iX += recVector.iX;
    pvObject->recPosition.iY += recVector.iY;
    pvObject->recPosition.iZ += recVector.iZ;

    if (DistanceBetweenObjects(pvObject, pvObject->pvUnknown08) >= 0xbb800)
    {
        return 0;
    }

    if (IsObjectAboveWorldScape(pvObject, 0) != 0)
    {
        pvObject->recPosition.iX = recRestored.iX;
        pvObject->recPosition.iY = recRestored.iY;
        pvObject->recPosition.iZ = recRestored.iZ;
        return 0;
    }

    iDistance = iDistance / 256;
    BuildPreCollide(&pvObject->recPosition, iDistance, pvObject->pvAnimationBlock);

    recPositionEnd.iX = pvObject->recPosition.iX / 256;
    recPositionEnd.iY = pvObject->recPosition.iY / 256;
    recPositionEnd.iZ = pvObject->recPosition.iZ / 256;
    recPositionStart.iX = recRestored.iX / 256;
    recPositionStart.iY = recRestored.iY / 256;
    recPositionStart.iZ = recRestored.iZ / 256;

    dwBestDistance = 0x7FFF;
    iBlockHitFound = 0;
    for (iFirstIndex = 0; iFirstIndex < iCollisionListCount1DDEE0; ++iFirstIndex)
    {
        if (rgpvPreCollideFirstObject1DD998[iFirstIndex] != pvObject->pvUnknown08)
        {
            pvCollisionList = CollisionListSegmentQuery(
                (CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iFirstIndex],
                (int *)&recPositionStart, (int *)&recPositionEnd, 0);
            if (pvCollisionList != NULL)
            {
                if (pvCollisionList != (CollisionList *)-1)
                {
                    for (iHitIndex = 0; iHitIndex < pvCollisionList->iHitCount; ++iHitIndex)
                    {
                        if (pvCollisionList->rgEntry[iHitIndex].dwDistance < dwBestDistance)
                        {
                            recRestored.iX = pvCollisionList->rgEntry[iHitIndex].recPosition.iX << 8;
                            recRestored.iY = pvCollisionList->rgEntry[iHitIndex].recPosition.iY << 8;
                            recRestored.iZ = pvCollisionList->rgEntry[iHitIndex].recPosition.iZ << 8;
                            dwBestDistance = pvCollisionList->rgEntry[iHitIndex].dwDistance;
                        }
                    }

                    iBlockHitFound = 1;
                }
            }
        }
    }

    if (iBlockHitFound != 1)
    {
        for (iFirstIndex = 0; ; ++iFirstIndex)
        {
            if (iFirstIndex >= rgptrCollisionListIndex1DDCD8[128])
            {
                return 1;
            }

            pvSecondObject = rgpvPreCollideSecondObject1DDA98[iFirstIndex];
            if (pvSecondObject != pvObject->pvUnknown08
                && TestObjectSphereListAgainstSegment(pvSecondObject, &recPositionStart, &recPositionEnd) != 0)
            {
                break;
            }
        }

        if (pvSecondObject->pvCombat != NULL)
        {
            sendmessage(pvObject, pvSecondObject, 53253);
        }
    }

    pvObject->recPosition.iX = recRestored.iX;
    pvObject->recPosition.iY = recRestored.iY;
    pvObject->recPosition.iZ = recRestored.iZ;
    return 0;
}
