
#include "redguard.h"
#include "node.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "animate.h"
#include "collide.h"
#include "combat.h"
#include "debug.h"
#include "gentask.h"
#include "object.h"
#include "fileio.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnumain.h"
#include "player.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "vector.h"

#include "WatcomEmulation.h"

extern int StartCharacterFallMeasure(struct ObjectRecord *pvObject);  // Address: 0x00069FB7

// Address: 0x001A4F3F
NodeMapRecord *pNodeMapChain1A4F3F;

// Address: 0x001A4F53
int *piNodeScratchIndex1A4F53;

// Address: 0x001A4F57
char *rgbNodeScratchMark1A4F57;

// Address: 0x001F289C
int iNodeScratchLength1F289C;

// Address: 0x001A4F5F
int iNodeMapSerial1A4F5F;

// Address: 0x001A4F3B
int iNodePathTrace1A4F3B = TRUE;

// Address: 0x001A4F47
int iNodePathNeedsJump1A4F47;

// Address: 0x001A4F4B
int iNodePathNeedsClimb1A4F4B;

// Address: 0x001F2898
int iNodeRouteTraceGate1F2898;

// Address: 0x001F28A4
IntPoint recNodePosition1F28A4;

// Address: 0x00081256
void ClearNodeTags(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvNodeMap == NULL)
    {
        pvObject->iDestinationNodeIndex = -1;
        pvObject->iNodeIndex = -1;
    }

    if (pvObject->iDestinationNodeIndex != -1)
    {
        if (pvObject->iDestinationNodeIndex < pvObject->pvNodeMap->iNodeCount)
        {
            NodeRecord *pvNode = pvObject->pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];

            if (pvNode != NULL && (unsigned char)pvObject->iId == pvNode->bTag)
            {
                pvNode->bTag = 0;
            }
        }

        pvObject->iDestinationNodeIndex = -1;
    }

    if (pvObject->iNodeIndex != -1)
    {
        if (pvObject->iNodeIndex < pvObject->pvNodeMap->iNodeCount)
        {
            NodeRecord *pvNode = pvObject->pvNodeMap->rgpvNodes[pvObject->iNodeIndex];

            if (pvNode != NULL && (unsigned char)pvObject->iId == pvNode->bTag)
            {
                pvNode->bTag = 0;
            }
        }

        pvObject->iNodeIndex = -1;
    }
}

// Address: 0x0007D105
// Address: 0x0007D105
int IsNodeRouteTo(NodeMapRecord *pMap, int iTargetNodeIndex, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pNodeRecord = pMap->rgpvNodes[iNodeIndex];
    int i;

    for (i = 0; pNodeRecord->bRouteCount > i; i++)
    {
        if (pNodeRecord->rgRoutes[i].iNodeIndex == iTargetNodeIndex)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x0007CD06
// Address: 0x0007CD06
void OpenNOO(char *strFileName, FILE *pFile)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    NodeMapRecord *pMap;
    NodeRecord *pNodeRecord;
    int iRecordSize;
    int iRouteTotal;
    int iNonTwoWayCount;
    int i;
    int j;
    int k;
    int m;

    Log("GENERAL.LOG", "OpenNOO( %s ) Opening a node map file", strFileName);

    if (pFile != NULL)
    {
        file = pFile;
    }
    else
    {
        file = fopenRedguard(strFileName, "rb");
        if (file == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "node.c");
            SysExit(120);
        }
    }

    pMap = (NodeMapRecord *)AllocateMemory(sizeof(NodeMapRecord));
    memset(pMap, 0, sizeof(NodeMapRecord));
    pMap->iNodeCount = ReadFileInt(file);
    ReadFileInt(file);
    pMap->recPosition.iX = ReadFileInt(file);
    pMap->recPosition.iY = ReadFileInt(file);
    pMap->recPosition.iZ = ReadFileInt(file);
    pMap->iRadius = ReadFileInt(file);
    pMap->rgpvNodes = (NodeRecord **)AllocateMemory(sizeof(NodeRecord *) * pMap->iNodeCount);

    PushLogMode(1);
    Log("GENERAL.LOG", "OpenNOO( %s ) Total nodes in map %d at (%d,%d,%d) radius %d", strFileName,
        pMap->iNodeCount, pMap->recPosition.iX, pMap->recPosition.iY, pMap->recPosition.iZ, pMap->iRadius);
    PopLogMode();

    for (i = 0; i < pMap->iNodeCount; i++)
    {
        iRecordSize = ReadFileInt(file);
        if (iRecordSize != 0)
        {
            pNodeRecord = (NodeRecord *)AllocateMemory(iRecordSize);
            ReadBlock((char *)pNodeRecord, iRecordSize, file);
            pMap->rgpvNodes[i] = pNodeRecord;
            pNodeRecord->bTag = 0;

            if (4 * pNodeRecord->bRouteCount + 8 != iRecordSize)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "node.c");
                SysExit(126);
            }

            for (j = 0; pNodeRecord->bRouteCount > j; j++)
            {
                if (pNodeRecord->rgRoutes[j].iNodeIndex < 0 || pNodeRecord->rgRoutes[j].iNodeIndex > pMap->iNodeCount)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "node.c");
                    SysExit(122);
                }
            }
        }
        else
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "node.c");
            SysExit(123);
            pMap->rgpvNodes[i] = NULL;
        }
    }

    if (pFile == NULL)
    {
        CloseFile(file);
    }

    iNonTwoWayCount = 0;
    iRouteTotal = 0;
    for (k = 0; k < pMap->iNodeCount; k++)
    {
        pNodeRecord = pMap->rgpvNodes[k];
        for (m = 0; pNodeRecord->bRouteCount > m; m++)
        {
            if (IsNodeRouteTo(pMap, k, pNodeRecord->rgRoutes[m].iNodeIndex) == FALSE)
            {
                iNonTwoWayCount++;
            }
        }
        iRouteTotal += pNodeRecord->bRouteCount;
    }

    if (iNonTwoWayCount != 0)
    {
        ErrorLog("OpenNOO( %s ) %d non two-way nodes found from total of %d routes, (%d nodes)",
                 strFileName, iNonTwoWayCount, iRouteTotal, pMap->iNodeCount);
    }

    pMap->pNext = pNodeMapChain1A4F3F;
    pMap->iId = iNodeMapSerial1A4F5F++;
    pNodeMapChain1A4F3F = pMap;

    if (pMap->iNodeCount + 8 > iNodeScratchLength1F289C)
    {
        iNodeScratchLength1F289C = pMap->iNodeCount + 8;
        if (piNodeScratchIndex1A4F53 != NULL)
        {
            FreeMemory((char *)piNodeScratchIndex1A4F53);
        }
        if (rgbNodeScratchMark1A4F57 != NULL)
        {
            FreeMemory(rgbNodeScratchMark1A4F57);
        }
        piNodeScratchIndex1A4F53 = (int *)AllocateMemory(4 * iNodeScratchLength1F289C);
        rgbNodeScratchMark1A4F57 = (char *)AllocateMemory(iNodeScratchLength1F289C);
    }

    Log("GENERAL.LOG", "OpenNOO( %s ) Finished", strFileName);
}

// Address: 0x0007CB8A
// Address: 0x0007CB8A
void OpenNodeSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "OpenNodeSystem() Opening node system");

    CloseNodeSystem();

    Log("GENERAL.LOG", "OpenNodeSystem() Finished");

    iNodeMapSerial1A4F5F = 0;
}

// Address: 0x0007CBD6
// Address: 0x0007CBD6
void CloseNodeSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pMap = pNodeMapChain1A4F3F;
    NodeMapRecord *pNextMap;
    int iMapIndex = 0;
    int i;

    Log("GENERAL.LOG", "CloseNodeSystem() Closing node system");
    while (pMap != NULL)
    {
        Log("GENERAL.LOG", "CloseNodeSystem() Closing map %d", iMapIndex);
        for (i = 0; i < pMap->iNodeCount; i++)
        {
            if (pMap->rgpvNodes[i] != NULL)
            {
                FreeMemory(pMap->rgpvNodes[i]);
            }
        }
        FreeMemory(pMap->rgpvNodes);
        pNextMap = pMap->pNext;
        FreeMemory(pMap);
        pMap = pNextMap;
        iMapIndex++;
    }
    if (piNodeScratchIndex1A4F53 != NULL)
    {
        FreeMemory(piNodeScratchIndex1A4F53);
    }
    if (rgbNodeScratchMark1A4F57 != NULL)
    {
        FreeMemory(rgbNodeScratchMark1A4F57);
    }
    piNodeScratchIndex1A4F53 = NULL;
    rgbNodeScratchMark1A4F57 = NULL;
    pNodeMapChain1A4F3F = NULL;
    iNodeScratchLength1F289C = 0;
    Log("GENERAL.LOG", "CloseNodeSystem() Finished");
}

// Address: 0x001A4F43
NodeMapRecord *pvCurrentNodeMap1A4F43;

// Address: 0x001A4F4F
NodeMapRecord *pvPlayerNodeMap1A4F4F;

// Address: 0x001F28A0
int iPlayerNodeIndex1F28A0;

// Address: 0x0007D4DA
// Address: 0x0007D4DA
int FindFreeNodeNearObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvMap;
    NodeMapRecord *pvBestMap;
    NodeRecord *pvNode;
    int *piPositionBlock;
    IntPoint recXYZ;
    int iBestDistance;
    int iBestIndex;
    int iIndex;
    int iDistance;

    pvBestMap = NULL;
    iBestIndex = -1;

    piPositionBlock = GetMapPositionBlock(pvObject);
    recXYZ.iX = piPositionBlock[0] >> 8;
    recXYZ.iY = (piPositionBlock[1] >> 8) + pvObject->recSize.recMax.iY;
    recXYZ.iZ = piPositionBlock[2] >> 8;

    iBestDistance = NODE_LOOKUP_START_DISTANCE;
    iBestIndex = -1;

    pvCurrentNodeMap1A4F43 = NULL;
    pvMap = pNodeMapChain1A4F3F;
    while (pvMap != NULL)
    {
        for (iIndex = 0; iIndex < pvMap->iNodeCount; iIndex++)
        {
            pvNode = pvMap->rgpvNodes[iIndex];
            if (pvNode->bTag == 0)
            {
                iDistance = abs(recXYZ.iX - (unsigned short)pvNode->recPosition.wX)
                            + abs(recXYZ.iY - pvNode->recPosition.wY)
                            + abs(recXYZ.iZ - (unsigned short)pvNode->recPosition.wZ);
                if (iDistance < iBestDistance)
                {
                    if (iDistance < NODE_NEAR_DISTANCE)
                    {
                        pvCurrentNodeMap1A4F43 = pvMap;
                        return iIndex;
                    }
                    iBestDistance = iDistance;
                    pvBestMap = pvMap;
                    iBestIndex = iIndex;
                }
            }
        }
        pvMap = pvMap->pNext;
    }

    if (pvBestMap != NULL)
    {
        pvCurrentNodeMap1A4F43 = pvBestMap;
        return iBestIndex;
    }

    pvCurrentNodeMap1A4F43 = NULL;
    return -1;
}

// Address: 0x0007D65C
// Address: 0x0007D65C
int FindNodeInNodeMaps(int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvMap = pNodeMapChain1A4F3F;
    NodeMapRecord *pvBestMap = NULL;
    int iBestDistance = NODE_LOOKUP_START_DISTANCE;
    int iBestIndex = -1;
    int iIndex;
    int iDistance;

    pvCurrentNodeMap1A4F43 = NULL;
    while (pvMap != NULL)
    {
        for (iIndex = 0; iIndex < pvMap->iNodeCount; iIndex++)
        {
            NodeRecord *pvNode = pvMap->rgpvNodes[iIndex];
            iDistance = abs(iX - (unsigned short)pvNode->recPosition.wX)
                        + abs(iY - pvNode->recPosition.wY)
                        + abs(iZ - (unsigned short)pvNode->recPosition.wZ);
            if (iDistance < iBestDistance)
            {
                if (iDistance < NODE_NEAR_DISTANCE)
                {
                    pvCurrentNodeMap1A4F43 = pvMap;
                    return iIndex;
                }
                iBestDistance = iDistance;
                pvBestMap = pvMap;
                iBestIndex = iIndex;
            }
        }
        pvMap = pvMap->pNext;
    }

    if (pvBestMap != NULL)
    {
        pvCurrentNodeMap1A4F43 = pvBestMap;
        return iBestIndex;
    }

    pvCurrentNodeMap1A4F43 = NULL;
    return -1;
}

// Address: 0x0007D79A
// Address: 0x0007D79A
int FindNodeForPosition(int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    return FindNodeInNodeMaps(iX, iY, iZ);
}

// Address: 0x0007D8FF
// Address: 0x0007D8FF
int UpdatePlayerNode7D8FF()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap;
    NodeRecord *pvNode;
    NodeRecord *pvRouteNode;
    int iDistance;
    int iBestDistance;
    int iBestNodeIndex;
    int iRouteIndex;
    int iRouteNodeIndex;
    int iRouteDistance;
    IntPoint recXYZ;

    recXYZ.iX = pvPlayerObject->recPosition.iX >> 8;
    recXYZ.iY = pvPlayerObject->recPosition.iY >> 8;
    recXYZ.iZ = pvPlayerObject->recPosition.iZ >> 8;

    if (pvPlayerNodeMap1A4F4F == NULL || iPlayerNodeIndex1F28A0 == -1)
    {
        iPlayerNodeIndex1F28A0 = FindNodeForPosition(recXYZ.iX, recXYZ.iY, recXYZ.iZ);
        pvPlayerNodeMap1A4F4F = pvCurrentNodeMap1A4F43;
        return iPlayerNodeIndex1F28A0;
    }

    pvNodeMap = pvPlayerNodeMap1A4F4F;

    if (pvNodeMap->bDisabled != 0)
    {
        pvPlayerNodeMap1A4F4F = NULL;
        iPlayerNodeIndex1F28A0 = -1;
        return -1;
    }

    if (Distance(recXYZ.iX - pvNodeMap->recPosition.iX, recXYZ.iY - pvNodeMap->recPosition.iY, recXYZ.iZ - pvNodeMap->recPosition.iZ)
        > pvNodeMap->iRadius)
    {
        iPlayerNodeIndex1F28A0 = FindNodeForPosition(pvPlayerObject->recPosition.iX >> 8,
                                                     pvPlayerObject->recPosition.iY >> 8,
                                                     pvPlayerObject->recPosition.iZ >> 8);
        pvPlayerNodeMap1A4F4F = pvCurrentNodeMap1A4F43;
        return iPlayerNodeIndex1F28A0;
    }

    pvNode = pvNodeMap->rgpvNodes[iPlayerNodeIndex1F28A0];

    iDistance = abs(recXYZ.iX - (unsigned short)pvNode->recPosition.wX)
              + abs(recXYZ.iY - pvNode->recPosition.wY)
              + abs(recXYZ.iZ - (unsigned short)pvNode->recPosition.wZ);

    if (iDistance < NODE_NEAR_DISTANCE)
    {
        return iPlayerNodeIndex1F28A0;
    }

    iBestDistance = iDistance;
    iBestNodeIndex = iPlayerNodeIndex1F28A0;

    for (iRouteIndex = 0; iRouteIndex < pvNode->bRouteCount; iRouteIndex++)
    {
        iRouteNodeIndex = pvNode->rgRoutes[iRouteIndex].iNodeIndex;
        pvRouteNode = pvNodeMap->rgpvNodes[iRouteNodeIndex];

        iRouteDistance = abs(recXYZ.iX - (unsigned short)pvRouteNode->recPosition.wX)
                       + abs(recXYZ.iY - pvRouteNode->recPosition.wY)
                       + abs(recXYZ.iZ - (unsigned short)pvRouteNode->recPosition.wZ);

        if (iRouteDistance < iBestDistance)
        {
            if (iRouteDistance < NODE_NEAR_DISTANCE)
            {
                iPlayerNodeIndex1F28A0 = iRouteNodeIndex;
                return iRouteIndex;
            }

            iBestDistance = iRouteDistance;
            iBestNodeIndex = iRouteNodeIndex;
        }
    }

    if (iBestDistance < 256 && iBestNodeIndex != -1)
    {
        iPlayerNodeIndex1F28A0 = iBestNodeIndex;
        return iBestNodeIndex;
    }

    iPlayerNodeIndex1F28A0 = FindNodeForPosition(recXYZ.iX, recXYZ.iY, recXYZ.iZ);
    pvPlayerNodeMap1A4F4F = pvCurrentNodeMap1A4F43;

    return iPlayerNodeIndex1F28A0;
}

// Address: 0x0007E32B
void disablenodemaps()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvMap;

    for (pvMap = pNodeMapChain1A4F3F; pvMap != NULL; pvMap = pvMap->pNext)
    {
        pvMap->bDisabled = 1;
    }
}

// Address: 0x0007E361
void enablenodemaps()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvMap;

    for (pvMap = pNodeMapChain1A4F3F; pvMap != NULL; pvMap = pvMap->pNext)
    {
        pvMap->bDisabled = 0;
    }
}

// Address: 0x0007E764
void ClearNodeMapTags7E764()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvMap;
    NodeRecord *pvNode;
    int iNodeIndex;

    for (pvMap = pNodeMapChain1A4F3F; pvMap != NULL; pvMap = pvMap->pNext)
    {
        for (iNodeIndex = 0; iNodeIndex < pvMap->iNodeCount; ++iNodeIndex)
        {
            pvNode = pvMap->rgpvNodes[iNodeIndex];
            pvNode->bTag = 0;
        }
    }
}

// Address: 0x00080215
// Address: 0x00080215
intptr_t playerinsight(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    CollisionList *pvList;
    int iListIndex;

    if (Distance(pvObject->recPosition.iX - pvPlayerObject->recPosition.iX,
                 pvObject->recPosition.iY - pvPlayerObject->recPosition.iY,
                 pvObject->recPosition.iZ - pvPlayerObject->recPosition.iZ) > NODE_COMBAT_SIGHT_RANGE)
    {
        return FALSE;
    }

    recPositionStart.iX = pvObject->recPosition.iX >> 8;
    recPositionStart.iY = pvObject->recPosition.iY >> 8;
    recPositionStart.iZ = pvObject->recPosition.iZ >> 8;
    recPositionEnd.iX = pvPlayerObject->recPosition.iX >> 8;
    recPositionEnd.iY = pvPlayerObject->recPosition.iY >> 8;
    recPositionEnd.iZ = pvPlayerObject->recPosition.iZ >> 8;

    for (iListIndex = 0; ; iListIndex++)
    {
        if (iListIndex >= iCollisionListCount1DDEE0)
        {
            return TRUE;
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex], &recPositionStart.iX, &recPositionEnd.iX, 0);
        if (pvList != NULL)
        {
            if (pvList != (CollisionList *)-1 && rgpvPreCollideFirstObject1DD998[iListIndex] != pvPlayerObject)
            {
                break;
            }
        }
    }

    return FALSE;
}

// Address: 0x0008071C
// Address: 0x0008071C
int ObjectInSightRange(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iRange)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPositionBlock;
    IntPoint recStart;
    IntPoint recEnd;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    CollisionList *pvList;
    int iListIndex;

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        DebugPrint5E89E("ObjectInSightRange( 0x%p, 0x%p, %d ) Entry", pvObject, pvTarget, iRange);
    }

    if (pvObject == NULL || pvTarget == NULL)
    {
        return FALSE;
    }

    piPositionBlock = GetMapPositionBlock(pvObject);
    recStart.iX = piPositionBlock[0];
    recStart.iY = piPositionBlock[1];
    recStart.iZ = piPositionBlock[2];
    piPositionBlock = GetMapPositionBlock(pvTarget);
    recEnd.iX = piPositionBlock[0];
    recEnd.iY = piPositionBlock[1];
    recEnd.iZ = piPositionBlock[2];

    if (Distance(recStart.iX - recEnd.iX, recStart.iY - recEnd.iY, recStart.iZ - recEnd.iZ) > iRange)
    {
        return FALSE;
    }

    recPositionStart.iX = recStart.iX >> 8;
    recPositionStart.iY = recStart.iY >> 8;
    recPositionStart.iZ = recStart.iZ >> 8;
    recPositionEnd.iX = recEnd.iX >> 8;
    recPositionEnd.iY = recEnd.iY >> 8;
    recPositionEnd.iZ = recEnd.iZ >> 8;

    for (iListIndex = 0; ; iListIndex++)
    {
        if (iListIndex >= iCollisionListCount1DDEE0)
        {
            return TRUE;
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex], &recPositionStart.iX, &recPositionEnd.iX, 0);
        if (pvList != NULL)
        {
            if (pvList != (CollisionList *)-1 && rgpvPreCollideFirstObject1DD998[iListIndex] != pvTarget)
            {
                break;
            }
        }
    }

    return FALSE;
}

// Address: 0x000805FB
// Address: 0x000805FB
int ObjectInCombatSightRange(ObjectRecord *pvObject, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPositionBlock;
    IntPoint recStart;
    IntPoint recEnd;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    CollisionList *pvList;
    int iListIndex;

    if (pvObject == NULL || pvTarget == NULL)
    {
        return FALSE;
    }

    piPositionBlock = GetMapPositionBlock(pvObject);
    recStart.iX = piPositionBlock[0];
    recStart.iY = piPositionBlock[1];
    recStart.iZ = piPositionBlock[2];
    piPositionBlock = GetMapPositionBlock(pvTarget);
    recEnd.iX = piPositionBlock[0];
    recEnd.iY = piPositionBlock[1];
    recEnd.iZ = piPositionBlock[2];

    if (Distance(recStart.iX - recEnd.iX, recStart.iY - recEnd.iY, recStart.iZ - recEnd.iZ) > NODE_COMBAT_SIGHT_RANGE)
    {
        return FALSE;
    }

    recPositionStart.iX = recStart.iX >> 8;
    recPositionStart.iY = recStart.iY >> 8;
    recPositionStart.iZ = recStart.iZ >> 8;
    recPositionEnd.iX = recEnd.iX >> 8;
    recPositionEnd.iY = recEnd.iY >> 8;
    recPositionEnd.iZ = recEnd.iZ >> 8;

    for (iListIndex = 0; ; iListIndex++)
    {
        if (iListIndex >= iCollisionListCount1DDEE0)
        {
            return TRUE;
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex], &recPositionStart.iX, &recPositionEnd.iX, 0);
        if (pvList != NULL)
        {
            if (pvList != (CollisionList *)-1 && rgpvPreCollideFirstObject1DD998[iListIndex] != pvTarget)
            {
                break;
            }
        }
    }

    return FALSE;
}

// Address: 0x0007E244
NodeMapRecord *DisplayNodeMap7E244()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvMap = pNodeMapChain1A4F3F;
    NodeMapRecord *pvNextMap = pvMap;
    NodeRecord *pvNode;
    int iNodeIndex;

    int iUnusedSeed = -1;

    (void)iUnusedSeed;

    for (pvMap = pvNextMap; pvMap != NULL; pvMap = pvMap->pNext)
    {
        for (iNodeIndex = 0; iNodeIndex < pvMap->iNodeCount; ++iNodeIndex)
        {
            pvNode = pvMap->rgpvNodes[iNodeIndex];
            ShowMarkerB829A((unsigned short)pvNode->recPosition.wX, pvNode->recPosition.wY - 32, NODE_MARKER_MODE,
                            (unsigned short)pvNode->recPosition.wZ, -1, 1, 256);
        }

        pvNextMap = pvMap->pNext;
    }

    return pvNextMap;
}

// Address: 0x0007E397
// Address: 0x0007E397
int ValidateObjectNodeMap(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;

    if (pvNodeMap == NULL)
    {
        pvObject->iNodeIndex = -1;
        pvObject->iDestinationNodeIndex = -1;
        pvObject->iNodeIndex1F9 = -1;
        return FALSE;
    }

    if (pvNodeMap->bDisabled)
    {
        ClearNodeTags(pvObject);
        pvObject->pvNodeMap = NULL;
        return FALSE;
    }

    if (pvObject->iNodeIndex < pvNodeMap->iNodeCount && pvObject->iDestinationNodeIndex < pvNodeMap->iNodeCount && pvObject->iNodeIndex1F9 < pvNodeMap->iNodeCount)
    {
        return TRUE;
    }

    ClearNodeTags(pvObject);
    pvObject->iNodeIndex = -1;
    pvObject->iDestinationNodeIndex = -1;
    pvObject->iNodeIndex1F9 = -1;
    pvObject->pvNodeMap = NULL;
    return FALSE;
}

// Address: 0x0007E8BB
// Address: 0x0007E8BB
void StepAiDelayByAiType(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->bAiDelay != 0xFF && pvObject->bAiDelay != 0)
    {
        if ((unsigned char)pvObject->bAiDelay >= recFrameRateState1A461C.iFrameStep)
        {
            pvObject->bAiDelay -= (unsigned char)recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            pvObject->bAiDelay = 0;
        }
    }

    switch (pvObject->bAiType - 1)
    {
        case 0:
            pvObject->pvFamily->Flags.bFlag01 = 4;
            break;

        case 1:
            pvObject->pvFamily->Flags.bFlag01 = 4;
            break;

        case 2:
            pvObject->pvFamily->Flags.bFlag01 = 15;
            break;

        case 3:
            pvObject->pvFamily->Flags.bFlag01 = 4;
            break;

        case 4:
            pvObject->pvFamily->Flags.bFlag01 = 15;
            break;

        default:
            break;
    }
}

// Address: 0x0007FBDD
int MoveObjectOntoNodeWithinStep(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;
    NodeRecord *pvNode;
    IntPointXZ recNode;
    int iDistance;

    if (pvNodeMap == NULL)
    {
        return TRUE;
    }

    if (ValidateObjectNodeMap(pvObject) == FALSE)
    {
        return FALSE;
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    recNode.iX = (unsigned short)pvNode->recPosition.wX;
    recNode.iZ = (unsigned short)pvNode->recPosition.wZ;
    iDistance = Distance(recNode.iX - (pvObject->recPosition.iX >> 8), 0,
                         recNode.iZ - (pvObject->recPosition.iZ >> 8));

    if ((384 * GetMovementSpeed(pvObject)) >> 8 <= iDistance)
    {
        return FALSE;
    }

    pvObject->recPosition.iX = recNode.iX << 8;
    pvObject->recPosition.iZ = recNode.iZ << 8;
    AddObjectToMapRemapQueue(pvObject);
    return TRUE;
}

// Address: 0x000809B6
int IsDestinationNodeBeyondFrameStep(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvNode;

    if (pvObject->iDestinationNodeIndex == -1 || pvObject->pvNodeMap == NULL)
    {
        return FALSE;
    }

    pvNode = pvObject->pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];

    return (int)movepos(pvObject, (unsigned short)pvNode->recPosition.wX << 8,
                   pvNode->recPosition.wY << 8,
                   (unsigned short)pvNode->recPosition.wZ << 8);
}

// Address: 0x000813D9
int DistanceToNode(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;
    NodeRecord *pvNode;

    if (pvNodeMap == NULL || pvObject->iDestinationNodeIndex == -1)
    {
        return -1;
    }

    if (iNodeIndex < 0 || iNodeIndex > pvNodeMap->iNodeCount)
    {
        return -1;
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];
    if (pvNode == NULL)
    {
        return -1;
    }

    return Distance((pvObject->recPosition.iX >> 8) - (unsigned short)pvNode->recPosition.wX,
                    (pvObject->recPosition.iY >> 8) - pvNode->recPosition.wY,
                    (pvObject->recPosition.iZ >> 8) - (unsigned short)pvNode->recPosition.wZ);
}

// Address: 0x0007E9A4
// Address: 0x0007E9A4
int RunNodePathTravel(ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ,
                      int iUnknown1, int iMode, char bRouteFlag5C, char bRouteFlag5B)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recXYZ;
    recXYZ.iX = iTargetX >> 8;
    recXYZ.iY = iTargetY >> 8;
    recXYZ.iZ = iTargetZ >> 8;
    NodeMapRecord *pvNodeMap;
    NodeRecord *pvNode;
    unsigned char bState;
    int iNodeResult;
    int iEndNode;
    int iTurn;

    if (pvObject->bFallFlag != 0 || pvObject->bJumpState != 0)
    {
        pvObject->pvFamily->Flags.bFlag01 = 15;
        pvObject->bAiMode = pvObject->iDestinationNodeIndex != -1;
        return 1;
    }

    if (pvObject->bWeaponState == 15)
    {
        WeaponState15EdgePass9D6D6(pvObject);
        pvObject->pvFamily->Flags.bFlag01 = 15;
        pvObject->bAiMode = pvObject->iDestinationNodeIndex != -1;
        return 1;
    }

    if (iUnknown1 != 0)
    {
        if (Distance(pvObject->recPosition.iX - iTargetX,
                     pvObject->recPosition.iY - iTargetY,
                     pvObject->recPosition.iZ - iTargetZ) < iUnknown1)
        {
            pvObject->pvFamily->Flags.bFlag01 = 15;
            pvObject->bAiMode = 0;
            if (iMode == 0 || GetLimitedRandomNumber(iMode) != 0
                || pvObject->pvAiAnimation->iCurrentAnimation != pvObject->iAnimationGroup
                || (rand_() & 0x1F) != 0x1F)
            {
                ClearNodeTags(pvObject);
                return 0;
            }
            do
            {
                iEndNode = rand_() & 3;
            } while (iEndNode != 3);
            PlayAnimation(pvObject, iEndNode + 1, 0);
            ClearNodeTags(pvObject);
            return 0;
        }
    }
    else if (atpos(pvObject, iTargetX, iTargetY, iTargetZ) != 0)
    {
        pvObject->pvFamily->Flags.bFlag01 = 15;
        pvObject->bAiMode = 0;
        if (iMode == 0 || GetLimitedRandomNumber(iMode) != 0
            || pvObject->pvAiAnimation->iCurrentAnimation != pvObject->iAnimationGroup
            || (rand_() & 0x1F) != 0x1F)
        {
            ClearNodeTags(pvObject);
            return 0;
        }
        do
        {
            iEndNode = rand_() & 3;
        } while (iEndNode != 3);
        PlayAnimation(pvObject, iEndNode + 1, 0);
        ClearNodeTags(pvObject);
        return 0;
    }

    if (pvObject->bAiMode != 11 && pvObject->bAiDelay == 0
        && IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ) == 1)
    {
        ClearNodeTags(pvObject);
        pvObject->bAiMode = 11;
    }

    pvNodeMap = pvObject->pvNodeMap;
    if (pvNodeMap == 0 && pvObject->bAiMode != 11)
    {
        if (FindNodeForPosition(recXYZ.iX, recXYZ.iY, recXYZ.iZ) == -1)
        {
            ClearNodeTags(pvObject);
            pvObject->pvFamily->Flags.bFlag01 = 15;
            return 1;
        }
        pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
        pvNodeMap = pvObject->pvNodeMap;
        pvObject->bAiMode = 0;
    }

    pvObject->pvFamily->Flags.bFlag01 = 4;

    if (iDebugNodeMarker == 1 && pvObject->iDestinationNodeIndex != -1 && pvNodeMap != 0)
    {
        pvNode = pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];
        ShowMarkerB829A((unsigned short)pvNode->recPosition.wX, pvNode->recPosition.wY - 16, 0x9580,
                        (unsigned short)pvNode->recPosition.wZ, -1, 1, 256);
    }

    bState = pvObject->bAiMode;

    if (bState < 8)
    {
        if (bState == 0)
        {
            if (pvObject->iNodeIndex == -1)
            {
                ClearNodeTags(pvObject);
                if (FindDestinationNodeNearObject(pvObject) != 0)
                {
                    pvObject->bAiMode = 1;
                }
                else
                {
                    pvObject->bAiDelay = 0;
                }
            }
            else
            {
                SetCurrentNode(pvObject, pvObject->iNodeIndex);
                pvObject->bAiMode = 8;
            }
            return 1;
        }

        if (bState <= 1)
        {
            if (pvObject->iDestinationNodeIndex != -1)
            {
                if (MoveObjectOntoNodeWithinStep(pvObject, pvObject->iDestinationNodeIndex) != 1)
                {
                    if (TurnToNode(pvObject, pvObject->iDestinationNodeIndex) == 1)
                    {
                        pvObject->bAiMode = 2;
                        pvObject->iAiLength = DistanceToNode(pvObject, pvObject->iDestinationNodeIndex);
                        if (iMode != 0)
                        {
                            if (GetLimitedRandomNumber(iMode) == 0)
                            {
                                pvObject->bAiMode = 9;
                                pvObject->iAiVariable1 = (int16_t)((rand_() & 0x7F) + 16);
                            }
                        }
                    }
                    return 1;
                }
                goto label_set_current;
            }
        }
        else
        {
            if (bState != 2)
            {
                goto label_state0;
            }
            if (pvObject->iDestinationNodeIndex != -1)
            {
                if (MoveObjectOntoNodeWithinStep(pvObject, pvObject->iDestinationNodeIndex) != 1)
                {
                    if (IsDestinationNodeBeyondFrameStep(pvObject) == 1)
                    {
                        iNodeResult = DistanceToNode(pvObject, pvObject->iDestinationNodeIndex);
                        if (iNodeResult == -1 || pvObject->iAiLength + 512 < iNodeResult)
                        {
                            if (FindDestinationNodeNearObject(pvObject) != 0)
                            {
                                pvObject->bAiMode = 1;
                            }
                            else
                            {
                                pvObject->bAiDelay = 0;
                            }
                        }
                        else
                        {
                            MoveForward(pvObject, 1);
                        }
                    }
                    return 1;
                }
                goto label_set_current;
            }
        }
    }
    else
    {
        if (bState > 8)
        {
            if (bState >= 0xB)
            {
                if (bState <= 0xB)
                {
                    pvObject->pvFamily->Flags.bFlag01 = 15;
                    if (pvObject->bSlideFlag != 0)
                    {
                        pvObject->bAiMode = 0;
                        pvObject->bAiDelay = 0xFF;
                    }
                    iTurn = (int)turntopos(pvObject, iTargetX, iTargetZ);
                    if (abs(iTurn) < 256 && movepos(pvObject, iTargetX, iTargetY, iTargetZ) != 0)
                    {
                        MoveForward(pvObject, 1);
                        AddObjectToMapRemapQueue(pvObject);
                    }
                    if (IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ) == 0
                        || pvObject->iMoveFlags1CD != 0)
                    {
                        pvObject->bAiMode = 0;
                        pvObject->bAiDelay = 0xFF;
                    }
                    return 1;
                }

                if (bState != 12)
                {
                    goto label_state0;
                }
                if (pvObject->iDestinationNodeIndex == -1)
                {
                    goto label_clear_and_stop;
                }
                if (MoveObjectOntoNodeWithinStep(pvObject, pvObject->iDestinationNodeIndex) != 1)
                {
                    if (TurnToNode(pvObject, pvObject->iDestinationNodeIndex) == 1)
                    {
                        StartCharacterFallMeasure(pvObject);
                    }
                    return 1;
                }
            label_set_current:
                SetCurrentNode(pvObject, pvObject->iDestinationNodeIndex);
                pvObject->bAiMode = 8;
                return 1;
            }

            if (bState == 9)
            {
                if (pvObject->iAiVariable1 >= recFrameRateState1A461C.iFrameStep)
                {
                    pvObject->iAiVariable1 = (int16_t)(pvObject->iAiVariable1 - recFrameRateState1A461C.iFrameStep);
                }
                else
                {
                    pvObject->iAiVariable1 = 0;
                }
                if (pvObject->iAiVariable1 != 0 && IsHoldingWeapon(pvObject) == 0)
                {
                    if (pvObject->pvAiAnimation->iCurrentAnimation == pvObject->iAnimationGroup
                        && (rand_() & 0x1F) == 0x1F)
                    {
                        do
                        {
                            iEndNode = rand_() & 3;
                        } while (iEndNode != 3);
                        PlayAnimation(pvObject, iEndNode + 1, 0);
                    }
                }
                else
                {
                    pvObject->bAiMode = 2;
                }
                return 1;
            }

        label_state0:
            pvObject->bAiMode = 0;
            return 1;
        }

        if (pvObject->iNodeIndex != -1)
        {
            iNodeResult = FindNodeForPosition(recXYZ.iX, recXYZ.iY, recXYZ.iZ);
            if (iNodeResult == -1)
            {
                ClearNodeTags(pvObject);
                pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
                pvObject->bAiMode = 0;
                return 1;
            }
            if (pvCurrentNodeMap1A4F43 != pvObject->pvNodeMap)
            {
                ClearNodeTags(pvObject);
                pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
            }
            iNodeResult = BreadthFirstRouteSearch(pvObject->pvNodeMap, pvObject->iNodeIndex, iNodeResult,
                                                  (unsigned char)pvObject->iId, bRouteFlag5C, bRouteFlag5B);
            if (iNodeResult != -1 && SetDestinationNode(pvObject, iNodeResult) != 0)
            {
                if (iNodePathNeedsJump1A4F47 != 0)
                {
                    pvObject->bAiMode = 12;
                }
                else
                {
                    pvObject->bAiMode = 1;
                }
                if (pvObject->bAiDelay == 0xFF)
                {
                    pvObject->bAiDelay = 0x40;
                }
                return 1;
            }
        }
    }

label_clear_and_stop:
    ClearNodeTags(pvObject);
    pvObject->bAiMode = 0;
    return 1;
}

// Address: 0x0007F3B9
// Address: 0x0007F3B9
int MoveObjectToRandomNodeWithinRange(ObjectRecord *pvObject, int iRange, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLimit = 2 * iRange;
    IntPoint recDestinationCell;
    NodeMapRecord *pvNodeMap;
    int iNodeIndex;
    NodeRecord *pvNode;
    int iTravelAnswer;

    if (Distance(pvObject->recPosition.iX - pvObject->recLocation.iX,
                 pvObject->recPosition.iY - pvObject->recLocation.iY,
                 pvObject->recPosition.iZ - pvObject->recLocation.iZ) > iRange)
    {
        recDestinationCell.iX = pvObject->recLocation.iX >> 8;
        recDestinationCell.iY = pvObject->recLocation.iY >> 8;
        recDestinationCell.iZ = pvObject->recLocation.iZ >> 8;
        pvObject->iAiVariable2 = FindNodeForPosition(recDestinationCell.iX, recDestinationCell.iY, recDestinationCell.iZ);
        pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
    }
    else if (pvObject->bAiMode == 0 && pvObject->iDestinationNodeIndex == -1 && pvObject->iNodeIndex == -1)
    {
        recDestinationCell.iX = (GetLimitedRandomNumber(iLimit) - iRange + pvObject->recLocation.iX) >> 8;
        recDestinationCell.iY = (GetLimitedRandomNumber(iLimit) - iRange + pvObject->recLocation.iY) >> 8;
        recDestinationCell.iZ = (GetLimitedRandomNumber(iLimit) - iRange + pvObject->recLocation.iZ) >> 8;
        pvObject->iAiVariable2 = FindNodeForPosition(recDestinationCell.iX, recDestinationCell.iY, recDestinationCell.iZ);
        pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
    }

    pvNodeMap = pvObject->pvNodeMap;
    iNodeIndex = pvObject->iAiVariable2;

    if (pvNodeMap == NULL || iNodeIndex < 0 || iNodeIndex > pvNodeMap->iNodeCount
        || pvNodeMap->rgpvNodes[iNodeIndex] == NULL)
    {
        pvObject->bAiMode = FALSE;
        ClearNodeTags(pvObject);
        return FALSE;
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    recDestinationCell.iX = (unsigned short)pvNode->recPosition.wX;
    recDestinationCell.iY = pvNode->recPosition.wY;
    recDestinationCell.iZ = (unsigned short)pvNode->recPosition.wZ;
    recDestinationCell.iX <<= 8;
    recDestinationCell.iY <<= 8;
    recDestinationCell.iZ <<= 8;

    iTravelAnswer = RunNodePathTravel(pvObject, recDestinationCell.iX, recDestinationCell.iY, recDestinationCell.iZ,
                                      0, iMode, 0, 0);

    if (iTravelAnswer == 0)
    {
        pvObject->bAiMode = FALSE;
        ClearNodeTags(pvObject);
    }

    return iTravelAnswer;
}

// Address: 0x0007F600
// Address: 0x0007F600
IntPoint *GetNodePosition(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;

    memset(&recNodePosition1F28A4, 0, sizeof(recNodePosition1F28A4));

    if (pvNodeMap == NULL)
    {
        return &recNodePosition1F28A4;
    }

    NodeRecord *pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    recNodePosition1F28A4.iX = (unsigned short)pvNode->recPosition.wX;
    recNodePosition1F28A4.iY = pvNode->recPosition.wY;
    recNodePosition1F28A4.iZ = (unsigned short)pvNode->recPosition.wZ;
    recNodePosition1F28A4.iX <<= 8;
    recNodePosition1F28A4.iY <<= 8;
    recNodePosition1F28A4.iZ <<= 8;

    return &recNodePosition1F28A4;
}

// Address: 0x00080DD5
// Address: 0x00080DD5
int SetDestinationNode(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;

    if (pvNodeMap == NULL)
    {
        pvObject->iDestinationNodeIndex = -1;
        pvObject->iNodeIndex = -1;

        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: SetDNode( 0x%p, %d ) Fail, object node-map is NULL", (const void *)pvObject, iNodeIndex);
        }

        return FALSE;
    }

    if (pvObject->iNodeIndex != -1)
    {
        NodeRecord *pvNode = pvNodeMap->rgpvNodes[pvObject->iNodeIndex];

        if (pvNode != NULL && (unsigned char)pvObject->iId == pvNode->bTag)
        {
            pvNode->bTag = 0;
        }

        pvObject->iNodeIndex = -1;
    }

    if (pvObject->iDestinationNodeIndex != -1)
    {
        NodeRecord *pvNode = pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];

        if (pvNode != NULL && (unsigned char)pvObject->iId == pvNode->bTag)
        {
            pvNode->bTag = 0;
        }

        pvObject->iDestinationNodeIndex = -1;
    }

    if (iNodeIndex < 0 || iNodeIndex > pvNodeMap->iNodeCount)
    {
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: SetDNode( 0x%p, %d ) Fail, out of range node map, (total nodes %d)", (const void *)pvObject, iNodeIndex, pvNodeMap->iNodeCount);
        }

        return FALSE;
    }

    NodeRecord *pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    if (pvNode == NULL)
    {
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: SetDNode( 0x%p, %d ) Fail, NULL node in node-map", (const void *)pvObject, iNodeIndex);
        }

        return FALSE;
    }

    if (pvNode->bTag != 0 && (int)pvNode->bTag != (int)(signed char)pvObject->iId)
    {
        if (pvObject == pvDebugMonitorObject1A642A)
        {
            DebugPrint5E89E("Monitor object: SetDNode( 0x%p, %d ) Fail, node in use by id %d", (const void *)pvObject, iNodeIndex, pvNode->bTag);
        }

        return FALSE;
    }

    pvObject->iDestinationNodeIndex = iNodeIndex;
    pvNode->bTag = (unsigned char)pvObject->iId;

    return TRUE;
}

// Address: 0x000810C2
// Address: 0x000810C2
int SetCurrentNode(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;

    if (pvNodeMap == NULL)
    {
        pvObject->iDestinationNodeIndex = -1;
        pvObject->iNodeIndex = -1;
        return FALSE;
    }

    if (pvObject->iDestinationNodeIndex != -1)
    {
        pvObject->iPreviousDestinationNodeIndex = pvObject->iDestinationNodeIndex;

        NodeRecord *pvNode = pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];

        if (pvNode != NULL && (unsigned char)pvObject->iId == pvNode->bTag)
        {
            pvNode->bTag = 0;
        }

        pvObject->iDestinationNodeIndex = -1;
    }

    if (pvObject->iNodeIndex != -1)
    {
        NodeRecord *pvNode = pvNodeMap->rgpvNodes[pvObject->iNodeIndex];

        if (pvNode != NULL && (unsigned char)pvObject->iId == pvNode->bTag)
        {
            pvNode->bTag = 0;
        }

        pvObject->iNodeIndex = -1;
    }

    if (iNodeIndex < 0 || iNodeIndex > pvNodeMap->iNodeCount)
    {
        return FALSE;
    }

    NodeRecord *pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    if (pvNode == NULL)
    {
        return FALSE;
    }

    if (pvNode->bTag && (unsigned char)pvObject->iId != pvNode->bTag)
    {
        return FALSE;
    }

    pvObject->iNodeIndex = iNodeIndex;
    pvNode->bTag = (unsigned char)pvObject->iId;

    return TRUE;
}

// Address: 0x0007E4B6
// Address: 0x0007E4B6
int IsNodeClearOfPlayer(NodeMapRecord *pMap, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iPlayerState1DEA10 == 0)
    {
        return TRUE;
    }

    if (pMap == NULL || iNodeIndex < 0 || iNodeIndex >= pMap->iNodeCount)
    {
        return TRUE;
    }

    NodeRecord *pvNode = pMap->rgpvNodes[iNodeIndex];

    return Distance((unsigned short)pvNode->recPosition.wX - (pvPlayerObject->recPosition.iX >> 8),
                    pvNode->recPosition.wY - (pvPlayerObject->recPosition.iY >> 8),
                    (unsigned short)pvNode->recPosition.wZ - (pvPlayerObject->recPosition.iZ >> 8)) >= iGameDialogRadius;
}

// Address: 0x0007DD77
// Address: 0x0007DD77
int BreadthFirstRouteSearch(NodeMapRecord *pMap, int iStartNode, int iEndNode, int iObjectTag, char bFamilyFlag5C, char bFamilyFlag5B)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSearchModeMask = NODE_ROUTE_DISTANCE_MASK;

    if (iStartNode == -1)
    {
        return -1;
    }

    if (iStartNode == iEndNode)
    {
        return iEndNode;
    }

    if (bFamilyFlag5C)
    {
        iSearchModeMask |= NODE_ROUTE_JUMP_FLAG;
    }

    if (bFamilyFlag5B)
    {
        iSearchModeMask |= NODE_ROUTE_CLIMB_FLAG;
    }

    if (pMap == NULL || pMap->bDisabled)
    {
        return -1;
    }

    memset(rgbNodeScratchMark1A4F57, 0, iNodeScratchLength1F289C);

    int *piHead = piNodeScratchIndex1A4F53;
    int *piTail = piNodeScratchIndex1A4F53 + 1;
    int iEntryCount = 1;

    *(int16_t *)piNodeScratchIndex1A4F53 = (int16_t)iStartNode;
    *((int16_t *)piNodeScratchIndex1A4F53 + 1) = 1;
    rgbNodeScratchMark1A4F57[iStartNode] = 1;

    if (iNodePathTrace1A4F3B)
    {
        PushLogMode(1);
        Log("PATH.LOG", "\nBreadth first search, start %d, end %d", iStartNode, iEndNode);
        PopLogMode();
    }

    for (;;)
    {
        if (iEntryCount >= iNodeScratchLength1F289C)
        {
            pvCurrentNodeMap1A4F43 = NULL;
            return -1;
        }

        if (piHead >= piTail)
        {
            break;
        }

        int iNode = *(int16_t *)piHead;
        int iLevel = (*piHead++ >> 16) + 1;
        NodeRecord *pvNode = pMap->rgpvNodes[iNode];

        for (int iRoute = 0; iRoute < pvNode->bRouteCount; iRoute++)
        {
            if ((unsigned short)pvNode->rgRoutes[iRoute].wRouteDistance <= 0x800 &&
                IsNodeClearOfPlayer(pMap, pvNode->rgRoutes[iRoute].iNodeIndex) == TRUE &&
                rgbNodeScratchMark1A4F57[pvNode->rgRoutes[iRoute].iNodeIndex] == 0 &&
                (pvNode->bTag == 0 || pvNode->bTag == iObjectTag))
            {
                rgbNodeScratchMark1A4F57[pvNode->rgRoutes[iRoute].iNodeIndex] = 1;
                *(int16_t *)piTail = pvNode->rgRoutes[iRoute].iNodeIndex;
                *((int16_t *)piTail + 1) = (int16_t)iLevel;

                if (pvNode->rgRoutes[iRoute].iNodeIndex == iEndNode)
                {
                    int iRouteNode = TraceNodeRouteFromEntry(pMap, piTail);
                    iNodePathTrace1A4F3B = 0;
                    return iRouteNode;
                }

                piTail++;
                iEntryCount++;
            }
        }
    }

    return -1;
}

// Address: 0x0007DFF5
// Address: 0x0007DFF5
int TraceNodeRouteFromEntry(NodeMapRecord *pMap, int *pQueueEntry)
{
    LOG_INCOMPLETE_FUNCTION()

    int iNode = -1;

    if (iNodeRouteTraceGate1F2898 == 1)
    {
        iNodePathNeedsJump1A4F47 = 0;
        iNodePathNeedsClimb1A4F4B = 0;
        return -1;
    }

    while (pQueueEntry > piNodeScratchIndex1A4F53)
    {
        iNode = *(int16_t *)pQueueEntry;
        pQueueEntry = FindNodeRouteParentEntry(pMap, pQueueEntry - 1, iNode, (*pQueueEntry >> 16) - 1);

        if (pQueueEntry == NULL)
        {
            iNodePathNeedsJump1A4F47 = 0;
            iNodePathNeedsClimb1A4F4B = 0;
            return -1;
        }
    }

    if (iNode == -1)
    {
        iNodePathNeedsJump1A4F47 = 0;
        iNodePathNeedsClimb1A4F4B = 0;
    }

    return iNode;
}

// Address: 0x0007E0C9
int *FindNodeRouteParentEntry(NodeMapRecord *pMap, int *pQueueEntry, int iChildNodeIndex, int iParentLevel)
{
    LOG_INCOMPLETE_FUNCTION()

    int *pParentEntry;
    int iBestRouteDistance;
    int iRouteDistance;

    iBestRouteDistance = NODE_PARENT_START_DISTANCE;
    pParentEntry = NULL;
    iNodePathNeedsJump1A4F47 = 0;
    iNodePathNeedsClimb1A4F4B = 0;

    while (pQueueEntry >= piNodeScratchIndex1A4F53)
    {
        if ((*pQueueEntry >> 16) == iParentLevel)
        {
            iRouteDistance = FindNodeRouteDistance(pMap, *(int16_t *)pQueueEntry, iChildNodeIndex);
            if (iRouteDistance != 0)
            {
                if ((iRouteDistance & NODE_ROUTE_DISTANCE_MASK) < iBestRouteDistance)
                {
                    iBestRouteDistance = iRouteDistance & NODE_ROUTE_DISTANCE_MASK;
                    pParentEntry = pQueueEntry;
                    if ((iRouteDistance & NODE_ROUTE_JUMP_FLAG) != 0)
                    {
                        iNodePathNeedsJump1A4F47 = TRUE;
                    }
                    if ((iRouteDistance & NODE_ROUTE_CLIMB_FLAG) != 0)
                    {
                        iNodePathNeedsClimb1A4F4B = TRUE;
                    }
                }
            }
        }
        pQueueEntry--;
    }

    return pParentEntry;
}

// Address: 0x0007E199
int FindNodeRouteDistance(NodeMapRecord *pMap, int iNodeIndex, int iTargetNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvNode;
    int iRouteIndex;

    if (pMap == NULL || iNodeIndex > pMap->iNodeCount || iTargetNodeIndex > pMap->iNodeCount)
    {
        return 0;
    }

    pvNode = pMap->rgpvNodes[iNodeIndex];

    for (iRouteIndex = 0; ; iRouteIndex++)
    {
        if (pvNode->bRouteCount <= iRouteIndex)
        {
            return 0;
        }
        if (pvNode->rgRoutes[iRouteIndex].iNodeIndex == iTargetNodeIndex)
        {
            break;
        }
    }

    return (unsigned short)pvNode->rgRoutes[iRouteIndex].wRouteDistance;
}

// Address: 0x0007D3B0
int FindNearestNodeInNodeMap(NodeMapRecord *pMap, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBestNode = -1;
    int iBestDistance;
    NodeRecord *pvNode;
    int iNodeIndex;
    int iNodeDistance;

    iBestDistance = NODE_LOOKUP_START_DISTANCE;
    iBestNode = -1;

    pvCurrentNodeMap1A4F43 = NULL;

    if (pMap != NULL && pMap->bDisabled == 0)
    {
        for (iNodeIndex = 0; iNodeIndex < pMap->iNodeCount; iNodeIndex++)
        {
            pvNode = pMap->rgpvNodes[iNodeIndex];

            iNodeDistance = abs(iX - (unsigned short)pvNode->recPosition.wX)
                          + abs(iY - pvNode->recPosition.wY)
                          + abs(iZ - (unsigned short)pvNode->recPosition.wZ);

            if (iNodeDistance < iBestDistance)
            {
                if (iNodeDistance < NODE_NEAR_DISTANCE)
                {
                    pvCurrentNodeMap1A4F43 = pMap;
                    return iNodeIndex;
                }

                iBestDistance = iNodeDistance;
                iBestNode = iNodeIndex;
            }
        }
    }

    if (iBestNode == -1)
    {
        pvCurrentNodeMap1A4F43 = NULL;
        return -1;
    }

    pvCurrentNodeMap1A4F43 = pMap;
    return iBestNode;
}

// Address: 0x0007E5A5
int IsObjectTurnedAwayFromPlayer(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvDestinationNode;
    int *piPositionBlock;
    IntPoint recNode;
    IntPoint recObject;
    IntPoint recPlayer;
    int iBaseAngle;

    if (pvObject->pvNodeMap == NULL || pvObject->iDestinationNodeIndex == -1 || iPlayerState1DEA10 == 0)
    {
        return TRUE;
    }

    if (pvObject->iDestinationNodeIndex < 0 || pvObject->iDestinationNodeIndex >= pvObject->pvNodeMap->iNodeCount)
    {
        return TRUE;
    }

    pvDestinationNode = pvObject->pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];
    recNode.iX = (unsigned short)pvDestinationNode->recPosition.wX;
    recNode.iY = pvDestinationNode->recPosition.wY;
    recNode.iZ = (unsigned short)pvDestinationNode->recPosition.wZ;
    (void)recNode.iX;
    (void)recNode.iY;
    (void)recNode.iZ;

    piPositionBlock = GetMapPositionBlock(pvObject);
    recObject.iX = piPositionBlock[0] >> 8;
    recObject.iY = piPositionBlock[1] >> 8;
    recObject.iZ = piPositionBlock[2] >> 8;

    piPositionBlock = GetMapPositionBlock(pvPlayerObject);
    recPlayer.iX = piPositionBlock[0] >> 8;
    recPlayer.iY = piPositionBlock[1] >> 8;
    recPlayer.iZ = piPositionBlock[2] >> 8;

    if (Distance(recObject.iX - recPlayer.iX, recObject.iY - recPlayer.iY, recObject.iZ - recPlayer.iZ) > iGameDialogRadius)
    {
        return TRUE;
    }

    iBaseAngle = AngleFromPositionDelta(recObject.iX - recPlayer.iX, recPlayer.iZ - recObject.iZ);

    return abs(AngleDifference(pvObject->recAngle.iY, iBaseAngle)) >= 256;
}

// Address: 0x0007F6FB
int TurnToNode(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;
    NodeRecord *pvNode;
    int iNodeAngle;

    if (pvNodeMap == NULL)
    {
        return FALSE;
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    iNodeAngle = -AngleFromPositionDelta(((unsigned short)pvNode->recPosition.wX << 8) - pvObject->recPosition.iX,
                                         ((unsigned short)pvNode->recPosition.wZ << 8) - pvObject->recPosition.iZ) & 0x7FF;

    return (int)turntoangle(pvObject, iNodeAngle);
}

// Address: 0x0007FF0D
int MoveObjectToNodeWithinMovementStep(ObjectRecord *pvObject, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;
    NodeRecord *pvNode;

    if (pvNodeMap == NULL)
    {
        return TRUE;
    }

    if (ValidateObjectNodeMap(pvObject) == FALSE)
    {
        return FALSE;
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    return MoveObjectToPositionWithinMovementStep(pvObject, (unsigned short)pvNode->recPosition.wX << 8,
                                                  (unsigned short)pvNode->recPosition.wZ << 8);
}

// Address: 0x0007FFA2
int AtNodePos(ObjectRecord *pvObject, int iX, int iZ, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStepSpeed;
    int iLength;

    iStepSpeed = (int)GetMovementSpeed(pvObject);

    if (iStepSpeed == 0)
    {
        iStepSpeed = FindLowestFamilyMoveSpeed(pvObject);
    }

    iStepSpeed += 2;

    iLength = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);

    iStepSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * (iStepSpeed << 8)) >> 8;

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        DebugPrint5E89E("AtNodePos( 0x%p, %d, %d, %d ) Speed %d(%d) length %d(%d)", pvObject, iX, iZ, iMode,
                        iStepSpeed >> 8, iStepSpeed, iLength >> 8, iLength);
    }

    return (iLength - iMode) <= iStepSpeed;
}

// Address: 0x00080191
int IsObjectAtNodeWithinStep(ObjectRecord *pvObject, int iNodeIndex, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;
    NodeRecord *pvNode;

    if (pvNodeMap == NULL)
    {
        return TRUE;
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    return AtNodePos(pvObject, (unsigned short)pvNode->recPosition.wX << 8,
                     (unsigned short)pvNode->recPosition.wZ << 8, iMode);
}

// Address: 0x00080861
// Address: 0x00080861
int IsPositionInObjectSight(ObjectRecord *pvObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPositionBlock;
    IntPoint recStart;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    CollisionList *pvList;
    int iListIndex;

    piPositionBlock = GetMapPositionBlock(pvObject);
    recStart.iX = piPositionBlock[0];
    recStart.iY = piPositionBlock[1];
    recStart.iZ = piPositionBlock[2];

    if (Distance(recStart.iX - iX, recStart.iY - iY, recStart.iZ - iZ) > NODE_POSITION_SIGHT_RANGE)
    {
        return FALSE;
    }

    recPositionStart.iX = recStart.iX >> 8;
    recPositionStart.iY = recStart.iY >> 8;
    recPositionStart.iZ = recStart.iZ >> 8;
    recPositionEnd.iX = iX >> 8;
    recPositionEnd.iY = iY >> 8;
    recPositionEnd.iZ = iZ >> 8;

    for (iListIndex = 0; ; iListIndex++)
    {
        if (iListIndex >= iCollisionListCount1DDEE0)
        {
            return TRUE;
        }

        if (rgbPreCollideType1DD8D8[iListIndex] == 16)
        {
            if (rgpvPreCollideFirstObject1DD998[iListIndex] == pvObject || rgpvPreCollideFirstObject1DD998[iListIndex] == pvPlayerObject
                || (intptr_t)&pvObject->recAnimation == rgptrCollisionListIndex1DDCD8[iListIndex])
            {
                continue;
            }
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex], &recPositionStart.iX, &recPositionEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1 && rgpvPreCollideFirstObject1DD998[iListIndex] != pvObject)
        {
            return FALSE;
        }
    }
}

// Address: 0x00081364
// Address: 0x00081364
int FindDestinationNodeNearObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap = pvObject->pvNodeMap;
    int iNodeIndex;

    (void)pvNodeMap;

    ClearNodeTags(pvObject);
    iNodeIndex = FindFreeNodeNearObject(pvObject);

    pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;

    if (pvCurrentNodeMap1A4F43 == NULL || iNodeIndex == -1)
    {
        return FALSE;
    }

    SetDestinationNode(pvObject, iNodeIndex);
    return TRUE;
}

// Address: 0x00080072
void ShowNodeAndNeighbourMarkers80072(struct NodeMapRecord *pvNodeMapRecord, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvNode;
    NodeRecord *pvNeighbourNode;
    int iRoute;

    if (pvNodeMapRecord != NULL)
    {
        ShowNodeMarker8012B(pvNodeMapRecord, iNodeIndex);
        pvNode = pvNodeMapRecord->rgpvNodes[iNodeIndex];

        for (iRoute = 0; iRoute < (int)pvNode->bRouteCount; ++iRoute)
        {
            pvNeighbourNode = pvNodeMapRecord->rgpvNodes[pvNode->rgRoutes[iRoute].iNodeIndex];
            ShowMarkerB829A((unsigned short)pvNeighbourNode->recPosition.wX, pvNeighbourNode->recPosition.wY - 16, NODE_MARKER_MODE_ROUTE_NEIGHBOUR,
                            (unsigned short)pvNeighbourNode->recPosition.wZ, -1, 1, 256);
        }
    }
}

// Address: 0x0008012B
void ShowNodeMarker8012B(struct NodeMapRecord *pvNodeMapRecord, int iNodeIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvNode;

    if (pvNodeMapRecord != NULL)
    {
        pvNode = pvNodeMapRecord->rgpvNodes[iNodeIndex];
        ShowMarkerB829A((unsigned short)pvNode->recPosition.wX, pvNode->recPosition.wY - 16, NODE_MARKER_MODE_CURRENT_NODE,
                        (unsigned short)pvNode->recPosition.wZ, -1, 1, 256);
    }
}

