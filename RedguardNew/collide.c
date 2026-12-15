
#include "redguard.h"
#include "memory.h"
#include "system.h"

#include "3dfx.h"
#include "animate.h"
#include "collide.h"
#include "combat.h"
#include "log.h"
#include "map.h"
#include "obj_fman.h"
#include "player.h"
#include "rope.h"
#include "vector.h"

#include <math.h>
#include <string.h>

#if defined(PORTED)
static const int iAnimationCombatStyleCount =
    sizeof(rgiAnimationGroupCombatStyle1A3366) / sizeof(rgiAnimationGroupCombatStyle1A3366[0]);
#endif

// Address: 0x001A36F2
SystemPostCollideHeights1A36F2 recSystemPostCollideHeights1A36F2 = { 40, 25 };

// Address: 0x001A36FA
RopeClearanceSource1A36FA recRopeClearanceSource1A36FA;

// Address: 0x001A372E
int iSystemSphereObjectScale = SPHERE_OBJECT_SCALE_DEFAULT;

// Address: 0x001A3761
CyrusSmoothPost1A3761 recCyrusSmoothPost1A3761 = { 2, 512, 25600 };

// Address: 0x001DDEE4
ObjectSizeRecord recObjectSizeScratch1DDEE4;

// Address: 0x001EAA7C
CollisionHitRecord recNearestCollisionHit1EAA7C;

// Address: 0x001EAA94
CollisionHitRecord recFarthestCollisionHit1EAA94;

// Address: 0x001DDEE0
int iCollisionListCount1DDEE0;

// Address: 0x001DDCD8
intptr_t rgptrCollisionListIndex1DDCD8[130];

// Address: 0x001A3702
PreCollisionState1A3702 recPreCollisionState1A3702;

// Address: 0x001A3716
PreCollisionState1A3702 recSavedPreCollisionState1A3716;

// Address: 0x001DDF15
SphereRecord recPreCollideSphere1DDF15;

// Address: 0x001DD8D8
unsigned char rgbPreCollideType1DD8D8[COLLISION_PRECOLLIDE_MAX];

// Address: 0x001DD918
unsigned char rgbPreCollideSecondFlag1DD918[COLLISION_PRECOLLIDE_MAX];

// Address: 0x001DD958
unsigned char rgbPreCollideFirstFlag1DD958[COLLISION_PRECOLLIDE_MAX];

// Address: 0x001DD998
ObjectRecord *rgpvPreCollideFirstObject1DD998[COLLISION_PRECOLLIDE_MAX];

// Address: 0x001DDA98
ObjectRecord *rgpvPreCollideSecondObject1DDA98[COLLISION_PRECOLLIDE_MAX];

// Address: 0x001DDB98
unsigned char rgbPreCollideFirstSlave1DDB98[COLLISION_PRECOLLIDE_MAX];

// Address: 0x001DDBD8
AnimationRecord *rgpvPreCollideSecondAnimation1DDBD8[COLLISION_PRECOLLIDE_MAX];

// Address: 0x00198C44
static const float fltCollisionRayMinimumSegmentSquared198C44 = 0.1f;

// Address: 0x00198C4C
static const double dblCollisionRayStartDistanceLimit198C4C = 4.0;

// Address: 0x00198C54
static const float fltCollisionRayHitDistanceScale198C54 = 32768.0f;

// Address: 0x00198C5C
static const double dblCollisionSpherePolygonDistanceLimit198C5C = 4.0;

// Address: 0x001943BC
static const float fltCollisionNormalScale1943BC = 256.0f;

// Address: 0x001943C0
static const float fltCollisionNormalScale1943C0 = 256.0f;

// Address: 0x000355AE
int BuildPreCollide(IntPoint *precPosition, int iDistance, AnimationRecord *pvSelfAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStatic;
    ObjectRecord *pvObject;
    RopeRecord *pvRope;
    int *piSpherePosition = (int *)&recPreCollideSphere1DDF15;

    Log("GENERAL.LOG", "BuildPreCollide( %d, %d, %d, %d, %p ) Entry", precPosition->iX, precPosition->iY, precPosition->iZ, iDistance, pvSelfAnimation);

    recSavedPreCollisionState1A3716.iDistance = recPreCollisionState1A3702.iDistance;
    recSavedPreCollisionState1A3716.pvAnimation = recPreCollisionState1A3702.pvAnimation;
    memcpy(&recSavedPreCollisionState1A3716.recPosition, &recPreCollisionState1A3702.recPosition, sizeof(recPreCollisionState1A3702.recPosition));

    recPreCollisionState1A3702.iDistance = iDistance;
    recPreCollisionState1A3702.pvAnimation = pvSelfAnimation;
    memcpy(&recPreCollisionState1A3702.recPosition, precPosition, sizeof(recPreCollisionState1A3702.recPosition));

    recPreCollideSphere1DDF15.iNumberOfSpheres = 1;
    piSpherePosition[0] = precPosition->iX >> 8;
    piSpherePosition[1] = precPosition->iY >> 8;
    piSpherePosition[2] = precPosition->iZ >> 8;
    recPreCollideSphere1DDF15.rgSphere[0].recCentre.fltX = 0.0f;
    recPreCollideSphere1DDF15.rgSphere[0].recCentre.fltY = 0.0f;
    recPreCollideSphere1DDF15.rgSphere[0].recCentre.fltZ = 0.0f;
    recPreCollideSphere1DDF15.rgSphere[0].fSize = (float)iDistance;

    iCollisionListCount1DDEE0 = 0;
    rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX] = 0;

    for (pvStatic = recMapSystemState1A37AE.pvStaticChainHead; pvStatic != NULL; pvStatic = pvStatic->pLast)
    {
        if (pvStatic->pvAnimation != pvSelfAnimation
            && pvStatic->pvAnimation != NULL
            && (pvStatic->bFlag41 & 0x02) == 0
            && SphereIntersectsAnimation((int *)&recPreCollideSphere1DDF15, iDistance, pvStatic->pvAnimation) == 1)
        {
            if ((pvStatic->bFlag41 & 0x01) != 0)
            {
                if (rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX] < COLLISION_PRECOLLIDE_MAX)
                {
                    rgpvPreCollideSecondAnimation1DDBD8[rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]] = pvStatic->pvAnimation;
                    rgbPreCollideSecondFlag1DD918[rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]] = pvStatic->bFlag41;
                    rgpvPreCollideSecondObject1DDA98[rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]] = NULL;
                    rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]++;
                }
            }
            else
            {
                if (iCollisionListCount1DDEE0 >= COLLISION_PRECOLLIDE_MAX)
                {
                    break;
                }

                rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0] = (intptr_t)pvStatic->pvAnimation;
                rgbPreCollideFirstSlave1DDB98[iCollisionListCount1DDEE0] = pvStatic->bFlag40;
                rgbPreCollideFirstFlag1DD958[iCollisionListCount1DDEE0] = pvStatic->bFlag41;
                rgbPreCollideType1DD8D8[iCollisionListCount1DDEE0] = 0x20;
                rgpvPreCollideFirstObject1DD998[iCollisionListCount1DDEE0] = NULL;
                rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0 + COLLISION_PRECOLLIDE_MAX] = (intptr_t)pvStatic;
                iCollisionListCount1DDEE0++;
            }
        }
    }

    for (pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
    {
        if (iCollisionListCount1DDEE0 >= COLLISION_PRECOLLIDE_MAX && rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX] >= COLLISION_PRECOLLIDE_MAX)
        {
            return iCollisionListCount1DDEE0;
        }

        if (IsInactivePlayerObject(pvObject) == 0
            && pvObject->bHidden == 0
            && pvObject->pvAnimationBlock != NULL
            && pvObject->pvAnimationBlock != pvSelfAnimation
            && pvObject->pvFamily->Flags.bFlag37 == 0
            && SphereIntersectsAnimation((int *)&recPreCollideSphere1DDF15, iDistance, pvObject->pvAnimationBlock) == 1)
        {
            if (pvObject->b3DArtObject == 1)
            {
                if (iCollisionListCount1DDEE0 < COLLISION_PRECOLLIDE_MAX)
                {
                    rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0] = (intptr_t)pvObject->pvAnimationBlock;
                    rgbPreCollideFirstSlave1DDB98[iCollisionListCount1DDEE0] = pvObject->bSlaveId;
                    rgbPreCollideType1DD8D8[iCollisionListCount1DDEE0] = 0x20;
                    rgbPreCollideFirstFlag1DD958[iCollisionListCount1DDEE0] = pvObject->bFlag1B;
                    rgpvPreCollideFirstObject1DD998[iCollisionListCount1DDEE0] = pvObject;
                    rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0 + COLLISION_PRECOLLIDE_MAX] = 0;
                    iCollisionListCount1DDEE0++;
                }
            }
            else if (rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX] < COLLISION_PRECOLLIDE_MAX)
            {
                rgpvPreCollideSecondObject1DDA98[rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]] = pvObject;
                rgpvPreCollideSecondAnimation1DDBD8[rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]] = NULL;
                rgbPreCollideSecondFlag1DD918[rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]] = pvObject->bFlag1B;
                rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]++;
            }
        }
    }

    for (pvRope = pvMapRopeChain1A41D7; pvRope != NULL; pvRope = pvRope->pvMapChainNext)
    {
        if (pvRope->iRopeBuildMarker != 0
            && pvRope->pvAnimation != NULL
            && (pvRope->bRopeFlag & 0x10) != 0)
        {
            if (iCollisionListCount1DDEE0 >= COLLISION_PRECOLLIDE_MAX)
            {
                break;
            }

            rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0] = (intptr_t)pvRope->pvAnimation;
            rgbPreCollideType1DD8D8[iCollisionListCount1DDEE0] = 0x80;
            rgbPreCollideFirstSlave1DDB98[iCollisionListCount1DDEE0] = 0;
            rgbPreCollideFirstFlag1DD958[iCollisionListCount1DDEE0] = 0;
            rgpvPreCollideFirstObject1DD998[iCollisionListCount1DDEE0] = NULL;
            rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0 + COLLISION_PRECOLLIDE_MAX] = 0;
            iCollisionListCount1DDEE0++;
        }
    }

#if defined(_DEBUG)
    static int iDebugPreCollideReportCount = 0;

    if (iDebugPreCollideReportCount < 200)
    {
        int iEntry;

        for (iEntry = 0; iEntry < iCollisionListCount1DDEE0; iEntry++)
        {
            AnimationRecord *pvEntryAnimation = (AnimationRecord *)rgptrCollisionListIndex1DDCD8[iEntry];
            ResourceSubBlock *pvEntryGeometry = pvEntryAnimation->pvSubBlock;
            ResourceObjectBlockRecord *pvEntryRecord = (ResourceObjectBlockRecord *)((char *)pvEntryGeometry
                                                                                     - offsetof(ResourceObjectBlockRecord, recSubBlock));
            char *pvEntryRecordStart = (char *)pvEntryRecord;
            char *pvEntryRecordEnd = (char *)pvEntryRecord + (intptr_t)pvEntryRecord->pNext;
            int iSlotReports = 0;

            if (pvEntryGeometry->pvCollisionRecords != NULL
                && ((char *)pvEntryGeometry->pvCollisionRecords < pvEntryRecordStart || (char *)pvEntryGeometry->pvCollisionRecords >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }
            if (pvEntryGeometry->pvBlockList != NULL
                && ((char *)pvEntryGeometry->pvBlockList < pvEntryRecordStart || (char *)pvEntryGeometry->pvBlockList >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }
            if (pvEntryGeometry->pvVertexList != NULL
                && ((char *)pvEntryGeometry->pvVertexList < pvEntryRecordStart || (char *)pvEntryGeometry->pvVertexList >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }
            if (pvEntryGeometry->pvNormalList != NULL
                && ((char *)pvEntryGeometry->pvNormalList < pvEntryRecordStart || (char *)pvEntryGeometry->pvNormalList >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }
            if (pvEntryGeometry->pvTextureRecordList != NULL
                && ((char *)pvEntryGeometry->pvTextureRecordList < pvEntryRecordStart || (char *)pvEntryGeometry->pvTextureRecordList >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }
            if (pvEntryGeometry->pvUvPairList != NULL
                && ((char *)pvEntryGeometry->pvUvPairList < pvEntryRecordStart || (char *)pvEntryGeometry->pvUvPairList >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }
            if (pvEntryGeometry->pvUvTripleList != NULL
                && ((char *)pvEntryGeometry->pvUvTripleList < pvEntryRecordStart || (char *)pvEntryGeometry->pvUvTripleList >= pvEntryRecordEnd))
            {
                iSlotReports++;
            }

            if (iSlotReports == 0)
            {
                continue;
            }

            iDebugPreCollideReportCount++;
            Log("GENERAL.LOG", "PRECOLLIDE entry %d object=%p animation=%p geometry=%p record=%p size=%d name=%.9s type=%d radius=%f groups=%d normals=%d blocks=%d frames=%d alloc=%d recs=%p blocks=%p vtx=%p nrm=%p tex=%p pair=%p slots=%p marks=%d",
                iEntry, rgpvPreCollideFirstObject1DD998[iEntry], pvEntryAnimation, pvEntryGeometry, pvEntryRecord, (int)(intptr_t)pvEntryRecord->pNext,
                pvEntryRecord->strName, pvEntryGeometry->bType, pvEntryGeometry->fRadius, pvEntryGeometry->iCollisionRecordCount,
                pvEntryGeometry->iTextureRecordCount, pvEntryGeometry->iBlockCount, pvEntryGeometry->iFrameRecordCount, pvEntryGeometry->iAllocatedSize,
                pvEntryGeometry->pvCollisionRecords, pvEntryGeometry->pvBlockList, pvEntryGeometry->pvVertexList,
                pvEntryGeometry->pvNormalList, pvEntryGeometry->pvTextureRecordList, pvEntryGeometry->pvUvPairList,
                pvEntryGeometry->pvUvSlotList, iSlotReports);
        }
    }
#endif

    Log("GENERAL.LOG", "BuildPreCollide( %d, %d, %d, %d, %p ) Finished, total entries %d", precPosition->iX, precPosition->iY, precPosition->iZ, iDistance, pvSelfAnimation, iCollisionListCount1DDEE0);

    return iCollisionListCount1DDEE0;
}

// Address: 0x002BF9A4
float rgfltCollisionMatrix2BF9A4[9];

// Address: 0x002BF95C
float rgfltCollisionMatrix2BF95C[9];

// Address: 0x002BF9C8
void *pvCollisionMatrix2BF9C8;

// Address: 0x001A7CC8
int iCollisionTransformSwitch1A7CC8 = 1;

// Address: 0x002BF4E4
CollisionList recCollisionList2BF4E4;

// Address: 0x00242D80
int rgdwCollisionNormalMask242D80[(COLLISION_NORMAL_MAX / 32) + 1];

// Address: 0x00035A31
int RebuildSavedPreCollide()
{
    LOG_INCOMPLETE_FUNCTION()

    PreCollisionArguments recArguments;

    recArguments.iDistance = recSavedPreCollisionState1A3716.iDistance;
    recArguments.pvAnimation = recSavedPreCollisionState1A3716.pvAnimation;
    recArguments.recPosition.iX = recSavedPreCollisionState1A3716.recPosition.iX;
    recArguments.recPosition.iY = recSavedPreCollisionState1A3716.recPosition.iY;
    recArguments.recPosition.iZ = recSavedPreCollisionState1A3716.recPosition.iZ;

    return BuildPreCollide(&recArguments.recPosition, recArguments.iDistance, recArguments.pvAnimation);
}

// Address: 0x00035A7D
int RebuildPreCollide()
{
    LOG_INCOMPLETE_FUNCTION()

    PreCollisionArguments recArguments;

    recArguments.iDistance = recPreCollisionState1A3702.iDistance;
    recArguments.pvAnimation = recPreCollisionState1A3702.pvAnimation;
    recArguments.recPosition.iX = recPreCollisionState1A3702.recPosition.iX;
    recArguments.recPosition.iY = recPreCollisionState1A3702.recPosition.iY;
    recArguments.recPosition.iZ = recPreCollisionState1A3702.recPosition.iZ;

    return BuildPreCollide(&recArguments.recPosition, recArguments.iDistance, recArguments.pvAnimation);
}

// Address: 0x00035DB9
ObjectSizeRecord *ScanObjectSize(struct FmanBuildRecord *pvFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectSizeRecord *pvSizeRecord;
    const FmanVertex *pVertex;
    int iVertex;

    pvSizeRecord = &recObjectSizeScratch1DDEE4;
    if (pvFrame == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "collide.c");
        SysExit(31);
    }

    pvSizeRecord->recMin.iX = 0;
    pvSizeRecord->recMax.iX = pvSizeRecord->recMin.iX;
    pvSizeRecord->recMin.iY = 0;
    pvSizeRecord->recMax.iY = pvSizeRecord->recMin.iY;
    pvSizeRecord->recMin.iZ = 0;
    pvSizeRecord->recMax.iZ = pvSizeRecord->recMin.iZ;

    pVertex = (const FmanVertex *)pvFrame->pvVertices;
    for (iVertex = 0; iVertex < pvFrame->dwVertexCount; iVertex++)
    {
        if (pVertex->fltX >= 0.0f)
        {
            if ((float)pvSizeRecord->recMax.iX < pVertex->fltX)
            {
                pvSizeRecord->recMax.iX = (int)pVertex->fltX;
            }
        }
        else if ((float)pvSizeRecord->recMin.iX > pVertex->fltX)
        {
            pvSizeRecord->recMin.iX = (int)pVertex->fltX;
        }

        if (pVertex->fltY >= 0.0f)
        {
            if ((float)pvSizeRecord->recMax.iY < pVertex->fltY)
            {
                pvSizeRecord->recMax.iY = (int)pVertex->fltY;
            }
        }
        else if ((float)pvSizeRecord->recMin.iY > pVertex->fltY)
        {
            pvSizeRecord->recMin.iY = (int)pVertex->fltY;
        }

        if (pVertex->fltZ >= 0.0f)
        {
            if ((float)pvSizeRecord->recMax.iZ < pVertex->fltZ)
            {
                pvSizeRecord->recMax.iZ = (int)pVertex->fltZ;
            }
        }
        else if ((float)pvSizeRecord->recMin.iZ > pVertex->fltZ)
        {
            pvSizeRecord->recMin.iZ = (int)pVertex->fltZ;
        }

        pVertex++;
    }

    pvSizeRecord->recMin.iX = abs(pvSizeRecord->recMin.iX);
    pvSizeRecord->recMin.iY = abs(pvSizeRecord->recMin.iY);
    pvSizeRecord->recMin.iZ = abs(pvSizeRecord->recMin.iZ);

    pvSizeRecord->recMax.iX = (iSystemSphereObjectScale * pvSizeRecord->recMax.iX) >> 8;
    pvSizeRecord->recMax.iZ = (iSystemSphereObjectScale * pvSizeRecord->recMax.iZ) >> 8;
    pvSizeRecord->recMin.iX = (iSystemSphereObjectScale * pvSizeRecord->recMin.iX) >> 8;
    pvSizeRecord->recMin.iZ = (iSystemSphereObjectScale * pvSizeRecord->recMin.iZ) >> 8;

    pvSizeRecord->recRadius.iX = pvSizeRecord->recMin.iX + pvSizeRecord->recMax.iX;
    pvSizeRecord->recRadius.iY = pvSizeRecord->recMin.iY + pvSizeRecord->recMax.iY;
    pvSizeRecord->recRadius.iZ = pvSizeRecord->recMin.iZ + pvSizeRecord->recMax.iZ;

    pvSizeRecord->recCenter.iX = 0;
    pvSizeRecord->recCenter.iY = 0;
    pvSizeRecord->recCenter.iZ = 0;

    Log("GENERAL.LOG", "ScanObjectSize( %p ) Final size (%d,%d,%d)", pvFrame,
        pvSizeRecord->recRadius.iX, pvSizeRecord->recRadius.iY, pvSizeRecord->recRadius.iZ);

    return pvSizeRecord;
}

// Address: 0x000360EE
SphereRecord *BuildSphereObject(ObjectSizeRecord *pvSizeRecord, int iScale)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSphere;
    int iRadius;
    int iOffset;
    int iCentre;
    int iSpan;
    int iStep;
    int iNumberOfSpheres;
    int iSphere;
    int iUnused;

    if (iScale <= 0)
    {
        iScale = SPHERE_OBJECT_SCALE_DEFAULT;
    }

    iUnused = 0;

    if (pvSizeRecord->recRadius.iX > pvSizeRecord->recRadius.iZ && pvSizeRecord->recRadius.iX > pvSizeRecord->recRadius.iY)
    {
        Log("GENERAL.LOG", "BuildSphereObject( %p ) Building x-oriented sphere object", pvSizeRecord);
        pvSizeRecord->bSphereAxis = SPHERE_AXIS_X;
        if (pvSizeRecord->recRadius.iZ <= pvSizeRecord->recRadius.iY)
        {
            iRadius = pvSizeRecord->recRadius.iY / 2;
        }
        else
        {
            iRadius = pvSizeRecord->recRadius.iZ / 2;
        }
        if (iRadius < 4)
        {
            iRadius = 4;
        }
        if (2 * iRadius > recSystemPostCollideHeights1A36F2.iPostCollideHeight)
        {
            iRadius -= recSystemPostCollideHeights1A36F2.iPostCollideHeight / 2;
            if (iRadius < 4)
            {
                iRadius = 4;
            }
            iOffset = iRadius - pvSizeRecord->recMin.iY;
        }
        else
        {
            iOffset = -recSystemPostCollideHeights1A36F2.iPostCollideHeight;
        }
        iSpan = pvSizeRecord->recRadius.iX;
        iStep = (3 * iRadius) >> 1;
        if (iStep != 0)
        {
            iNumberOfSpheres = iSpan / iStep;
        }
        else
        {
            iNumberOfSpheres = iSpan;
        }
        if (iNumberOfSpheres < 1)
        {
            iNumberOfSpheres = 1;
        }
        iCentre = iRadius - pvSizeRecord->recMin.iX;
        pvSphere = (SphereRecord *)BuildObjectCopyBlock(iNumberOfSpheres + 1);
        iRadius = (iScale * iRadius) >> 8;
        for (iSphere = 0; iSphere < iNumberOfSpheres; iSphere++)
        {
            pvSphere->rgSphere[iSphere].recCentre.fltX = (float)iCentre;
            pvSphere->rgSphere[iSphere].recCentre.fltY = (float)iOffset;
            pvSphere->rgSphere[iSphere].recCentre.fltZ = 0.0f;
            pvSphere->rgSphere[iSphere].fSize = (float)iRadius;
            iUnused += iStep;
        }
        pvSphere->rgSphere[iSphere] = pvSphere->rgSphere[0];
        pvSphere->iNumberOfSpheres = (int16_t)iNumberOfSpheres;
    }
    else if (pvSizeRecord->recRadius.iZ > pvSizeRecord->recRadius.iX && pvSizeRecord->recRadius.iZ > pvSizeRecord->recRadius.iY)
    {
        Log("GENERAL.LOG", "BuildSphereObject( %p ) Building z-oriented sphere object", pvSizeRecord);
        pvSizeRecord->bSphereAxis = SPHERE_AXIS_Z;
        if (pvSizeRecord->recRadius.iX <= pvSizeRecord->recRadius.iY)
        {
            iRadius = pvSizeRecord->recRadius.iY / 2;
        }
        else
        {
            iRadius = pvSizeRecord->recRadius.iX / 2;
        }
        if (iRadius < 4)
        {
            iRadius = 4;
        }
        if (2 * iRadius > recSystemPostCollideHeights1A36F2.iPostCollideHeight)
        {
            iRadius -= recSystemPostCollideHeights1A36F2.iPostCollideHeight / 2;
            if (iRadius < 4)
            {
                iRadius = 4;
            }
            iOffset = iRadius - pvSizeRecord->recMin.iY;
        }
        else
        {
            iOffset = -recSystemPostCollideHeights1A36F2.iPostCollideHeight;
        }
        iSpan = pvSizeRecord->recRadius.iZ;
        iStep = (3 * iRadius) >> 1;
        if (iStep != 0)
        {
            iNumberOfSpheres = iSpan / iStep;
        }
        else
        {
            iNumberOfSpheres = iSpan;
        }
        if (iNumberOfSpheres < 1)
        {
            iNumberOfSpheres = 1;
        }
        iCentre = iRadius - pvSizeRecord->recMin.iZ;
        pvSphere = (SphereRecord *)BuildObjectCopyBlock(iNumberOfSpheres + 1);
        iRadius = (iScale * iRadius) >> 8;
        for (iSphere = 0; iSphere < iNumberOfSpheres; iSphere++)
        {
            pvSphere->rgSphere[iSphere].recCentre.fltX = 0.0f;
            pvSphere->rgSphere[iSphere].recCentre.fltY = (float)iOffset;
            pvSphere->rgSphere[iSphere].recCentre.fltZ = (float)iCentre;
            pvSphere->rgSphere[iSphere].fSize = (float)iRadius;
            iCentre += iStep;
        }
        pvSphere->rgSphere[iSphere] = pvSphere->rgSphere[0];
        pvSphere->iNumberOfSpheres = (int16_t)iNumberOfSpheres;
    }
    else
    {
        Log("GENERAL.LOG", "BuildSphereObject( %p ) Building y-oriented sphere object", pvSizeRecord);
        pvSizeRecord->bSphereAxis = SPHERE_AXIS_Y;
        if (pvSizeRecord->recRadius.iX <= pvSizeRecord->recRadius.iZ)
        {
            iRadius = pvSizeRecord->recRadius.iZ / 2;
        }
        else
        {
            iRadius = pvSizeRecord->recRadius.iX / 2;
        }
        if (iRadius < 4)
        {
            iRadius = 4;
        }
        iSpan = pvSizeRecord->recRadius.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight;
        if (iSpan < 0)
        {
            iSpan = recSystemPostCollideHeights1A36F2.iPostCollideHeight;
        }
        iStep = 3 * (iRadius >> 1);
        iNumberOfSpheres = iSpan / iStep;
        if (iNumberOfSpheres < 2)
        {
            iNumberOfSpheres = 2;
        }
        iCentre = iRadius - pvSizeRecord->recMin.iY;
        pvSphere = (SphereRecord *)BuildObjectCopyBlock(iNumberOfSpheres + 1);
        iRadius = (iScale * iRadius) >> 8;
        for (iSphere = 0; iNumberOfSpheres - 1 > iSphere; iSphere++)
        {
            pvSphere->rgSphere[iSphere].recCentre.fltX = 0.0f;
            pvSphere->rgSphere[iSphere].recCentre.fltY = (float)iCentre;
            pvSphere->rgSphere[iSphere].recCentre.fltZ = 0.0f;
            pvSphere->rgSphere[iSphere].fSize = (float)iRadius;
            iCentre += iStep;
        }
        pvSphere->rgSphere[iSphere].recCentre.fltX = 0.0f;
        pvSphere->rgSphere[iSphere].recCentre.fltY = (float)(pvSizeRecord->recMax.iY
            - recSystemPostCollideHeights1A36F2.iPostCollideHeight - iRadius);
        pvSphere->rgSphere[iSphere].recCentre.fltZ = 0.0f;
        pvSphere->rgSphere[iSphere].fSize = (float)iRadius;
        pvSphere->iNumberOfSpheres = (int16_t)iNumberOfSpheres;
        iSphere++;
        pvSphere->rgSphere[iSphere].recCentre.fltX = 0.0f;
        pvSphere->rgSphere[iSphere].recCentre.fltY = (float)(pvSizeRecord->recMax.iY - iRadius - iSystemStandingHeight - 2);
        pvSphere->rgSphere[iSphere].recCentre.fltZ = 0.0f;
        pvSphere->rgSphere[iSphere].fSize = (float)iRadius;
    }

    Log("GENERAL.LOG", "BuildSphereObject( %p ) Total spheres %d, span %d, dis %d, radius %d", pvSizeRecord,
        pvSphere->iNumberOfSpheres, iSpan, iStep, iRadius);

    return pvSphere;
}

// Address: 0x000368C7
SphereRecord *GetCollideSphereOfObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSphereRecord;

    if (pvObject == NULL)
    {
        return NULL;
    }

    pvSphereRecord = pvObject->pvSphere;

    if (pvObject->pvAiAnimation != NULL
        && pvObject->pvCombat != NULL
#if defined(PORTED)
        && pvObject->pvAiAnimation->iCurrentAnimation > AI_ANIMATION_GROUP_NONE
        && pvObject->pvAiAnimation->iCurrentAnimation < iAnimationCombatStyleCount
#endif
        && rgiAnimationGroupCombatStyle1A3366[pvObject->pvAiAnimation->iCurrentAnimation] == AI_ANIMATION_COMBAT_STYLE_DEFEND
        && pvObject->pvCombat->pvDefendSphere != NULL)
    {
        pvSphereRecord = pvObject->pvCombat->pvDefendSphere;
    }

    if (pvSphereRecord == NULL)
    {
        return NULL;
    }

    pvSphereRecord->recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
    pvSphereRecord->recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
    pvSphereRecord->recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
    pvSphereRecord->recAngle.iX = (2048 - pvObject->recAngle.iX) & 0x7FF;
    pvSphereRecord->recAngle.iY = (2048 - pvObject->recAngle.iY) & 0x7FF;
    pvSphereRecord->recAngle.iZ = (2048 - pvObject->recAngle.iZ) & 0x7FF;

    return pvSphereRecord;
}

// Address: 0x000B7C5E
CollisionList *CollisionListQuery(CollisionBlockRecord *pvBlock, SphereRecord *pvSphereRecord, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    CollisionList *pvList;
    CollisionListEntry *pvEntry;
    float *pfPosition;
    float *pfNormal;
    int iEntry;

    pvList = CollisionSphereQuery(pvBlock, pvSphereRecord, iFlags);
    if (pvList != (CollisionList *)-1 && pvList != NULL)
    {
        for (iEntry = 0; iEntry < pvList->iHitCount; iEntry++)
        {
            pvEntry = &pvList->rgEntry[iEntry];
            pfPosition = (float *)&pvEntry->recPosition.iX;
            pfNormal = (float *)&pvEntry->recNormal.iX;

#if defined(PORTED)
            pvEntry->recPosition.iX = (int)nearbyintf(pfPosition[0]);
            pvEntry->recPosition.iY = (int)nearbyintf(pfPosition[1]);
            pvEntry->recPosition.iZ = (int)nearbyintf(pfPosition[2]);
#else
            pvEntry->recPosition.iX = (int)pfPosition[0];
            pvEntry->recPosition.iY = (int)pfPosition[1];
            pvEntry->recPosition.iZ = (int)pfPosition[2];
#endif

            pfNormal[0] = pfNormal[0] * fltCollisionNormalScale1943BC;
            pfNormal[1] = pfNormal[1] * fltCollisionNormalScale1943BC;
            pfNormal[2] = pfNormal[2] * fltCollisionNormalScale1943BC;

#if defined(PORTED)
            pvEntry->recNormal.iX = (int)nearbyintf(pfNormal[0]);
            pvEntry->recNormal.iY = (int)nearbyintf(pfNormal[1]);
            pvEntry->recNormal.iZ = (int)nearbyintf(pfNormal[2]);
#else
            pvEntry->recNormal.iX = (int)pfNormal[0];
            pvEntry->recNormal.iY = (int)pfNormal[1];
            pvEntry->recNormal.iZ = (int)pfNormal[2];
#endif
        }
    }

    return pvList;
}

// Address: 0x000B7D60
CollisionList *CollisionListSegmentQuery(CollisionBlockRecord *pvBlock, int *piPositionStart, int *piPositionEnd, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recPositionStart;
    FloatPoint recPositionEnd;
    CollisionList *pvList;
    CollisionListEntry *pvEntry;
    float *pfPosition;
    float *pfNormal;
    int iEntry;

    recPositionStart.fltX = (float)piPositionStart[0];
    recPositionStart.fltY = (float)piPositionStart[1];
    recPositionStart.fltZ = (float)piPositionStart[2];
    recPositionEnd.fltX = (float)piPositionEnd[0];
    recPositionEnd.fltY = (float)piPositionEnd[1];
    recPositionEnd.fltZ = (float)piPositionEnd[2];

    pvList = NULL;
    pvList = CollisionRayQuery(pvBlock, (float *)&recPositionStart, (float *)&recPositionEnd, iFlags);
    if (pvList != (CollisionList *)-1 && pvList != NULL)
    {
        for (iEntry = 0; iEntry < pvList->iHitCount; iEntry++)
        {
            pvEntry = &pvList->rgEntry[iEntry];
            pfPosition = (float *)&pvEntry->recPosition.iX;
            pfNormal = (float *)&pvEntry->recNormal.iX;

#if defined(PORTED)
            pvEntry->recPosition.iX = (int)nearbyintf(pfPosition[0]);
            pvEntry->recPosition.iY = (int)nearbyintf(pfPosition[1]);
            pvEntry->recPosition.iZ = (int)nearbyintf(pfPosition[2]);
#else
            pvEntry->recPosition.iX = (int)pfPosition[0];
            pvEntry->recPosition.iY = (int)pfPosition[1];
            pvEntry->recPosition.iZ = (int)pfPosition[2];
#endif

            pfNormal[0] = pfNormal[0] * fltCollisionNormalScale1943C0;
            pfNormal[1] = pfNormal[1] * fltCollisionNormalScale1943C0;
            pfNormal[2] = pfNormal[2] * fltCollisionNormalScale1943C0;

#if defined(PORTED)
            pvEntry->recNormal.iX = (int)nearbyintf(pfNormal[0]);
            pvEntry->recNormal.iY = (int)nearbyintf(pfNormal[1]);
            pvEntry->recNormal.iZ = (int)nearbyintf(pfNormal[2]);
#else
            pvEntry->recNormal.iX = (int)pfNormal[0];
            pvEntry->recNormal.iY = (int)pfNormal[1];
            pvEntry->recNormal.iZ = (int)pfNormal[2];
#endif
        }
    }

    return pvList;
}

// Address: 0x000DA700
CollisionList *CollisionSphereQuery(CollisionBlockRecord *pvBlock, SphereRecord *pvSphereRecord, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    CollisionTestSphere rgTestSphere[COLLISION_SPHERE_MAX];
    CollisionGeometryRecord *pvGeometry;
    CollisionGroupRecord *pvGroup;
    CollisionPolyRecord *piPoly;
    SphereEntry *pvSphereEntry;
    CollisionTestSphere *pvTestSphere;
    const float *pfCollisionMatrix;
    float fRadiusSquared;
    FloatPoint recDelta;
    FloatPoint recTransform;
    FloatPoint recCentre;
    FloatPoint recDistance;
    FloatPoint recGroupDelta;
    float fGroupDeltaSquared;
    float fGroupScale;
    FloatPoint recScaled;
    int iSphereMask;
    int iSphereIndex;
    int iGroupIndex;
    int iPolyIndex;
    int iNumberOfNormals;

    if (pvSphereRecord->iNumberOfSpheres == 0)
    {
        return (CollisionList *)-1;
    }
    if (pvSphereRecord->iNumberOfSpheres > COLLISION_SPHERE_MAX)
    {
        dw3dfxRenderCounter2C21F4++;
        return (CollisionList *)-1;
    }

    recCollisionList2BF4E4.iHitCount = 0;
    pvGeometry = pvBlock->pvGeometry;
    pfCollisionMatrix = (const float *)pvCollisionMatrix2BF9C8;
    fRadiusSquared = pvGeometry->fRadius * pvGeometry->fRadius;

    recDelta.fltX = pvBlock->recPosition.fltX - pvSphereRecord->recPosition.fltX;
    recDelta.fltY = pvBlock->recPosition.fltY - pvSphereRecord->recPosition.fltY;
    recDelta.fltZ = pvBlock->recPosition.fltZ - pvSphereRecord->recPosition.fltZ;

    recTransform.fltX = recDelta.fltX * pfCollisionMatrix[0] + recDelta.fltY * pfCollisionMatrix[3] + recDelta.fltZ * pfCollisionMatrix[6];
    recTransform.fltY = recDelta.fltX * pfCollisionMatrix[1] + recDelta.fltY * pfCollisionMatrix[4] + recDelta.fltZ * pfCollisionMatrix[7];
    recTransform.fltZ = recDelta.fltX * pfCollisionMatrix[2] + recDelta.fltY * pfCollisionMatrix[5] + recDelta.fltZ * pfCollisionMatrix[8];

    iSphereMask = 0;
    for (iSphereIndex = 0, pvSphereEntry = &pvSphereRecord->rgSphere[0], pvTestSphere = &rgTestSphere[0];
         iSphereIndex < pvSphereRecord->iNumberOfSpheres;
         pvSphereEntry++, pvTestSphere++, ++iSphereIndex)
    {
        pvTestSphere->fRadiusSquared = pvSphereEntry->fSize * pvSphereEntry->fSize;
        recDistance.fltX = pvSphereEntry->recCentre.fltX - recTransform.fltX;
        recDistance.fltY = pvSphereEntry->recCentre.fltY - recTransform.fltY;
        recDistance.fltZ = pvSphereEntry->recCentre.fltZ - recTransform.fltZ;
        if (fRadiusSquared + pvTestSphere->fRadiusSquared
            >= recDistance.fltY * recDistance.fltY + recDistance.fltX * recDistance.fltX + recDistance.fltZ * recDistance.fltZ)
        {
            pvTestSphere->recPosition.fltX = pvSphereEntry->recCentre.fltX;
            pvTestSphere->recPosition.fltY = pvSphereEntry->recCentre.fltY;
            pvTestSphere->recPosition.fltZ = pvSphereEntry->recCentre.fltZ;
            recCentre.fltX = pvTestSphere->recPosition.fltX;
            recCentre.fltY = pvTestSphere->recPosition.fltY;
            recCentre.fltZ = pvTestSphere->recPosition.fltZ;

            pvTestSphere->recPosition.fltX = recCentre.fltY * pfCollisionMatrix[1] + recCentre.fltX * pfCollisionMatrix[0] + recCentre.fltZ * pfCollisionMatrix[2];
            pvTestSphere->recPosition.fltY = recCentre.fltX * pfCollisionMatrix[3] + recCentre.fltY * pfCollisionMatrix[4] + recCentre.fltZ * pfCollisionMatrix[5];
            pvTestSphere->recPosition.fltZ = recCentre.fltX * pfCollisionMatrix[6] + recCentre.fltY * pfCollisionMatrix[7] + recCentre.fltZ * pfCollisionMatrix[8];

            pvTestSphere->recPosition.fltX = pvSphereRecord->recPosition.fltX + pvTestSphere->recPosition.fltX - pvBlock->recPosition.fltX;
            pvTestSphere->recPosition.fltY = pvSphereRecord->recPosition.fltY + pvTestSphere->recPosition.fltY - pvBlock->recPosition.fltY;
            pvTestSphere->recPosition.fltZ = pvSphereRecord->recPosition.fltZ + pvTestSphere->recPosition.fltZ - pvBlock->recPosition.fltZ;

            recCentre.fltX = pvTestSphere->recPosition.fltX;
            recCentre.fltY = pvTestSphere->recPosition.fltY;
            recCentre.fltZ = pvTestSphere->recPosition.fltZ;

            pvTestSphere->recPosition.fltX = recCentre.fltX * pvBlock->rgfltTransform[0][0] + recCentre.fltY * pvBlock->rgfltTransform[1][0] + recCentre.fltZ * pvBlock->rgfltTransform[2][0];
            pvTestSphere->recPosition.fltY = recCentre.fltX * pvBlock->rgfltTransform[0][1] + recCentre.fltY * pvBlock->rgfltTransform[1][1] + recCentre.fltZ * pvBlock->rgfltTransform[2][1];
            pvTestSphere->recPosition.fltZ = recCentre.fltX * pvBlock->rgfltTransform[0][2] + recCentre.fltY * pvBlock->rgfltTransform[1][2] + recCentre.fltZ * pvBlock->rgfltTransform[2][2];

            iSphereMask |= 1 << iSphereIndex;
        }
    }

    if (iSphereMask == 0)
    {
        return (CollisionList *)-1;
    }
    if (iFlags == 2)
    {
        return NULL;
    }
    if (pvGeometry->iNumberOfGroups == 0)
    {
        return (CollisionList *)-1;
    }

    iNumberOfNormals = pvGeometry->iNumberOfNormals;
    if (iNumberOfNormals > COLLISION_NORMAL_MAX)
    {
        dw3dfxRenderCounter2C21F4++;
        return (CollisionList *)-1;
    }
    memset(rgdwCollisionNormalMask242D80, 0, sizeof(int) * ((iNumberOfNormals >> 5) + 1));


    for (iSphereIndex = 0, pvTestSphere = &rgTestSphere[0];
         iSphereIndex < pvSphereRecord->iNumberOfSpheres;
         pvTestSphere++, ++iSphereIndex)
    {
        if ((iSphereMask & (1 << iSphereIndex)) == 0)
        {
            continue;
        }

        for (iGroupIndex = 0, pvGroup = pvGeometry->pvGroup;
             iGroupIndex < pvGeometry->iNumberOfGroups;
             pvGroup = (CollisionGroupRecord *)((char *)pvGroup + COLLISION_GROUP_HEADER_SIZE
                 + sizeof(CollisionPolyRecord) * pvGroup->iNumberOfPolys), ++iGroupIndex)
        {
            recGroupDelta.fltX = pvTestSphere->recPosition.fltX - pvGroup->recCentre.fltX;
            recGroupDelta.fltY = pvTestSphere->recPosition.fltY - pvGroup->recCentre.fltY;
            recGroupDelta.fltZ = pvTestSphere->recPosition.fltZ - pvGroup->recCentre.fltZ;
            fGroupDeltaSquared = recGroupDelta.fltY * recGroupDelta.fltY + recGroupDelta.fltX * recGroupDelta.fltX + recGroupDelta.fltZ * recGroupDelta.fltZ;
            fGroupScale = pvGroup->fRadius / sqrtf(fGroupDeltaSquared);
            recScaled.fltY = recGroupDelta.fltY * fGroupScale * pvGroup->recExtent.fltY;
            recScaled.fltX = recGroupDelta.fltX * fGroupScale * pvGroup->recExtent.fltX;
            recScaled.fltZ = fGroupScale * recGroupDelta.fltZ * pvGroup->recExtent.fltZ;
            if (recScaled.fltY * recScaled.fltY + recScaled.fltX * recScaled.fltX + recScaled.fltZ * recScaled.fltZ
                + pvTestSphere->fRadiusSquared >= fGroupDeltaSquared)
            {
                if (iFlags == 1)
                {
                    return NULL;
                }

                dw3dfxRenderCounter2BF8F8++;
                dw3dfxRenderCounter2BF8F4 += pvGroup->iNumberOfPolys;
                for (iPolyIndex = 0, piPoly = &pvGroup->rgPoly[0];
                     iPolyIndex < pvGroup->iNumberOfPolys;
                     piPoly = (CollisionPolyRecord *)((char *)piPoly + sizeof(CollisionPolyRecord)), ++iPolyIndex)
                {
                    CollisionSpherePolygonTest(pvBlock, piPoly, pvTestSphere);
                    if (recCollisionList2BF4E4.iHitCount == COLLISION_HIT_MAX)
                    {
                        dw3dfxRenderCounter2C21F4++;
                        break;
                    }
                }

                if (iPolyIndex != pvGroup->iNumberOfPolys)
                {
                    break;
                }
            }
        }
    }

    if (recCollisionList2BF4E4.iHitCount == 0)
    {
        return (CollisionList *)-1;
    }

    return &recCollisionList2BF4E4;
}

// Address: 0x000DAD5C
int CollisionSpherePolygonTest(CollisionBlockRecord *pvBlock, CollisionPolyRecord *piPoly, CollisionTestSphere *pvTestSphere)
{
    LOG_INCOMPLETE_FUNCTION()

    CollisionVertexLists *pvVertexLists;
    ResourceFrameRecord *pvEntry;
    const CollisionVertex *pvVertex;
    const CollisionVertex *pvNextVertex;
    const CollisionVertex *pvNormal;
    CollisionListEntry *pvListEntry;
    float *pfHit;
    float *pfNormal;
    float fPlaneDistance;
    float fCurrentDistanceSquared;
    FloatPoint recCurrent;
    FloatPoint recNext;
    FloatPoint recSegment;
    float fSegmentDot;
    float fSegmentLengthSquared;
    FloatPoint recEdgeStart;
    FloatPoint recEdgeEnd;
    FloatPoint recHit;
    FloatPoint recNormal;
    int iMaskDword;
    int iMaskBit;
    int iInsideTest;
    int iVertexCount;

    iMaskDword = piPoly->iNormalIndex >> 5;
    iMaskBit = 1 << (piPoly->iNormalIndex & 0x1F);
    if ((rgdwCollisionNormalMask242D80[iMaskDword] & iMaskBit) != 0)
    {
        return 0;
    }

    pvVertexLists = pvBlock->pvGeometry->pvVertexLists;
    pvEntry = &piPoly->pvVertexBlock->rgVertex[0];
    pvVertex = &pvVertexLists->pvPosition[pvEntry->dwVertexIndex];
    pvNormal = &pvVertexLists->pvNormal[piPoly->iNormalIndex];

    fPlaneDistance = (pvVertex->recPosition.fltY - pvTestSphere->recPosition.fltY) * pvNormal->recPosition.fltY
        + (pvVertex->recPosition.fltX - pvTestSphere->recPosition.fltX) * pvNormal->recPosition.fltX
        + (pvVertex->recPosition.fltZ - pvTestSphere->recPosition.fltZ) * pvNormal->recPosition.fltZ;
    if (iCollisionTransformSwitch1A7CC8)
    {
        if (fPlaneDistance > dblCollisionSpherePolygonDistanceLimit198C5C)
        {
            return 0;
        }
    }
    if (fPlaneDistance * fPlaneDistance > pvTestSphere->fRadiusSquared)
    {
        return 0;
    }

    dw3dfxRenderCounter2BF8FC += piPoly->pvVertexBlock->bNumberOfVertices;

    pvListEntry = &recCollisionList2BF4E4.rgEntry[recCollisionList2BF4E4.iHitCount];
    pfHit = (float *)&pvListEntry->recPosition.iX;
    pfNormal = (float *)&pvListEntry->recNormal.iX;
    pfHit[0] = pvNormal->recPosition.fltX * fPlaneDistance + pvTestSphere->recPosition.fltX;
    pfHit[1] = pvNormal->recPosition.fltY * fPlaneDistance + pvTestSphere->recPosition.fltY;
    pfHit[2] = pvNormal->recPosition.fltZ * fPlaneDistance + pvTestSphere->recPosition.fltZ;

    iInsideTest = 0;
    iVertexCount = piPoly->pvVertexBlock->bNumberOfVertices;
    for (dw3dfxRenderCounter2BF8F0++; iVertexCount != 0; iVertexCount--)
    {
        if (iVertexCount == 1)
        {
            pvEntry = &piPoly->pvVertexBlock->rgVertex[0];
        }
        else
        {
            pvEntry = pvEntry + 1;
        }
        pvNextVertex = &pvVertexLists->pvPosition[pvEntry->dwVertexIndex];

        recNext.fltX = pvNextVertex->recPosition.fltX - pvTestSphere->recPosition.fltX;
        recNext.fltY = pvNextVertex->recPosition.fltY - pvTestSphere->recPosition.fltY;
        recNext.fltZ = pvNextVertex->recPosition.fltZ - pvTestSphere->recPosition.fltZ;
        if (recNext.fltY * recNext.fltY + recNext.fltX * recNext.fltX + recNext.fltZ * recNext.fltZ <= pvTestSphere->fRadiusSquared)
        {
            break;
        }

        recCurrent.fltX = pvVertex->recPosition.fltX - pvTestSphere->recPosition.fltX;
        recCurrent.fltY = pvVertex->recPosition.fltY - pvTestSphere->recPosition.fltY;
        recCurrent.fltZ = pvVertex->recPosition.fltZ - pvTestSphere->recPosition.fltZ;
        fCurrentDistanceSquared = recCurrent.fltY * recCurrent.fltY + recCurrent.fltX * recCurrent.fltX + recCurrent.fltZ * recCurrent.fltZ;
        if (fCurrentDistanceSquared <= pvTestSphere->fRadiusSquared)
        {
            break;
        }

        recSegment.fltX = recCurrent.fltX - recNext.fltX;
        recSegment.fltY = recCurrent.fltY - recNext.fltY;
        recSegment.fltZ = recCurrent.fltZ - recNext.fltZ;
        fSegmentDot = recCurrent.fltX * recSegment.fltX + recCurrent.fltY * recSegment.fltY + recCurrent.fltZ * recSegment.fltZ;
        fSegmentLengthSquared = recSegment.fltX * recSegment.fltX + recSegment.fltY * recSegment.fltY + recSegment.fltZ * recSegment.fltZ;
        if (fSegmentDot >= 0.0 && fSegmentDot <= (double)fSegmentLengthSquared)
        {
            if (fSegmentLengthSquared * pvTestSphere->fRadiusSquared
                >= fCurrentDistanceSquared * fSegmentLengthSquared - fSegmentDot * fSegmentDot)
            {
                break;
            }
        }

        recEdgeStart.fltX = pvVertex->recPosition.fltX - pfHit[0];
        recEdgeStart.fltY = pvVertex->recPosition.fltY - pfHit[1];
        recEdgeStart.fltZ = pvVertex->recPosition.fltZ - pfHit[2];
        recEdgeEnd.fltX = pvNextVertex->recPosition.fltX - pfHit[0];
        recEdgeEnd.fltY = pvNextVertex->recPosition.fltY - pfHit[1];
        recEdgeEnd.fltZ = pvNextVertex->recPosition.fltZ - pfHit[2];
        if ((recEdgeStart.fltZ * recEdgeEnd.fltX - recEdgeEnd.fltZ * recEdgeStart.fltX) * pvNormal->recPosition.fltY
            + (recEdgeStart.fltY * recEdgeEnd.fltZ - recEdgeEnd.fltY * recEdgeStart.fltZ) * pvNormal->recPosition.fltX
            + (recEdgeStart.fltX * recEdgeEnd.fltY - recEdgeEnd.fltX * recEdgeStart.fltY) * pvNormal->recPosition.fltZ < 0.0)
        {
            iInsideTest = 1;
        }

        pvVertex = pvNextVertex;
    }

    if (iVertexCount == 0 && iInsideTest != 0)
    {
        return 0;
    }

    recHit.fltX = pfHit[0];
    recHit.fltY = pfHit[1];
    recHit.fltZ = pfHit[2];
    pfHit[0] = recHit.fltX * pvBlock->rgfltTransform[0][0] + recHit.fltY * pvBlock->rgfltTransform[0][1] + recHit.fltZ * pvBlock->rgfltTransform[0][2];
    pfHit[1] = recHit.fltX * pvBlock->rgfltTransform[1][0] + recHit.fltY * pvBlock->rgfltTransform[1][1] + recHit.fltZ * pvBlock->rgfltTransform[1][2];
    pfHit[2] = recHit.fltX * pvBlock->rgfltTransform[2][0] + recHit.fltY * pvBlock->rgfltTransform[2][1] + recHit.fltZ * pvBlock->rgfltTransform[2][2];
    pfHit[0] = pvBlock->recPosition.fltX + pfHit[0];
    pfHit[1] = pvBlock->recPosition.fltY + pfHit[1];
    pfHit[2] = pvBlock->recPosition.fltZ + pfHit[2];

    pvListEntry->ptrVertexBlock = (intptr_t)piPoly->pvVertexBlock;

    pfNormal[0] = pvNormal->recPosition.fltX;
    pfNormal[1] = pvNormal->recPosition.fltY;
    pfNormal[2] = pvNormal->recPosition.fltZ;
    recNormal.fltX = pfNormal[0];
    recNormal.fltY = pfNormal[1];
    recNormal.fltZ = pfNormal[2];
    pfNormal[0] = recNormal.fltX * pvBlock->rgfltTransform[0][0] + recNormal.fltY * pvBlock->rgfltTransform[0][1] + recNormal.fltZ * pvBlock->rgfltTransform[0][2];
    pfNormal[1] = recNormal.fltX * pvBlock->rgfltTransform[1][0] + recNormal.fltY * pvBlock->rgfltTransform[1][1] + recNormal.fltZ * pvBlock->rgfltTransform[1][2];
    pfNormal[2] = recNormal.fltX * pvBlock->rgfltTransform[2][0] + recNormal.fltY * pvBlock->rgfltTransform[2][1] + recNormal.fltZ * pvBlock->rgfltTransform[2][2];

    pvListEntry->dwDistance = -1;

    rgdwCollisionNormalMask242D80[iMaskDword] |= iMaskBit;
    recCollisionList2BF4E4.iHitCount++;

    return 1;
}

// Address: 0x000D9E34
CollisionList *CollisionRayQuery(CollisionBlockRecord *pvBlock, float *pfPositionStart, float *pfPositionEnd, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recPositionStart;
    FloatPoint recPositionEnd;
    CollisionGeometryRecord *pvGeometry;
    CollisionGroupRecord *pvGroup;
    CollisionPolyRecord *piPoly;
    float fRadiusSquared;
    float fEndSquared;
    float fStartSquared;
    FloatPoint recSegment;
    float fSegmentSquared;
    float fSegmentDot;
    FloatPoint recInvExtent;
    FloatPoint recScaledStart;
    float fScaledStartSquared;
    FloatPoint recScaledEnd;
    int iGroupIndex;
    int iPolyIndex;
    int bGroupHit;

    recCollisionList2BF4E4.iHitCount = 0;
    pvGeometry = pvBlock->pvGeometry;
    fRadiusSquared = pvGeometry->fRadius * pvGeometry->fRadius;

    fStartSquared = pfPositionEnd[0] - pvBlock->recPosition.fltX;
    recScaledEnd.fltX = pfPositionEnd[1] - pvBlock->recPosition.fltY;
    recScaledEnd.fltY = pfPositionEnd[2] - pvBlock->recPosition.fltZ;
    recPositionEnd.fltX = fStartSquared * pvBlock->rgfltTransform[0][0] + recScaledEnd.fltX * pvBlock->rgfltTransform[1][0]
        + recScaledEnd.fltY * pvBlock->rgfltTransform[2][0];
    recPositionEnd.fltY = fStartSquared * pvBlock->rgfltTransform[0][1] + recScaledEnd.fltX * pvBlock->rgfltTransform[1][1]
        + recScaledEnd.fltY * pvBlock->rgfltTransform[2][1];
    recPositionEnd.fltZ = fStartSquared * pvBlock->rgfltTransform[0][2] + recScaledEnd.fltX * pvBlock->rgfltTransform[1][2]
        + recScaledEnd.fltY * pvBlock->rgfltTransform[2][2];

    recScaledStart.fltX = pfPositionStart[0] - pvBlock->recPosition.fltX;
    recScaledStart.fltY = pfPositionStart[1] - pvBlock->recPosition.fltY;
    recScaledStart.fltZ = pfPositionStart[2] - pvBlock->recPosition.fltZ;
    recPositionStart.fltX = recScaledStart.fltX * pvBlock->rgfltTransform[0][0] + recScaledStart.fltY * pvBlock->rgfltTransform[1][0]
        + recScaledStart.fltZ * pvBlock->rgfltTransform[2][0];
    recPositionStart.fltY = recScaledStart.fltX * pvBlock->rgfltTransform[0][1] + recScaledStart.fltY * pvBlock->rgfltTransform[1][1]
        + recScaledStart.fltZ * pvBlock->rgfltTransform[2][1];
    recPositionStart.fltZ = recScaledStart.fltX * pvBlock->rgfltTransform[0][2] + recScaledStart.fltY * pvBlock->rgfltTransform[1][2]
        + recScaledStart.fltZ * pvBlock->rgfltTransform[2][2];

    fStartSquared = recPositionStart.fltY * recPositionStart.fltY + recPositionStart.fltX * recPositionStart.fltX
        + recPositionStart.fltZ * recPositionStart.fltZ;
    fEndSquared = recPositionEnd.fltY * recPositionEnd.fltY + recPositionEnd.fltX * recPositionEnd.fltX
        + recPositionEnd.fltZ * recPositionEnd.fltZ;

    if (fEndSquared > fRadiusSquared)
    {
        fStartSquared = recPositionStart.fltY * recPositionStart.fltY + recPositionStart.fltX * recPositionStart.fltX
            + recPositionStart.fltZ * recPositionStart.fltZ;
        if (fStartSquared > fRadiusSquared)
        {
            recSegment.fltX = recPositionStart.fltX - recPositionEnd.fltX;
            recSegment.fltY = recPositionStart.fltY - recPositionEnd.fltY;
            recSegment.fltZ = recPositionStart.fltZ - recPositionEnd.fltZ;
            fSegmentSquared = recSegment.fltY * recSegment.fltY + recSegment.fltX * recSegment.fltX + recSegment.fltZ * recSegment.fltZ;
            if (fSegmentSquared < fltCollisionRayMinimumSegmentSquared198C44)
            {
                return (CollisionList *)-1;
            }
            fSegmentDot = recPositionStart.fltY * recSegment.fltY + recPositionStart.fltX * recSegment.fltX
                + recPositionStart.fltZ * recSegment.fltZ;
            if (fSegmentDot < 0.0 || fSegmentDot > (double)fSegmentSquared
                || fSegmentSquared * fRadiusSquared < fStartSquared * fSegmentSquared - fSegmentDot * fSegmentDot)
            {
                return (CollisionList *)-1;
            }
        }
    }

    if (iFlags == 2 || pvGeometry->pvGroup == NULL)
    {
        return NULL;
    }



    for (iGroupIndex = 0, pvGroup = pvGeometry->pvGroup;
         iGroupIndex < pvGeometry->iNumberOfGroups;
         pvGroup = (CollisionGroupRecord *)((char *)pvGroup + COLLISION_GROUP_HEADER_SIZE
             + sizeof(CollisionPolyRecord) * pvGroup->iNumberOfPolys), ++iGroupIndex)
    {

        recInvExtent.fltX = 1.0f / pvGroup->recExtent.fltX;
        recInvExtent.fltZ = 1.0f / pvGroup->recExtent.fltZ;
        recInvExtent.fltY = 1.0f / pvGroup->recExtent.fltY;

        recScaledStart.fltX = (recPositionStart.fltX - pvGroup->recCentre.fltX) * recInvExtent.fltX;
        recScaledStart.fltY = (recPositionStart.fltY - pvGroup->recCentre.fltY) * recInvExtent.fltY;
        recScaledStart.fltZ = (recPositionStart.fltZ - pvGroup->recCentre.fltZ) * recInvExtent.fltZ;
        fScaledStartSquared = recScaledStart.fltY * recScaledStart.fltY + recScaledStart.fltX * recScaledStart.fltX + recScaledStart.fltZ * recScaledStart.fltZ;
        fRadiusSquared = pvGroup->fRadius * pvGroup->fRadius;

        bGroupHit = FALSE;
        if (fScaledStartSquared <= fRadiusSquared)
        {
            bGroupHit = TRUE;
        }
        else
        {
            recScaledEnd.fltX = (recPositionEnd.fltX - pvGroup->recCentre.fltX) * recInvExtent.fltX;
            recScaledEnd.fltY = (recPositionEnd.fltY - pvGroup->recCentre.fltY) * recInvExtent.fltY;
            recScaledEnd.fltZ = (recPositionEnd.fltZ - pvGroup->recCentre.fltZ) * recInvExtent.fltZ;
            if (recScaledEnd.fltY * recScaledEnd.fltY + recScaledEnd.fltX * recScaledEnd.fltX + recScaledEnd.fltZ * recScaledEnd.fltZ <= fRadiusSquared)
            {
                bGroupHit = TRUE;
            }
            else
            {
                recSegment.fltX = recScaledStart.fltX - recScaledEnd.fltX;
                recSegment.fltY = recScaledStart.fltY - recScaledEnd.fltY;
                recSegment.fltZ = recScaledStart.fltZ - recScaledEnd.fltZ;
                fSegmentSquared = recSegment.fltY * recSegment.fltY + recSegment.fltX * recSegment.fltX + recSegment.fltZ * recSegment.fltZ;
                if (fSegmentSquared >= 0.1f)
                {
                    fSegmentDot = recScaledStart.fltY * recSegment.fltY + recScaledStart.fltX * recSegment.fltX + recScaledStart.fltZ * recSegment.fltZ;
                    if (fSegmentDot > 0.0 && fSegmentDot <= (double)fSegmentSquared
                        && fSegmentSquared * fRadiusSquared >= fScaledStartSquared * fSegmentSquared
                            - fSegmentDot * fSegmentDot)
                    {
                        bGroupHit = TRUE;
                    }
                }
            }
        }

        if (bGroupHit == FALSE)
        {
            continue;
        }

        if (iFlags == 1)
        {
            return NULL;
        }

        dw3dfxRenderCounter2BF8F8++;
        dw3dfxRenderCounter2BF8F4 += pvGroup->iNumberOfPolys;
        for (iPolyIndex = 0, piPoly = &pvGroup->rgPoly[0];
             iPolyIndex < pvGroup->iNumberOfPolys;
             piPoly = (CollisionPolyRecord *)((char *)piPoly + sizeof(CollisionPolyRecord)), ++iPolyIndex)
        {
            CollisionRayPolygonTest(pvBlock, piPoly, (float *)&recPositionStart, (float *)&recPositionEnd);
            if (recCollisionList2BF4E4.iHitCount == COLLISION_HIT_MAX)
            {
                dw3dfxRenderCounter2C21F4++;
                break;
            }
        }

        if (iPolyIndex != pvGroup->iNumberOfPolys)
        {
            break;
        }
    }

    if (recCollisionList2BF4E4.iHitCount == 0)
    {
        return (CollisionList *)-1;
    }

    return &recCollisionList2BF4E4;
}

// Address: 0x000DA31C
int CollisionRayPolygonTest(CollisionBlockRecord *pvBlock, CollisionPolyRecord *piPoly, float *pfPositionStart, float *pfPositionEnd)
{
    LOG_INCOMPLETE_FUNCTION()

    CollisionVertexLists *pvVertexLists;
    ResourceFrameRecord *pvEntry;
    const CollisionVertex *pvVertex;
    const CollisionVertex *pvNextVertex;
    const CollisionVertex *pvNormal;
    CollisionListEntry *pvListEntry;
    float *pfHit;
    float *pfNormal;
    float fStartDistance;
    float fEndDistance;
    float fParameter;
    float fDistance;
    FloatPoint recHit;
    FloatPoint recNormal;
    FloatPoint recEdgeStart;
    FloatPoint recEdgeEnd;
    int iVertexCount;

    pvVertexLists = pvBlock->pvGeometry->pvVertexLists;


    pvEntry = &piPoly->pvVertexBlock->rgVertex[0];
    pvVertex = &pvVertexLists->pvPosition[pvEntry->dwVertexIndex];
    pvNormal = &pvVertexLists->pvNormal[piPoly->iNormalIndex];

    fStartDistance = (pvVertex->recPosition.fltY - pfPositionStart[1]) * pvNormal->recPosition.fltY
        + (pvVertex->recPosition.fltX - pfPositionStart[0]) * pvNormal->recPosition.fltX
        + (pvVertex->recPosition.fltZ - pfPositionStart[2]) * pvNormal->recPosition.fltZ;
    if (iCollisionTransformSwitch1A7CC8 && fStartDistance > dblCollisionRayStartDistanceLimit198C4C)
    {
        return 0;
    }

    fEndDistance = (pvVertex->recPosition.fltY - pfPositionEnd[1]) * pvNormal->recPosition.fltY
        + (pvVertex->recPosition.fltX - pfPositionEnd[0]) * pvNormal->recPosition.fltX
        + (pvVertex->recPosition.fltZ - pfPositionEnd[2]) * pvNormal->recPosition.fltZ;
    if (fStartDistance >= 0.0 && fEndDistance >= 0.0)
    {
        return 0;
    }
    if (fStartDistance < 0.0 && fEndDistance < 0.0)
    {
        return 0;
    }

    iVertexCount = piPoly->pvVertexBlock->bNumberOfVertices;
    fParameter = fStartDistance / (fStartDistance - fEndDistance);

    dw3dfxRenderCounter2BF8F0++;
    dw3dfxRenderCounter2BF8FC += piPoly->pvVertexBlock->bNumberOfVertices;

    pvListEntry = &recCollisionList2BF4E4.rgEntry[recCollisionList2BF4E4.iHitCount];
    pfHit = (float *)&pvListEntry->recPosition.iX;
    pfNormal = (float *)&pvListEntry->recNormal.iX;

    fDistance = fParameter * fltCollisionRayHitDistanceScale198C54;
#if defined(PORTED)
    pvListEntry->dwDistance = (int)nearbyintf(fDistance);
#else
    pvListEntry->dwDistance = (int)fDistance;
#endif

    pfHit[0] = (pfPositionEnd[0] - pfPositionStart[0]) * fParameter + pfPositionStart[0];
    pfHit[1] = (pfPositionEnd[1] - pfPositionStart[1]) * fParameter + pfPositionStart[1];
    pfHit[2] = (pfPositionEnd[2] - pfPositionStart[2]) * fParameter + pfPositionStart[2];

    iVertexCount = piPoly->pvVertexBlock->bNumberOfVertices;
    while (--iVertexCount != -1)
    {
        pvVertex = &pvVertexLists->pvPosition[pvEntry->dwVertexIndex];
        if (iVertexCount != 0)
        {
            pvEntry = pvEntry + 1;
        }
        else
        {
            pvEntry = &piPoly->pvVertexBlock->rgVertex[0];
        }
        pvNextVertex = &pvVertexLists->pvPosition[pvEntry->dwVertexIndex];

        recEdgeStart.fltX = pvVertex->recPosition.fltX - pfHit[0];
        recEdgeStart.fltY = pvVertex->recPosition.fltY - pfHit[1];
        recEdgeStart.fltZ = pvVertex->recPosition.fltZ - pfHit[2];
        recEdgeEnd.fltX = pvNextVertex->recPosition.fltX - pfHit[0];
        recEdgeEnd.fltY = pvNextVertex->recPosition.fltY - pfHit[1];
        recEdgeEnd.fltZ = pvNextVertex->recPosition.fltZ - pfHit[2];
        if ((recEdgeStart.fltZ * recEdgeEnd.fltX - recEdgeEnd.fltZ * recEdgeStart.fltX) * pvNormal->recPosition.fltY
            + (recEdgeStart.fltY * recEdgeEnd.fltZ - recEdgeEnd.fltY * recEdgeStart.fltZ) * pvNormal->recPosition.fltX
            + (recEdgeStart.fltX * recEdgeEnd.fltY - recEdgeEnd.fltX * recEdgeStart.fltY) * pvNormal->recPosition.fltZ < 0.0)
        {
            return 0;
        }
    }

    recHit.fltX = pfHit[0];
    recHit.fltY = pfHit[1];
    recHit.fltZ = pfHit[2];
    pfHit[0] = recHit.fltX * pvBlock->rgfltTransform[0][0] + recHit.fltY * pvBlock->rgfltTransform[0][1] + recHit.fltZ * pvBlock->rgfltTransform[0][2];
    pfHit[1] = recHit.fltX * pvBlock->rgfltTransform[1][0] + recHit.fltY * pvBlock->rgfltTransform[1][1] + recHit.fltZ * pvBlock->rgfltTransform[1][2];
    pfHit[2] = recHit.fltX * pvBlock->rgfltTransform[2][0] + recHit.fltY * pvBlock->rgfltTransform[2][1] + recHit.fltZ * pvBlock->rgfltTransform[2][2];
    pfHit[0] = pvBlock->recPosition.fltX + pfHit[0];
    pfHit[1] = pvBlock->recPosition.fltY + pfHit[1];
    pfHit[2] = pvBlock->recPosition.fltZ + pfHit[2];

    pvListEntry->ptrVertexBlock = (intptr_t)piPoly->pvVertexBlock;

    pfNormal[0] = pvNormal->recPosition.fltX;
    pfNormal[1] = pvNormal->recPosition.fltY;
    pfNormal[2] = pvNormal->recPosition.fltZ;
    recNormal.fltX = pfNormal[0];
    recNormal.fltY = pfNormal[1];
    recNormal.fltZ = pfNormal[2];
    pfNormal[0] = recNormal.fltX * pvBlock->rgfltTransform[0][0] + recNormal.fltY * pvBlock->rgfltTransform[0][1] + recNormal.fltZ * pvBlock->rgfltTransform[0][2];
    pfNormal[1] = recNormal.fltX * pvBlock->rgfltTransform[1][0] + recNormal.fltY * pvBlock->rgfltTransform[1][1] + recNormal.fltZ * pvBlock->rgfltTransform[1][2];
    pfNormal[2] = recNormal.fltX * pvBlock->rgfltTransform[2][0] + recNormal.fltY * pvBlock->rgfltTransform[2][1] + recNormal.fltZ * pvBlock->rgfltTransform[2][2];

    recCollisionList2BF4E4.iHitCount++;

    return 1;
}

// Address: 0x00036A12
void ReadSizeRecordOfObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectSizeRecord *pvSourceSizeRecord;
    int iCombatStyle;

    if (pvObject == NULL)
    {
        return;
    }
    if (pvObject->pvCombat == NULL)
    {
        return;
    }
    if (pvObject->pvAiAnimation == NULL)
    {
        return;
    }

#if defined(PORTED)
    if (pvObject->pvAiAnimation->iCurrentAnimation > AI_ANIMATION_GROUP_NONE
        && pvObject->pvAiAnimation->iCurrentAnimation < iAnimationCombatStyleCount)
    {
        iCombatStyle = rgiAnimationGroupCombatStyle1A3366[pvObject->pvAiAnimation->iCurrentAnimation];
    }
    else
    {
        iCombatStyle = AI_ANIMATION_COMBAT_STYLE_NONE;
    }
#else
    iCombatStyle = rgiAnimationGroupCombatStyle1A3366[pvObject->pvAiAnimation->iCurrentAnimation];
#endif

    if (iCombatStyle == AI_ANIMATION_COMBAT_STYLE_DEFEND && pvObject->pvCombat->pvDefendSphere != NULL)
    {
        pvSourceSizeRecord = &pvObject->pvCombat->recDefendSize;
    }
    else if (iCombatStyle == AI_ANIMATION_COMBAT_STYLE_FIGHT && pvObject->pvCombat->pvFightSphere != NULL)
    {
        pvSourceSizeRecord = &pvObject->pvCombat->recFightSize;
    }
    else
    {
        pvSourceSizeRecord = &pvObject->pvCombat->recObjectSize;
    }

    memcpy(&pvObject->recSize, pvSourceSizeRecord, OBJECT_SIZE_RECORD_SIZE);
}
