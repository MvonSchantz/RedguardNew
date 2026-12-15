
#include "redguard.h"
#include "collide2.h"

#include "3dfx.h"
#include "animate.h"
#include "cheats.h"
#include "collide.h"
#include "combat.h"
#include "control.h"
#include "debug.h"
#include "dialog.h"
#include "findedge.h"
#include "gentask.h"
#include "log.h"
#include "main.h"
#include "mapfam.h"
#include "mnumain.h"
#include "physics.h"
#include "player.h"
#include "speed.h"
#include "surface.h"
#include "task.h"
#include "vector.h"
#include "xngine.h"

#include <stdlib.h>

#if defined(PORTED)
static const int iAnimationCombatStyleCount =
    sizeof(rgiAnimationGroupCombatStyle1A3366) / sizeof(rgiAnimationGroupCombatStyle1A3366[0]);
#endif

// Address: 0x001A4D47
Collide2MeasureState1A4D47 recCollide2MeasureState1A4D47;

// Address: 0x001A4D17
int iUnknown1A4D17 = 0;

// Address: 0x001A4D1B
int iUnknown1A4D1B = 0;


// Address: 0x00065096
// Address: 0x00065096
void MarkSurfaceSlopeUnder(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int bSecondSegment;
    int iPostCollideHeight;
    int iFirstHeadY;
    int iSecondHeadY;
    IntPoint recSegmentStart;
    IntPoint recSegmentEnd;
    IntPoint recBlockSegmentStart;
    IntPoint recBlockSegmentEnd;
    int iFirstDistance;
    int iSecondDistance;
    int iFirstHitY;
    int iSecondHitY;
#if defined(PORTED)
    IntPoint recFirstNormal = {0, 0, 0};
#else
    IntPoint recFirstNormal;
#endif
    IntPoint recSecondNormal;
    int iListIndex;
    int iEntryIndex;
    int iHitDistance;
    int iSlopeClass;
    int iFirstSlopeClass;
    int iSecondSlopeClass;
    int iHeadingAngle;
    int iSlopeAngle;
    int *piMapPositionBlock;
    int *piMapTargetPositionBlock;
    IntPoint *precScapeRay;
    IntPoint *precAngleTriple;
    CollisionList *pvList;

    if (recCollide2MeasureState1A4D47.iMeasureGuard != 0)
    {
        return;
    }

    recCollide2MeasureState1A4D47.iMeasureGuard = 1;
    bSecondSegment = 0;

    if ((pvObject->pvFamily->Flags.bFlag01 & 2) == 0
        || (pvObject == pvPlayerObject && iPlayerState1DE9EC != 0))
    {
        recCollide2MeasureState1A4D47.iLandMark = 0;
        recCollide2MeasureState1A4D47.iSlideMark = 0;
        return;
    }

    iPostCollideHeight = recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    piMapPositionBlock = GetMapPositionBlock(pvObject);
    iFirstHeadY = pvObject->recSize.recMax.iY + (piMapPositionBlock[1] >> 8);
    recSegmentStart.iX = piMapPositionBlock[0] >> 8;
    recSegmentStart.iY = iFirstHeadY - iPostCollideHeight;
    recSegmentStart.iZ = piMapPositionBlock[2] >> 8;
    recSegmentEnd.iX = recSegmentStart.iX;
    recSegmentEnd.iY = iFirstHeadY + iPostCollideHeight;
    recSegmentEnd.iZ = recSegmentStart.iZ;

    piMapTargetPositionBlock = GetMapTargetPositionBlock(pvObject);
    iSecondHeadY = pvObject->recSize.recMax.iY + (piMapTargetPositionBlock[1] >> 8);
    if (pvObject->recPosition.iX != pvObject->iPositionX3 || pvObject->recPosition.iZ != pvObject->iPositionZ3)
    {
        recBlockSegmentStart.iX = piMapTargetPositionBlock[0] >> 8;
        recBlockSegmentStart.iY = iSecondHeadY - iPostCollideHeight;
        recBlockSegmentStart.iZ = piMapTargetPositionBlock[2] >> 8;
        recBlockSegmentEnd.iX = recBlockSegmentStart.iX;
        recBlockSegmentEnd.iY = iSecondHeadY + iPostCollideHeight;
        recBlockSegmentEnd.iZ = recBlockSegmentStart.iZ;
        bSecondSegment = 1;
    }

    iFirstDistance = 9999999;
    iSecondDistance = 9999999;
    iFirstHitY = 9999999;
    iSecondHitY = 9999999;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSegmentStart.iX, &recSegmentEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                iHitDistance = abs(16384 - (int)pvList->rgEntry[iEntryIndex].dwDistance);
                if (iHitDistance < iFirstDistance)
                {
                    iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                    if (iSlopeClass == 4 || iSlopeClass == 2)
                    {
                        iFirstDistance = iHitDistance;
                        recFirstNormal = pvList->rgEntry[iEntryIndex].recNormal;
                        iFirstHitY = pvList->rgEntry[iEntryIndex].recPosition.iY;
                    }
                }
            }
        }

        if (bSecondSegment != 0)
        {
            pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                &recBlockSegmentStart.iX, &recBlockSegmentEnd.iX, 0);
            if (pvList != NULL && pvList != (CollisionList *)-1)
            {
                for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
                {
                    iHitDistance = abs(16384 - (int)pvList->rgEntry[iEntryIndex].dwDistance);
                    if (iHitDistance < iSecondDistance)
                    {
                        iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                        if (iSlopeClass == 4 || iSlopeClass == 2)
                        {
                            iSecondDistance = iHitDistance;
                            recSecondNormal = pvList->rgEntry[iEntryIndex].recNormal;
                            iSecondHitY = pvList->rgEntry[iEntryIndex].recPosition.iY;
                        }
                    }
                }
            }
        }
    }

    if (bWorldSystemOpen1A3671 != 0)
    {
        precScapeRay = ScapeRayFromPoint(recSegmentStart.iX, recSegmentStart.iZ);
        if ((float)recSegmentEnd.iY >= fltScapeHeight2009B4)
        {
            iHitDistance = abs(iFirstHitY - iFirstHeadY);
            iSlopeClass = (int)(fltScapeHeight2009B4 - (float)iFirstHeadY);
            if (iHitDistance > abs(iSlopeClass))
            {
                recFirstNormal.iX = precScapeRay->iX;
                recFirstNormal.iY = precScapeRay->iY;
                recFirstNormal.iZ = precScapeRay->iZ;
                iFirstHitY = (int)fltScapeHeight2009B4;
                iFirstDistance = 0;
            }
        }

        if (bSecondSegment != 0)
        {
            precScapeRay = ScapeRayFromPoint(recBlockSegmentStart.iX, recBlockSegmentStart.iZ);
            if ((float)recBlockSegmentEnd.iY >= fltScapeHeight2009B4)
            {
                iHitDistance = abs(iSecondHitY - iSecondHeadY);
                iSlopeClass = (int)(fltScapeHeight2009B4 - (float)iSecondHeadY);
                if (iHitDistance > abs(iSlopeClass))
                {
                    recSecondNormal.iX = precScapeRay->iX;
                    recSecondNormal.iY = precScapeRay->iY;
                    recSecondNormal.iZ = precScapeRay->iZ;
                    iSecondHitY = (int)fltScapeHeight2009B4;
                    iSecondDistance = 0;
                }
            }
        }
    }

    if (bSecondSegment == 0)
    {
        recSecondNormal = recFirstNormal;
        iSecondHitY = iFirstHitY;
    }

    if (iFirstDistance == 9999999 && iSecondDistance == 9999999)
    {
        recCollide2MeasureState1A4D47.iLandMark = 0;
        recCollide2MeasureState1A4D47.iSlideMark = 0;
        return;
    }

    iFirstSlopeClass = ClassifyScapeSlope(&recFirstNormal);
    iSecondSlopeClass = ClassifyScapeSlope(&recSecondNormal);
    if (iFirstSlopeClass == 4 && iSecondSlopeClass == 4)
    {
        recCollide2MeasureState1A4D47.iLandMark = 0;
        recCollide2MeasureState1A4D47.iSlideMark = 0;
        return;
    }

    if (iFirstSlopeClass == 2 && iSecondSlopeClass == 2)
    {
        recCollide2MeasureState1A4D47.iLandMark = 0;
        recCollide2MeasureState1A4D47.iSlideMark = 1;
        return;
    }

    if (iFirstSlopeClass != 2)
    {
        recCollide2MeasureState1A4D47.iLandMark = 0;
        recCollide2MeasureState1A4D47.iSlideMark = 0;
        return;
    }

    precAngleTriple = GetAngleTripleFromVectorOrigin(&recFirstNormal);
    iHeadingAngle = -AngleFromPositionDelta(piMapPositionBlock[0] - piMapTargetPositionBlock[0],
                                           piMapPositionBlock[2] - piMapTargetPositionBlock[2]) & 0x7FF;
    iSlopeAngle = (precAngleTriple->iY + iHeadingAngle) & 0x7FF;
    if (iSlopeAngle >= 512 && iSlopeAngle < 1536)
    {
        if (pvObject->pvFamily->Flags.bFlag59 != 0 || IsObjectWalking(pvObject) != 0)
        {
            recCollide2MeasureState1A4D47.iLandMark = 1;
            recCollide2MeasureState1A4D47.iSlideMark = 0;
        }
        else
        {
            recCollide2MeasureState1A4D47.iLandMark = 0;
            recCollide2MeasureState1A4D47.iSlideMark = 1;
        }
    }
    else
    {
        recCollide2MeasureState1A4D47.iLandMark = 1;
        recCollide2MeasureState1A4D47.iSlideMark = 0;
    }
}

// Address: 0x00062021
// Address: 0x00062021
void CollideUnder(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPostCollideHeight;
    int iJumpHeight;
    int iFallDistance;

    iPostCollideHeight = recSystemPostCollideHeights1A36F2.iPostCollideHeight;

    Log("GENERAL.LOG", "CollideUnder( %p ) Entry", pvObject);

    if (IsInAir(pvObject) != 0)
    {
        StepObjectOntoWorldSurface(pvObject);
    }

    if (IsBouncing(pvObject) != 0)
    {
        if (StepBounceAction(pvObject) == 1)
        {
            return;
        }
    }
    else if (MeasureObjectJumpState(pvObject) == TRUE)
    {
        return;
    }

    if ((dwCheatYeahbaby1F29E0 != 0 || iDebugFinalVersion == 0)
        && pvObject == pvPlayerObject
        && (recKeyboardData2055C0.rgKeyState[73] != 0 || recKeyboardData2055C0.rgKeyState[81] != 0 || iPlayerState1A388D != 0))
    {
        pvObject->bWeaponState = 0;
        pvObject->bSlideFlag = 0;
        pvObject->bJumpState = 0;
        pvObject->bFallFlag = 0;
        pvObject->pvGateRecord = NULL;
        pvObject->bTravelDirection = 0;

        Log("GENERAL.LOG", "CollideUnder( %p ) Exit, player PGUP or PGDN", pvObject);
        return;
    }

    if (pvObject->bWeaponState >= 0x0A && pvObject->bWeaponState <= 0x13)
    {
        Log("GENERAL.LOG", "CollideUnder( %p ) Exit, object pulling up", pvObject);
        return;
    }

    if (recSurfaceUnderBlock1EFC18.iSurfaceHeight == 0xF8000000)
    {
        if (pvObject == pvPlayerObject && dwCheatMagiccarpet1F29C4 == 1)
        {
            pvObject->bFallFlag = 0;
            Log("GENERAL.LOG", "CollideUnder( %p ) Exit, player magic carpet cheat", pvObject);
            return;
        }

        if (pvObject->pvFamily->Flags.bFlag6B != 0)
        {
            pvObject->bFallFlag = 0;
            return;
        }

        if (pvObject->b3DArtObject != 0)
        {
            if (pvObject->bFallFlag == 0)
            {
                pvObject->bFallFlag = 1;
                iJumpHeight = pvObject->pvFamily->Flags.bJumpHeight;
                pvObject->iJumpTargetY1C2 = iJumpHeight * dwJumpHeightScale1A4C52 + pvObject->recPosition.iY;
                pvObject->bJumpTimer1C6 = 30;
            }

            ApplyJumpHeightMeasure(pvObject);
        }
        else
        {
            if (pvObject->bFallFlag == 0)
            {
                if (pvObject->bUnknown1B0 != 0 && abs(pvObject->bUnknown1B0 - 24) < 4)
                {
                    jump(pvObject);
                    Log("GENERAL.LOG", "CollideUnder( %p ) Exit, object jumping from rope", pvObject);
                    return;
                }

                if ((pvObject->iAction & 3) != 0 || (pvObject->iActionFlag & 3) != 0)
                {
                    pvObject->iAction &= ~3;
                    pvObject->iActionFlag &= ~3;
                    pvObject->recPosition = pvObject->recUnknown108;
                    StartJumpAnimation69D6E(pvObject, 8);

                    if (pvObject->bTorchBurn != 0)
                    {
                        SetAiAnimation(pvObject, ANIM_JUMP_RIGHT_START_TORCH, 0);
                    }
                    else
                    {
                        SetAiAnimation(pvObject, ANIM_JUMP_RIGHT_START, 0);
                    }

                    MeasureObjectJumpState(pvObject);
                    Log("GENERAL.LOG", "CollideUnder( %p ) Exit, forced object jump from edge", pvObject);
                    return;
                }

                iJumpHeight = pvObject->pvFamily->Flags.bJumpHeight;
                pvObject->iJumpTargetY1C2 = iJumpHeight * dwJumpHeightScale1A4C52 + pvObject->recPosition.iY;
                pvObject->bJumpTimer1C6 = 30;

                if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_JUMP_FORWARD_TORCH
                    || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_JUMP_FORWARD_ARMS
                    || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_JUMP_FORWARD)
                {
                    MoveCharacterInDirection(pvObject, pvObject->bTravelDirection, 4096);
                }

                if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN
                    || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_TORCH)
                {
                    if (pvObject->pvAiAnimation->bAnimationRanOut != 0)
                    {
                        pvObject->recPosition = pvObject->recUnknown108;
                        SetAiAnimation(pvObject, pvObject->iAnimationGroup, 0);
                        Log("GENERAL.LOG", "CollideUnder( %p ) Exit, forced object stop at edge", pvObject);
                        return;
                    }

                    pvObject->bFallFlag = 1;

                    if (pvObject->bTorchBurn != 0)
                    {
                        SetAiAnimation(pvObject, 60, 0);
                    }
                    else
                    {
                        SetAiAnimation(pvObject, 59, 0);
                    }
                }
                else
                {
                    pvObject->bFallFlag = 1;

                    if (IsHoldingWeapon(pvObject) != 0)
                    {
                        if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_FIGHT_FALL_ATTACK)
                        {
                            SetAiAnimation(pvObject, ANIM_FIGHT_FALL, 0);
                        }
                    }
                    else if (pvObject->bTorchBurn != 0)
                    {
                        SetAiAnimation(pvObject, ANIM_FALL_TORCH, 0);
                    }
                    else
                    {
                        SetAiAnimation(pvObject, ANIM_FALL, 0);
                    }
                }
            }

            if (BeginPlayerHangState(pvObject) != 0)
            {
                pvObject->bFallFlag = 0;
                Log("GENERAL.LOG", "CollideUnder( %p ) Exit, object is hanging", pvObject);
            }
            else
            {
                if (pvObject == pvPlayerObject
                    && (pvObject->bFallFlag & 0x7F) == 2
                    && recControlKeys1AF260.iForward != 0)
                {
                    pvObject->bFallFlag = (pvObject->bFallFlag & 0x80) | 1;
                }

                if ((pvObject->bFallFlag & 0x7F) == 3)
                {
                    if (pvObject->bTorchBurn != 0)
                    {
                        PlayAnimation(pvObject, 64, 0);
                    }
                    else
                    {
                        PlayAnimation(pvObject, 63, 0);
                    }
                }
                else if ((signed char)pvObject->bFallFlag >= 0 || pvObject->bTorchBurn != 0)
                {
                    if (pvObject->bFallFlag == 8
                        && abs(pvObject->recPosition.iY - pvObject->iJumpTargetY1C2) < 0x8000)
                    {
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, 60, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, 59, 0);
                        }
                    }
                    else if (pvObject->bFallFlag == 9
                             && abs(pvObject->recPosition.iY - pvObject->iJumpTargetY1C2) < 0x8000)
                    {
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, 62, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, 61, 0);
                        }
                    }
                    else if (IsHoldingWeapon(pvObject) != 0)
                    {
                        if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_FIGHT_FALL_ATTACK)
                        {
                            SetAiAnimation(pvObject, ANIM_FIGHT_FALL, 0);
                        }
                    }
                    else if (pvObject->bTorchBurn != 0)
                    {
                        PlayAnimation(pvObject, 57, 0);
                    }
                    else
                    {
                        PlayAnimation(pvObject, ANIM_FALL, 0);
                    }
                }
                else
                {
                    PlayAnimation(pvObject, ANIM_FALL_UP_ARMS, 0);
                }

                ApplyJumpHeightMeasure(pvObject);
                Log("GENERAL.LOG", "CollideUnder( %p ) Exit, object is falling", pvObject);
            }
        }
    }
    else
    {
        if (pvObject == pvPlayerObject && pvObject->bFallFlag == 3)
        {
            iPlayerState1DE9E8 = 6;
        }

        if (pvObject->bFallFlag != 0)
        {
            pvObject->bUnknown1B0 = 0;
            iFallDistance = abs(pvObject->recPosition.iY - pvObject->iJumpTargetY1C2);
            pvObject->bDeepWaterState = (unsigned char)ReadObjectSurfaceState(pvObject, &recSurfaceUnderBlock1EFC18);

            if (pvObject->bDeepWaterState >= 1 && pvObject->bDeepWaterState <= 4)
            {
                iFallDistance = 0;
            }

            if (iFallDistance <= recGameFallSlideHurt1A4D2F.iFallDeathHeight)
            {
                if (iFallDistance <= recGameFallSlideHurt1A4D2F.iFallHurtHeight)
                {
                    if ((pvObject->bFallFlag & 0x7F) == 8)
                    {
                        if (IsHoldingWeapon(pvPlayerObject) != 0)
                        {
                            PlayAnimation(pvObject, 130, 0);
                        }
                        else if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, 68, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, 67, 0);
                        }
                    }
                    else if ((pvObject->bFallFlag & 0x7F) == 9)
                    {
                        if (IsHoldingWeapon(pvPlayerObject) != 0)
                        {
                            PlayAnimation(pvObject, 131, 0);
                        }
                        else if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_LAND_LEFT_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_LAND_LEFT, 0);
                        }
                    }
                    else if (IsHoldingWeapon(pvObject) != 0)
                    {
                        if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_FIGHT_LAND_ATTACK
                            && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_FIGHT_FALL_ATTACK)
                        {
                            PlayAnimation(pvObject, ANIM_FIGHT_LAND, 0);
                        }
                    }
                    else if (pvObject->bTorchBurn != 0)
                    {
                        PlayAnimation(pvObject, 66, 0);
                    }
                    else
                    {
                        PlayAnimation(pvObject, 65, 0);
                    }

                    pvObject->bFallFlag = 0;
                }
                else
                {
                    if (IsInWaterOrLava(pvObject) == 0)
                    {
                        PlayAnimation(pvObject, 73, 0);
                        zapobject(pvObject, -recGameFallSlideHurt1A4D2F.iFallHurtZap);
                    }

                    pvObject->bFallFlag = 0;
                }
            }
            else if (pvObject == pvPlayerObject && recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass == 2)
            {
                iPlayerState1DE9FC = 1;
            }
            else
            {
                if (pvObject == pvPlayerObject)
                {
                    perhaps_iPlayerDeathAnimationGroup1A38B5 = 74;
                }
                else
                {
                    PlayAnimation(pvObject, 74, 0);
                }

                zapobject(pvObject, -256);
                pvObject->bFallFlag = 0;
            }
        }

        pvObject->recPosition.iY = recSurfaceUnderBlock1EFC18.iSurfaceHeight;

        if (recCollide2MeasureState1A4D47.iSlideMark != 0 && pvObject->bAiType == 0)
        {
            pvObject->bFallFlag = 0;
            MeasureObjectSlide(pvObject);
            Log("GENERAL.LOG", "CollideUnder( %p ) Exit, object is sliding", pvObject);
        }
        else
        {
            if (pvObject->bSlideFlag != 0)
            {
                if ((pvObject == pvPlayerObject && iPlayerState1DE9FC != 0)
                    || pvObject->iMoveDistance1C7 > recGameFallSlideHurt1A4D2F.iSlideHurtHeight)
                {
                    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SLIDE
                        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SLIDE_FORWARD_TORCH)
                    {
                        MoveCharacterInDirection(pvObject, 2, 2048);
                    }
                    else
                    {
                        MoveCharacterInDirection(pvObject, 3, 2048);
                    }

                    if (pvObject == pvPlayerObject)
                    {
                        perhaps_iPlayerDeathAnimationGroup1A38B5 = 74;
                    }
                    else
                    {
                        PlayAnimation(pvObject, 73, 0);
                    }

                    zapobject(pvObject, -recGameFallSlideHurt1A4D2F.iSlideHurtZap);
                }

                pvObject->bSlideFlag = 0;
            }
            else
            {
                pvObject->bSlideFlag = 0;
            }

            pvObject->bFallFlag = 0;
            Log("GENERAL.LOG", "CollideUnder( %p ) Exit", pvObject);
        }
    }
}

// Address: 0x00062AE5
void MeasureObjectSlide(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *precObjectAngles;
    IntPoint *precSlopeAngles;
    int iSlopeAngle;
    int iSlopePitchAngle;
    int iAngleDifference;
    int iSlideDistance;

    precObjectAngles = GetAngleTripleOfObject(pvObject);
    if (recSurfaceUnderBlock1EFC18.iSurfaceHeight != 0xF8000000
        && recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass == 2)
    {
        precSlopeAngles = GetAngleTripleFromVectorOrigin(&recSurfaceUnderBlock1EFC18.recSurfaceNormal);
        iSlopeAngle = -precSlopeAngles->iY & 0x7FF;
        iSlopePitchAngle = -precSlopeAngles->iX & 0x7FF;
        iSlideDistance = iGameSlideSpeed;
        iAngleDifference = AngleDifference((iSlopeAngle + 1024) & 0x7FF, precObjectAngles->iY);
        if (abs(iAngleDifference) >= 512)
        {
            turntoangle(pvObject, iSlopeAngle);
            if (pvObject->bSlideFlag != FALSE)
            {
                if (pvObject->bTorchBurn != FALSE)
                {
                    PlayAnimation(pvObject, ANIM_SLIDE_BACKWARD_TORCH, FALSE);
                }
                else
                {
                    PlayAnimation(pvObject, ANIM_SLIDE_BACKWARD, FALSE);
                }
            }
            else if (pvObject->bTorchBurn != FALSE)
            {
                SetAiAnimation(pvObject, ANIM_SLIDE_BACKWARD_TORCH, FALSE);
            }
            else
            {
                SetAiAnimation(pvObject, ANIM_SLIDE_BACKWARD, FALSE);
            }

            pvObject->bMoveState |= 0xC0;
        }
        else
        {
            turntoangle(pvObject, (iSlopeAngle + 1024) & 0x7FF);
            if (pvObject->bSlideFlag != FALSE)
            {
                if (pvObject->bTorchBurn != FALSE)
                {
                    PlayAnimation(pvObject, ANIM_SLIDE_FORWARD_TORCH, FALSE);
                }
                else
                {
                    PlayAnimation(pvObject, ANIM_SLIDE, FALSE);
                }
            }
            else if (pvObject->bTorchBurn != FALSE)
            {
                SetAiAnimation(pvObject, ANIM_SLIDE_FORWARD_TORCH, FALSE);
            }
            else
            {
                SetAiAnimation(pvObject, ANIM_SLIDE, FALSE);
            }

            pvObject->bMoveState |= 0x30;
        }

        iSlideDistance = (recFrameTimingState1EEBF4.iFrameStepPublished * (iSlideDistance << 7)) >> 8;
        if (iSlideDistance > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                (iSlopeAngle + 1024) & 0x7FF, iSlideDistance);
        }

        if (SurfaceUnder(pvObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight) != 0xF8000000)
        {
            pvObject->recPosition.iY = recSurfaceUnderBlock1EFC18.iSurfaceHeight;
        }

        if (pvObject->bSlideFlag == FALSE)
        {
            pvObject->iMoveDistance1C7 = 0;
        }

        pvObject->iMoveDistance1C7 += iSlideDistance;
        pvObject->bSlideFlag = TRUE;
    }
    else if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SLIDE
             && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SLIDE_BACKWARD
             && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SLIDE_FORWARD_TORCH
             && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SLIDE_BACKWARD_TORCH)
    {
        if (pvObject->bTorchBurn != FALSE)
        {
            PlayAnimation(pvObject, ANIM_SLIDE_FORWARD_TORCH, FALSE);
        }
        else
        {
            PlayAnimation(pvObject, ANIM_SLIDE, FALSE);
        }
    }
}

// Address: 0x00062E0C
int MeasureObjectJumpState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iJumpStateArmsFlag;
    unsigned int iJumpState;
    int iPostCollideHeight;

    iPostCollideHeight = recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    iJumpStateArmsFlag = pvObject->bJumpState & JUMP_STATE_ARMS_FLAG;
    iJumpState = pvObject->bJumpState & ~JUMP_STATE_ARMS_FLAG;

    if (pvObject->bJumpState == 0)
    {
        return FALSE;
    }

    if (iJumpState == JUMP_STATE_JUMP_BACKWARD)
    {
        if (pvObject->bTorchBurn != 0)
        {
            if (pvObject->pvAiAnimation->rgpAnimationGroup[ANIM_JUMP_BACKWARD_TORCH] == NULL)
            {
                pvObject->bJumpState = 0;
                return FALSE;
            }

            if (pvObject->pvAiAnimation->iNextAnimation != ANIM_JUMP_BACKWARD_TORCH)
            {
                return TRUE;
            }
        }
        else
        {
            if (pvObject->pvAiAnimation->rgpAnimationGroup[ANIM_JUMP_BACKWARD] == NULL)
            {
                pvObject->bJumpState = 0;
                return FALSE;
            }

            if (pvObject->pvAiAnimation->iNextAnimation != ANIM_JUMP_BACKWARD)
            {
                return FALSE;
            }
        }
    }

    if (pvObject->pvAiAnimation->iNextAnimation == ANIM_JUMP_START_TORCH
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_JUMP_START
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_JUMP_RIGHT_START
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_JUMP_LEFT_START
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_FIGHT_JUMP_START)
    {
        return FALSE;
    }

    if (pvObject->pvAiAnimation->iNextAnimation == ANIM_JUMP_RIGHT_START_TORCH
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_JUMP_LEFT_START_TORCH)
    {
        return FALSE;
    }

    if (BeginPlayerHangState(pvObject) != FALSE)
    {
        pvObject->bJumpState = 0;
        return TRUE;
    }

    switch (iJumpState)
    {
        case JUMP_STATE_JUMP:
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_TORCH, FALSE);
            }
            else if (iJumpStateArmsFlag != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_UP_ARMS, FALSE);
            }
            else if (IsHoldingWeapon(pvObject) != FALSE)
            {
                PlayAnimation(pvObject, ANIM_FIGHT_JUMP, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP, FALSE);
            }
            break;

        case JUMP_STATE_JUMP_FORWARD:
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_FORWARD_TORCH, FALSE);
            }
            else if (iJumpStateArmsFlag != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_FORWARD_ARMS, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP_FORWARD, FALSE);
            }
            break;

        case JUMP_STATE_JUMP_BACKWARD:
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_BACKWARD_TORCH, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP_BACKWARD, FALSE);
            }
            break;

        case JUMP_STATE_JUMP_RIGHT:
        case JUMP_STATE_JUMP_OFF_ROPE:
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_RIGHT_TORCH, FALSE);
            }
            else if (iJumpStateArmsFlag != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_RUN_ARMS, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP_RUN, FALSE);
            }
            break;

        case JUMP_STATE_JUMP_LEFT:
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_LEFT_TORCH, FALSE);
            }
            else if (iJumpStateArmsFlag != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_RUN_ARMS, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP_LEFT, FALSE);
            }
            break;

        default:
            break;
    }

    ApplyArtObjectJumpHeightMeasure(pvObject);

    if (pvObject->bJumpState == 0)
    {
        return TRUE;
    }

    if ((pvObject->recSize.recMax.iY - 4) << 8 > FindLowestClearHeightAboveObject(pvObject))
    {
        pvObject->bJumpState = 0;
        pvObject->recPosition.iX = pvObject->iPositionX3;
        pvObject->recPosition.iY = pvObject->iPositionY3;
        pvObject->recPosition.iZ = pvObject->iPositionZ3;
    }

    return TRUE;
}

// Address: 0x000631D9
// Address: 0x000631D9
void PolyPushCharacter(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint piVector;
    IntPoint piPushVector;
    SphereRecord *pvSphereRecord;
    CollisionList *pvList;
    int iBaseAngle;
    int iPushDistance;
    int iHitCount;
    int iSphereSize;
    IntPointXZ recNormalOffset;
    int iDotProduct;
    int iTurnAngle;
    int iAngleDifference;
    int iIndex;
    int iEntryIndex;
    int iScratchSlot184;
    int iBestIndex;
    int iBestDistance;


    iPushDistance = 0;
    iHitCount = 0;
    pvSphereRecord = (SphereRecord *)pvObjectCopyBlock1A3755;
    iScratchSlot184 = 0;
    iUnknown1EFC08 = iSurfaceAroundCount1EFBFC;
    iBaseAngle = GetHeadingAngleToTargetPosition(pvObject);
    piVector.iX = pvObject->recPosition.iX - pvObject->iPositionX3;
    piVector.iY = pvObject->recPosition.iY - pvObject->iPositionY3;
    piVector.iZ = pvObject->recPosition.iZ - pvObject->iPositionZ3;
    NormalizeVector(&piVector);

    iBestIndex = -1;
    iBestDistance = 1000000;

    for (iIndex = 0; iIndex < iSurfaceAroundCount1EFBFC; iIndex++)
    {
        if (pvObject->bSlideFlag != 0 && rgrecSurfaceAround1EF8EC[iIndex].bSurfaceReadClass == 64)
        {
            iUnknown1EFC08--;
        }
        else if (rgrecSurfaceAround1EF8EC[iIndex].bSurfaceSlopeClass != 4
            && IsVectorAngleWithinRightAngle(&rgrecSurfaceAround1EF8EC[iIndex].recSurfaceNormal, iBaseAngle) == 1)
        {
            if (iCyrusAutoGrab == 1 && GrabStandingItem(pvObject) != 0)
            {
                return;
            }

            LandObject(pvObject);

            recNormalOffset.iX = rgrecSurfaceAround1EF8EC[iIndex].recSurfaceNormal.iX * piVector.iX;
            recNormalOffset.iZ = rgrecSurfaceAround1EF8EC[iIndex].recSurfaceNormal.iZ * piVector.iZ;
            iDotProduct = (recNormalOffset.iX + recNormalOffset.iZ) >> 8;

            if (iDotProduct <= iSystemSlideRange)
            {
                if (pvObject->bSlideFlag == 0)
                {
                    pvObject->recPosition.iX = pvObject->iPositionX3;
                    pvObject->recPosition.iZ = pvObject->iPositionZ3;
                    pvObject->bMoveFlag1CD |= 2;
                }
            }
            else
            {
                recNormalOffset.iZ = rgrecSurfaceAround1EF8EC[iIndex].recSurfaceNormal.iZ * iDotProduct;
                recNormalOffset.iX = rgrecSurfaceAround1EF8EC[iIndex].recSurfaceNormal.iX * iDotProduct;
                recNormalOffset.iX = piVector.iX - (recNormalOffset.iX >> 8);
                recNormalOffset.iZ = piVector.iZ - (recNormalOffset.iZ >> 8);
                pvObject->recPosition.iX = (recNormalOffset.iX >> 4) + pvObject->iPositionX3;
                pvObject->recPosition.iZ = (recNormalOffset.iZ >> 4) + pvObject->iPositionZ3;

                if (pvObject->bJumpState != 0
                    || pvObject->bFallFlag != 0
                    || pvObject->bWeaponState != 0
                    || pvObject->bSlideFlag != 0
                    || ObjectPositionDiffersFromThirdPosition(pvObject) != 1)
                {
                    pvObject->bMoveFlag1CD |= 2;
                }
                else
                {
                    pvObject->bMoveFlag1CD |= 1;
                    iTurnAngle = TurnAngleTowardVectorOrigin(&rgrecSurfaceAround1EF8EC[iIndex].recSurfaceNormal,
                        iBaseAngle);
                    iAngleDifference = abs(AngleDifference(pvObject->recAngle.iY, iBaseAngle));
                    if (iAngleDifference > 512)
                    {
                        iTurnAngle = (iTurnAngle + 1024) & 0x7FF;
                    }

                    pvObject->recAngle.iY = iTurnAngle;
                }
            }
        }
    }

    if ((pvObject != pvPlayerObject || dwCheatMoonraker1F29B8 == 0)
        && (IsBouncing(pvObject) != 0
            || iSystemPreValidate == 0
            || recFrameTimingState1EEBF4.iFrameRatePublished < 6))
    {
        MeasureObjectLanding(pvObject);
    }

    iSphereSize = (int)pvSphereRecord->rgSphere[0].fSize;
    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        iSphereSize = (iSphereSize * 128) >> 8;
    }
    else if (pvObject->bFallFlag != 0 && pvObject->bTravelDirection == 3)
    {
        iSphereSize = (iSphereSize * 200) >> 8;
    }
    else if ((pvObject->bFallFlag & 0x7F) != 0 || (pvObject->bJumpState & 0x7F) != 0)
    {
        iSphereSize = (iSphereSize * 200) >> 8;
    }

    for (iIndex = 0; iIndex < pvSphereRecord->iNumberOfSpheres; iIndex++)
    {
        pvSphereRecord->rgSphere[iIndex].fSize = (float)iSphereSize;
    }

    StoreMapPositionOfObject(pvObject);

    pvSphereRecord->recPosition.fltX = (float)(recMapPosition1BB28C.iX + pvObject->recSize.recCenter.iX);
    pvSphereRecord->recPosition.fltY = (float)(recMapPosition1BB28C.iY + pvObject->recSize.recCenter.iY);
    pvSphereRecord->recPosition.fltZ = (float)(recMapPosition1BB28C.iZ + pvObject->recSize.recCenter.iZ);

    iPushDistance = Distance(pvObject->recPosition.iX - pvObject->iPositionX3,
        0,
        pvObject->recPosition.iZ - pvObject->iPositionZ3) >> 8;
    if (iPushDistance < iCyrusPolyPushUnits)
    {
        iPushDistance = iCyrusPolyPushUnits;
    }

    iHitCount = 0;

    piPushVector.iZ = 0;
    piPushVector.iY = piPushVector.iZ;
    piPushVector.iX = piPushVector.iY;

    BuildCameraMatrix(pvSphereRecord->recAngle.iX,
        pvSphereRecord->recAngle.iY,
        pvSphereRecord->recAngle.iZ,
        rgfltCollisionMatrix2BF95C);
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

    for (iIndex = 0; iIndex < iCollisionListCount1DDEE0; iIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iIndex],
            pvSphereRecord,
            0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
        {
            piPushVector.iX += pvList->rgEntry[iEntryIndex].recNormal.iX;
            piPushVector.iY += pvList->rgEntry[iEntryIndex].recNormal.iY;
            piPushVector.iZ += pvList->rgEntry[iEntryIndex].recNormal.iZ;
            iHitCount++;
        }
    }

    if (iHitCount != 0)
    {
        if (piPushVector.iX != 0)
        {
            piPushVector.iX /= iHitCount;
        }

        if (piPushVector.iY != 0)
        {
            piPushVector.iY /= iHitCount;
        }

        if (piPushVector.iZ != 0)
        {
            piPushVector.iZ /= iHitCount;
        }

        NormalizeVector(&piPushVector);
        piPushVector.iX >>= 8;
        piPushVector.iY >>= 8;
        piPushVector.iZ >>= 8;
        pvObject->recPosition.iX += iPushDistance * piPushVector.iX;
        pvObject->recPosition.iZ += iPushDistance * piPushVector.iZ;
        pvObject->bMoveFlag1CD |= 4;
    }

    if (pvObject->pvFamily->Flags.bFlag59 == 0)
    {
        pvObject->recUnknown108 = pvObject->recPosition;
    }

    PushCharacterOutOfGeometry(pvObject, 25);
}

// Address: 0x0006610E
// Address: 0x0006610E
void PushCharacterOutOfGeometry(ObjectRecord *pvObject, int iSphereSize)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord recSphereRecord;
    IntPoint recPushVector;
    CollisionList *pvList;
    IntPoint recPosition;
    int iPushCount;
    int iPushDistance;
    int iListIndex;
    int iEntryIndex;
    int *piMapPositionBlock;

    if (pvObject->pvCombat == NULL
#if defined(PORTED)
        || pvObject->pvAiAnimation == NULL
        || pvObject->pvAiAnimation->iCurrentAnimation <= AI_ANIMATION_GROUP_NONE
        || pvObject->pvAiAnimation->iCurrentAnimation >= iAnimationCombatStyleCount
#endif
        || rgiAnimationGroupCombatStyle1A3366[pvObject->pvAiAnimation->iCurrentAnimation]
            != AI_ANIMATION_COMBAT_STYLE_FIGHT)
    {
        return;
    }

    recPosition.iX = 0;
    recPosition.iY = (pvObject->recSize.recMax.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight
        - iSphereSize) << 8;
    recPosition.iZ = -14336;
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);

    recSphereRecord.iNumberOfSpheres = 1;
    recSphereRecord.rgSphere[0].fSize = (float)iSphereSize;
    recSphereRecord.recAngle.iZ = 0;
    recSphereRecord.recAngle.iY = recSphereRecord.recAngle.iZ;
    recSphereRecord.recAngle.iX = recSphereRecord.recAngle.iY;
    recSphereRecord.rgSphere[0].recCentre.fltZ = 0;
    recSphereRecord.rgSphere[0].recCentre.fltY = recSphereRecord.rgSphere[0].recCentre.fltZ;
    recSphereRecord.rgSphere[0].recCentre.fltX = recSphereRecord.rgSphere[0].recCentre.fltY;

    rgfltCollisionMatrix2BF9A4[0] = 1.0f;
    rgfltCollisionMatrix2BF9A4[1] = 0.0f;
    rgfltCollisionMatrix2BF9A4[2] = 0.0f;
    rgfltCollisionMatrix2BF9A4[3] = 0.0f;
    rgfltCollisionMatrix2BF9A4[4] = 1.0f;
    rgfltCollisionMatrix2BF9A4[5] = 0.0f;
    rgfltCollisionMatrix2BF9A4[6] = 0.0f;
    rgfltCollisionMatrix2BF9A4[7] = 0.0f;
    rgfltCollisionMatrix2BF9A4[8] = 1.0f;
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF9A4;

    piMapPositionBlock = GetMapPositionBlock(pvObject);
    recSphereRecord.recPosition.fltX = (float)piMapPositionBlock[0];
    recSphereRecord.recPosition.fltY = (float)piMapPositionBlock[1];
    recSphereRecord.recPosition.fltZ = (float)piMapPositionBlock[2];
    recSphereRecord.recPosition.fltX = ((float)recPosition.iX + recSphereRecord.recPosition.fltX) * 0.00390625f;
    recSphereRecord.recPosition.fltY = ((float)recPosition.iY + recSphereRecord.recPosition.fltY) * 0.00390625f;
    recSphereRecord.recPosition.fltZ = ((float)recPosition.iZ + recSphereRecord.recPosition.fltZ) * 0.00390625f;

    if (pvObject == pvPlayerObject)
    {
        DebugPrint5E89E("PLAYER IN PUSHOUT: XC%f / YC%f / ZC%f / SRad = %f\n",
            recSphereRecord.recPosition.fltX, recSphereRecord.recPosition.fltY,
            recSphereRecord.recPosition.fltZ, recSphereRecord.rgSphere[0].fSize);
    }

    iPushCount = 0;
    recPushVector.iZ = 0;
    recPushVector.iY = recPushVector.iZ;
    recPushVector.iX = recPushVector.iY;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSphereRecord, 0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
        {
            if (IsVectorAngleWithinRightAngle(&pvList->rgEntry[iEntryIndex].recNormal,
                (pvObject->recAngle.iY + 1024) & 0x7FF) == 1)
            {
                recPushVector.iX += pvList->rgEntry[iEntryIndex].recNormal.iX;
                recPushVector.iY += pvList->rgEntry[iEntryIndex].recNormal.iY;
                recPushVector.iZ += pvList->rgEntry[iEntryIndex].recNormal.iZ;
                if (pvObject == pvPlayerObject)
                {
                    DebugPrint5E89E("PLAYER PUSHOUT: fnormal (%d,%d,%d)",
                        pvList->rgEntry[iEntryIndex].recNormal.iX,
                        pvList->rgEntry[iEntryIndex].recNormal.iY,
                        pvList->rgEntry[iEntryIndex].recNormal.iZ);
                }

                iPushCount++;
            }
        }
    }

    iPushDistance = Distance(pvObject->recPosition.iX - pvObject->iPositionX3,
        0,
        pvObject->recPosition.iZ - pvObject->iPositionZ3) >> 8;
    if (iPushDistance < 4)
    {
        iPushDistance = 4;
    }

    if (iPushCount != 0)
    {
        if (recPushVector.iX != 0)
        {
            recPushVector.iX /= iPushCount;
        }

        if (recPushVector.iY != 0)
        {
            recPushVector.iY /= iPushCount;
        }

        if (recPushVector.iZ != 0)
        {
            recPushVector.iZ /= iPushCount;
        }

        NormalizeVector(&recPushVector);
        recPushVector.iX >>= 8;
        recPushVector.iY >>= 8;
        recPushVector.iZ >>= 8;
        pvObject->recPosition.iX += iPushDistance * recPushVector.iX;
        pvObject->recPosition.iZ += iPushDistance * recPushVector.iZ;
        pvObject->bMoveFlag1CD |= 4;
        if (pvObject == pvPlayerObject)
        {
            DebugPrint5E89E("PLAYER PUSHOUT: (%d,%d,%d), push_count %d, multiplier %d",
                recPushVector.iX, recPushVector.iY, recPushVector.iZ, iPushCount, iPushDistance);
        }
    }

    if (pvObject->pvFamily->Flags.bFlag59 == 0)
    {
        pvObject->recUnknown108 = pvObject->recPosition;
    }
}
