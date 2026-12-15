
#include "redguard.h"
#include "map.h"

#include "3dfx.h"
#include "3dlib.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "animate.h"
#include "camera.h"
#include "codeobj.h"
#include "combat.h"
#include "dialog.h"
#include "effects.h"
#include "fx.h"
#include "fxlights.h"
#include "gentask.h"
#include "item.h"
#include "lightobj.h"
#include "log.h"
#include "main.h"
#include "mapfam.h"
#include "memory.h"
#include "message.h"
#include "nodeput.h"
#include "obj_fman.h"
#include "object.h"
#include "particle.h"
#include "player.h"
#include "pvolist.h"
#include "rai.h"
#include "rain.h"
#include "rope.h"
#include "rtx.h"
#include "shell.h"
#include "surface.h"
#include "system.h"
#include "task.h"
#include "vector.h"
#include "weaponai.h"
#include "xngine.h"

// Address: 0x001A37AE
MapSystemState recMapSystemState1A37AE;

// Address: 0x001A377E
int iMapRemapQueueCount;

// Address: 0x001A3786
unsigned short *rgwMapGridCell;

// Address: 0x001A3782
ObjectRecord **rgpvMapRemapQueue;

// Address: 0x001A378A
MapGridRecord **rgpvMapGridChain;

// Address: 0x001A378E
int iMapGridCount;

// Address: 0x001A3792
int iMapGridNextFree;

// Address: 0x001A3796
unsigned short *pwMapGridRemapActiveCell1A3796;

MapQueryPosition recMapQueryPosition1A379A;

// Address: 0x001A37A2
int iMapPlaneDepth1A37A2 = 3000;

// Address: 0x001A37A6
int iUnknown1A37A6;

// Address: 0x001A37AA
int bMapChainFlaggedObjectsOnly1A37AA;


int iMapTotalObjectCount1DE294;  // Address: 0x001DE294
int iMapChainObjectCount1DE298;  // Address: 0x001DE298
int iMapFlaggedObjectCount1DE29C;  // Address: 0x001DE29C
int iCombatChainCount1DE2A0;  // Address: 0x001DE2A0
int iRopeChainCount1DE2A4;  // Address: 0x001DE2A4
int iCodeChainCount1DE2A8;  // Address: 0x001DE2A8

// Address: 0x001DE2B0
unsigned short *pwMapGridCellEnd;

// Address: 0x000466FC
intptr_t GetAttribute(ObjectRecord *pvObject, int iFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyRecord *pvFamily = pvObject->pvFamily;

    if (pvFamily != NULL)
    {
        return pvFamily->rgFlag[iFlag];
    }

    return 0;
}

// Address: 0x00046666
intptr_t SetAttribute(ObjectRecord *pvObject, int iFlag, char bValue)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyRecord *pvFamily = pvObject == NULL ? NULL : pvObject->pvFamily;

    if (pvFamily != NULL)
    {
        pvFamily->rgFlag[iFlag] = bValue;

        if (iFlag == 44 && IsDead(pvObject) != 0)
        {
            SetDialogMapFlag(pvObject, bValue);
        }

        if (iFlag == 6)
        {
            pvFamily->Flags.bFlag6Mirror = bValue;
        }

        if (iFlag == 1)
        {
            pvFamily->Flags.bFlag1Mirror = bValue;
        }
    }

    return 0;
}

// Address: 0x00046742
intptr_t IsDead(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return (pvObject == pvPlayerObject && iPlayerFlag1A38B1 != 0)
        || pvObject->bAiType == 8;
}

// Address: 0x0004679A
void MarkObjectDead(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject != NULL)
    {
        pvObject->bAiType = 8;
    }
}

// Address: 0x00077794
int SetDialogMapFlag(ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    ClearNodeTags(pvObject);

    pvObject->pvCombat->iDeadPanicGroup = iValue;

    return iValue;
}

// Address: 0x000777C9
int GetDialogMapFlag(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iDeadPanicGroup;
}

// Address: 0x0009C1BA
void ClearMapFlags(void)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMap = recMapSystemState1A37AE.pvMapChainHead;

    while (pvMap != NULL)
    {
        if (pvMap->pvFamily->Flags.bFlag75 != 0)
        {
            SetAttribute(pvMap, 117, 0);
        }

        pvMap = pvMap->pLast;
    }
}

// Address: 0x0003B553
int ProjectObjectPositionToScreen(ObjectRecord *pvObject, int *piScreenX, int *piScreenY, int *piScreenBottomY)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];
    IntPoint recPosition;
    int iBottomOffset;
    int iHeightOffset;
    IntPointXY recScreenPosition;

    iBottomOffset = pvObject->recSize.recMin.iY << 8;
    iHeightOffset = pvObject->pvFamily->Flags.bFlag36;
    if (iHeightOffset != 0)
    {
        iHeightOffset = 500 * (iHeightOffset - 127);
    }
    iBottomOffset += iHeightOffset;

    memset(rgfMatrix, 0, sizeof(rgfMatrix));
    SubtractVectors(&recPosition.iX, (int *)&pvObject->recPosition, (int *)&recCameraState1DE95C.recSceneState.recPosition);
    BuildCameraMatrix(recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY, 0, rgfMatrix);
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, rgfMatrix);

    recScreenPosition.iX = (int)((float)(perhaps_recPerspectiveScale2009E8.iX * recPosition.iX / recPosition.iZ) + flt3dfxCenterX2C21F8);
    recScreenPosition.iY = (int)((float)(perhaps_recPerspectiveScale2009E8.iY * recPosition.iY / recPosition.iZ) + flt3dfxCenterY2C21FC);
    *piScreenBottomY = (int)((float)(perhaps_recPerspectiveScale2009E8.iY * (recPosition.iY - iBottomOffset) / recPosition.iZ) + flt3dfxCenterY2C21FC);

    recScreenPosition.iX = TEXT_LAYOUT_WIDTH * recScreenPosition.iX / rec3dfxBoardSize1A7DE8.iWidth;
    recScreenPosition.iY = TEXT_LAYOUT_HEIGHT * recScreenPosition.iY / rec3dfxBoardSize1A7DE8.iHeight;
    *piScreenBottomY = TEXT_LAYOUT_HEIGHT * *piScreenBottomY / rec3dfxBoardSize1A7DE8.iHeight;
    *piScreenX = recScreenPosition.iX;
    *piScreenY = recScreenPosition.iY;

    return recScreenPosition.iY;
}

// Address: 0x0003B6C2
ObjectRecord *SpawnObjectFromScriptFile(char *strFileName, int iUnused, int *rgPosition, int *rgAngles)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iUnused;

    ObjectRecord *pvObject = AllocateMemory(sizeof(ObjectRecord));

    memset(pvObject, 0, sizeof(ObjectRecord));
    InitObjectRecord(pvObject);

    memcpy(&pvObject->recPosition.iX, rgPosition, 3 * sizeof(int));
    memcpy(&pvObject->recLocation.iX, &pvObject->recPosition.iX, 3 * sizeof(int));
    SetObjectStartAngles(pvObject, rgAngles);

    recMapSystemState1A37AE.iTotalObjects++;
    recMapSystemState1A37AE.iTotalObjectBytes += (int)sizeof(ObjectRecord);

    if (bRaiSystemOpen1A640A != 0)
    {
        OpenRAIObject(strFileName, pvObject, -1, TRUE);
    }
    else
    {
        OpenAi(strFileName, pvObject);
    }

    if (bRaiSystemOpen1A640A != 0)
    {
        OpenRaiAnimation(strFileName, pvObject);
    }
    else
    {
        OpenAiAnim(strFileName, pvObject);
    }

    pvObject->bActive = 0;
    AddObjectToMapRemapQueue(pvObject);
    pwMapGridRemapActiveCell1A3796 = NULL;
    pvObject->iId = 0;
    pvObject->iMapGridIndex = 0;

    return pvObject;
}

// Address: 0x0003B8DD
void OpenMapSystem(int iGridCount)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "OpenMapSystem(%d) Opening the map system", iGridCount);

    CloseMapSystem();

    rgwMapGridCell = (unsigned short *)AllocateMemory(MAP_GRID_CELL_ARRAY_SIZE);
    pwMapGridCellEnd = rgwMapGridCell + MAP_GRID_CELL_COUNT - 1;
    memset(rgwMapGridCell, 0, MAP_GRID_CELL_ARRAY_SIZE);

    rgpvMapRemapQueue = (ObjectRecord **)AllocateMemory(iSystemMaxRemapObjects * (int)sizeof(ObjectRecord *));
    memset(rgpvMapRemapQueue, 0, iSystemMaxRemapObjects * (int)sizeof(ObjectRecord *));

    rgpvMapGridChain = (MapGridRecord **)AllocateMemory((iGridCount + 1) * (int)sizeof(MapGridRecord *));
    iMapGridCount = iGridCount + 1;
    iMapGridNextFree = 1;
    memset(rgpvMapGridChain, 0, iMapGridCount * (int)sizeof(MapGridRecord *));

    recMapSystemState1A37AE.bEntireMapBuilt = 0;

    iMapPlaneDepth1A37A2 = abs(recXngineClipPlanes2009F0.iBackPlaneSHL8 - recXngineClipPlanes2009F0.iFrontPlaneSHL8) >> 8;

    ResetMapSystem();

    Log("GENERAL.LOG", "OpenMapSystem(%d) Finished", iGridCount);
}

// Address: 0x0003D4EA
int ResetMapSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    recMapSystemState1A37AE.pvMapChainHead = NULL;
    recMapSystemState1A37AE.pvStaticChainHead = NULL;
    recMapSystemState1A37AE.pvLightChainHead = NULL;
    recMapSystemState1A37AE.pvFlatChainHead = NULL;
    recMapSystemState1A37AE.pvCodeChainHead = NULL;
    pvMapRopeChain1A41D7 = NULL;
    pvCombatChainHead1A4E2D = NULL;
    pwMapGridRemapActiveCell1A3796 = NULL;
    recMapSystemState1A37AE.bEntireMapBuilt = 0;
    recMapSystemState1A37AE.bSaveGameMapBuild = 0;

    int iResult = 0;

    if (rgpvMapRemapQueue != NULL)
    {
        for (int i = 0; i < iSystemMaxRemapObjects; i++)
        {
            rgpvMapRemapQueue[i] = NULL;
        }

        iResult = iSystemMaxRemapObjects;
        iMapRemapQueueCount = 0;
    }

    return iResult;
}

// Address: 0x0003BEED
void GrowMapGridChain(int iExtraGrids)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMapGridChain != NULL)
    {
        MapGridRecord **rgpvOldChain = rgpvMapGridChain;

        rgpvMapGridChain = (MapGridRecord **)AllocateMemory((iExtraGrids + iMapGridCount) * (int)sizeof(MapGridRecord *));
        memset(rgpvMapGridChain, 0, (iExtraGrids + iMapGridCount) * (int)sizeof(MapGridRecord *));
        memcpy(rgpvMapGridChain, rgpvOldChain, iMapGridCount * (int)sizeof(MapGridRecord *));
        iMapGridCount += iExtraGrids;
        FreeMemory(rgpvOldChain);
    }
    else
    {
        rgpvMapGridChain = (MapGridRecord **)AllocateMemory(iExtraGrids * (int)sizeof(MapGridRecord *));
        memset(rgpvMapGridChain, 0, iExtraGrids * (int)sizeof(MapGridRecord *));
        iMapGridCount = iExtraGrids;
        iMapGridNextFree = 1;
    }
}

// Address: 0x0003BD69
int AllocateMapGrid()
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMapGridChain == NULL)
    {
        GrowMapGridChain(1000);
    }

    if (iMapGridNextFree >= iMapGridCount)
    {
        GrowMapGridChain(1000);
    }

    MapGridRecord *pvGrid = (MapGridRecord *)AllocateMemory(sizeof(MapGridRecord));
    pvGrid->pvObjectChainHead = NULL;
    pvGrid->pvStaticChainHead = NULL;
    pvGrid->pvLightChainHead = NULL;
    pvGrid->pvFlatChainHead = NULL;
    pvGrid->pvCodeChainHead = NULL;

    while (rgpvMapGridChain[iMapGridNextFree] != NULL)
    {
        iMapGridNextFree++;

        if (iMapGridNextFree >= iMapGridCount)
        {
            GrowMapGridChain(1000);
        }
    }

    rgpvMapGridChain[iMapGridNextFree] = pvGrid;
    iMapGridNextFree++;

    return iMapGridNextFree - 1;
}

// Address: 0x0003C069
MapStaticRecord *AllocateMapStaticInGrid(int iGridIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iGridIndex >= iMapGridCount || iGridIndex <= 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "map.c");
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGridIndex];

    if (pvGrid == NULL)
    {
        return NULL;
    }

    MapStaticRecord *pvStatic = (MapStaticRecord *)AllocateMemory(sizeof(MapStaticRecord));
    memset(pvStatic, 0, sizeof(MapStaticRecord));
    pvStatic->pvAnimation = NULL;
    pvStatic->pNext = pvGrid->pvStaticChainHead;
    pvStatic->pLast = pvGrid->pvStaticChainHead;
    pvGrid->pvStaticChainHead = pvStatic;

    return pvStatic;
}

// Address: 0x0003C1DD
MapLightRecord *AllocateMapLightInGrid(int iGridIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iGridIndex >= iMapGridCount || iGridIndex <= 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "map.c");
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGridIndex];

    if (pvGrid == NULL)
    {
        return NULL;
    }

    MapLightRecord *pvLight = (MapLightRecord *)AllocateMemory(sizeof(MapLightRecord));
    memset(pvLight, 0, sizeof(MapLightRecord));
    pvLight->pNext = pvGrid->pvLightChainHead;
    pvLight->ptrLastChain = (intptr_t)pvGrid->pvLightChainHead;
    pvGrid->pvLightChainHead = pvLight;

    return pvLight;
}

// Address: 0x0003C292
MapStaticRecord *AllocateMapStatic(unsigned short iPositionX, unsigned short iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned short *pwCell = rgwMapGridCell + ((iPositionZ & 0xFE00) >> 2) + (iPositionX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "map.c");
        SysExit(117);
    }

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    return AllocateMapStaticInGrid(*pwCell);
}

// Address: 0x0003C47E
MapLightRecord *AllocateMapLight(unsigned short iPositionX, unsigned short iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned short *pwCell = rgwMapGridCell + ((iPositionZ & 0xFE00) >> 2) + (iPositionX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "map.c");
        SysExit(117);
    }

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    return AllocateMapLightInGrid(*pwCell);
}

// Address: 0x0003C522
void RemapObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPredecessor = NULL;

    if (pvObject != NULL && bShellOpen1A6448 == FALSE && pvObject->bActive == 0)
    {
        IntPointXZ recCell;

        if (HasPositionBlock(pvObject) != 0)
        {
            int *piPosition = GetMapPositionBlock(pvObject);

            recCell.iX = (unsigned short)(piPosition[0] >> 8);
            recCell.iZ = (unsigned short)(piPosition[2] >> 8);
        }
        else
        {
            recCell.iX = (unsigned short)(pvObject->recPosition.iX >> 8);
            recCell.iZ = (unsigned short)(pvObject->recPosition.iZ >> 8);
        }

        unsigned short *pwCell = rgwMapGridCell + ((recCell.iZ & 0xFE00) >> 2) + (recCell.iX >> 9);

        if (pvObject->iMapGridIndex != 0 && *pwCell == pvObject->iMapGridIndex)
        {
            return;
        }

        if (*pwCell == 0)
        {
            *pwCell = (unsigned short)AllocateMapGrid();
        }

        if (pvObject->iMapGridIndex < 0 || pvObject->iMapGridIndex > iMapGridCount)
        {
            ErrorLog("RemapObject( %p ) Exit, bad grid index of %d encountered, total grids %d",
                pvObject, pvObject->iMapGridIndex, iMapGridCount);
            pvObjectAddress = pvObject;
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "map.c");
            SysExit(119);
        }

        if (pvObject->iMapGridIndex != 0)
        {
            MapGridRecord *pvGrid = rgpvMapGridChain[pvObject->iMapGridIndex];

            for (ObjectRecord *pvWalk = pvGrid->pvObjectChainHead; pvWalk != NULL; pvWalk = pvWalk->pNext)
            {
                if (pvWalk == pvObject)
                {
                    if (pvPredecessor != NULL)
                    {
                        pvPredecessor->pNext = pvObject->pNext;
                    }
                    else
                    {
                        pvGrid->pvObjectChainHead = pvObject->pNext;
                    }

                    break;
                }

                pvPredecessor = pvWalk;
            }
        }

        pvObject->iMapGridIndex = *pwCell;

        MapGridRecord *pvNewGrid = rgpvMapGridChain[pvObject->iMapGridIndex];
        pvObject->pNext = pvNewGrid->pvObjectChainHead;
        pvNewGrid->pvObjectChainHead = pvObject;

        int iDistance = Distance(recCameraState1DE95C.recSceneState.recPosition.iX - pvObject->recPosition.iX, 0,
            recCameraState1DE95C.recSceneState.recPosition.iZ - pvObject->recPosition.iZ) >> 8;

        if (iDistance > 3584)
        {
            pwMapGridRemapActiveCell1A3796 = NULL;
        }
    }
}

// Address: 0x0003C752
void UnmapObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvPredecessor = NULL;

    if (bShellOpen1A6448 == FALSE && pvObject != NULL && pvObject->bActive == 0 && pvObject->iMapGridIndex != 0)
    {
        if (pvObject->iMapGridIndex < 0 || pvObject->iMapGridIndex > iMapGridCount)
        {
            ErrorLog("UnmapObject( %p ) Exit, bad grid index of %d encountered, total grids %d",
                pvObject, pvObject->iMapGridIndex, iMapGridCount);
            pvObjectAddress = pvObject;
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "map.c");
            SysExit(119);
        }

        MapGridRecord *pvGrid = rgpvMapGridChain[pvObject->iMapGridIndex];

        for (ObjectRecord *pvWalk = pvGrid->pvObjectChainHead; pvWalk != NULL; pvWalk = pvWalk->pNext)
        {
            if (pvWalk == pvObject)
            {
                if (pvPredecessor != NULL)
                {
                    pvPredecessor->pNext = pvObject->pNext;
                }
                else
                {
                    pvGrid->pvObjectChainHead = pvObject->pNext;
                }

                break;
            }

            pvPredecessor = pvWalk;
        }

        pvObject->pNext = NULL;
        pvObject->iMapGridIndex = 0;
        pwMapGridRemapActiveCell1A3796 = NULL;
    }
}

// Address: 0x0003CB2C
void BuildMapChainAtPosition(int iWorldX, int iWorldZ, int iSceneAngleY)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWindowColumns = MAP_WINDOW_CELL_COUNT;
    int iWindowRows = MAP_WINDOW_CELL_COUNT;
    unsigned short *pwWindowCell;
    unsigned short *pwCell;
    int iColumn;
    int iRow;

    (void)iSceneAngleY;

    recMapQueryPosition1A379A.iX = iWorldX;
    recMapQueryPosition1A379A.iZ = iWorldZ;
    recMapSystemState1A37AE.bEntireMapBuilt = FALSE;

    iWorldX -= MAP_WINDOW_QUERY_MARGIN;

    if (iWorldX < 0)
    {
        iWorldX = 0;
    }
    else if (iWorldX + 2 * MAP_WINDOW_QUERY_MARGIN > MAP_GRID_COORDINATE_MAX)
    {
        iWorldX = MAP_GRID_COORDINATE_MAX - 2 * MAP_WINDOW_QUERY_MARGIN;
    }

    iWorldZ -= MAP_WINDOW_QUERY_MARGIN;

    if (iWorldZ < 0)
    {
        iWorldZ = 0;
    }
    else if (iWorldZ + 2 * MAP_WINDOW_QUERY_MARGIN > MAP_GRID_COORDINATE_MAX)
    {
        iWorldZ = MAP_GRID_COORDINATE_MAX - 2 * MAP_WINDOW_QUERY_MARGIN;
    }

    if (iWindowColumns > 0 && iWindowRows > 0)
    {
        pwWindowCell = rgwMapGridCell + ((iWorldZ & 0xFE00) >> 2) + (iWorldX >> 9);

        if (pwWindowCell > pwMapGridCellEnd)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "map.c");
            SysExit(117);
        }

        if (pwWindowCell == pwMapGridRemapActiveCell1A3796)
        {
            return;
        }

        pwMapGridRemapActiveCell1A3796 = pwWindowCell;
        BuildMapRopeChainNearCamera();

        recMapSystemState1A37AE.pvMapChainHead = NULL;
        recMapSystemState1A37AE.pvStaticChainHead = NULL;
        recMapSystemState1A37AE.pvLightChainHead = NULL;
        recMapSystemState1A37AE.pvFlatChainHead = NULL;
        recMapSystemState1A37AE.pvCodeChainHead = NULL;
        iUnknown1A37A6 = 1;

        iWindowRows -= 2;

        pwCell = pwWindowCell + 1;

        for (iColumn = 1; iColumn < iWindowColumns - 1; iColumn++)
        {
            if (*pwCell != 0)
            {
                AppendMapGridChain(*pwCell, FALSE);
            }

            pwCell++;
        }

        pwCell = pwWindowCell + MAP_WINDOW_ROW_STRIDE;

        for (iRow = 0; iRow < iWindowRows; iRow++)
        {
            unsigned short *pwRowCell = pwCell;

            for (iColumn = 0; iColumn < iWindowColumns; iColumn++)
            {
                if (*pwCell != 0)
                {
                    if (iColumn == 0 || iColumn == iWindowColumns - 1)
                    {
                        AppendMapGridChain(*pwCell, FALSE);
                    }
                    else
                    {
                        AppendMapGridChain(*pwCell, TRUE);
                    }
                }

                pwCell++;
            }

            pwCell = pwRowCell + MAP_WINDOW_ROW_STRIDE;
        }

        pwCell++;

        for (iColumn = 1; iColumn < iWindowColumns - 1; iColumn++)
        {
            if (*pwCell != 0)
            {
                AppendMapGridChain(*pwCell, FALSE);
            }

            pwCell++;
        }

        if (pvActiveObjectChain1A3741 != NULL)
        {
            if (recMapSystemState1A37AE.pvMapChainHead != NULL)
            {
                recMapSystemState1A37AE.pvMapChainTail->pLast = pvActiveObjectChain1A3741;
            }
            else
            {
                recMapSystemState1A37AE.pvMapChainHead = pvActiveObjectChain1A3741;
            }
        }

        pvCombatChainHead1A4E2D = NULL;
        iCombatChainCount1F0584 = 0;

        for (ObjectRecord *pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
        {
            CombatRecord *pvCombat = pvObject->pvCombat;

            if (pvCombat != NULL)
            {
                pvCombat->pNext = pvCombatChainHead1A4E2D;
                pvCombatChainHead1A4E2D = pvCombat;
                iCombatChainCount1F0584++;
            }
        }
    }
    else
    {
        recMapSystemState1A37AE.pvMapChainHead = pvActiveObjectChain1A3741;
        recMapSystemState1A37AE.pvStaticChainHead = NULL;
        recMapSystemState1A37AE.pvLightChainHead = NULL;
        recMapSystemState1A37AE.pvFlatChainHead = NULL;
        recMapSystemState1A37AE.pvCodeChainHead = NULL;
        pvMapRopeChain1A41D7 = NULL;
    }
}

// Address: 0x0003D244
MapStaticRecord *BuildMapStaticFromAnimation(AnimationRecord *pvAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStatic = AllocateMapStatic((unsigned short)(int)pvAnimation->recPosition.fltX,
        (unsigned short)(int)pvAnimation->recPosition.fltZ);

    pvStatic->pvDataBlock = GetResourceSubBlockByName((char *)pvAnimation->pvSubBlock);
    pvStatic->recPosition.iX = (int)pvAnimation->recPosition.fltX;
    pvStatic->recPosition.iY = (int)pvAnimation->recPosition.fltY;
    pvStatic->recPosition.iZ = (int)pvAnimation->recPosition.fltZ;
    SetIdentityMatrix((float *)pvStatic->rgiMatrix1C);
    RotateMatrixY((float *)pvStatic->rgiMatrix1C, (-pvAnimation->recAngle.iY) & 0x7FF);
    RotateMatrixX((float *)pvStatic->rgiMatrix1C, (-pvAnimation->recAngle.iX) & 0x7FF);
    RotateMatrixZ((float *)pvStatic->rgiMatrix1C, (-pvAnimation->recAngle.iZ) & 0x7FF);
    recMapSystemState1A37AE.iTotalStatics++;
    recMapSystemState1A37AE.iTotalStaticBytes += MAP_STATIC_RECORD_SIZE;

    return pvStatic;
}

// Address: 0x0003D339
// Address: 0x0003D339
void AddObjectToMapRemapQueue(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (iMapRemapQueueCount == 0)
    {
        rgpvMapRemapQueue[0] = pvObject;
        iMapRemapQueueCount++;
        return;
    }

    for (i = 0; i < iMapRemapQueueCount; i++)
    {
        if (rgpvMapRemapQueue[i] == pvObject)
        {
            return;
        }
    }

    if (iMapRemapQueueCount < iSystemMaxRemapObjects)
    {
        rgpvMapRemapQueue[iMapRemapQueueCount] = pvObject;
        iMapRemapQueueCount++;
    }
    else
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "map.c");
        SysExit(196);
    }
}

// Address: 0x0003D3FC
// Address: 0x0003D3FC
void RemoveObjectFromRemapQueue(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (iMapRemapQueueCount != 0)
    {
        for (i = 0; i < iMapRemapQueueCount; i++)
        {
            if (rgpvMapRemapQueue[i] == pvObject)
            {
                rgpvMapRemapQueue[i] = NULL;
            }
        }
    }
}

// Address: 0x0003D466
int RemapQueuedObjects()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (iMapRemapQueueCount != 0)
    {
        int i = 0;

        for (; i < iMapRemapQueueCount; i++)
        {
            if (rgpvMapRemapQueue[i] != NULL)
            {
                RemapObject(rgpvMapRemapQueue[i]);
            }

            rgpvMapRemapQueue[i] = NULL;
        }

        iResult = i;
        iMapRemapQueueCount = 0;
    }

    return iResult;
}

// Address: 0x0003A9EB
void FreeMapStatic(void *pvStatic)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvStatic != NULL)
    {
        recMapSystemState1A37AE.iTotalStatics--;
        recMapSystemState1A37AE.iTotalStaticBytes -= MAP_STATIC_RECORD_SIZE;
    }
}

// Address: 0x0003A9BE
void FreeMapLight(void *pvLight)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvLight != NULL)
    {
        recMapSystemState1A37AE.iTotalLights--;
        recMapSystemState1A37AE.iTotalLightBytes -= MAP_LIGHT_RECORD_SIZE;
    }
}

// Address: 0x0003A991
void FreeMapFlat(void *pvFlat)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvFlat != NULL)
    {
        recMapSystemState1A37AE.iTotalFlats--;
        recMapSystemState1A37AE.iTotalFlatBytes -= MAP_FLAT_RECORD_SIZE;
    }
}

// Address: 0x00083CC5
void FreeMapCode(CodeRecord *pvCode)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bRaiSystemOpen1A640A == FALSE && pvCode->pvScriptHookBlock != NULL)
    {
        FreeMemory(pvCode->pvScriptHookBlock);
    }

    if (pvCode->bGateByte != 0 && pvCode->pvLightBlock != NULL)
    {
        FreeMemory(pvCode->pvLightBlock);
    }

    FreeMemory(pvCode);

    recMapSystemState1A37AE.iTotalCodes--;
    recMapSystemState1A37AE.iTotalCodeBytes -= MAP_CODE_RECORD_SIZE;
}

// Address: 0x0003BC7B
void FreeMapGrid(MapGridRecord *pvGrid)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvGrid != NULL)
    {
        void *pvNext;

        for (void *pvStatic = pvGrid->pvStaticChainHead; pvStatic != NULL; pvStatic = pvNext)
        {
            pvNext = *(void **)pvStatic;
            FreeMapStatic(pvStatic);
        }

        for (ObjectRecord *pvObject = pvGrid->pvObjectChainHead; pvObject != NULL; pvObject = (ObjectRecord *)pvNext)
        {
            pvNext = pvObject->pNext;
            CloseObject(pvObject);
        }

        for (CodeRecord *pvCode = pvGrid->pvCodeChainHead; pvCode != NULL; pvCode = pvNext)
        {
            pvNext = pvCode->pNext;
            FreeMapCode(pvCode);
        }

        for (void *pvLight = pvGrid->pvLightChainHead; pvLight != NULL; pvLight = pvNext)
        {
            pvNext = *(void **)pvLight;
            FreeMapLight(pvLight);
        }

        for (void *pvFlat = pvGrid->pvFlatChainHead; pvFlat != NULL; pvFlat = pvNext)
        {
            pvNext = *(void **)pvFlat;
            FreeMapFlat(pvFlat);
        }

        FreeMemory(pvGrid);
    }
}

// Address: 0x0003B9E9
void CloseMapSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "CloseMapSystem() Closing the map system");

    if (rgwMapGridCell != NULL)
    {
        FreeMemory(rgwMapGridCell);
    }

    rgwMapGridCell = NULL;

    if (rgpvMapGridChain != NULL)
    {
        LogTestMapMessage("CloseMapSystem() Deallocating grids");

        for (int i = 0; i < iMapGridCount; i++)
        {
            if (rgpvMapGridChain[i] != NULL)
            {
                FreeMapGrid(rgpvMapGridChain[i]);
            }
        }

        FreeMemory(rgpvMapGridChain);
    }

    if (rgpvMapRemapQueue != NULL)
    {
        FreeMemory(rgpvMapRemapQueue);
    }

    rgpvMapRemapQueue = NULL;
    iMapRemapQueueCount = 0;
    iMapGridCount = 0;
    iMapGridNextFree = 0;
    rgpvMapGridChain = NULL;

    recMapSystemState1A37AE.iTotalObjects = 0;
    recMapSystemState1A37AE.iTotalStatics = 0;
    recMapSystemState1A37AE.iTotalLights = 0;
    recMapSystemState1A37AE.iTotalFlats = 0;
    recMapSystemState1A37AE.iTotalCodes = 0;
    recMapSystemState1A37AE.iLightBlockCount1A37EA = 0;
    recMapSystemState1A37AE.iFlatBlockCount1A37EE = 0;
    recMapSystemState1A37AE.iUnknown1A37F2 = 0;
    recMapSystemState1A37AE.iUnknown1A37F6 = 0;
    recMapSystemState1A37AE.iTotalObjectBytes = 0;
    recMapSystemState1A37AE.iTotalStaticBytes = 0;
    recMapSystemState1A37AE.iTotalLightBytes = 0;
    recMapSystemState1A37AE.iTotalFlatBytes = 0;
    recMapSystemState1A37AE.iTotalCodeBytes = 0;
    recMapSystemState1A37AE.iLightBlockBytes1A380E = 0;
    recMapSystemState1A37AE.iFlatBlockBytes1A3812 = 0;
    recMapSystemState1A37AE.iUnknown1A3816 = 0;
    recMapSystemState1A37AE.iUnknown1A381A = 0;

    ResetMapSystem();

    Log("GENERAL.LOG", "CloseMapSystem() Finished");

    LogTestMapMessage("CloseMapSystem() Completed");
}

// Address: 0x0003CFF4
ObjectRecord *BuildEntireMap()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;
    CombatRecord *pvCombat;
    RopeRecord *pvRope;
    int iGridNumber;

    if (recMapSystemState1A37AE.bEntireMapBuilt == 1)
    {
        return recMapSystemState1A37AE.pvMapChainHead;
    }

    recMapSystemState1A37AE.pvMapChainHead = NULL;
    recMapSystemState1A37AE.pvStaticChainHead = NULL;
    recMapSystemState1A37AE.pvLightChainHead = NULL;
    recMapSystemState1A37AE.pvFlatChainHead = NULL;
    recMapSystemState1A37AE.pvCodeChainHead = NULL;
    pvMapRopeChain1A41D7 = NULL;
    pvCombatChainHead1A4E2D = NULL;

    for (iGridNumber = 1; iGridNumber < iMapGridCount; iGridNumber++)
    {
        AppendMapGridChain(iGridNumber, TRUE);
    }

    if (pvActiveObjectChain1A3741 != NULL)
    {
        if (recMapSystemState1A37AE.pvMapChainHead != NULL)
        {
            recMapSystemState1A37AE.pvMapChainTail->pLast = pvActiveObjectChain1A3741;
        }
        else
        {
            recMapSystemState1A37AE.pvMapChainHead = pvActiveObjectChain1A3741;
        }
    }

    Log("GENERAL.LOG", "BuildEntireMap() Building combat list");

    pvCombatChainHead1A4E2D = NULL;
    iCombatChainCount1F0584 = 0;

    for (pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
    {
        pvCombat = pvObject->pvCombat;
        if (pvCombat != NULL)
        {
            Log("GENERAL.LOG", "BuildEntireMap() Object 0x%p. combat 0x%p", pvObject, pvCombat);
            pvCombat->pNext = pvCombatChainHead1A4E2D;
            pvCombatChainHead1A4E2D = pvCombat;
            iCombatChainCount1F0584++;
        }
    }

    for (pvRope = pvRopeChain1A41D3; pvRope != NULL; pvRope = pvRope->pNext)
    {
        pvRope->pvMapChainNext = pvMapRopeChain1A41D7;
        pvMapRopeChain1A41D7 = pvRope;
    }

    recMapSystemState1A37AE.bEntireMapBuilt = 1;

    return recMapSystemState1A37AE.pvMapChainHead;
}

// Address: 0x0003D187
// Address: 0x0003D187
intptr_t iswithinmap(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return TRUE;
}

// Address: 0x0003D1AB
// Address: 0x0003D1AB
intptr_t iswithinview(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recPosition;

    if (pwMapGridRemapActiveCell1A3796 == NULL)
    {
        return FALSE;
    }

    if (IsSlave(pvObject) != 0)
    {
        recPosition.iX = pvObject->iPositionX2;
        recPosition.iY = pvObject->iPositionY2;
        recPosition.iZ = pvObject->iPositionZ2;
    }
    else
    {
        recPosition.iX = pvObject->recPosition.iX;
        recPosition.iY = pvObject->recPosition.iY;
        recPosition.iZ = pvObject->recPosition.iZ;
    }

    return Distance((recCameraState1DE95C.recSceneState.recPosition.iX >> 8) - (recPosition.iX >> 8),
                    0,
                    (recCameraState1DE95C.recSceneState.recPosition.iZ >> 8) - (recPosition.iZ >> 8))
           <= iMapPlaneDepth1A37A2;
}

// Address: 0x0003D5AA
void CountMapChains()
{
    LOG_INCOMPLETE_FUNCTION()

    iMapChainObjectCount1DE298 = 0;
    iCodeChainCount1DE2A8 = 0;
    iRopeChainCount1DE2A4 = 0;
    iCombatChainCount1DE2A0 = 0;
    iMapFlaggedObjectCount1DE29C = 0;

    for (ObjectRecord *pvMap = recMapSystemState1A37AE.pvMapChainHead; pvMap != NULL; pvMap = pvMap->pLast)
    {
        iMapChainObjectCount1DE298++;
        if (pvMap->pvFamily->Flags.bFlag7A != 0)
        {
            iMapFlaggedObjectCount1DE29C++;
        }
    }

    for (CodeRecord *pvCode = recMapSystemState1A37AE.pvCodeChainHead; pvCode != NULL; pvCode = pvCode->pLast)
    {
        iCodeChainCount1DE2A8++;
    }

    for (RopeRecord *pvRope = pvMapRopeChain1A41D7; pvRope != NULL; pvRope = pvRope->pvMapChainNext)
    {
        iRopeChainCount1DE2A4++;
    }

    for (CombatRecord *pvCombat = pvCombatChainHead1A4E2D; pvCombat != NULL; pvCombat = pvCombat->pNext)
    {
        iCombatChainCount1DE2A0++;
    }
}

// Address: 0x0003C876
// Address: 0x0003C876
void AppendMapGridChain(int iGridNumber, int bAllObjects)
{
    LOG_INCOMPLETE_FUNCTION()

    MapGridRecord *pvGrid;
    ObjectRecord *pvObject;
    CodeRecord *pvCode;
    MapChainLink *pChain;

    if (iGridNumber >= iMapGridCount || iGridNumber <= 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "map.c");
        SysExit(118);
    }

    pvGrid = rgpvMapGridChain[iGridNumber];
    if (pvGrid != NULL)
    {
        if (pvGrid->pvObjectChainHead != NULL && iNomCommandLineParameterIsNotZero == 0)
        {
            if (bWalkCommandLineParameter != 0 || bMapChainFlaggedObjectsOnly1A37AA != 0)
            {
                for (pvObject = pvGrid->pvObjectChainHead; pvObject != NULL; pvObject = pvObject->pNext)
                {
                    if (pvObject->b3DArtObject != 0)
                    {
                        if (recMapSystemState1A37AE.pvMapChainHead != NULL)
                        {
                            recMapSystemState1A37AE.pvMapChainTail->pLast = pvObject;
                        }
                        else
                        {
                            recMapSystemState1A37AE.pvMapChainHead = pvObject;
                        }
                        recMapSystemState1A37AE.pvMapChainTail = pvObject;
                        pvObject->pLast = NULL;
                    }
                }
            }
            else
            {
                for (pvObject = pvGrid->pvObjectChainHead; pvObject != NULL; pvObject = pvObject->pNext)
                {
                    if (pvObject->pvFamily->Flags.bFlag71 == 0 || bAllObjects != 0)
                    {
                        if (recMapSystemState1A37AE.pvMapChainHead != NULL)
                        {
                            recMapSystemState1A37AE.pvMapChainTail->pLast = pvObject;
                        }
                        else
                        {
                            recMapSystemState1A37AE.pvMapChainHead = pvObject;
                        }
                        recMapSystemState1A37AE.pvMapChainTail = pvObject;
                        pvObject->pLast = NULL;
                    }
                }
            }
        }

        if (pvGrid->pvCodeChainHead != NULL)
        {
            for (pvCode = pvGrid->pvCodeChainHead; pvCode != NULL; pvCode = pvCode->pNext)
            {
                if (pvCode->bGateByte == 0 || recMapSystemState1A37AE.bSaveGameMapBuild == 0)
                {
                    if (recMapSystemState1A37AE.pvCodeChainHead != NULL)
                    {
                        recMapSystemState1A37AE.pvCodeChainTail->pLast = pvCode;
                    }
                    else
                    {
                        recMapSystemState1A37AE.pvCodeChainHead = pvCode;
                    }
                    recMapSystemState1A37AE.pvCodeChainTail = pvCode;
                    pvCode->pLast = NULL;
                }
            }
        }

        if (bStaticRenderActive1A1E47 != 0 && pvGrid->pvStaticChainHead != NULL)
        {
            pChain = (MapChainLink *)pvGrid->pvStaticChainHead;
            if (recMapSystemState1A37AE.pvStaticChainHead != NULL)
            {
                recMapSystemState1A37AE.pvStaticChainTail->pLast = (MapStaticRecord *)pChain;
            }
            else
            {
                recMapSystemState1A37AE.pvStaticChainHead = (MapStaticRecord *)pChain;
            }
            while (pChain->pNext != NULL)
            {
                pChain = pChain->pNext;
            }
            recMapSystemState1A37AE.pvStaticChainTail = (MapStaticRecord *)pChain;
            pChain->pLast = NULL;
        }

        if (pvGrid->pvLightChainHead != NULL)
        {
            pChain = (MapChainLink *)pvGrid->pvLightChainHead;
            if (recMapSystemState1A37AE.pvLightChainHead != NULL)
            {
                ((MapChainLink *)recMapSystemState1A37AE.pvLightChainTail)->pLast = pChain;
            }
            else
            {
                recMapSystemState1A37AE.pvLightChainHead = (MapLightRecord *)pChain;
            }
            while (pChain->pNext != NULL)
            {
                pChain = pChain->pNext;
            }
            recMapSystemState1A37AE.pvLightChainTail = pChain;
            pChain->pLast = NULL;
        }

        if (pvGrid->pvFlatChainHead != NULL)
        {
            pChain = (MapChainLink *)pvGrid->pvFlatChainHead;
            if (recMapSystemState1A37AE.pvFlatChainHead != NULL)
            {
                ((MapChainLink *)recMapSystemState1A37AE.pvFlatChainTail)->pLast = pChain;
            }
            else
            {
                recMapSystemState1A37AE.pvFlatChainHead = (MapFlatRecord *)pChain;
            }
            while (pChain->pNext != NULL)
            {
                pChain = pChain->pNext;
            }
            recMapSystemState1A37AE.pvFlatChainTail = pChain;
            pChain->pLast = NULL;
        }
    }
}

// Address: 0x0003D682
// Address: 0x0003D682
void BuildMapChainFromGridChains()
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned short *pwGridCell = rgwMapGridCell;
    int iRow;
    int iColumn;

    recMapSystemState1A37AE.pvMapChainHead = NULL;
    recMapSystemState1A37AE.pvStaticChainHead = NULL;
    recMapSystemState1A37AE.pvLightChainHead = NULL;
    recMapSystemState1A37AE.pvFlatChainHead = NULL;
    recMapSystemState1A37AE.pvCodeChainHead = NULL;
    pvMapRopeChain1A41D7 = NULL;
    pvCombatChainHead1A4E2D = NULL;

    for (iRow = 0; iRow < MAP_GRID_CELL_SIDE; iRow++)
    {
        for (iColumn = 0; iColumn < MAP_GRID_CELL_SIDE; iColumn++)
        {
            if (*pwGridCell != 0)
            {
                AppendMapGridChain(*pwGridCell, TRUE);
            }
            pwGridCell++;
        }
    }

    if (pvActiveObjectChain1A3741 != NULL)
    {
        if (recMapSystemState1A37AE.pvMapChainHead != NULL)
        {
            recMapSystemState1A37AE.pvMapChainTail->pLast = pvActiveObjectChain1A3741;
        }
        else
        {
            recMapSystemState1A37AE.pvMapChainHead = pvActiveObjectChain1A3741;
        }
    }
}

// Address: 0x0003BBB6
void ClearMapGridObjectChains()
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMapGridChain != NULL)
    {
        for (int i = 0; i < iMapGridCount; i++)
        {
            MapGridRecord *pvGrid = rgpvMapGridChain[i];

            if (pvGrid != NULL && pvGrid->pvObjectChainHead != NULL)
            {
                ClearObjectChainLinks(pvGrid->pvObjectChainHead);
                pvGrid->pvObjectChainHead = NULL;
            }
        }
    }
}

// Address: 0x0003BC2E
void ClearObjectChainLinks(ObjectRecord *pvChainHead)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvNext;

    for (ObjectRecord *pvObject = pvChainHead; pvObject != NULL; pvObject = pvNext)
    {
        pvNext = pvObject->pNext;
        pvObject->pNext = NULL;
        pvObject->pLast = NULL;
        pvObject->iMapGridIndex = 0;
    }
}

// Address: 0x0004DC1B
ObjectRecord *FindObjectById(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvWalk;
    int iGridIndex;

    if (iId == OBJECT_ID_PLAYER)
    {
        return pvPlayerObject;
    }

    if (iId == OBJECT_ID_CAMERA)
    {
        return recCameraState1DE95C.pvObject;
    }

    for (iGridIndex = 1; iGridIndex < iMapGridNextFree; ++iGridIndex)
    {
        for (pvWalk = rgpvMapGridChain[iGridIndex]->pvObjectChainHead; pvWalk != NULL; pvWalk = pvWalk->pNext)
        {
            if (pvWalk->iId == iId)
            {
                return pvWalk;
            }
        }
    }

    return NULL;
}

// Address: 0x0003ACFF
IntPoint *FindObjectLocation3ACFF(struct ObjectRecord *pvObject, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectLocationList *pvLocationList = pvObject->pvLocation;

    if (pvLocationList != NULL && pvLocationList->iCount >= iFlags && iFlags >= 0)
    {
        return &pvLocationList->rgLocation[iFlags].recPosition;
    }

    return &pvObject->recLocation;
}

// Address: 0x0003D77C
void UpdatePlayerViewAttrib(struct ObjectRecord *pvPlayerObject)
{
    LOG_INCOMPLETE_FUNCTION()

    struct ObjectRecord *pvSavedPlayer = pvPlayerObject;
    (void)pvSavedPlayer;
}

// Address: 0x000331E3
void NewScene()
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSceneAngles;
    int iAngleDelta;

    Log("GENERAL.LOG", "NewScene() Entry");

    iXngineAmbientLightSHL8 = iXngineAmbientLight << 8;

    if (rec3dfxCameraPosition2CA268.recPosition.fltX < 0.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltX = 0.0f;
    }
    else if (rec3dfxCameraPosition2CA268.recPosition.fltX > 65535.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltX = 65535.0f;
    }

    if (rec3dfxCameraPosition2CA268.recPosition.fltZ < 0.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltZ = 0.0f;
    }
    else if (rec3dfxCameraPosition2CA268.recPosition.fltZ > 65535.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltZ = 65535.0f;
    }

    SmoothGlideCamera();

    recSceneAngles.iX = recCameraState1DE95C.recSceneState.recAngle.iX;
    recSceneAngles.iY = recCameraState1DE95C.recSceneState.recAngle.iY;
    recSceneAngles.iZ = recCameraState1DE95C.recSceneState.recAngle.iZ;

    i3dfxCameraAngleX2C21EC = recSceneAngles.iX;
    i3dfxCameraAngleY2CA274 = recSceneAngles.iY;
    i3dfxCameraAngleZ2CA264 = recSceneAngles.iZ;

    if (perhaps_iCameraAngleBankMode1A1D43 == 1)
    {
        iAngleDelta = AbsDiffClamp2048(recSceneAngles.iY, recXngineAngle1DD8C8.iY);
    }
    else if (perhaps_iCameraAngleBankMode1A1D43 == 2)
    {
        iAngleDelta = AbsDiffClamp2048(recXngineAngle1DD8C8.iY, recSceneAngles.iY);
    }
    else
    {
        iAngleDelta = 0;
    }

    if (iAngleDelta > 64)
    {
        iAngleDelta = 64;
    }
    else if (iAngleDelta < -64)
    {
        iAngleDelta = -64;
    }

    recSceneAngles.iZ += iAngleDelta;

    if (perhaps_iCameraAngleShake1A36B6 != 0)
    {
        if ((iMainLoopFrame1E9F78 & 1) != 0)
        {
            recSceneAngles.iX += perhaps_iCameraAngleShake1A36B6;
        }
        else
        {
            recSceneAngles.iX -= perhaps_iCameraAngleShake1A36B6;
            perhaps_iCameraAngleShake1A36B6 >>= 1;
        }
    }

    BuildCameraMatrix(recSceneAngles.iX & 0x7FF, recSceneAngles.iY & 0x7FF, recSceneAngles.iZ & 0x7FF, rgflt3dfxCameraMatrix2C2208);

    SetupSceneFog();
    ClearRenderCounters();
    perhaps_iXngineSceneChanged1A36B2 = 0;

    Log("GENERAL.LOG", "NewScene() Finished");
}

// Address: 0x0003337C
void RenderMapList()
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStatic;
    ObjectRecord *pvObject;
    MapLightRecord *pvLight;
    MapFlatRecord *pvFlat;
    CodeRecord *pvCode;
    RopeRecord *pvRope;
    ObjectRecord *pvCodeObject;
    int iSceneModel;
    char *strStaticModel;


    pvStatic = recMapSystemState1A37AE.pvStaticChainHead;
    pvObject = recMapSystemState1A37AE.pvMapChainHead;
    pvLight = recMapSystemState1A37AE.pvLightChainHead;
    pvFlat = recMapSystemState1A37AE.pvFlatChainHead;
    pvCode = recMapSystemState1A37AE.pvCodeChainHead;
    pvRope = pvMapRopeChain1A41D7;

    if (i3DManagerDummyManager == 0)
    {
        Log("GENERAL.LOG", "RenderMapList() Maintain manager");
        FlushFmanBuildLists();
        Log("GENERAL.LOG", "RenderMapList() Maintain manager finished");
    }

    Log("GENERAL.LOG", "RenderMapList() Entry");

    if (iXngineSunBrightness1A3669 > 0)
    {
        recEffectDrawLight2009F8.recPosition.iX = recXngineSunDirection1A365D.iX;
        recEffectDrawLight2009F8.recPosition.iY = recXngineSunDirection1A365D.iY;
        recEffectDrawLight2009F8.recPosition.iZ = recXngineSunDirection1A365D.iZ;
        recEffectDrawLight2009F8.recColor.wRed = (int)recXngineSunColor1A6F29.recColor.fltRed;
        recEffectDrawLight2009F8.recColor.wGreen = (int)recXngineSunColor1A6F29.recColor.fltGreen;
        recEffectDrawLight2009F8.recColor.wBlue = (int)recXngineSunColor1A6F29.recColor.fltBlue;
        recEffectDrawLight2009F8.wIntensity = iXngineSunBrightness1A3669;
        recEffectDrawLight2009F8.wRadius = 0;
        Log("GENERAL.LOG", "RenderMapList() Adding sun light");
        PushLightRecord(&recEffectDrawLight2009F8, 1);
    }

    Log("GENERAL.LOG", "RenderMapList() Adding ropes");

    pvRope = pvMapRopeChain1A41D7;
    while (pvRope != NULL)
    {
        RunRopeScenePass(pvRope, 0);
        pvRope = pvRope->pvMapChainNext;
    }

    Log("GENERAL.LOG", "RenderMapList() Adding objects");

    if (recPvoListState1A7386.bPvoListOpen != 0)
    {
        BuildPvoTreeRecordEntries();
    }

    while (pvObject != NULL)
    {
        if (MapListTakesObject(pvObject) == 1)
        {
            pvObject->pvAnimationBlock = NULL;

            if (pvObject->bHidden == 0 && pvObject->bDead == 0)
            {
                if (pvObject->b3DArtObject == 1)
                {
                    pvObject->pvAnimationBlock = &pvObject->recAnimation;
                    pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
                    SetObjectAnimationPosition(pvObject);

                    if (pvObject->pv3DArtFrame != NULL
                        && SetObjectAnimationOrientation(pvObject) == 1
                        && pvObject->bUnknown23A == 0)
                    {
                        DrawAnimationFrame(pvObject->pvAnimationBlock, 0);
                    }
                }
                else if (FramePvoListTakesObject(pvObject) != 0)
                {
                    if (pvObject->wCharacterAnimationHandle == -1)
                    {
                        pvObject->wCharacterAnimationHandle = -1;
                        pvObject->pv3DArtFrame = NULL;
                        pvObject->pvAnimationBlock = NULL;
                    }
                    else
                    {
                        if (pvObject->wCharacterAnimationHandle == 0)
                        {
                            LogObject(pvObject, "ERROR.LOG");
                        }

                        pvObject->pv3DArtFrame = (ResourceSubBlock *)Man3dBuildFrame(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame);

                        if (pvObject->pv3DArtFrame == NULL)
                        {
                            pvObject->wCharacterAnimationHandle = -1;
                            pvObject->pv3DArtFrame = NULL;
                            pvObject->pvAnimationBlock = NULL;
                        }
                        else
                        {
#if defined(PORTED)
                            CachePortedArtFrameRadius(pvObject, pvObject->pv3DArtFrame);
#endif
                            pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
                            SetObjectAnimationPosition(pvObject);

                            if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
                            {
                                OffsetPositionByAngleFloat(&pvObject->recAnimation.recPosition.fltX,
                                                           &pvObject->recAnimation.recPosition.fltZ,
                                                           pvObject->recAngle.iY,
                                                           14);
                            }

                            if (SetObjectAnimationOrientation(pvObject) == 1)
                            {
                                RotateObjectAnimationMatrix(pvObject);
                                MarkObjectInfoHandleUsed(pvObject->wCharacterAnimationHandle);

                                if (pvObject->bUnknown23A == 0)
                                {
                                    DrawObjectAnimationFrame(pvObject);
                                }
                            }
                            else
                            {
                                pvObject->wCharacterAnimationHandle = -1;
                                pvObject->pv3DArtFrame = NULL;
                                pvObject->pvAnimationBlock = NULL;
                            }

                            if (pvObject->pvFamily->Flags.bWeaponItemKey != 0
                                && (pvObject != pvPlayerObject || pvObject->pvFamily->Flags.bPlayerSheathed != 1))
                            {
                                DrawObjectWeapon(pvObject, 0, 0, 0);
                            }

                            if (pvObject->bTorchItemKey != 0)
                            {
                                DrawObjectTorchLight(pvObject, 0, 0, 0);
                            }
                        }
                    }
                }
                else
                {
                    if (pvObject->wCharacterAnimationHandle != -1)
                    {
                        SetObjectAnimationPosition(pvObject);
                        SetObjectAnimationOrientation(pvObject);
                    }

                    pvObject->wCharacterAnimationHandle = -1;
                    pvObject->pv3DArtFrame = NULL;
                    pvObject->pvAnimationBlock = NULL;
                }

                if (pvObject->bUnknown23A == 0)
                {
                    DrawObjectFlatBC8BB(pvObject);
                }
            }
        }

        pvObject = pvObject->pLast;
    }

    if (bFxLightFlag1A5B7C == 0)
    {
        while (pvCode != NULL)
        {
            if (pvCode->pvLightBlock != NULL)
            {
                pvCodeObject = OpenCodeRecord(pvCode);
                DrawCodeRecordLight8446F(pvCodeObject);
                CloseCodeRecord(pvCodeObject, pvCode);
            }

            pvCode = pvCode->pLast;
        }
    }

    DrawRainDrops();

    if (iPvoEntryCount1A73BE != 0)
    {
        DrawFrameObjectAnimations();
    }
    else
    {
        while (pvStatic != NULL)
        {
            DrawAnimationFrame(pvStatic->pvAnimation, 0);
            pvStatic = pvStatic->pLast;
        }
    }

    XngineAddSceneModel();

    for (iSceneModel = 0; iSceneModel < perhaps_iXngineSceneChanged1A36B2; ++iSceneModel)
    {
        if (iDebugRenderLog != 0)
        {
            PushLogMode(1);
            strStaticModel = GetResourceSubBlockArtPath(rgAnimationRecordPool1BB40C[iSceneModel].pvSubBlock);
            Log("RENDER.LOG", "Static model %s", strStaticModel);
            PopLogMode();
        }

        DrawAnimationFrame(&rgAnimationRecordPool1BB40C[iSceneModel], 0);
    }

    while (pvFlat != NULL)
    {
        DrawMapFlatB831D(pvFlat);
        pvFlat = pvFlat->pLast;
    }

    DrawParticleSceneBEF57();

    if (bFxLightFlag1A5B7C != 0)
    {
        while (pvLight != NULL)
        {
            PushLightRecord((IncompleteLightRecord *)pvLight, 0);
            pvLight = (MapLightRecord *)pvLight->ptrLastChain;
        }
    }

    DrawEffects();
    ShowDebugNodeMarkers84EDC();
    iDebugRenderLog = 0;
    Log("GENERAL.LOG", "RenderMapList() Finished");
}

// Address: 0x00033948
void SetObjectAnimationPosition(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSavedAnimationPositionY;
    int iSurfaceState;
    IntPointXZ recPosition;

    if (IsSlave(pvObject) == 0)
    {
        if (SetAnimationPositionFromPositionBlock(pvObject) == 0)
        {
            if (perhaps_bExitFlag1A4067 == 0)
            {
                pvObject->recAnimation.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
                pvObject->recAnimation.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
                pvObject->recAnimation.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
                return;
            }

            if (pvObject == pvPlayerObject)
            {
                iUnknown1A1DCF = 1;
            }

            pvObject->recAnimation.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
            pvObject->recAnimation.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);

            if ((pvObject->pvFamily->rgFlag[1] & 0x04) == 0)
            {
                pvObject->recAnimation.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
                return;
            }

            if (pvObject == pvPlayerObject && pvObject->pvFamily->rgFlag[105] == 1)
            {
                if (IsInDeepWater(pvObject) != 0)
                {
                    ResetAllAction(pvObject);
                    zapplayer(NULL, -255);
                }
                else if (IsInWater(pvObject) != 0)
                {
                    ResetAllAction(pvObject);
                }
            }

            switch (pvObject->bDeepWaterState)
            {
                case 3:
                case 2:
                case 4:
                    if (pvObject == pvPlayerObject && iPlayerFlag1A38B1 != 0)
                    {
                        pvObject->recAnimation.recPosition.fltY =
                            (float)((pvObject->recPosition.iY >> 8) + 64 + perhaps_iPlayerDeathFrameCount1A38B9);
                        return;
                    }

                    iSavedAnimationPositionY = (int)pvObject->recAnimation.recPosition.fltY;
                    dwInWater1FA8C4 = (IsInWater(pvObject) != FALSE);

                    if (pvObject->bDeepWaterState == 2)
                    {
                        iSurfaceState = 256;
                    }
                    else
                    {
                        recPosition.iZ = (int)pvObject->recAnimation.recPosition.fltZ;
                        recPosition.iX = (int)pvObject->recAnimation.recPosition.fltX;
                        iSurfaceState = ReadSurfaceAtPoint(recPosition.iX, recPosition.iZ);
                        if (iSurfaceState != 256 && iSurfaceState != 0)
                        {
                            iSurfaceState *= 2;
                            if (iSurfaceState > 256)
                            {
                                iSurfaceState = 256;
                            }
                        }
                    }

                    pvObject->recAnimation.recPosition.fltY =
                        (float)((pvObject->recPosition.iY >> 8) + (iSurfaceState >> 2));

                    if (pvObject->pvAiAnimation->iCurrentAnimation >= 141
                        && pvObject->pvAiAnimation->iCurrentAnimation <= 143)
                    {
                        pvObject->recAnimation.recPosition.fltY =
                            (float)iGameSwimDepth + pvObject->recAnimation.recPosition.fltY;
                    }

                    if (abs((int)((float)iSavedAnimationPositionY - pvObject->recAnimation.recPosition.fltY)) > 16)
                    {
                        AddFlatEffectAtObject(pvObject, 9472);
                    }
                    break;

                case 1:
                    pvObject->recAnimation.recPosition.fltY = (float)((pvObject->recPosition.iY >> 8) + 64);
                    break;

                case 5:
                    if (pvObject == pvPlayerObject)
                    {
                        pvObject->recAnimation.recPosition.fltY =
                            (float)((pvObject->recPosition.iY >> 8) + 64 + perhaps_iPlayerDeathFrameCount1A38B9);
                        perhaps_iPlayerDeathMode1DEA14 = 1;
                    }
                    else
                    {
                        pvObject->recAnimation.recPosition.fltY = (float)((pvObject->recPosition.iY >> 8) + 64);
                    }

                    if (IsObjectHitOrJumping(pvObject) == 0)
                    {
                        adjusthealth(pvObject, -255, 1);
                    }
                    break;

                case 11:
                    if (pvObject == pvPlayerObject)
                    {
                        pvObject->recAnimation.recPosition.fltY =
                            (float)((pvObject->recPosition.iY >> 8) + 64 + perhaps_iPlayerDeathFrameCount1A38B9);
                    }
                    else
                    {
                        pvObject->recAnimation.recPosition.fltY = (float)((pvObject->recPosition.iY >> 8) + 64);
                    }

                    if (IsObjectHitOrJumping(pvObject) == 0)
                    {
                        adjusthealth(pvObject, -255, 1);
                    }
                    break;

                default:
                    pvObject->recAnimation.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
                    break;
            }

            iUnknown1A1DCF = 0;
        }
    }
}

// Address: 0x00033DC8
// Address: 0x00033DC8
void DrawMapLists()
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStatic;
    ObjectRecord *pvObject;
    int iSceneModel;


    pvStatic = recMapSystemState1A37AE.pvStaticChainHead;
    pvObject = recMapSystemState1A37AE.pvMapChainHead;

    if (i3DManagerDummyManager == 0)
    {
        FlushFmanBuildLists();
    }

    if (iXngineSunBrightness1A3669 > 0)
    {
        recEffectDrawLight2009F8.recPosition.iX = recXngineSunDirection1A365D.iX;
        recEffectDrawLight2009F8.recPosition.iY = recXngineSunDirection1A365D.iY;
        recEffectDrawLight2009F8.recPosition.iZ = recXngineSunDirection1A365D.iZ;
        recEffectDrawLight2009F8.recColor.wRed = (int)recXngineSunColor1A6F29.recColor.fltRed;
        recEffectDrawLight2009F8.recColor.wGreen = (int)recXngineSunColor1A6F29.recColor.fltGreen;
        recEffectDrawLight2009F8.recColor.wBlue = (int)recXngineSunColor1A6F29.recColor.fltBlue;
        recEffectDrawLight2009F8.wIntensity = iXngineSunBrightness1A3669;
        recEffectDrawLight2009F8.wRadius = 0;
        PushLightRecord(&recEffectDrawLight2009F8, 1);
    }

    while (pvObject != NULL)
    {
        if (pvObject->bHidden == 0 && pvObject->b3DArtObject == 1)
        {
            pvObject->pvAnimationBlock = &pvObject->recAnimation;
            pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
            SetObjectAnimationPosition(pvObject);

            if (pvObject->pv3DArtFrame != NULL
                && SetObjectAnimationOrientation(pvObject) == 1
                && pvObject->bUnknown23A == 0)
            {
                DrawAnimationFrame(pvObject->pvAnimationBlock, 0);
            }
        }

        pvObject = pvObject->pLast;
    }

    while (pvStatic != NULL)
    {
        DrawAnimationFrame(pvStatic->pvAnimation, 0);
        pvStatic = pvStatic->pLast;
    }

    for (iSceneModel = 0; iSceneModel < perhaps_iXngineSceneChanged1A36B2; ++iSceneModel)
    {
        DrawAnimationFrame(&rgAnimationRecordPool1BB40C[iSceneModel], 0);
    }
}

// Address: 0x00033F8A
// Address: 0x00033F8A
int SetObjectAnimationOrientation(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvGateRecord != NULL)
    {
        pvObject->recAppliedAngle.iX = pvObject->recAngle.iX;
        pvObject->recAppliedAngle.iY = pvObject->recAngle.iY;
        pvObject->recAppliedAngle.iZ = pvObject->recAngle.iZ;
        pvObject->pvAnimationBlock = &pvObject->recAnimation;
        return 1;
    }

    pvObject->wUnknown1A9 = (int16_t)(pvObject->recAngle.iY - pvObject->recAppliedAngle.iY);

    if (IsSlave(pvObject) != 0)
    {
        return 1;
    }

    if (pvObject->bUnknown0C2 == 1)
    {
        pvObject->pvAnimationBlock = &pvObject->recAnimation;
        return 1;
    }

    if (pvObject == pvPlayerObject && pvObject->recAngle.iZ != 0)
    {
        SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iY & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iX & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iZ & 0x7FF);
        pvObject->pvAnimationBlock = &pvObject->recAnimation;
        return 1;
    }

    pvObject->pvAnimationBlock = &pvObject->recAnimation;

    if (pvObject->recAngle.iY == pvObject->recAppliedAngle.iY
        && pvObject->recAngle.iX == pvObject->recAppliedAngle.iX
        && pvObject->recAngle.iZ == pvObject->recAppliedAngle.iZ)
    {
        return 1;
    }

    if (pvObject->pvFamily->Flags.bFlag1C == 1)
    {
        BuildCameraMatrix(pvObject->recAngle.iX, pvObject->recAngle.iY, pvObject->recAngle.iZ,
                          pvObject->recAnimation.rgfltMatrix2C);
        return 1;
    }

    if (pvObject->pvFamily->Flags.bFlag1C == 2)
    {
        SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iY & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iX & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, -pvObject->recAngle.iZ & 0x7FF);
        return 1;
    }

    RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C,
                  -(pvObject->recAngle.iY - pvObject->recAppliedAngle.iY) & 0x7FF);
    RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C,
                  -(pvObject->recAngle.iX - pvObject->recAppliedAngle.iX) & 0x7FF);
    RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C,
                  -(pvObject->recAngle.iZ - pvObject->recAppliedAngle.iZ) & 0x7FF);

    return 1;
}

// Address: 0x00034251
void RotateObjectAnimationMatrix(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAiAnimation;
    IntPoint recPosition;

    pvAiAnimation = pvObject->pvAiAnimation;
    if (pvAiAnimation == NULL)
    {
        return;
    }

    if (pvAiAnimation->iCurrentAnimation == AI_ANIMATION_GROUP_NONE
        && pvAiAnimation->iNextAnimation == AI_ANIMATION_GROUP_NONE)
    {
        return;
    }

    if ((pvAiAnimation->recRotation.wX - pvAiAnimation->recAppliedRotation.wX)
        | (pvAiAnimation->recRotation.wY - pvAiAnimation->recAppliedRotation.wY)
        | (pvAiAnimation->recRotation.wZ - pvAiAnimation->recAppliedRotation.wZ))
    {
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C,
                      (pvAiAnimation->recAppliedRotation.wY - pvAiAnimation->recRotation.wY) & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C,
                      (pvAiAnimation->recAppliedRotation.wX - pvAiAnimation->recRotation.wX) & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C,
                      (pvAiAnimation->recAppliedRotation.wZ - pvAiAnimation->recRotation.wZ) & 0x7FF);
    }

    pvAiAnimation->recAppliedRotation = pvAiAnimation->recRotation;

    if ((pvAiAnimation->recPosition.wX | pvAiAnimation->recPosition.wY | pvAiAnimation->recPosition.wZ) == 0)
    {
        return;
    }

    recPosition.iX = pvAiAnimation->recPosition.wX;
    recPosition.iY = pvAiAnimation->recPosition.wY;
    recPosition.iZ = pvAiAnimation->recPosition.wZ;
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    pvObject->recAnimation.recPosition.fltX += (float)(recPosition.iX >> 8);
    pvObject->recAnimation.recPosition.fltY += (float)(recPosition.iY >> 8);
    pvObject->recAnimation.recPosition.fltZ += (float)(recPosition.iZ >> 8);
}

