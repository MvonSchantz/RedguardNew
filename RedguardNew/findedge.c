
#include <stdlib.h>

#include "redguard.h"
#include "findedge.h"
#include "3dfx.h"
#include "animate.h"
#include "collide.h"
#include "combat.h"
#include "debug.h"
#include "gentask.h"
#include "main.h"
#include "mapfam.h"
#include "object.h"
#include "player.h"
#include "task.h"
#include "vector.h"
#include "xngine.h"


// Address: 0x001F703C
int rgiPreCollideCeilingHeight1F703C[32];

// Address: 0x001F70BC
IntPoint recWallHitPosition1F70BC;

// Address: 0x001F70C8
IntPoint recWallHitNormal1F70C8;

// Address: 0x001F70D4
int iPreCollideCeilingCount1F70D4;

// Address: 0x001F70D8
IntPoint recSlopeHitPosition1F70D8;

// Address: 0x001F70E4
IntPoint recSlopeHitNormal1F70E4;

// Address: 0x001F70F0
unsigned int dwWallHitParam1F70F0;

// Address: 0x001F70F4
struct ObjectRecord *pvSlopeHitObject1F70F4;

// Address: 0x001F70F8
struct AnimationRecord *pvSlopeHitAnimation1F70F8;

// Address: 0x001F70FC
unsigned int dwSlopeHitParam1F70FC;

// Address: 0x001F7100
struct ObjectRecord *pvEdgeDefaultObject1F7100;

// Address: 0x001F7104
EdgeRecord rgrecEdgeList1F7104[4];

// Address: 0x001F7250
int iEdgeCount1F7250;

// Address: 0x001A6247
int perhaps_rgiFrameHeight1A6247[22] = {
    35, 35, 35, 35, 38, 29, 15, 0,
    -7, -21, -42, -56, -58, -60, -59, -61,
    -61, -61, -61, -61, -61, -61
};

// Address: 0x001A629F
int perhaps_rgiFrameHeight1A629F[22] = {
    28, 28, 27, 27, 28, 24, 21, 16,
    8, 7, 6, 5, 4, 4, 4, 5,
    4, 3, 2, 2, 2, 2
};

// Address: 0x001A62F7
int perhaps_rgiFrameHeight1A62F7[26] = {
    81, 67, 45, 24, 11, -1, -19, -28,
    -29, -29, -29, -29, -45, -53, -58, -60,
    -61, -61, -60, -60, -60, -60, -60, -60,
    -60, -60
};

// Address: 0x001A635F
int perhaps_rgiFrameHeight1A635F[26] = {
    30, 30, 30, 26, 20, 16, 8, 3,
    -6, -6, -4, 0, -6, -3, 1, 0,
    2, 2, 2, 2, 2, 2, 2, 2,
    2, 2
};

// Address: 0x001A63C7
struct AnimationRecord *perhaps_pvHangingEdgeAnimation1A63C7;

// Address: 0x0009E100
EdgeRecord *FindEdgeOfType(ObjectRecord *pvObject, int iEdgeType)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;
    int iBestIndex;
    int iBestDistance;
    int iParameterPair;
    int iHandHeight;
    int iEdgeDistance;
    IntPoint *precVertex;

    iBestIndex = -1;
    iBestDistance = 999999;
    if (iEdgeType == EDGE_TYPE_HANGABLE)
    {
        iParameterPair = ReadAnimationGroupParameterPair(pvObject, ANIM_IDLE_LEDGE);
        if (iParameterPair == -1)
        {
            return NULL;
        }

        precVertex = GetCacheFrameVertexPosition(iParameterPair >> 8, (unsigned char)iParameterPair,
            pvObject->wVertexIndex);
        iHandHeight = precVertex->iY + pvObject->recPosition.iY;
        for (iIndex = 0; iIndex < iEdgeCount1F7250; iIndex++)
        {
            if (rgrecEdgeList1F7104[iIndex].bEdgeType != iEdgeType)
            {
                continue;
            }

            iEdgeDistance = abs(rgrecEdgeList1F7104[iIndex].recPoint.iY - iHandHeight);
            if (iEdgeDistance < iBestDistance)
            {
                iBestDistance = iEdgeDistance;
                iBestIndex = iIndex;
            }
        }

        if (iBestIndex == -1)
        {
            return NULL;
        }

        return &rgrecEdgeList1F7104[iBestIndex];
    }

    for (iIndex = 0;; iIndex++)
    {
        if (iIndex >= iEdgeCount1F7250)
        {
            return NULL;
        }

        if (rgrecEdgeList1F7104[iIndex].bEdgeType == iEdgeType)
        {
            return &rgrecEdgeList1F7104[iIndex];
        }
    }
}

// Address: 0x0009E252
int FindEdges(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

    iCollisionTransformSwitch1A7CC8 = 0;
    iEdgeCount1F7250 = 0;
    if (pvObject->bUnknown1BF != 0 || IsHoldingWeapon(pvObject) != 0)
    {
        iCollisionTransformSwitch1A7CC8 = 1;
        return 0;
    }

    iResult = BuildEdgeList(pvObject, 0);
    if (iResult != 0)
    {
        iCollisionTransformSwitch1A7CC8 = 1;
        return iResult;
    }

    if (iDebugDisplayEdges)
    {
        DebugPrint5E89E("Find Edge1 %d", iResult);
    }

    iResult = BuildEdgeList(pvObject, 6144);
    if (iDebugDisplayEdges)
    {
        DebugPrint5E89E("Find Edge2 %d", iResult);
    }

    iCollisionTransformSwitch1A7CC8 = 1;
    return iResult;
}

// Address: 0x0009E32C
int BuildEdgeList(ObjectRecord *pvObject, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMaxGravityRise;
    int iHandHeight;
    int iPlantTopHeight;
    int iPlantBottomHeight;
    int iPullUpBottomHeight;
    int iEdgeHeight;
    int iSlopeClass;
    int iHangableCount;
    int iHandPlantCount;
    int iPullUpCount;
    int iListIndex;
    int iEntryIndex;
    int iCeilingIndex;
    int iParameterPair;
    IntPointXZ recOffset;
    int iEdgeCollideFlags;
    unsigned int dwHitParam;
    int *piMapPosition;
    CollisionList *pvList;
    IntPoint *precAngle;
    IntPoint *precVertex;
    IntPoint recRayStart;
    IntPoint recRayEnd;

    iMaxGravityRise = GetJumpRiseHeight(pvObject) >> 9;
    if (iMaxGravityRise < 14)
    {
        iMaxGravityRise = 14;
    }

    piMapPosition = GetMapPositionBlock(pvObject);
    memset(&recRayStart, 0, sizeof(IntPoint));
    memset(&recRayEnd, 0, sizeof(IntPoint));
    recRayEnd.iZ = iDistance + 9728;
    recRayStart.iZ = iDistance + 9728;
    recRayEnd.iY = -40960;
    recRayStart.iY = 40960;
    RotateVectorByMatrix(&recRayStart.iX, &recRayStart.iY, &recRayStart.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recRayEnd.iX, &recRayEnd.iY, &recRayEnd.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    recRayStart.iX = (*piMapPosition + recRayStart.iX) >> 8;
    recRayStart.iY = (piMapPosition[1] + recRayStart.iY) >> 8;
    recRayStart.iZ = (piMapPosition[2] + recRayStart.iZ) >> 8;
    recRayEnd.iX = (*piMapPosition + recRayEnd.iX) >> 8;
    recRayEnd.iY = (piMapPosition[1] + recRayEnd.iY) >> 8;
    recRayEnd.iZ = (piMapPosition[2] + recRayEnd.iZ) >> 8;
    if (iDebugDisplayEdges)
    {
        DebugPrint5E89E("v1 (%d,%d,%d) v2 (%d,%d,%d)", recRayStart.iX, recRayStart.iY, recRayStart.iZ,
            recRayEnd.iX, recRayEnd.iY, recRayEnd.iZ);
        DrawRedWorldLine(&recRayStart, &recRayEnd, 0, 0);
    }

    iEdgeCount1F7250 = 0;
    iPreCollideCeilingCount1F70D4 = 0;
    if (iDebugDisplayEdges)
    {
        perhaps_iEdgeBuildDebugMarker1A1E5B = 1;
        DebugPrint5E89E("%d objects in pre-collide", iCollisionListCount1DDEE0);
    }

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (iDebugDisplayEdges)
        {
            DebugPrint5E89E("Checking collisions on %s",
                GetAnimationRecordArtName((AnimationRecord *)rgptrCollisionListIndex1DDCD8[iListIndex]));
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recRayStart.iX, &recRayEnd.iX, 0);
        dwSlopeHitParam1F70FC = 0;
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            if (iDebugDisplayEdges)
            {
                DebugPrint5E89E("Collision!!!");
            }

            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                recSlopeHitNormal1F70E4 = pvList->rgEntry[iEntryIndex].recNormal;
                if (iDebugDisplayEdges)
                {
                    DebugPrint5E89E("fnormal (%d,%d,%d) class %d param %d",
                        pvList->rgEntry[iEntryIndex].recNormal.iX,
                        pvList->rgEntry[iEntryIndex].recNormal.iY,
                        pvList->rgEntry[iEntryIndex].recNormal.iZ,
                        ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal),
                        pvList->rgEntry[iEntryIndex].dwDistance);
                }

                iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                if (iSlopeClass == 4)
                {
                    dwHitParam = pvList->rgEntry[iEntryIndex].dwDistance;
                    if (dwHitParam > dwSlopeHitParam1F70FC)
                    {
                        dwSlopeHitParam1F70FC = dwHitParam;
                        recSlopeHitPosition1F70D8 = pvList->rgEntry[iEntryIndex].recPosition;
                        recSlopeHitNormal1F70E4 = pvList->rgEntry[iEntryIndex].recNormal;
                        pvSlopeHitAnimation1F70F8 = (AnimationRecord *)rgptrCollisionListIndex1DDCD8[iListIndex];
                        pvSlopeHitObject1F70F4 = rgpvPreCollideFirstObject1DD998[iListIndex];
                    }
                }
                else if (iSlopeClass == 8 && (rgbPreCollideFirstFlag1DD958[iListIndex] & 8) == 0)
                {
                    rgiPreCollideCeilingHeight1F703C[iPreCollideCeilingCount1F70D4] =
                        pvList->rgEntry[iEntryIndex].recPosition.iY;
                    iPreCollideCeilingCount1F70D4++;
                    if (iDebugDisplayEdges)
                    {
                        DebugPrint5E89E("Ceiling stored (%d,%d,%d)",
                            pvList->rgEntry[iEntryIndex].recPosition.iX,
                            pvList->rgEntry[iEntryIndex].recPosition.iY,
                            pvList->rgEntry[iEntryIndex].recPosition.iZ);
                    }
                }
            }
        }

        if (dwSlopeHitParam1F70FC != 0)
        {
            CheckVerticalEdge(pvObject, iDistance);
        }
    }

    if (iDebugDisplayEdges)
    {
        DebugPrint5E89E("Edges found %d", iEdgeCount1F7250);
    }

    perhaps_iEdgeBuildDebugMarker1A1E5B = 0;
    if (iEdgeCount1F7250 == 0)
    {
        return EDGE_TYPE_NONE;
    }

    StoreMapPositionOfObject(pvObject);
    iParameterPair = ReadAnimationGroupParameterPair(pvObject, ANIM_IDLE_LEDGE);
    if (iParameterPair == -1)
    {
        iHandHeight = recMapPosition1BB28C.iY - 1000;
    }
    else
    {
        precVertex = GetCacheFrameVertexPosition(iParameterPair >> 8, (unsigned char)iParameterPair,
            pvObject->wVertexIndex);
        iHandHeight = (precVertex->iY >> 8) + recMapPosition1BB28C.iY;
    }

    iPlantTopHeight = recMapPosition1BB28C.iY - (pvObject->recSize.recMin.iY >> 2);
    iPlantBottomHeight = recMapPosition1BB28C.iY + pvObject->recSize.recMax.iY
        - recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    iPullUpBottomHeight = recMapPosition1BB28C.iY - pvObject->recSize.recMin.iY - iMaxGravityRise;
    iPullUpCount = 0;
    iHandPlantCount = 0;
    iHangableCount = 0;
    for (iListIndex = 0; iListIndex < iEdgeCount1F7250; iListIndex++)
    {
        iEdgeHeight = rgrecEdgeList1F7104[iListIndex].recPoint.iY >> 8;
        if (pvObject->bFallFlag
            || pvObject->bJumpState
            || (pvObject->bWeaponState >= 0x0E && pvObject->bWeaponState <= 0x11))
        {
            if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15
                || abs(iHandHeight - (rgrecEdgeList1F7104[iListIndex].recPoint.iY >> 8)) < iMaxGravityRise)
            {
                rgrecEdgeList1F7104[iListIndex].bEdgeType = EDGE_TYPE_HANGABLE;
            }
            else
            {
                rgrecEdgeList1F7104[iListIndex].bEdgeType = EDGE_TYPE_NONE;
            }
        }
        else if (iEdgeHeight >= iPullUpBottomHeight && iEdgeHeight < iPlantTopHeight)
        {
            rgrecEdgeList1F7104[iListIndex].bEdgeType = EDGE_TYPE_PULL_UP;
        }
        else
        {
            rgrecEdgeList1F7104[iListIndex].bEdgeType =
                (iEdgeHeight >= iPlantTopHeight && iEdgeHeight < iPlantBottomHeight);
        }

        for (iCeilingIndex = 0; iCeilingIndex < iPreCollideCeilingCount1F70D4; iCeilingIndex++)
        {
            if (abs(iEdgeHeight - rgiPreCollideCeilingHeight1F703C[iCeilingIndex]) < 8)
            {
                if (iDebugDisplayEdges)
                {
                    DebugPrint5E89E("Edge invalidated by ceiling, edge yco %d, ceiling %d", iEdgeHeight,
                        rgiPreCollideCeilingHeight1F703C[iCeilingIndex]);
                }

                rgrecEdgeList1F7104[iListIndex].bEdgeType = EDGE_TYPE_NONE;
            }
        }

        if (rgrecEdgeList1F7104[iListIndex].bEdgeType != EDGE_TYPE_NONE)
        {
            precAngle = GetAngleTripleFromVectorOrigin(&rgrecEdgeList1F7104[iListIndex].recNormalV);
            rgrecEdgeList1F7104[iListIndex].iAngle = -precAngle->iY & 0x7FF;
            if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15
                || abs(AngleDifference(pvObject->recAngle.iY, rgrecEdgeList1F7104[iListIndex].iAngle)) <= 256)
            {
                recOffset.iX = 0;
                recOffset.iZ = 4096;
                RotatePositionByAngle(&recOffset.iX, &recOffset.iZ, rgrecEdgeList1F7104[iListIndex].iAngle);
                iEdgeCollideFlags = MeasureEdgePullUp(pvObject,
                    recOffset.iX + rgrecEdgeList1F7104[iListIndex].recPoint.iX,
                    rgrecEdgeList1F7104[iListIndex].recPoint.iY
                        - (pvObject->recSize.recMax.iY << 8) - iSystemStandingHeight,
                    recOffset.iZ + rgrecEdgeList1F7104[iListIndex].recPoint.iZ);
                if ((iEdgeCollideFlags & ECOL_PULL_UP) == 0
                    && rgrecEdgeList1F7104[iListIndex].bEdgeType != EDGE_TYPE_HANGABLE)
                {
                    if (iDebugDisplayEdges)
                    {
                        DebugPrint5E89E("Edge invalidated by ECOL_PULL_UP");
                    }

                    rgrecEdgeList1F7104[iListIndex].bEdgeType = EDGE_TYPE_NONE;
                }

                if ((iEdgeCollideFlags & ECOL_DOOR_FIX) == 0
                    && rgrecEdgeList1F7104[iListIndex].bEdgeType == EDGE_TYPE_HANGABLE)
                {
                    if (iDebugDisplayEdges)
                    {
                        DebugPrint5E89E("Pullup invalidated by ECOL_DOOR_FIX");
                    }

                    rgrecEdgeList1F7104[iListIndex].bPullUpValid = 0;
                }
                else
                {
                    if (iDebugDisplayEdges)
                    {
                        DebugPrint5E89E("Pullup validated by ECOL_PULL_UP");
                    }

                    rgrecEdgeList1F7104[iListIndex].bPullUpValid = iEdgeCollideFlags & ECOL_PULL_UP;
                }
            }
            else
            {
                if (iDebugDisplayEdges)
                {
                    DebugPrint5E89E("Edge invalidated by angle");
                }

                rgrecEdgeList1F7104[iListIndex].bEdgeType = EDGE_TYPE_NONE;
            }
        }

        if (iDebugDisplayEdges && pvObject == pvPlayerObject)
        {
            DebugPrint5E89E("plant top %d, plant bottom %d, hands %d, max gravity %d, diff %d",
                iPlantTopHeight, iPlantBottomHeight, iHandHeight, GetJumpRiseHeight(pvObject) >> 8,
                abs(iHandHeight - (rgrecEdgeList1F7104[iListIndex].recPoint.iY >> 8)));
        }

        switch (rgrecEdgeList1F7104[iListIndex].bEdgeType)
        {
            case EDGE_TYPE_HAND_PLANT:
                iHandPlantCount++;
                break;

            case EDGE_TYPE_PULL_UP:
                iPullUpCount++;
                break;

            case EDGE_TYPE_HANGABLE:
                iHangableCount++;
                break;
        }
    }

    if (iHandPlantCount != 0)
    {
        return EDGE_TYPE_HAND_PLANT;
    }

    if (iPullUpCount != 0)
    {
        return EDGE_TYPE_PULL_UP;
    }

    if (iHangableCount != 0)
    {
        return EDGE_TYPE_HANGABLE;
    }

    return EDGE_TYPE_NONE;
}

// Address: 0x0009EBA4
int CheckVerticalEdge(ObjectRecord *pvObject, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWallFoundFlag;
    int iListIndex;
    int iEntryIndex;
    int *piMapPosition;
    IntPoint *precAngle;
    CollisionList *pvList;
    unsigned int dwHitParam;
    IntPoint recRayStart;
    IntPoint recRayEnd;

    iWallFoundFlag = 0;
    piMapPosition = GetMapPositionBlock(pvObject);
    precAngle = GetAngleTripleOfObject(pvObject);
    if (iEdgeCount1F7250 >= 4)
    {
        return 0;
    }

    memset(&recRayStart, 0, sizeof(IntPoint));
    memset(&recRayEnd, 0, sizeof(IntPoint));
    recRayStart.iZ = iDistance + 9728;
    recRayEnd.iZ = iDistance;
    RotateVectorByMatrix(&recRayStart.iX, &recRayStart.iY, &recRayStart.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recRayEnd.iX, &recRayEnd.iY, &recRayEnd.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    recRayStart.iY = (recSlopeHitPosition1F70D8.iY + 16) << 8;
    recRayEnd.iY = recRayStart.iY;
    recRayStart.iX = (*piMapPosition + recRayStart.iX) >> 8;
    recRayStart.iY >>= 8;
    recRayStart.iZ = (piMapPosition[2] + recRayStart.iZ) >> 8;
    recRayEnd.iX = (*piMapPosition + recRayEnd.iX) >> 8;
    recRayEnd.iY >>= 8;
    recRayEnd.iZ = (piMapPosition[2] + recRayEnd.iZ) >> 8;
    if (iDebugDisplayEdges)
    {
        DrawRedWorldLine(&recRayStart, &recRayEnd, 0, 0);
        if (pvObject == pvPlayerObject)
        {
            DebugPrint5E89E("CheckVEdge (%d,%d,%d) (%d,%d,%d)", recRayStart.iX, recRayStart.iY,
                recRayStart.iZ, recRayEnd.iX, recRayEnd.iY, recRayEnd.iZ);
        }
    }

    dwWallHitParam1F70F0 = 0;
    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recRayStart.iX, &recRayEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                if (ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal) == 1)
                {
                    if (iDebugDisplayEdges)
                    {
                        DebugPrint5E89E("Wall found");
                    }

                    if (IsVectorAngleWithinAngleRange(&pvList->rgEntry[iEntryIndex].recNormal,
                        precAngle->iY, 256) == 1)
                    {
                        dwHitParam = pvList->rgEntry[iEntryIndex].dwDistance;
                        if (iDebugDisplayEdges)
                        {
                            DebugPrint5E89E("Wall found tol %d, ctol %d",
                                pvList->rgEntry[iEntryIndex].dwDistance, dwWallHitParam1F70F0);
                        }

                        if (dwHitParam > dwWallHitParam1F70F0)
                        {
                            dwWallHitParam1F70F0 = dwHitParam;
                            recWallHitPosition1F70BC = pvList->rgEntry[iEntryIndex].recPosition;
                            recWallHitNormal1F70C8 = pvList->rgEntry[iEntryIndex].recNormal;
                            pvSlopeHitObject1F70F4 = rgpvPreCollideFirstObject1DD998[iListIndex];
                        }
                    }
                    else
                    {
                        if (iDebugDisplayEdges)
                        {
                            DebugPrint5E89E("Wall out of turn range");
                        }
                    }
                }
            }
        }
    }

    if (dwWallHitParam1F70F0 == 0)
    {
        return 0;
    }

    if (iDebugDisplayEdges && pvObject == pvPlayerObject)
    {
        DebugPrint5E89E("CheckVEdge (%d,%d,%d) (%d,%d,%d)", recRayStart.iX, recRayStart.iY,
            recRayStart.iZ, recRayEnd.iX, recRayEnd.iY, recRayEnd.iZ);
    }

    recRayStart.iY += 24;
    recRayEnd.iY += 24;
    iWallFoundFlag = 0;
    if (iDebugDisplayEdges)
    {
        DrawRedWorldLine(&recRayStart, &recRayEnd, 0, 0);
    }

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recRayStart.iX, &recRayEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                if (ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal) == 1
                    && IsVectorAngleWithinAngleRange(&pvList->rgEntry[iEntryIndex].recNormal,
                        precAngle->iY, 256) == 1)
                {
                    iWallFoundFlag = 1;
                    if (iDebugDisplayEdges && pvObject == pvPlayerObject)
                    {
                        DebugPrint5E89E("CheckVEdge wall 2 (%d,%d,%d)",
                            pvList->rgEntry[iEntryIndex].recPosition.iX,
                            pvList->rgEntry[iEntryIndex].recPosition.iY,
                            pvList->rgEntry[iEntryIndex].recPosition.iZ);
                    }

                    break;
                }
            }
        }

        if (iWallFoundFlag == 1)
        {
            break;
        }
    }

    rgrecEdgeList1F7104[iEdgeCount1F7250].recEdgeV = recWallHitPosition1F70BC;
    rgrecEdgeList1F7104[iEdgeCount1F7250].recNormalV = recWallHitNormal1F70C8;
    rgrecEdgeList1F7104[iEdgeCount1F7250].dwVerticalParam = dwWallHitParam1F70F0;
    rgrecEdgeList1F7104[iEdgeCount1F7250].recEdgeH = recSlopeHitPosition1F70D8;
    rgrecEdgeList1F7104[iEdgeCount1F7250].recNormalH = recSlopeHitNormal1F70E4;
    rgrecEdgeList1F7104[iEdgeCount1F7250].dwHorizontalParam = dwSlopeHitParam1F70FC;
    rgrecEdgeList1F7104[iEdgeCount1F7250].bWallIndex = iWallFoundFlag;
    rgrecEdgeList1F7104[iEdgeCount1F7250].pvAnimation = pvSlopeHitAnimation1F70F8;
    if (pvSlopeHitObject1F70F4 != NULL)
    {
        rgrecEdgeList1F7104[iEdgeCount1F7250].pvUnknown4F = pvSlopeHitObject1F70F4;
    }
    else
    {
        rgrecEdgeList1F7104[iEdgeCount1F7250].pvUnknown4F = pvEdgeDefaultObject1F7100;
    }

    rgrecEdgeList1F7104[iEdgeCount1F7250].recPoint.iY = recSlopeHitPosition1F70D8.iY << 8;
    rgrecEdgeList1F7104[iEdgeCount1F7250].recPoint.iX = recWallHitPosition1F70BC.iX << 8;
    rgrecEdgeList1F7104[iEdgeCount1F7250].recPoint.iZ = recWallHitPosition1F70BC.iZ << 8;
    iEdgeCount1F7250++;
    return TRUE;
}

// Address: 0x0009F5DC
int MeasureEdgePullUp(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPullUpClear;
    int iDoorFixClear;
    int iListIndex;
    int iEntryIndex;
    SphereRecord *pvSphereRecord;
    CollisionList *pvList;
    SphereRecord recTestSphere;

    pvSphereRecord = GetCollideSphereOfObject(pvObject);
    iPullUpClear = TRUE;
    iDoorFixClear = TRUE;
    if (pvSphereRecord == NULL)
    {
        return 0;
    }

    pvSphereRecord->recPosition.fltX = (float)(iPositionX >> 8);
    pvSphereRecord->recPosition.fltY = (float)(iPositionY >> 8);
    pvSphereRecord->recPosition.fltZ = (float)(iPositionZ >> 8);
    memset(&recTestSphere, 0, sizeof(SphereRecord));
    recTestSphere.rgSphere[0].fSize = (float)(recSystemPostCollideHeights1A36F2.iPostCollideHeight >> 1);
    recTestSphere.recPosition.fltX = pvSphereRecord->recPosition.fltX;
    recTestSphere.recPosition.fltY = (float)pvObject->recSize.recMax.iY - recTestSphere.rgSphere[0].fSize
        + pvSphereRecord->recPosition.fltY;
    recTestSphere.recPosition.fltZ = pvSphereRecord->recPosition.fltZ;
    recTestSphere.iNumberOfSpheres = 1;
    BuildCameraMatrix(pvSphereRecord->recAngle.iX, pvSphereRecord->recAngle.iY, pvSphereRecord->recAngle.iZ,
        rgfltCollisionMatrix2BF95C);
    rgfltCollisionMatrix2BF9A4[0] = 1.0f;
    rgfltCollisionMatrix2BF9A4[1] = 0.0f;
    rgfltCollisionMatrix2BF9A4[2] = 0.0f;
    rgfltCollisionMatrix2BF9A4[3] = 0.0f;
    rgfltCollisionMatrix2BF9A4[4] = 1.0f;
    rgfltCollisionMatrix2BF9A4[5] = 0.0f;
    rgfltCollisionMatrix2BF9A4[6] = 0.0f;
    rgfltCollisionMatrix2BF9A4[7] = 0.0f;
    rgfltCollisionMatrix2BF9A4[8] = 1.0f;
    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;
        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            pvSphereRecord, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            iPullUpClear = FALSE;
            return (iDoorFixClear << 1) | iPullUpClear;
        }

        if (iDoorFixClear != 0)
        {
            pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF9A4;
            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                &recTestSphere, 0);
            if (pvList != NULL && pvList != (CollisionList *)-1)
            {
                for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
                {
                    if (ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal) == 8)
                    {
                        iDoorFixClear = FALSE;
                    }
                }
            }
        }
    }

    return (iDoorFixClear << 1) | iPullUpClear;
}

// Address: 0x0009F200
int FindLowestClearHeightAboveObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBestHeight;
    int iWorldHeight;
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

    iBestHeight = 999999;
    piPositionBlock = GetMapPositionBlock(pvObject);
    iWorldHeight = piPositionBlock[1] >> 8;
    recRayStart.iY = pvObject->recSize.recMax.iY + iWorldHeight;
    recRayEnd.iX = piPositionBlock[0] >> 8;
    recRayStart.iX = recRayEnd.iX;
    recRayEnd.iZ = piPositionBlock[2] >> 8;
    recRayStart.iZ = recRayEnd.iZ;
    recRayEnd.iY = iWorldHeight;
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
                    && pvList->rgEntry[iEntryIndex].recPosition.iZ < iBestHeight)
                {
                    iBestHeight = pvList->rgEntry[iEntryIndex].recPosition.iZ;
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
        if (iScapeHeight > iWorldHeight && iScapeHeight < iBestHeight)
        {
            iBestHeight = iScapeHeight;
        }
    }

    if (iBestHeight == 999999)
    {
        return 256000;
    }

    return (iBestHeight << 8) - piPositionBlock[1];
}

// Address: 0x0009F11A
void SetObjectPositionAtHandPoint(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iParameterPair;
    IntPointXZ recPosition;
    int iStandHeight;
    IntPoint *precVertex;

    iParameterPair = ReadAnimationGroupParameterPair(pvObject, ANIM_IDLE_LEDGE);
    if (iParameterPair == -1)
    {
        return;
    }

    precVertex = GetCacheFrameVertexPosition(iParameterPair >> 8, (unsigned char)iParameterPair,
        pvObject->wVertexIndex);
    recPosition.iX = 0;
    recPosition.iZ = perhaps_rgiFrameHeight1A635F[0] << 8;
    RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->iAngle160 + 1024) & 0x7FF);
    recPosition.iX += pvObject->recUnknown168.iX;
    recPosition.iZ += pvObject->recUnknown168.iZ;
    iStandHeight = pvObject->recUnknown168.iY + iSystemStandingHeight;
    pvObject->recPosition.iY = abs(precVertex->iY) + iStandHeight + 512;
    pvObject->recPosition.iX = recPosition.iX;
    pvObject->recPosition.iZ = recPosition.iZ;
}

// Address: 0x0009F39A
int GetAnimationRunHeight(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRunHeight;
    AiAnimationRecord *pvAiAnimation;
    AiAnimationGroupRecord *pvGroup;

    pvAiAnimation = pvObject->pvAiAnimation;
    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 0)
    {
        return 0;
    }

    if (pvAiAnimation == NULL)
    {
        return 0;
    }

    pvGroup = pvAiAnimation->rgpAnimationGroup[pvAiAnimation->iCurrentAnimation];
    iRunHeight = pvAiAnimation->iProgramCounter - (pvGroup->iLastProgramCounter >> 1);
    if (iRunHeight < 0)
    {
        iRunHeight = 0;
    }

    return iRunHeight << 8;
}

// Address: 0x0009F426
void DisplayEdgeList()
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;

    for (iIndex = 0; iIndex < iEdgeCount1F7250; iIndex++)
    {
        if (rgrecEdgeList1F7104[iIndex].bEdgeType == EDGE_TYPE_NONE)
        {
            DebugPrint5E89E("Edges %d, type NONE", iEdgeCount1F7250);
        }
        else if (rgrecEdgeList1F7104[iIndex].bEdgeType == EDGE_TYPE_HAND_PLANT)
        {
            DebugPrint5E89E("Edges %d, type HAND PLANT", iEdgeCount1F7250);
        }
        else if (rgrecEdgeList1F7104[iIndex].bEdgeType == EDGE_TYPE_PULL_UP)
        {
            DebugPrint5E89E("Edges %d, type PULL UP", iEdgeCount1F7250);
        }
        else if (rgrecEdgeList1F7104[iIndex].bEdgeType == EDGE_TYPE_HANGABLE)
        {
            DebugPrint5E89E("Edges %d, type HANGABLE", iEdgeCount1F7250);
        }
        else
        {
            DebugPrint5E89E("Edges %d, type UNKNOWN!!", iEdgeCount1F7250);
        }

        DebugPrint5E89E("Wall %d p(%d,%d,%d) v(%d,%d,%d) h(%d,%d,%d)",
            rgrecEdgeList1F7104[iIndex].bWallIndex,
            rgrecEdgeList1F7104[iIndex].recPoint.iX >> 8,
            rgrecEdgeList1F7104[iIndex].recPoint.iY >> 8,
            rgrecEdgeList1F7104[iIndex].recPoint.iZ >> 8,
            rgrecEdgeList1F7104[iIndex].recEdgeV.iX,
            rgrecEdgeList1F7104[iIndex].recEdgeV.iY,
            rgrecEdgeList1F7104[iIndex].recEdgeV.iZ,
            rgrecEdgeList1F7104[iIndex].recEdgeH.iX,
            rgrecEdgeList1F7104[iIndex].recEdgeH.iY,
            rgrecEdgeList1F7104[iIndex].recEdgeH.iZ);
        DebugPrint5E89E("Normal v(%d,%d,%d) h(%d,%d,%d), angle %d",
            rgrecEdgeList1F7104[iIndex].recNormalV.iX,
            rgrecEdgeList1F7104[iIndex].recNormalV.iY,
            rgrecEdgeList1F7104[iIndex].recNormalV.iZ,
            rgrecEdgeList1F7104[iIndex].recNormalH.iX,
            rgrecEdgeList1F7104[iIndex].recNormalH.iY,
            rgrecEdgeList1F7104[iIndex].recNormalH.iZ,
            rgrecEdgeList1F7104[iIndex].iAngle);
    }
}

// Address: 0x0009F857
int IsHangableEdgeLeftOfObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSavedPosition;
    IntPoint recPosition;

    recSavedPosition = pvObject->recPosition;
    recPosition.iZ = 0;
    recPosition.iY = 0;
    recPosition.iX = ((int)pvObject->pvFamily->Flags.bStrafeSpeed << 8) + (pvObject->recSize.recMin.iX << 8);
    recPosition.iX = -recPosition.iX;
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    pvObject->recPosition.iX += recPosition.iX;
    pvObject->recPosition.iZ += recPosition.iZ;
    FindEdges(pvObject);
    pvObject->recPosition = recSavedPosition;
    if (FindEdgeOfType(pvObject, EDGE_TYPE_HANGABLE) != NULL)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x0009F91E
int IsHangableEdgeRightOfObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSavedPosition;
    IntPoint recPosition;

    recSavedPosition = pvObject->recPosition;
    recPosition.iZ = 0;
    recPosition.iY = 0;
    recPosition.iX = ((int)pvObject->pvFamily->Flags.bStrafeSpeed << 8) + (pvObject->recSize.recMax.iX << 8);
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    pvObject->recPosition.iX += recPosition.iX;
    pvObject->recPosition.iZ += recPosition.iZ;
    FindEdges(pvObject);
    pvObject->recPosition = recSavedPosition;
    if (FindEdgeOfType(pvObject, EDGE_TYPE_HANGABLE) != NULL)
    {
        return TRUE;
    }

    return FALSE;
}
