
#include "redguard.h"
#include "spheres.h"

#include "WatcomEmulation.h"
#include "3dlib.h"
#include "collide.h"
#include "combat.h"
#include "fx.h"
#include "gentask.h"
#include "item.h"
#include "main.h"
#include "map.h"
#include "mnumain.h"
#include "object.h"
#include "player.h"
#include "rope.h"
#include "speed.h"
#include "task.h"
#include "vector.h"

// Address: 0x001F0598
int iDragonBreathFireballDelay1F0598;

// Address: 0x001F059C
SphereListEntry rgSphereList1F059C[SPHERE_LIST_MAX];
SphereListEntry rgSphereList1F101C[SPHERE_LIST_MAX];
SphereListEntry rgSphereList1F1A9C[SPHERE_LIST_MAX];

// Address: 0x001A4E4E
int iSphereListCount1A4E4E;
int iSphereListCount1A4E56;
int iSphereListCount1A4E5E;

// Address: 0x001A4E52
void *pvSphereListOwner1A4E52;
void *pvSphereListOwner1A4E5A;
void *pvSphereListOwner1A4E62;

// Address: 0x001A4E66
int iSphereListCount1A4E66;

// Address: 0x001A4E6E
struct ObjectRecord *perhaps_pvSphereEffectListObject1A4E6E;
struct ObjectRecord *perhaps_pvSphereEffectListObject1A4E76;
struct ObjectRecord *perhaps_pvSphereEffectListObject1A4E7E;

// Address: 0x001A4E86
int iTestSphereIndex1A4E86;
int iTestGateSlot1A4E8A;

// Address: 0x001A4E8E
int iGateIndex;

// Address: 0x00077B21
// Address: 0x00077B21
intptr_t dragonbreathtask(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvDragonSwordItem;
    struct CombatRecord *pvCombat;
    struct ObjectRecord *pvBallObject;
    struct ObjectRecord *pvTargetObject;
    IntPoint recAimingAngles;
    IntPoint recAimingVertexPosition;
    IntPoint recFlameOffset;
    IntPoint recOriginVertexPosition;

    if (pvObject->bAiType == 8)
    {
        pvDragonSwordItem = Finditem(0x4B);
        if (pvDragonSwordItem != NULL && pvDragonSwordItem->iPlayerTotal != 0)
        {
            chargeweapon(pvPlayerObject, 0);
            Selectplayerweapon();
        }

        return 0;
    }

    if (GetLimitedRandomNumber(DRAGON_BREATH_FLAME_RANDOM_LIMIT_BASE / recFrameTimingState1EEBF4.iFrameStepPublished) == 0
        && GetDialogLineSpokenByObjectFlag(pvObject) != 0)
    {
        if ((rand_() & 1) != 0)
        {
            recFlameOffset = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
                pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex3);
        }
        else
        {
            recFlameOffset = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
                pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex4);
        }

        RotateVectorByMatrix(&recFlameOffset.iX, &recFlameOffset.iY, &recFlameOffset.iZ,
            pvObject->recAnimation.rgfltMatrix2C);

        AddFlatEffect(pvObject, pvObject->recPosition.iX + recFlameOffset.iX,
                      pvObject->recPosition.iY + recFlameOffset.iY,
                      pvObject->recPosition.iZ + recFlameOffset.iZ, 0, 205952, 1);
    }

    if (iDragonBreathFireballDelay1F0598 != 0)
    {
        if (iDragonBreathFireballDelay1F0598 >= recFrameRateState1A461C.iFrameStep)
        {
            iDragonBreathFireballDelay1F0598 -= recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            iDragonBreathFireballDelay1F0598 = 0;
        }

        return 1;
    }

    pvCombat = pvObject->pvCombat;
    pvTargetObject = pvCombat->pvTargetObject;

    if ((pvCombat->bDialogFlags & DIALOG_STATE_FLAG_WEAPON_DRAWN) != 0 && pvTargetObject != NULL)
    {
        if (Distance(pvTargetObject->recPosition.iX - pvObject->recPosition.iX,
                     pvTargetObject->recPosition.iY - pvObject->recPosition.iY,
                     pvTargetObject->recPosition.iZ - pvObject->recPosition.iZ) >= DRAGON_BREATH_FIREBALL_MIN_DISTANCE)
        {
            recOriginVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
                pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex);
            recAimingVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle,
                pvObject->wCharacterAnimationFrame, pvObject->wVertexIndex2);

            RotateVectorByMatrix(&recOriginVertexPosition.iX, &recOriginVertexPosition.iY,
                &recOriginVertexPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
            RotateVectorByMatrix(&recAimingVertexPosition.iX, &recAimingVertexPosition.iY,
                &recAimingVertexPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);

            recAimingAngles = *GetAimingAngleTripleFromPositionPair(&recAimingVertexPosition, &recOriginVertexPosition);

            recAimingAngles.iX = -(recAimingAngles.iX - 120) & 0x7FF;
            recAimingAngles.iY &= 0x7FF;
            recAimingAngles.iZ &= 0x7FF;

            recOriginVertexPosition.iX += pvObject->recPosition.iX;
            recOriginVertexPosition.iY += pvObject->recPosition.iY;
            recOriginVertexPosition.iZ += pvObject->recPosition.iZ;

            pvBallObject = SpawnObjectFromScriptFile("DRAGBALL", 0, (int *)&recOriginVertexPosition,
                (int *)&recAimingAngles);
            pvBallObject->pvUnknown08 = pvObject;

            iDragonBreathFireballDelay1F0598 = GetLimitedRandomNumber(DRAGON_BREATH_FIREBALL_DELAY_LIMIT)
                + DRAGON_BREATH_FIREBALL_DELAY_BASE;
        }

        return 1;
    }

    return 1;
}

// Address: 0x00077E3E
// Address: 0x00077E3E
SphereListEntry *BuildObjectSphereList(struct ObjectRecord *pvObject, int iListNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereListEntry *pvListBase;
    SphereListEntry *pvEntry;
    SphereScaleRecord *pvScaleEntry;
    SphereRecord *pvSphereRecord;
    int *piListCount;
    int *piMapPosition;
    int iNumberOfSpheres;
    int iSphereIndex;
    int iAnimationHandle;
    int iAnimationFrame;

    pvScaleEntry = pvObject->pvSphereScaleBlock;
    iAnimationHandle = 0;
    iAnimationFrame = 0;
    piMapPosition = GetMapPositionBlock(pvObject);

    if (pvSphereListOwner1A4E52 == pvObject)
    {
        iSphereListCount1A4E66 = iSphereListCount1A4E4E;
        return rgSphereList1F059C;
    }
    if (pvSphereListOwner1A4E5A == pvObject)
    {
        iSphereListCount1A4E66 = iSphereListCount1A4E56;
        return rgSphereList1F101C;
    }
    if (pvSphereListOwner1A4E62 == pvObject)
    {
        iSphereListCount1A4E66 = iSphereListCount1A4E5E;
        return rgSphereList1F1A9C;
    }

    if (iListNumber == 1)
    {
        pvListBase = rgSphereList1F059C;
        pvEntry = pvListBase;
        piListCount = &iSphereListCount1A4E4E;
        pvSphereListOwner1A4E52 = NULL;
    }
    else if (iListNumber == 2)
    {
        pvListBase = rgSphereList1F101C;
        pvEntry = pvListBase;
        piListCount = &iSphereListCount1A4E56;
        pvSphereListOwner1A4E5A = NULL;
    }
    else
    {
        pvListBase = rgSphereList1F1A9C;
        pvEntry = pvListBase;
        piListCount = &iSphereListCount1A4E5E;
        pvSphereListOwner1A4E62 = NULL;
    }

    if (pvObject->b3DArtObject == 1
        || pvObject->wCharacterAnimationHandle == -1
        || pvObject->bHidden != 0
        || pvObject->pvAnimationBlock == NULL)
    {
        return NULL;
    }

    if (pvObject->wCharacterAnimationHandle != -1)
    {
        iAnimationHandle = pvObject->wCharacterAnimationHandle;
    }
    if (pvObject->wCharacterAnimationFrame != -1)
    {
        iAnimationFrame = pvObject->wCharacterAnimationFrame;
    }

    iNumberOfSpheres = pvObject->iSphereScaleHeader;
    *piListCount = 0;
    while (--iNumberOfSpheres != -1)
    {
        if ((pvScaleEntry->bFlags & 2) != 0
            || ((pvScaleEntry->bFlags & 4) != 0
                && (pvScaleEntry->iFrameIndex & 0xFF) == iAnimationHandle
                && ((pvScaleEntry->iFrameIndex >> 8) & 0xFF) == iAnimationFrame))
        {
            ++*piListCount;
            pvEntry->pNext = &pvListBase[*piListCount];
            pvEntry->recPosition.iX = (int)pvScaleEntry->recSphere.wX << 8;
            pvEntry->recPosition.iY = (int)pvScaleEntry->recSphere.wY << 8;
            pvEntry->recPosition.iZ = (int)pvScaleEntry->recSphere.wZ << 8;
            RotateVectorByMatrix(&pvEntry->recPosition.iX, &pvEntry->recPosition.iY,
                &pvEntry->recPosition.iZ, pvObject->pvAnimationBlock->rgfltMatrix2C);
            pvEntry->recPosition.iX += piMapPosition[0];
            pvEntry->recPosition.iY += piMapPosition[1];
            pvEntry->recPosition.iZ += piMapPosition[2];
            pvEntry->iRadius = (int)pvScaleEntry->wSphereRadius << 8;
            if ((pvScaleEntry->bFlags & 1) != 0)
            {
                pvEntry->bSolid = TRUE;
            }
            else
            {
                pvEntry->bSolid = FALSE;
            }
            if (*piListCount >= SPHERE_LIST_MAX)
            {
                break;
            }
            pvEntry = pvEntry->pNext;
        }
        pvScaleEntry++;
    }

    if (pvObject->pvFamily->Flags.bFlag38 == 0)
    {
        pvSphereRecord = GetCollideSphereOfObject(pvObject);
        if (pvSphereRecord != NULL)
        {
            for (iSphereIndex = 0; pvSphereRecord->iNumberOfSpheres > iSphereIndex; iSphereIndex++)
            {
                ++*piListCount;
                pvEntry->pNext = &pvListBase[*piListCount];
                pvEntry->recPosition.iX = (int)pvSphereRecord->rgSphere[iSphereIndex].recCentre.fltX << 8;
                pvEntry->recPosition.iY = (int)pvSphereRecord->rgSphere[iSphereIndex].recCentre.fltY << 8;
                pvEntry->recPosition.iZ = (int)pvSphereRecord->rgSphere[iSphereIndex].recCentre.fltZ << 8;
                RotateVectorByMatrix(&pvEntry->recPosition.iX, &pvEntry->recPosition.iY,
                    &pvEntry->recPosition.iZ, pvObject->pvAnimationBlock->rgfltMatrix2C);
                pvEntry->recPosition.iX += piMapPosition[0];
                pvEntry->recPosition.iY += piMapPosition[1];
                pvEntry->recPosition.iZ += piMapPosition[2];
                pvEntry->iRadius = (int)pvSphereRecord->rgSphere[iSphereIndex].fSize << 8;
                pvEntry->bSolid = FALSE;
                if (*piListCount >= SPHERE_LIST_MAX)
                {
                    break;
                }
                pvEntry = pvEntry->pNext;
            }
        }
    }

    if (*piListCount == 0)
    {
        return NULL;
    }

    pvListBase[*piListCount - 1].pNext = NULL;
    iSphereListCount1A4E66 = *piListCount;
    if (iListNumber == 1)
    {
        pvSphereListOwner1A4E52 = pvObject;
    }
    else if (iListNumber == 2)
    {
        pvSphereListOwner1A4E5A = pvObject;
    }
    else
    {
        pvSphereListOwner1A4E62 = pvObject;
    }

    return pvListBase;
}

// Address: 0x000782A5
// Address: 0x000782A5
SphereListEntry *BuildRopeGateSphereList(struct RopeRecord *pvRope, int iListNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereListEntry *pvListBase;
    SphereListEntry *pvEntry;
    RopeSegmentEntryRecord *pvSegmentEntry;
    int *piListCount;
    int iNumberOfSegments;

    pvSegmentEntry = pvRope->pvSegmentTable;
    if (pvRope == NULL)
    {
        return NULL;
    }

    if (pvSphereListOwner1A4E52 == pvRope)
    {
        iSphereListCount1A4E66 = iSphereListCount1A4E4E;
        return rgSphereList1F059C;
    }
    if (pvSphereListOwner1A4E5A == pvRope)
    {
        iSphereListCount1A4E66 = iSphereListCount1A4E56;
        return rgSphereList1F101C;
    }
    if (pvSphereListOwner1A4E62 == pvRope)
    {
        iSphereListCount1A4E66 = iSphereListCount1A4E5E;
        return rgSphereList1F1A9C;
    }

    if (iListNumber == 1)
    {
        pvListBase = rgSphereList1F059C;
        pvEntry = pvListBase;
        piListCount = &iSphereListCount1A4E4E;
        pvSphereListOwner1A4E52 = NULL;
    }
    else if (iListNumber == 2)
    {
        pvListBase = rgSphereList1F101C;
        pvEntry = pvListBase;
        piListCount = &iSphereListCount1A4E56;
        pvSphereListOwner1A4E5A = NULL;
    }
    else
    {
        pvListBase = rgSphereList1F1A9C;
        pvEntry = pvListBase;
        piListCount = &iSphereListCount1A4E5E;
        pvSphereListOwner1A4E62 = NULL;
    }

    if (pvRope->iRopeBuildMarker == 0
        || pvRope->iSegmentCount == 0
        || pvRope->pvSegmentTable == NULL)
    {
        return NULL;
    }

    iNumberOfSegments = pvRope->iSegmentCount;
    *piListCount = 0;
    while (--iNumberOfSegments != -1)
    {
        ++*piListCount;
        pvEntry->pNext = &pvListBase[*piListCount];
        pvEntry->recPosition.iX = (int)pvSegmentEntry->wSegmentX << 8;
        pvEntry->recPosition.iY = (int)pvSegmentEntry->wSegmentHeight << 8;
        pvEntry->recPosition.iZ = (int)pvSegmentEntry->wSegmentZ << 8;
        pvEntry->recPosition.iX += pvRope->recPosition.iX;
        pvEntry->recPosition.iY += pvRope->recPosition.iY;
        pvEntry->recPosition.iZ += pvRope->recPosition.iZ;
        pvEntry->iRadius = (int)pvSegmentEntry->wRopeRadius << 8;
        pvEntry->bSolid = FALSE;
        if (*piListCount >= SPHERE_LIST_MAX)
        {
            break;
        }
        pvEntry = pvEntry->pNext;
        pvSegmentEntry++;
    }

    if (*piListCount == 0)
    {
        return NULL;
    }

    pvListBase[*piListCount - 1].pNext = NULL;
    iSphereListCount1A4E66 = *piListCount;
    if (iListNumber == 1)
    {
        pvSphereListOwner1A4E52 = pvRope;
    }
    else if (iListNumber == 2)
    {
        pvSphereListOwner1A4E5A = pvRope;
    }
    else
    {
        pvSphereListOwner1A4E62 = pvRope;
    }

    return pvListBase;
}

// Address: 0x00078AC7
// Address: 0x00078AC7
int TestSpherePairForClearGate(SphereListEntry *pvObjectSphereList, int iSphereIndex,
    SphereListEntry *pvRopeGateSphereList, int iGateSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereListEntry *pvSphere;
    SphereListEntry *pvGateSphere;
    int iRadiusSum;

    pvSphere = &pvObjectSphereList[iSphereIndex];
    pvGateSphere = &pvRopeGateSphereList[iGateSlot];
    iRadiusSum = pvSphere->iRadius + pvGateSphere->iRadius;
    if (Distance(pvSphere->recPosition.iX - pvGateSphere->recPosition.iX,
        pvSphere->recPosition.iY - pvGateSphere->recPosition.iY,
        pvSphere->recPosition.iZ - pvGateSphere->recPosition.iZ) >= iRadiusSum)
    {
        return 0;
    }

    iTestSphereIndex1A4E86 = iSphereIndex;
    iTestGateSlot1A4E8A = iGateSlot;
    if (pvSphere->bSolid == 1)
    {
        return 1;
    }

    return 2;
}

// Address: 0x00078B68
int TestSphereAgainstSegment(SphereListEntry *pvObjectSphereList, int iSphereIndex,
    IntPoint *precPointStart, IntPoint *precPointEnd)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereListEntry *pvSphere;

    pvSphere = &pvObjectSphereList[iSphereIndex];
    if (SphereSegmentCollisionTest(pvSphere->recPosition.iX >> 8, pvSphere->recPosition.iY >> 8,
        pvSphere->recPosition.iZ >> 8, pvSphere->iRadius >> 8, precPointStart, precPointEnd) != 1)
    {
        return 0;
    }

    iTestSphereIndex1A4E86 = iSphereIndex;
    if (pvSphere->bSolid == 1)
    {
        return 1;
    }

    return 2;
}

// Address: 0x00078E3C
int TestObjectSphereListAgainstSegment(struct ObjectRecord *pvObject, IntPoint *precPointStart,
    IntPoint *precPointEnd)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereListEntry *pvSphereList;
    int iResult = 0;
    int iSphereCount;
    int iSphereIndex;

    pvSphereList = BuildObjectSphereList(pvObject, 1);
    if (pvSphereList == NULL)
    {
        return 0;
    }

    iSphereCount = iSphereListCount1A4E66;
    for (iSphereIndex = 0; ; ++iSphereIndex)
    {
        if (iSphereIndex >= iSphereCount)
        {
            return iResult;
        }

        iResult |= TestSphereAgainstSegment(pvSphereList, iSphereIndex, precPointStart, precPointEnd);
        if ((iResult & 1) != 0)
        {
            break;
        }
    }

    return iResult;
}

// Address: 0x00078D15
// Address: 0x00078D15
int TestSphereListsForClearGate(SphereListEntry *pvObjectSphereList, int iObjectSphereCount,
    SphereListEntry *pvRopeGateSphereList, int iRopeGateCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iClearFlags = 0;
    int iSphereIndex;
    int iGateSlot;
    int iPairClear;

    iGateIndex = iRopeGateCount - 1;
    for (iSphereIndex = 0; iSphereIndex < iObjectSphereCount; iSphereIndex++)
    {
        for (iGateSlot = 0; iGateSlot < iRopeGateCount; iGateSlot++)
        {
            iPairClear = TestSpherePairForClearGate(pvObjectSphereList,
                iSphereIndex, pvRopeGateSphereList, iGateSlot);
            if (iPairClear != 0)
            {
                iClearFlags |= iPairClear;
                if (iGateSlot < iGateIndex)
                {
                    iGateIndex = iGateSlot;
                }
            }
        }
    }

    return iClearFlags;
}

// Address: 0x00078C80
// Address: 0x00078C80
int RopeGateIsClear(struct ObjectRecord *pvObject, struct RopeRecord *pvRope)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereListEntry *pvObjectSphereList;
    SphereListEntry *pvRopeGateSphereList;
    int iObjectSphereCount;

    if (pvObject == NULL || pvRope == NULL)
    {
        return 0;
    }

    pvObjectSphereList = BuildObjectSphereList(pvObject, 1);
    if (pvObjectSphereList == NULL)
    {
        return 0;
    }

    iObjectSphereCount = iSphereListCount1A4E66;

    pvRopeGateSphereList = BuildRopeGateSphereList(pvRope, 2);
    if (pvRopeGateSphereList == NULL)
    {
        return 0;
    }

    return TestSphereListsForClearGate(pvObjectSphereList, iObjectSphereCount,
        pvRopeGateSphereList, iSphereListCount1A4E66);
}

// Address: 0x0007918D
int ClearSpheres7918D()
{
    LOG_INCOMPLETE_FUNCTION()

    pvSphereListOwner1A4E52 = NULL;
    pvSphereListOwner1A4E5A = pvSphereListOwner1A4E52;
    pvSphereListOwner1A4E62 = pvSphereListOwner1A4E5A;
    perhaps_pvSphereEffectListObject1A4E6E = NULL;
    perhaps_pvSphereEffectListObject1A4E76 = perhaps_pvSphereEffectListObject1A4E6E;
    perhaps_pvSphereEffectListObject1A4E7E = perhaps_pvSphereEffectListObject1A4E76;

    return 0;
}
