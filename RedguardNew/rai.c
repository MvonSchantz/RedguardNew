
#include "redguard.h"
#include "rai.h"

#include "memory.h"

#include "WatcomEmulation.h"

#include "3dlib.h"

#include "fxtex.h"

#include "pvolist.h"

#include "obj_fman.h"

#include "andyvid.h"

#include "log.h"

#include "system.h"

#include "task.h"

#include "main.h"

#include "fileio.h"

#include "node.h"

#include "map.h"

#include <string.h>

#include "3dobjman.h"

#include "collide.h"

#include "animate.h"

#include "combat.h"

#include "library.h"

#include "anchor.h"

#include "player.h"

#include "physics.h"

#include "debug.h"

#include "rtx.h"

#include <stdlib.h>

#include <ctype.h>

#include "rope.h"

#include "codeobj.h"

#include "lightobj.h"

#include "flatobj.h"

#include "world.h"

#include "bsfile5.h"

// Address: 0x001A6416
static char strsPathFXARTBuffer[ART_PATH_SIZE];
char *strPathFXART = strsPathFXARTBuffer;

// Address: 0x001A641A
static char strsPathSOUP386Buffer[128];
char *strPathSOUP386 = strsPathSOUP386Buffer;

// Address: 0x001A641E
static char strsGameRobPathBuffer[ART_PATH_SIZE];
char *strGameRobPath1A641E = strsGameRobPathBuffer;

// Address: 0x001A6426
static char strsDebugMonitorObjectBuffer[128];
char *strDebugMonitorObject = strsDebugMonitorObjectBuffer;

// Address: 0x001A642A
ObjectRecord *pvDebugMonitorObject1A642A;

int iPortedRaiScriptBlockSize = 0;

#if defined(SCRIPT_DEBUG)
int iDebugScriptPositionReportCount = 0;
#endif

// Address: 0x00192A0A
char strFirstTimeRaiRecordName192A0A[130];

// Address: 0x00192BA3
char strRaiRecordName192BA3[130];

// Address: 0x00192AD6
char strRaiRecordName192AD6[130];

// Address: 0x00192FC3
char strRaiStaticMarkerName192FC3[130];

// Address: 0x001930A6
float fltRaiMatrixScale1930A6 = 0x1.0p-28f;

// Address: 0x001930AA
char strMapRopeLinkFileName1930AA[130];

// Address: 0x0019312C
char strMapRopeObjectFileName19312C[130];

// Address: 0x001A640A
int bRaiSystemOpen1A640A;

// Address: 0x001A640E
static char strsFxArtPathScratchBuffer[ART_PATH_SIZE];
char *strPathFxArtScratch1A640E = strsFxArtPathScratchBuffer;

// Address: 0x001A6406
RaiMapRecord *pvRaiChain1A6406;

// Address: 0x001F828C
int bRaiMultiFileAnimation1F828C;

// Address: 0x001F8290
int dwRaiCounter1F8290;

// Address: 0x001F8294
int dwRaiCounter1F8294;

// Address: 0x001A642E
int dwRaiOpenCounter1A642E;

// Address: 0x001F8298
int dwRaiDefinitionChecksum1F8298;

// Address: 0x00193258
char strSoup386DefinitionPath193258[0x80];

// Address: 0x001F7C8C
MapMarkerRecord rgrecMarker1F7C8C[RAI_FALLBACK_MARKER_COUNT];

// Address: 0x001F7C0C
char rgbMarkerFlag1F7C0C[RAI_FALLBACK_MARKER_COUNT];

void ExpandRaiScriptRecordBlock(RaiScriptRecord *pvRecord, const SavedRaiScriptRecord *pvSaved, int iCount)
{
    int iRecord;

    for (iRecord = 0; iRecord < iCount; iRecord++)
    {
        memcpy(pvRecord->strName, pvSaved->strName, sizeof(pvRecord->strName));
        pvRecord->pNext = NULL;
        pvRecord->iUseCountSource = pvSaved->dwUseCountSource;
        pvRecord->iOpenCount = pvSaved->dwOpenCount;
        pvRecord->iUnknown15 = pvSaved->dwUnknown15;
        pvRecord->pvNameSpace = (char *)(intptr_t)pvSaved->dwNameSpace;
        pvRecord->pvAttributes = (char *)(intptr_t)pvSaved->dwAttributes;
        pvRecord->iAnimationFileCount = pvSaved->dwAnimationFileCount;
        pvRecord->iUnknown25 = pvSaved->dwUnknown25;
        pvRecord->pvAnimationFiles = (char *)(intptr_t)pvSaved->dwAnimationFiles;
        pvRecord->iUnknown2D = pvSaved->dwUnknown2D;
        pvRecord->pvAnimationGroups = (RaiAnimationGroupEntry *)(intptr_t)pvSaved->dwAnimationGroups;
        pvRecord->iSphereScaleCount = pvSaved->dwSphereScaleCount;
        pvRecord->iUnknown39 = pvSaved->dwUnknown39;
        pvRecord->pvFsphere = (SphereScaleRecord *)(intptr_t)pvSaved->dwFsphere;
        pvRecord->iUnknown41 = pvSaved->dwUnknown41;
        pvRecord->iUnknown45 = pvSaved->dwUnknown45;
        pvRecord->iUnknown49 = pvSaved->dwUnknown49 / (int)sizeof(int32_t) * (int)sizeof(intptr_t);
        pvRecord->iUnknown4D = pvSaved->dwUnknown4D;
        pvRecord->pvScriptStart = (char *)(intptr_t)pvSaved->dwScriptStart;
        pvRecord->pvScriptExit = (char *)(intptr_t)pvSaved->dwScriptExit;
        pvRecord->iUnknown59 = pvSaved->dwUnknown59;
        pvRecord->pvHooks = (char *)(intptr_t)pvSaved->dwHooks;
        pvRecord->iLocationCount = pvSaved->dwLocationCount;
        pvRecord->iUnknown65 = pvSaved->dwUnknown65;
        pvRecord->pvLocations = (ObjectLocationRecord *)(intptr_t)pvSaved->dwLocations;
        pvRecord->iUnknown6D = pvSaved->dwUnknown6D;
        pvRecord->pvExtra = (RaiExtraRecord *)(intptr_t)pvSaved->dwExtra;
        pvRecord->iScriptWordCount = pvSaved->dwScriptWordCount;
        pvRecord->iUnknown79 = pvSaved->dwUnknown79;
        pvRecord->dwLocalVariableSourceOffset = pvSaved->dwLocalVariableSourceOffset / (int)sizeof(int32_t) * (int)sizeof(intptr_t);
        pvRecord->dwLocalVariableOffset = pvSaved->dwLocalVariableOffset / (int)sizeof(int32_t) * (int)sizeof(intptr_t);
        pvRecord->iAnimationCount = pvSaved->dwAnimationCount;
        pvRecord->iSizeRecordIndex = pvSaved->dwSizeRecordIndex;
        pvRecord->iFightSizeRecordIndex = pvSaved->dwFightSizeRecordIndex;
        pvRecord->iDefendSizeRecordIndex = pvSaved->dwDefendSizeRecordIndex;
        pvRecord->iUnknown95 = pvSaved->dwUnknown95;
        pvRecord->iUnknown99 = pvSaved->dwUnknown99;
        pvRecord->pvVcollide = (char *)(intptr_t)pvSaved->dwVcollide;
        pvRecord->iVcollideCount = pvSaved->dwVcollideCount;

        pvRecord++;
        pvSaved++;
    }
}

void ExpandMapStaticRecordBlock(MapStaticRecord *pvRecord, const SavedMapStaticRecord *pvSaved, int iCount)
{
    int iRecord;

    for (iRecord = 0; iRecord < iCount; iRecord++)
    {
        pvRecord->pNext = NULL;
        pvRecord->pLast = NULL;
        pvRecord->pvAnimation = NULL;
        pvRecord->pvDataBlock = NULL;
        memcpy((char *)&pvRecord->pLast, pvSaved->strArtName, sizeof(pvSaved->strArtName));
        pvRecord->recPosition.iX = pvSaved->recPosition.iX;
        pvRecord->recPosition.iY = pvSaved->recPosition.iY;
        pvRecord->recPosition.iZ = pvSaved->recPosition.iZ;
        memcpy(pvRecord->rgiMatrix1C, pvSaved->rgiMatrix1C, sizeof(pvRecord->rgiMatrix1C));
        pvRecord->bFlag40 = pvSaved->bFlag40;
        pvRecord->bFlag41 = pvSaved->bFlag41;

        pvRecord++;
        pvSaved++;
    }
}

static void ExpandMapLightRecordBlock(MapLightRecord *pvRecord, SavedMapLightRecord *pvSaved, int iCount)
{
    int iRecord;

    for (iRecord = 0; iRecord < iCount; iRecord++)
    {
        pvRecord->pNext = NULL;
        pvRecord->ptrLastChain = pvSaved->dwWorldNumber;
        pvRecord->recPosition.iX = pvSaved->recPosition.iX;
        pvRecord->recPosition.iY = pvSaved->recPosition.iY;
        pvRecord->recPosition.iZ = pvSaved->recPosition.iZ;
        pvRecord->wRadius = pvSaved->wRadius;
        pvRecord->wIntensity = pvSaved->wIntensity;
        pvRecord->recColor.wRed = pvSaved->recColor.wRed;
        pvRecord->recColor.wGreen = pvSaved->recColor.wGreen;
        pvRecord->recColor.wBlue = pvSaved->recColor.wBlue;
        pvRecord->bUnknown1E = pvSaved->bUnknown1E;
        pvRecord->bLightKeepFlag = pvSaved->bLightKeepFlag;
        pvRecord->iUnknown20 = pvSaved->dwUnknown20;
        pvRecord->iUnknown24 = pvSaved->dwUnknown24;
        pvRecord->wUnknown28 = pvSaved->wUnknown28;

        pvRecord++;
        pvSaved++;
    }
}

static void ExpandMapFlatRecordBlock(MapFlatRecord *pvRecord, SavedMapFlatRecord *pvSaved, int iCount)
{
    int iRecord;

    for (iRecord = 0; iRecord < iCount; iRecord++)
    {
        pvRecord->pNext = NULL;
        pvRecord->pLast = NULL;
        pvRecord->recPosition.iX = pvSaved->recPosition.iX;
        pvRecord->recPosition.iY = pvSaved->recPosition.iY;
        pvRecord->recPosition.iZ = pvSaved->recPosition.iZ;
        pvRecord->wFlatColor = pvSaved->wFlatColor;
        pvRecord->wTextureIndex = pvSaved->wTextureIndex;

        pvRecord++;
        pvSaved++;
    }
}

// Address: 0x000A4FB4
// Address: 0x000A4FB4
void OpenRAI(char *strMapName, int iWorldNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    RaiMapRecord *pMap;
    RaiScriptRecord *pvRecord;
    SavedRaiScriptRecord *pvSavedBlock;
    SavedMapStaticRecord *pvSavedStaticBlock;
    SavedMapLightRecord *pvSavedLightBlock;
    SavedMapFlatRecord *pvSavedFlatBlock;
    int32_t *piSavedOffsets;
    TaskScriptRecord1A2103 *pvScriptRecord;
    TaskScriptRecord1A2103 *pvPreviousScriptRecord;
    int iChunkSize;
    int iRecord;
    int iNodeMapCount;
    int iNodeMapSize;
    int iFilePosition;

    (void)iWorldNumber;

    dwRaiOpenCounter1A642E = 0;

    Log("RAI.LOG", "OpenRAI( %s ) Entry", strMapName);

    file = fopenRedguard(strMapName, "rb");
    if (file == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(105);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading header data", strMapName);
    if (FindChunkSize("RAHD", file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }

    pMap = (RaiMapRecord *)AllocateMemory(sizeof(RaiMapRecord));
    memset(pMap, 0, sizeof(RaiMapRecord));
    pMap->pNext = pvRaiChain1A6406;
    pvRaiChain1A6406 = pMap;

    pMap->iMapRecordCount = ReadFileInt(file);
    dwRaiDefinitionChecksum1F8298 = ReadFileInt(file);
    if (CheckSoup386Checksum(dwRaiDefinitionChecksum1F8298) == FALSE)
    {
        CloseFile(file);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(108);
    }

    pMap->pvMapRecordBlock = (RaiScriptRecord *)AllocateMemory(sizeof(RaiScriptRecord) * (size_t)pMap->iMapRecordCount);
    pvSavedBlock = (SavedRaiScriptRecord *)AllocateMemory(sizeof(SavedRaiScriptRecord) * (size_t)pMap->iMapRecordCount);
    ReadBlock((char *)pvSavedBlock, sizeof(SavedRaiScriptRecord) * (size_t)pMap->iMapRecordCount, file);
    ExpandRaiScriptRecordBlock(pMap->pvMapRecordBlock, pvSavedBlock, pMap->iMapRecordCount);
    FreeMemory(pvSavedBlock);

    Log("RAI.LOG", "OpenRAI( %s ) Loading fsphere data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAFS", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    if (iChunkSize >= 11)
    {
        pMap->pvFsphereBlock = AllocateMemory((size_t)iChunkSize);
        ReadBlock(pMap->pvFsphereBlock, (size_t)iChunkSize, file);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading string data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAST", file);
    if (iChunkSize != 0)
    {
        pMap->pvStringBlock = AllocateMemory((size_t)iChunkSize);
        ReadBlock(pMap->pvStringBlock, (size_t)iChunkSize, file);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading string tables", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RASB", file);
    if (iChunkSize != 0)
    {
        pMap->pvStringTableBlock = (char **)AllocateMemory(sizeof(char *) * ((size_t)iChunkSize / 4));
        piSavedOffsets = (int32_t *)AllocateMemory((size_t)iChunkSize);
        ReadBlock((char *)piSavedOffsets, (size_t)iChunkSize, file);
        pMap->iStringTableCount = iChunkSize / 4;
        for (iRecord = 0; iRecord < pMap->iStringTableCount; iRecord++)
        {
            pMap->pvStringTableBlock[iRecord] = (char *)((intptr_t)piSavedOffsets[iRecord]
                + (intptr_t)pMap->pvStringBlock);
        }
        FreeMemory(piSavedOffsets);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading local variable data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAVA", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
#if defined(PORTED)
    pMap->piLocalVariableBlock = (intptr_t *)AllocateMemory(sizeof(intptr_t) * ((size_t)iChunkSize / 4));
    piSavedOffsets = (int32_t *)AllocateMemory((size_t)iChunkSize);
    ReadBlock((char *)piSavedOffsets, (size_t)iChunkSize, file);
    for (iRecord = 0; iRecord < iChunkSize / 4; iRecord++)
    {
        pMap->piLocalVariableBlock[iRecord] = piSavedOffsets[iRecord];
    }
    FreeMemory(piSavedOffsets);
#else
    pMap->piLocalVariableBlock = (intptr_t *)AllocateMemory((size_t)iChunkSize);
    ReadBlock((char *)pMap->piLocalVariableBlock, (size_t)iChunkSize, file);
#endif
    pMap->iLocalVariableCount = iChunkSize / 4;

    Log("RAI.LOG", "OpenRAI( %s ) Loading script data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RASC", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvScriptBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvScriptBlock, (size_t)iChunkSize, file);

    iPortedRaiScriptBlockSize = iChunkSize;

    Log("RAI.LOG", "OpenRAI( %s ) Loading hook data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAHK", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvHookBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvHookBlock, (size_t)iChunkSize, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading location data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RALC", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvLocationBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvLocationBlock, (size_t)iChunkSize, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading extra data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAEX", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvExtraBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvExtraBlock, (size_t)iChunkSize, file);

    rewind(file);
    iChunkSize = FindChunkSize("RAVC", file);
    if (iChunkSize != 0)
    {
        Log("RAI.LOG", "OpenRAI( %s ) Loading vcollide data", strMapName);
        pMap->pvVcollideBlock = AllocateMemory((size_t)iChunkSize);
        ReadBlock(pMap->pvVcollideBlock, (size_t)iChunkSize, file);
    }
    else
    {
        pMap->pvVcollideBlock = NULL;
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading attribute data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAAT", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvAttributeBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvAttributeBlock, (size_t)iChunkSize, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading animation file data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAAN", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvAnimationFileBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvAnimationFileBlock, (size_t)iChunkSize, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading animation group data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RAGR", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvAnimationGroupBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvAnimationGroupBlock, (size_t)iChunkSize, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading name space data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("RANM", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvNameSpaceBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvNameSpaceBlock, (size_t)iChunkSize, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading object data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("MPOB", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->iObjectCount = ReadFileInt(file);
    pMap->pvObjectBlock = AllocateMemory((size_t)iChunkSize - 4);
    ReadBlock(pMap->pvObjectBlock, (size_t)iChunkSize - 4, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading rope data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("MPRP", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    if (iChunkSize <= 4)
    {
        pMap->iRopeCount = 0;
        pMap->pvRopeBlock = NULL;
    }
    else
    {
        pMap->iRopeCount = ReadFileInt(file);
        pMap->pvRopeBlock = AllocateMemory((size_t)iChunkSize - 4);
        ReadBlock(pMap->pvRopeBlock, (size_t)iChunkSize - 4, file);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading node map data", strMapName);
    rewind(file);
    dwRaiCounter1F8290 = 0;
    if (FindChunkSize("WDNM", file) != 0)
    {
        iNodeMapCount = ReadFileInt(file);
        if (iNodeMapCount > 0)
        {
            dwRaiCounter1F8290 = 1;
            for (; --iNodeMapCount != -1; )
            {
                iNodeMapSize = ReadFileInt(file);
                iFilePosition = (int)ftell(file);
                OpenNOO(strMapName, file);
                fseek(file, iNodeMapSize + iFilePosition, SEEK_SET);
            }
        }
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading static data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("MPSO", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    if (iChunkSize <= 4)
    {
        pMap->iStaticCount = 0;
        pMap->pvStaticBlock = NULL;
        pMap->pvStaticComputedBlock = NULL;
    }
    else
    {
        pMap->iStaticCount = ReadFileInt(file);
        pMap->pvStaticBlock = (char *)AllocateMemory(sizeof(MapStaticRecord) * (size_t)pMap->iStaticCount);
        pvSavedStaticBlock = (SavedMapStaticRecord *)AllocateMemory(sizeof(SavedMapStaticRecord) * (size_t)pMap->iStaticCount);
        ReadBlock((char *)pvSavedStaticBlock, sizeof(SavedMapStaticRecord) * (size_t)pMap->iStaticCount, file);
        ExpandMapStaticRecordBlock((MapStaticRecord *)pMap->pvStaticBlock, pvSavedStaticBlock, pMap->iStaticCount);
        FreeMemory(pvSavedStaticBlock);
        pMap->pvStaticComputedBlock = AllocateMemory(sizeof(AnimationRecord) * (size_t)pMap->iStaticCount);
        memset(pMap->pvStaticComputedBlock, 0, sizeof(AnimationRecord) * (size_t)pMap->iStaticCount);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading light data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("MPSL", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    if (iChunkSize <= 4)
    {
        pMap->iLightCount = 0;
        pMap->pvLightBlock = NULL;
    }
    else
    {
        pMap->iLightCount = ReadFileInt(file);
        pMap->pvLightBlock = (char *)AllocateMemory(sizeof(MapLightRecord) * (size_t)pMap->iLightCount);
        pvSavedLightBlock = (SavedMapLightRecord *)AllocateMemory(sizeof(SavedMapLightRecord) * (size_t)pMap->iLightCount);
        ReadBlock((char *)pvSavedLightBlock, sizeof(SavedMapLightRecord) * (size_t)pMap->iLightCount, file);
        ExpandMapLightRecordBlock((MapLightRecord *)pMap->pvLightBlock, pvSavedLightBlock, pMap->iLightCount);
        FreeMemory(pvSavedLightBlock);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading flat data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("MPSF", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    if (iChunkSize <= 4)
    {
        pMap->iFlatCount = 0;
        pMap->pvFlatBlock = NULL;
    }
    else
    {
        pMap->iFlatCount = ReadFileInt(file);
        pMap->pvFlatBlock = (char *)AllocateMemory(sizeof(MapFlatRecord) * (size_t)pMap->iFlatCount);
        pvSavedFlatBlock = (SavedMapFlatRecord *)AllocateMemory(sizeof(SavedMapFlatRecord) * (size_t)pMap->iFlatCount);
        ReadBlock((char *)pvSavedFlatBlock, sizeof(SavedMapFlatRecord) * (size_t)pMap->iFlatCount, file);
        ExpandMapFlatRecordBlock((MapFlatRecord *)pMap->pvFlatBlock, pvSavedFlatBlock, pMap->iFlatCount);
        FreeMemory(pvSavedFlatBlock);
    }

    Log("RAI.LOG", "OpenRAI( %s ) Loading marker data", strMapName);
    rewind(file);
    if (FindChunkSize("MPMK", file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->iMarkerCount = ReadFileInt(file);
    pMap->pvMarkerBlock = AllocateMemory(12 * (size_t)pMap->iMarkerCount);
    ReadBlock(pMap->pvMarkerBlock, 12 * (size_t)pMap->iMarkerCount, file);
    pMap->pvMarkerFlagBlock = AllocateMemory((size_t)pMap->iMarkerCount);
    ReadBlock(pMap->pvMarkerFlagBlock, (size_t)pMap->iMarkerCount, file);

    Log("RAI.LOG", "OpenRAI( %s ) Loading size data", strMapName);
    rewind(file);
    iChunkSize = FindChunkSize("MPSZ", file);
    if (iChunkSize == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(106);
    }
    pMap->pvSizeBlock = AllocateMemory((size_t)iChunkSize);
    ReadBlock(pMap->pvSizeBlock, (size_t)iChunkSize, file);

    CloseFile(file);

    pvRecord = pMap->pvMapRecordBlock;
    pvPreviousScriptRecord = NULL;
    pvTaskScriptChain1A2103 = (TaskScriptRecord1A2103 *)AllocateMemory(sizeof(TaskScriptRecord1A2103) * (size_t)pMap->iMapRecordCount);
    pvScriptRecord = pvTaskScriptChain1A2103;
    Log("RAI.LOG", "OpenRAI( %s ) Processing %d entries", strMapName, pMap->iMapRecordCount);
    for (iRecord = 0; iRecord < pMap->iMapRecordCount; iRecord++)
    {
        if (pMap->iMapRecordCount - 1 == iRecord)
        {
            pvRecord->pNext = NULL;
        }
        else
        {
            pvRecord->pNext = pvRecord + 1;
        }

        if (pvRecord->pvNameSpace != NULL)
        {
            pvRecord->pvNameSpace = pvRecord->pvNameSpace + (intptr_t)pMap->pvNameSpaceBlock;
        }
        else
        {
            pvRecord->pvNameSpace = NULL;
        }

        pvRecord->pvAttributes = pvRecord->pvAttributes + (intptr_t)pMap->pvAttributeBlock;

        if (pvRecord->iAnimationFileCount != 0)
        {
            pvRecord->pvAnimationFiles = pvRecord->pvAnimationFiles + (intptr_t)pMap->pvAnimationFileBlock;
        }
        else
        {
            pvRecord->pvAnimationFiles = NULL;
        }

        if (pvRecord->pvFsphere != NULL)
        {
            pvRecord->pvFsphere = (SphereScaleRecord *)((intptr_t)pvRecord->pvFsphere * 11 + (intptr_t)pMap->pvFsphereBlock);
        }
        else
        {
            pvRecord->pvFsphere = NULL;
        }

        pvRecord->pvScriptStart = pvRecord->pvScriptStart + (intptr_t)pMap->pvScriptBlock;
        pvRecord->pvScriptExit = pvRecord->pvScriptExit + (intptr_t)pvRecord->pvScriptStart;

        if (pvRecord->pvHooks != NULL)
        {
            pvRecord->pvHooks = pvRecord->pvHooks + (intptr_t)pMap->pvHookBlock;
        }
        else
        {
            pvRecord->pvHooks = NULL;
        }

        if (pvRecord->pvLocations != NULL)
        {
            pvRecord->pvLocations = (ObjectLocationRecord *)((intptr_t)pvRecord->pvLocations / 12 * 12 + (intptr_t)pMap->pvLocationBlock);
        }
        else
        {
            pvRecord->pvLocations = NULL;
        }

        pvRecord->pvExtra = (RaiExtraRecord *)((intptr_t)pvRecord->pvExtra / 2 * 2 + (intptr_t)pMap->pvExtraBlock);

        pvRecord->pvAnimationGroups = (RaiAnimationGroupEntry *)((intptr_t)pvRecord->pvAnimationGroups + (intptr_t)pMap->pvAnimationGroupBlock);

        pvRecord->dwLocalVariableOffset = pvRecord->dwLocalVariableSourceOffset;

        pvScriptRecord->strName = pvRecord->strName;
        pvScriptRecord->pvScript = pvRecord->pvScriptStart;
        pvScriptRecord->pvOffset10 = pvRecord->pvHooks;
        pvScriptRecord->iUseCount = (int16_t)pvRecord->iUseCountSource - 1;

        if (pMap->pvVcollideBlock != NULL && pvRecord->pvVcollide != (char *)-1 && pvRecord->iVcollideCount > 0)
        {
            pvRecord->pvVcollide = pvRecord->pvVcollide + (intptr_t)pMap->pvVcollideBlock;
        }
        else
        {
            pvRecord->pvVcollide = NULL;
            pvRecord->iVcollideCount = 0;
        }

        pvScriptRecord->iSerial = dwTaskScriptSerial1AF280;
        dwTaskScriptSerial1AF280++;

        pvPreviousScriptRecord = pvScriptRecord;
        pvScriptRecord = pvScriptRecord + 1;
        pvPreviousScriptRecord->pNext = pvScriptRecord;

        pvRecord = pvRecord + 1;
    }
    pvPreviousScriptRecord->pNext = NULL;

    SetRAI(pMap);

    Log("RAI.LOG", "OpenRAI( %s ) Exit", strMapName);

    OpenPvoList();

    iMapTotalObjectCount1DE294 = recMapSystemState1A37AE.iTotalObjects;
}

// Address: 0x000A5F9A
// Address: 0x000A5F9A
void SetRAI(RaiMapRecord *pMap)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("RAI.LOG", "SetRAI( %p ) Entry", pMap);

    Log("RAI.LOG", "SetRAI( %p ) Setting %d local variables", pMap, pMap->iLocalVariableCount);
    iTaskScriptStackCount1A210B = pMap->iLocalVariableCount;
    pvTaskScriptStack1A2107 = pMap->piLocalVariableBlock;

    Log("RAI.LOG", "SetRAI( %p ) Setting %d strings", pMap, pMap->iStringTableCount);
    if (pMap->iStringTableCount != 0)
    {
        pvTaskRecordStack1A210F = (void **)pMap->pvStringTableBlock;
        rgbTaskRecordStackMark1A2113 = AllocateMemory(pMap->iStringTableCount);
        memset(rgbTaskRecordStackMark1A2113, 0, (size_t)pMap->iStringTableCount);
        iTaskRecordStackCount1A2117 = pMap->iStringTableCount;
        iTaskScriptStackOffset1A211B = (int)(sizeof(void *) * (size_t)pMap->iStringTableCount);
    }
    else
    {
        pvTaskRecordStack1A210F = NULL;
        rgbTaskRecordStackMark1A2113 = NULL;
        iTaskRecordStackCount1A2117 = 0;
        iTaskScriptStackOffset1A211B = 0;
    }

    Log("RAI.LOG", "SetRAI( %p ) Setting %d map markers", pMap, pMap->iMarkerCount);
    SetRaiMarkers(pMap);

    Log("RAI.LOG", "SetRAI( %p ) Exit", pMap);
}

// Address: 0x000A7E1E
// Address: 0x000A7E1E
int SetRaiMarkers(RaiMapRecord *pMap)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strStaticMarkerName = strRaiStaticMarkerName192FC3;
    AnimationRecord *pvStaticComputed = (AnimationRecord *)pMap->pvStaticComputedBlock;

    pwMapGridRemapActiveCell1A3796 = NULL;
    recMapSystemState1A37AE.pvMapChainHead = NULL;
    recMapSystemState1A37AE.pvStaticChainHead = NULL;
    recMapSystemState1A37AE.pvLightChainHead = NULL;
    recMapSystemState1A37AE.pvFlatChainHead = NULL;
    recMapSystemState1A37AE.iTotalObjects = iObjectPoolCount1A3749 + 3;
    recMapSystemState1A37AE.iTotalStatics = 0;
    recMapSystemState1A37AE.iTotalLights = 0;
    recMapSystemState1A37AE.iTotalFlats = 0;
    dwUnknown1A2CFF = 0;

    int iTotalSteps = 2 * (pMap->iFlatCount + pMap->iLightCount + pMap->iStaticCount + pMap->iRopeCount + pMap->iObjectCount);
    int iCurrentStep = iTotalSteps / 2;

    DrawLoadingBar(iTotalSteps, iCurrentStep);

    if (recSystemLoadFlags1A1D1A.cStaticsLoad != 0)
    {
        MapStaticRecord *pvStaticRecord = (MapStaticRecord *)pMap->pvStaticBlock;
        recMapSystemState1A37AE.iTotalStatics = pMap->iStaticCount;

        for (int iStaticIndex = 0; iStaticIndex < pMap->iStaticCount; iStaticIndex++)
        {
            strcpy(strStaticMarkerName, MakeFxArtPath((char *)&pvStaticRecord->pLast));
            pvStaticRecord->pLast = NULL;
            pvStaticRecord->pNext = pvStaticRecord->pLast;
            AppendMapStatic(pvStaticRecord);
            pvStaticRecord->pvDataBlock = GetResourceSubBlockByName(strStaticMarkerName);
            ResourceObjectBlockRecord *pvResourceRecord = FindResourceObjectBlockRecordByName(strStaticMarkerName);
            if (pvResourceRecord != NULL)
            {
                pvStaticRecord->bFlag41 = (unsigned char)pvResourceRecord->bUnknown11;
            }

            AnimationRecord *pvAnimation = pvStaticComputed;
            pvStaticComputed = (AnimationRecord *)((char *)pvStaticComputed + sizeof(AnimationRecord));
            pvStaticRecord->pvAnimation = pvAnimation;
            pvAnimation->recPosition.fltX = (float)pvStaticRecord->recPosition.iX;
            pvAnimation->recPosition.fltY = (float)pvStaticRecord->recPosition.iY;
            pvAnimation->recPosition.fltZ = (float)pvStaticRecord->recPosition.iZ;
            pvAnimation->pvSubBlock = pvStaticRecord->pvDataBlock;
            memcpy(pvAnimation->rgfltMatrix2C, &pvStaticRecord->rgiMatrix1C[0], sizeof(pvAnimation->rgfltMatrix2C));
            InitAnimationRecord(pvAnimation);
            recMapSystemState1A37AE.iTotalStaticBytes += MAP_STATIC_RECORD_SIZE;
            pvStaticRecord = (MapStaticRecord *)((char *)pvStaticRecord + sizeof(MapStaticRecord));
            DrawLoadingBar(iTotalSteps, iCurrentStep++);
        }
    }

    if (recSystemLoadFlags1A1D1A.cLightsLoad != 0)
    {
        MapLightRecord *pvLightRecord = (MapLightRecord *)pMap->pvLightBlock;
        recMapSystemState1A37AE.iTotalLights = pMap->iLightCount;

        for (int iLightIndex = 0; iLightIndex < pMap->iLightCount; iLightIndex++)
        {
            if (pvLightRecord->bLightKeepFlag == 1 && recWorldLoadState1A3F58.iWorldNumber == pvLightRecord->ptrLastChain)
            {
                recMapSystemState1A37AE.iTotalLightBytes += MAP_LIGHT_RECORD_SIZE;
                pvLightRecord->ptrLastChain = 0;
                AppendMapLight(pvLightRecord);
            }
            pvLightRecord = (MapLightRecord *)((char *)pvLightRecord + sizeof(MapLightRecord));
        }
    }

    if (recSystemLoadFlags1A1D1A.cFlatsLoad != 0)
    {
        MapFlatRecord *pvFlatRecord = (MapFlatRecord *)pMap->pvFlatBlock;
        recMapSystemState1A37AE.iTotalFlats = pMap->iFlatCount;

        for (int iFlatIndex = 0; iFlatIndex < pMap->iFlatCount; iFlatIndex++)
        {
            AppendMapFlat(pvFlatRecord);
            recMapSystemState1A37AE.iTotalFlatBytes += MAP_FLAT_RECORD_SIZE;
            pvFlatRecord = (MapFlatRecord *)((char *)pvFlatRecord + sizeof(MapFlatRecord));
            DrawLoadingBar(iTotalSteps, iCurrentStep++);
        }
    }

    if (recSystemLoadFlags1A1D1A.cRopesLoad != 0)
    {
        RopeMapMarkerRecord *pvRopeRecord = (RopeMapMarkerRecord *)pMap->pvRopeBlock;

        for (int iRopeIndex = 0; iRopeIndex < pMap->iRopeCount; iRopeIndex++)
        {
            MapRAIRope(pvRopeRecord);
            pvRopeRecord = (RopeMapMarkerRecord *)((char *)pvRopeRecord + sizeof(RopeMapMarkerRecord));
            DrawLoadingBar(iTotalSteps, iCurrentStep++);
        }
    }

    if (recSystemLoadFlags1A1D1A.cObjectsLoad != 0)
    {
        RaiObjectMarkerRecord *pvMarkerRecord = (RaiObjectMarkerRecord *)pMap->pvObjectBlock;

        for (int iMarkerIndex = 0; iMarkerIndex < pMap->iObjectCount; iMarkerIndex++)
        {
            if (pvMarkerRecord->bKind == 6)
            {
                if ((int)pvMarkerRecord->wWorldNumber == recWorldLoadState1A3F58.iWorldNumber)
                {
                    CodeRecord *pvCode = AppendMapCode((unsigned short)(pvMarkerRecord->recPosition.iX >> 8),
                        (unsigned short)(pvMarkerRecord->recPosition.iZ >> 8));
                    pvCode->recPosition.iX = pvMarkerRecord->recPosition.iX;
                    pvCode->recPosition.iY = pvMarkerRecord->recPosition.iY;
                    pvCode->recPosition.iZ = pvMarkerRecord->recPosition.iZ;
                    pvCode->bGateByte = 1;
                    pvCode->iSerial = 0;
                    SetCodeScriptLinks(pvMarkerRecord->strObjectName, pvCode);
                    ObjectRecord *pvGateObject = OpenCodeRecord(pvCode);
                    pvGateObject->pvLight = GetLightBlock(pvGateObject);
                    LightBlock *pvGateLight = pvGateObject->pvLight;
                    pvGateLight->bLightOn = 1;
                    pvGateLight->bLightOnRequest = pvGateLight->bLightOn;
                    pvGateLight->wIntensityTarget = pvMarkerRecord->wLightIntensity;
                    pvGateLight->wIntensity = pvGateLight->wIntensityTarget;
                    pvGateLight->wRadiusTarget = pvMarkerRecord->wLightRadius;
                    pvGateLight->wRadius = pvGateLight->wRadiusTarget;
                    pvGateLight->recColor.wRed = pvMarkerRecord->recColor.wRed;
                    pvGateLight->wColorRedTarget = pvGateLight->recColor.wRed;
                    pvGateLight->recColor.wGreen = pvMarkerRecord->recColor.wGreen;
                    pvGateLight->wColorGreenTarget = pvGateLight->recColor.wGreen;
                    pvGateLight->recColor.wBlue = pvMarkerRecord->recColor.wBlue;
                    pvGateLight->wColorBlueTarget = pvGateLight->recColor.wBlue;
                    CloseCodeRecord(pvGateObject, pvCode);
                    recMapSystemState1A37AE.iTotalCodeBytes += MAP_CODE_RECORD_SIZE;
                }
            }
            else if (pvMarkerRecord->bKind == 2)
            {
                CodeRecord *pvCode = AppendMapCode((unsigned short)(pvMarkerRecord->recPosition.iX >> 8),
                    (unsigned short)(pvMarkerRecord->recPosition.iZ >> 8));
                pvCode->recPosition.iX = pvMarkerRecord->recPosition.iX;
                pvCode->recPosition.iY = pvMarkerRecord->recPosition.iY;
                pvCode->recPosition.iZ = pvMarkerRecord->recPosition.iZ;
                pvCode->iSerial = dword_1A5A1A++;
                recMapSystemState1A37AE.iTotalCodeBytes += MAP_CODE_RECORD_SIZE;
                SetCodeScriptLinks(pvMarkerRecord->strObjectName, pvCode);
            }
            else
            {
                ObjectRecord *pvObject;

                if (pvMarkerRecord->bActiveFlag != 0)
                {
                    pvObject = OpenActiveObject();
                }
                else
                {
                    pvObject = AppendMapObject((unsigned short)(pvMarkerRecord->recPosition.iX >> 8),
                        (unsigned short)(pvMarkerRecord->recPosition.iZ >> 8));
                }

                pvObject->recPosition.iX = pvMarkerRecord->recPosition.iX;
                pvObject->recPosition.iY = pvMarkerRecord->recPosition.iY;
                pvObject->recPosition.iZ = pvMarkerRecord->recPosition.iZ;
                pvObject->recLocation.iX = pvObject->recPosition.iX;
                pvObject->recLocation.iY = pvObject->recPosition.iY;
                pvObject->recLocation.iZ = pvObject->recPosition.iZ;
                recMapSystemState1A37AE.iTotalObjects++;
                recMapSystemState1A37AE.iTotalObjectBytes += MAP_OBJECT_RECORD_SIZE;
                pvObject->iId = (int16_t)recMapSystemState1A37AE.iTotalObjects;
                OpenRAIObject(pvMarkerRecord->strObjectName, pvObject, (int)pvMarkerRecord->wSphereScale, FALSE);
                SetObjectStartAngles(pvObject, (int *)&pvMarkerRecord->recAngle.iX);

                if (pvMarkerRecord->bKind < 3)
                {
                    if (pvMarkerRecord->bKind == 1)
                    {
                        if (pvObject->pvAnimation == NULL && pvObject->b3DArtObject == 0 && pvMarkerRecord->strArtFileName[0] != 0)
                        {
                            if (pvMarkerRecord->bFrameCount == 1)
                            {
                                Log("RAI.LOG", "OpenRAIMap( %p ) Loading ROB file %s, static data %d",
                                    pMap, MakeFxArtPath(pvMarkerRecord->strArtFileName), (int)pvObject->b3DArtObject);
                                pvObject->b3DArtObject = 1;
                                pvObject->pv3DArtFrame = GetResourceSubBlockByName(MakeFxArtPath(pvMarkerRecord->strArtFileName));
                                ResourceObjectBlockRecord *pvResourceRecord = FindResourceObjectBlockRecordByName(MakeFxArtPath(pvMarkerRecord->strArtFileName));
                                if (pvResourceRecord != NULL)
                                {
                                    pvObject->bFlag1B = (unsigned char)pvResourceRecord->bUnknown11;
                                }
                                pvObject->pvAnimation = NULL;
                            }
                            else
                            {
                                pvObject->pvAnimation = (int16_t *)AllocateMemory(2 * (int)pvMarkerRecord->bFrameCount + 2);
                                int16_t *pwAnimation = pvObject->pvAnimation;
                                OpenTrackRecord(pwAnimation, "0x%p: anim list", pvObject);
                                *pwAnimation++ = (int16_t)pvMarkerRecord->bFrameCount;
                                b3DManagerNewObjectLock1A3FBB = 0;
                                int iObjectHandle = (ManLoad3dObject(MakeFxArtPath(pvMarkerRecord->strArtFileName)) & 0xFF) << 8;

                                for (int iFrameIndex = 0; iFrameIndex < (int)pvMarkerRecord->bFrameCount; iFrameIndex++)
                                {
                                    *pwAnimation++ = (int16_t)(iObjectHandle | iFrameIndex);
                                }

                                if (pvObject->pvSphere != NULL)
                                {
                                    FreeMemory(pvObject->pvSphere);
                                }
                                memcpy(&pvObject->recSize, FindResourceObjectDataByName(MakeFxArtPath(pvMarkerRecord->strArtFileName)), sizeof(ObjectSizeRecord));
                                pvObject->pvSphere = BuildSphereObject(&pvObject->recSize, 256);
                                OpenTrackRecord(pvObject->pvSphere, "0x%p: sphere_object", pvObject);
                                if (pvObject->pvFamily != NULL)
                                {
                                    pvObject->pvFamily->Flags.bFlag7D = (unsigned char)TakeRaiOpenCounter();
                                }
                            }
                        }

                        OpenRaiAnimation(pvMarkerRecord->strObjectName, pvObject);
                        pvObject->pvAnimationBlock = NULL;
                    }
                }
                else if (pvMarkerRecord->bKind <= 3)
                {
                    flat(pvObject, (int16_t)pvMarkerRecord->wFlatTextureBits);
                }
                else if (pvMarkerRecord->bKind == 4)
                {
                    pvObject->pvLight = GetLightBlock(pvObject);
                    LightBlock *pvObjectLight = pvObject->pvLight;
                    pvObjectLight->bLightOn = 1;
                    pvObjectLight->bLightOnRequest = pvObjectLight->bLightOn;
                    pvObjectLight->wIntensityTarget = pvMarkerRecord->wLightIntensity;
                    pvObjectLight->wIntensity = pvObjectLight->wIntensityTarget;
                    pvObjectLight->wRadiusTarget = pvMarkerRecord->wLightRadius;
                    pvObjectLight->wRadius = pvObjectLight->wRadiusTarget;
                }
            }

            pvMarkerRecord = (RaiObjectMarkerRecord *)((char *)pvMarkerRecord + sizeof(RaiObjectMarkerRecord));
            DrawLoadingBar(iTotalSteps, iCurrentStep++);
        }
    }

    return FlushFmanBuildLists();
}

// Address: 0x000A946F
// Address: 0x000A946F
int CheckSoup386Checksum(int iChecksum)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iDebugDefChecksum == 0)
    {
        return TRUE;
    }

    memset(strSoup386DefinitionPath193258, 0, sizeof(strSoup386DefinitionPath193258));
    strcpy(strSoup386DefinitionPath193258, strPathSOUP386);
    strcat(strSoup386DefinitionPath193258, "SOUP386.DEF");

    return ComputeFileChecksum(strSoup386DefinitionPath193258) == iChecksum;
}

// Address: 0x000A9824
// Address: 0x000A9824
int TakeRaiOpenCounter()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSerial = dwRaiOpenCounter1A642E++;
    dwRaiOpenCounter1A642E = (unsigned char)dwRaiOpenCounter1A642E;

    return iSerial;
}

// Address: 0x000A4CD7
// Address: 0x000A4CD7
void OpenRaiSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    WriteLogHeader("RAI.LOG");

    CloseRaiSystem();

    if (strPathFXART[0] == 0)
    {
        strcpy(strPathFXART, "FXART\\");
    }

    if (strPathSOUP386[0] == 0)
    {
        strcpy(strPathSOUP386, "SOUP386\\");
    }

    bRaiSystemOpen1A640A = TRUE;
}

// Address: 0x000A4D37
void CloseRaiSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvRecord;
    RaiMapRecord *pvNext;

    pvRecord = pvRaiChain1A6406;
    while (pvRecord != NULL)
    {
        pvNext = pvRecord->pNext;
        CloseRaiMap(pvRecord);
        pvRecord = pvNext;
    }
    pvRaiChain1A6406 = NULL;
    bRaiSystemOpen1A640A = FALSE;
    dwRaiCounter1F8290 = 0;
    dwRaiCounter1F8294 = 0;
}

// Address: 0x000A4D9C
void CloseRaiMap(RaiMapRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvRecord != NULL)
    {
        if (pvRecord->pvAttributeBlock != NULL)
        {
            FreeMemory(pvRecord->pvAttributeBlock);
        }
        if (pvRecord->pvAnimationGroupBlock != NULL)
        {
            FreeMemory(pvRecord->pvAnimationGroupBlock);
        }
        if (pvRecord->pvNameSpaceBlock != NULL)
        {
            FreeMemory(pvRecord->pvNameSpaceBlock);
        }
        if (pvRecord->pvMapRecordBlock != NULL)
        {
            FreeMemory(pvRecord->pvMapRecordBlock);
        }
        if (pvRecord->pvAnimationFileBlock != NULL)
        {
            FreeMemory(pvRecord->pvAnimationFileBlock);
        }
        if (pvRecord->pvFsphereBlock != NULL)
        {
            FreeMemory(pvRecord->pvFsphereBlock);
        }
        if (pvRecord->pvStringBlock != NULL)
        {
            FreeMemory(pvRecord->pvStringBlock);
        }
        if (pvRecord->pvStringTableBlock != NULL)
        {
            FreeMemory(pvRecord->pvStringTableBlock);
        }
        if (pvRecord->pvScriptBlock != NULL)
        {
            FreeMemory(pvRecord->pvScriptBlock);
        }
        if (pvRecord->pvHookBlock != NULL)
        {
            FreeMemory(pvRecord->pvHookBlock);
        }
        if (pvRecord->pvLocationBlock != NULL)
        {
            FreeMemory(pvRecord->pvLocationBlock);
        }
        if (pvRecord->pvExtraBlock != NULL)
        {
            FreeMemory(pvRecord->pvExtraBlock);
        }
        if (pvRecord->piLocalVariableBlock != NULL)
        {
            FreeMemory(pvRecord->piLocalVariableBlock);
        }
        if (pvRecord->pvFlatBlock != NULL)
        {
            FreeMemory(pvRecord->pvFlatBlock);
        }
        if (pvRecord->pvMarkerBlock != NULL)
        {
            FreeMemory(pvRecord->pvMarkerBlock);
        }
        if (pvRecord->pvMarkerFlagBlock != NULL)
        {
            FreeMemory(pvRecord->pvMarkerFlagBlock);
        }
        if (pvRecord->pvLightBlock != NULL)
        {
            FreeMemory(pvRecord->pvLightBlock);
        }
        if (pvRecord->pvStaticBlock != NULL)
        {
            FreeMemory(pvRecord->pvStaticBlock);
        }
        if (pvRecord->pvRopeBlock != NULL)
        {
            FreeMemory(pvRecord->pvRopeBlock);
        }
        if (pvRecord->pvObjectBlock != NULL)
        {
            FreeMemory(pvRecord->pvObjectBlock);
        }
        if (pvRecord->pvSizeBlock != NULL)
        {
            FreeMemory(pvRecord->pvSizeBlock);
        }
        if (pvRecord->pvVcollideBlock != NULL)
        {
            FreeMemory(pvRecord->pvVcollideBlock);
        }
        if (pvRecord->pvStaticComputedBlock != NULL)
        {
            FreeMemory(pvRecord->pvStaticComputedBlock);
        }
        CloseFlatP();
        ClearTextureGroup(31);
        FreeMemory(pvRecord);
        ClosePvoList();
    }
}

// Address: 0x000A60D5
// Address: 0x000A60D5
RaiScriptRecord *FirstTimeRAI(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvMapRecord = pvRaiChain1A6406;
    RaiScriptRecord *pvRecord = pvMapRecord->pvMapRecordBlock;
    char *strRecordName = strFirstTimeRaiRecordName192A0A;
    int iRecord;

    if (strnicmp(strName, strPathSOUP386, strlen(strPathSOUP386)) == 0)
    {
        strcpy(strRecordName, strName + strlen(strPathSOUP386));
    }
    else
    {
        strcpy(strRecordName, strName);
    }

    strupr(strRecordName);

    if (strlen(strRecordName) > 3 && stricmp(strRecordName + strlen(strRecordName) - 3, ".AI") == 0)
    {
        strRecordName[strlen(strRecordName) - 3] = 0;
    }

    for (iRecord = 0; ; iRecord++)
    {
        if (iRecord >= pvMapRecord->iMapRecordCount)
        {
            strcpy(strAccessString1, strRecordName);
            strcpy(strAccessString2, strName);
            ErrorLog("FirstTimeRAI( %s ) Missing AI in RGM file, original filename %s", strName, strRecordName);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "rai.c");
            SysExit(107);
        }

        if (stricmp(strRecordName, pvRecord->strName) == 0)
        {
            break;
        }

        pvRecord++;
    }

    if (pvRecord->iOpenCount > 0)
    {
        pvRecord->dwLocalVariableSourceOffset += (int)(sizeof(void *) * pvRecord->iScriptWordCount);
    }

    pvRecord->iOpenCount++;

    return pvRecord;
}

// Address: 0x000A6434
// Address: 0x000A6434
RaiScriptRecord *FindRaiRecordByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvMapRecord = pvRaiChain1A6406;
    RaiScriptRecord *pvRecord = pvMapRecord->pvMapRecordBlock;
    char *strRecordName = strRaiRecordName192BA3;
    int iRecord;

    if (strnicmp(strName, strPathSOUP386, strlen(strPathSOUP386)) == 0)
    {
        strcpy(strRecordName, strName + strlen(strPathSOUP386));
    }
    else
    {
        strcpy(strRecordName, strName);
    }

    if (strlen(strRecordName) > 3 && stricmp(strRecordName + strlen(strRecordName) - 3, ".AI") == 0)
    {
        strRecordName[strlen(strRecordName) - 3] = 0;
    }

    for (iRecord = 0; iRecord < pvMapRecord->iMapRecordCount; iRecord++)
    {
        if (stricmp(strRecordName, pvRecord->strName) == 0)
        {
            return pvRecord;
        }

        pvRecord++;
    }

    return NULL;
}

// Address: 0x000A63A1
// Address: 0x000A63A1
RaiScriptRecord *FindRaiRecordByScriptStart(char *pvScriptStart)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvMapRecord = pvRaiChain1A6406;
    RaiScriptRecord *pvRecord = pvMapRecord->pvMapRecordBlock;
    int iRecord;

    for (iRecord = 0; ; iRecord++)
    {
        if (iRecord >= pvMapRecord->iMapRecordCount)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "rai.c");
            SysExit(104);
            return NULL;
        }

        if (pvRecord->pvScriptStart == pvScriptStart)
        {
            return pvRecord;
        }

        pvRecord++;
    }
}

// Address: 0x000A624A
// Address: 0x000A624A
RaiScriptRecord *FindRAI(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvMapRecord = pvRaiChain1A6406;
    RaiScriptRecord *pvRecord = pvMapRecord->pvMapRecordBlock;
    char *strRecordName = strRaiRecordName192AD6;
    int iRecord;

    if (strnicmp(strName, strPathSOUP386, strlen(strPathSOUP386)) == 0)
    {
        strcpy(strRecordName, strName + strlen(strPathSOUP386));
    }
    else
    {
        strcpy(strRecordName, strName);
    }

    strupr(strRecordName);

    if (strlen(strRecordName) > 3 && stricmp(strRecordName + strlen(strRecordName) - 3, ".AI") == 0)
    {
        strRecordName[strlen(strRecordName) - 3] = 0;
    }

    for (iRecord = 0; iRecord < pvMapRecord->iMapRecordCount; iRecord++)
    {
        if (stricmp(strRecordName, pvRecord->strName) == 0)
        {
            return pvRecord;
        }

        pvRecord++;
    }

    strcpy(strAccessString1, strRecordName);
    strcpy(strAccessString2, strName);
    ErrorLog("FindRAI( %s ) Missing AI in RGM file, original filename %s", strName, strRecordName);
    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "rai.c");
    SysExit(107);

    return NULL;
}

// Address: 0x000A957E
MapMarkerRecord *GetMapMarker(int iMarker)
{
    LOG_INCOMPLETE_FUNCTION()

    MapMarkerRecord *pvMarker;

    if (bRaiSystemOpen1A640A == FALSE)
    {
        if (iMarker < 0 || iMarker >= RAI_FALLBACK_MARKER_COUNT)
        {
            SysExit(29);
        }
        if (rgbMarkerFlag1F7C0C[iMarker] == 0)
        {
            SysExit(28);
        }
        pvMarker = &rgrecMarker1F7C8C[iMarker];
    }
    else
    {
        if (iMarker < 0 || iMarker >= pvRaiChain1A6406->iMarkerCount)
        {
            ErrorLog("GetMapMarker( %d ) Marker out of range, total markers %d", iMarker, pvRaiChain1A6406->iMarkerCount);
            SysExit(29);
        }
        if (pvRaiChain1A6406->pvMarkerFlagBlock[iMarker] != 1)
        {
            SysExit(28);
        }
        pvMarker = (MapMarkerRecord *)(pvRaiChain1A6406->pvMarkerBlock + 12 * iMarker);
    }

    return pvMarker;
}

// Address: 0x000A9646
int DisplayMarkersA9646()
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvMarkerFlagBlock = pvRaiChain1A6406->pvMarkerFlagBlock;
    MapMarkerRecord *pvMarker = (MapMarkerRecord *)pvRaiChain1A6406->pvMarkerBlock;
    int iMarker = 0;

    if (bRaiSystemOpen1A640A != 0)
    {
        for (; iMarker < pvRaiChain1A6406->iMarkerCount; ++iMarker)
        {
            if (*pvMarkerFlagBlock != 0)
            {
                ShowMarkerB829A(pvMarker->recPosition.iX, pvMarker->recPosition.iY, RAI_MARKER_MODE, pvMarker->recPosition.iZ, -1, 1, 256);
            }

            ++pvMarkerFlagBlock;
            ++pvMarker;
        }
    }

    return iMarker;
}

// Address: 0x000A6530
// Address: 0x000A6530
ObjectRecord *OpenRAIObject(char *strName, ObjectRecord *pvObject, int iSphereScale, int bCreateNewObject)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvMapRecord;
    RaiScriptRecord *pvRecord;
#if defined(PORTED)
    RaiExtraRecord *pvExtraRecord = NULL;
#else
    RaiExtraRecord *pvExtraRecord;
#endif
    ResourceObjectBlockRecord *pvResourceRecord;
    ObjectSizeRecord *pvSizeRecord;
    ObjectLocationRecord *pvLocation;
    ObjectLocationRecord *pvLocationSource;
    SphereScaleRecord *pvScaleEntry;
    unsigned char *pbScaleEntry;
    int16_t *pwAnimation;
    char *strFileName;
    int iAnimationFile;
    int iAnimationEntry;
    int iFileCount;
    int iFaces;
    int iHandle;
#if defined(PORTED)
    int iLocalWord;
#endif
    int iLocationCount;
    int iScaleEntry;
    int iFrameIndex;
    int iScale;

    int iExtraWord08;
    int iExtraVirtualTexture = 0;

    pvMapRecord = pvRaiChain1A6406;
    bRaiMultiFileAnimation1F828C = 0;

    if (bCreateNewObject == 0)
    {
        pvRecord = FirstTimeRAI(strName);
    }
    else
    {
        pvRecord = FindRAI(strName);
    }

    Log("RAI.LOG", "OpenRAIObject( %s, %p ) Loading RAI file", strName, pvObject);

    if (pvObject == NULL)
    {
        pvObject = OpenActiveObject();
        if (pvObject == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "rai.c");
            SysExit(65);
        }
    }

    if (pvRecord->pvNameSpace != NULL)
    {
        AddLibraryRecord(pvObject, pvRecord->pvNameSpace);
    }

    if (pvRecord->pvExtra != NULL)
    {
        pvExtraRecord = pvRecord->pvExtra;
        pvObject->wVertexIndex = pvExtraRecord->wUnknown00;
        pvObject->wVertexIndex2 = pvExtraRecord->wUnknown02;
        pvObject->wVertexIndex3 = pvExtraRecord->wUnknown04;
        pvObject->wVertexIndex4 = pvExtraRecord->wUnknown06;
        iExtraWord08 = pvExtraRecord->wUnknown08;
        iExtraVirtualTexture = pvExtraRecord->wVirtualTexture;
    }

    if (strDebugMonitorObject[0] != 0 && stricmp(strName, strDebugMonitorObject) == 0)
    {
        pvDebugMonitorObject1A642A = pvObject;
        pvRtxAutomaticallySelectedObjectAddress = pvDebugMonitorObject1A642A;
    }

    if (pvRecord->iAnimationFileCount == 0)
    {
        pvObject->wCharacterAnimationHandle = -1;
        pvObject->wCharacterAnimationFrame = pvObject->wCharacterAnimationHandle;
        pvObject->pvAnimationBlock = NULL;
    }
    else if (pvRecord->iUnknown2D == -1 && pvRecord->iAnimationFileCount == 1 && pvRecord->iAnimationCount <= 1)
    {
        strFileName = pvRecord->pvAnimationFiles + 5;
        b3DManagerNewObjectLock1A3FBB = tolower((unsigned char)strFileName[0]) == 's';
        strFileName++;
        pvObject->b3DArtObject = 1;
        pvObject->pv3DArtFrame = GetResourceSubBlockByName(strFileName);
        pvResourceRecord = FindResourceObjectBlockRecordByName(strFileName);
        if (pvResourceRecord != NULL)
        {
            pvObject->bFlag1B = pvResourceRecord->bUnknown11;
        }
        pvObject->pvAnimation = NULL;
    }
    else
    {
        pvObject->pvAnimation = (int16_t *)AllocateMemory(2 * (pvRecord->iAnimationCount + 1));
        pwAnimation = pvObject->pvAnimation;
        *pwAnimation++ = (int16_t)pvRecord->iAnimationCount;
        strFileName = pvRecord->pvAnimationFiles;

        for (iAnimationFile = 0; iAnimationFile < pvRecord->iAnimationFileCount; iAnimationFile++)
        {
            iFaces = *(int *)strFileName;
            strFileName += 4;
            iFileCount = (unsigned char)strFileName[0];
            strFileName++;
            if (iFileCount > 255)
            {
                iFileCount = 255;
            }
            b3DManagerNewObjectLock1A3FBB = tolower((unsigned char)strFileName[0]) == 's';
            strFileName++;
            if (pvExtraRecord->wVirtualTexture != 0)
            {
                iHandle = Man3dLoadVirtual(strFileName, pvExtraRecord->wVirtualTexture, iFaces);
            }
            else
            {
                iHandle = ManLoad3dObject(strFileName);
            }
            if (iAnimationFile == 0)
            {
                pvResourceRecord = FindResourceObjectBlockRecordByName(strFileName);
                if (pvResourceRecord != NULL)
                {
                    if (pvResourceRecord->bObjectFrameCount != 0 && (unsigned char)pvResourceRecord->bObjectFrameCount < 0xFE)
                    {
                        pvObject->recAnimation.fltFrameRate = (float)(int16_t)pvResourceRecord->bObjectFrameCount;
                    }
                    pvObject->recAnimation.iFlags = pvResourceRecord->bObjectFlags;
                }
            }
            iHandle = (iHandle & 0xFF) << 8;
            for (iAnimationEntry = 0; iAnimationEntry < iFileCount; iAnimationEntry++)
            {
                *pwAnimation++ = (int16_t)(iHandle | iAnimationEntry);
            }
            while (*strFileName++ != '\0')
            {
            }
        }
        bRaiMultiFileAnimation1F828C = 1;
    }

    pvObject->pvFamily = (FamilyRecord *)AllocateMemory(0x100);
    OpenTrackRecord(pvObject->pvFamily, "0x%p: attribute", pvObject);
    memcpy(pvObject->pvFamily, pvRecord->pvAttributes, 0x100);
    if ((int8_t)pvObject->pvFamily->Flags.bJumpTime <= 0)
    {
        pvObject->pvFamily->Flags.bJumpTime = (unsigned char)recSystemJump1A4CF2.iJumpTime;
    }
    if (pvObject->pvFamily->Flags.bJumpHeight < 1)
    {
        pvObject->pvFamily->Flags.bJumpHeight = (unsigned char)(recSystemJump1A4CF2.iJumpHeight >> 8);
    }
    recMapSystemState1A37AE.iTotalObjectBytes += 0x100;
    if (pvObject->pvFamily->Flags.bWeaponDrawFrameCount == 0)
    {
        pvObject->pvFamily->Flags.bWeaponDrawFrameCount = 2;
    }
    if (pvObject->pvFamily->Flags.bWeaponSheathFrameCount == 0)
    {
        pvObject->pvFamily->Flags.bWeaponSheathFrameCount = 10;
    }
    if (iDebugDisableFamily == 1)
    {
        pvObject->pvFamily->Flags.bMasterId = 0;
        pvObject->pvFamily->Flags.bSlaveId = 0;
    }
    pvObject->pvFamily->Flags.bFlag6Mirror = pvObject->pvFamily->Flags.bFlag06;
    pvObject->pvFamily->Flags.bFlag1Mirror = pvObject->pvFamily->Flags.bFlag01;
    if (bRaiMultiFileAnimation1F828C == 1)
    {
        pvObject->pvFamily->Flags.bFlag7D = (unsigned char)TakeRaiOpenCounter();
    }
    AddGroupAnchor(pvObject);
    AddUserGroupAnchor(pvObject);

    iLocationCount = pvRecord->iLocationCount;
    pvLocationSource = pvRecord->pvLocations;
    AddObjectLocation(pvObject);
    while (--iLocationCount != -1)
    {
        pvLocation = AddObjectLocation(pvObject);
        pvLocation->recPosition.iX += pvLocationSource->recPosition.iX;
        pvLocation->recPosition.iY += pvLocationSource->recPosition.iY;
        pvLocation->recPosition.iZ += pvLocationSource->recPosition.iZ;
        pvLocationSource++;
    }

    pvObject->pvAiHookBlock = pvRecord->pvHooks;
    pvObject->pvScript = pvRecord->pvScriptStart;
    pvObject->pbScriptDataEnd = (unsigned char *)pvRecord->pvScriptExit;
    if (pvObject->pbScriptDataEnd != NULL && pvRecord->pvScriptExit != pvRecord->pvScriptStart)
    {
        pvObject->pbScriptDataStart = (unsigned char *)pvObject->pvScript;
    }
    else
    {
        pvObject->pbScriptDataStart = NULL;
    }

#if defined(SCRIPT_DEBUG)
    if (pvMapRecord->pvScriptBlock != NULL
        && iPortedRaiScriptBlockSize > 0
        && iDebugScriptPositionReportCount < 8
        && pvRecord->pvScriptStart != NULL
        && (pvRecord->pvScriptStart < pvMapRecord->pvScriptBlock
            || pvRecord->pvScriptStart >= pvMapRecord->pvScriptBlock + iPortedRaiScriptBlockSize
            || (pvRecord->pvScriptExit != NULL
                && (pvRecord->pvScriptExit < pvMapRecord->pvScriptBlock
                    || pvRecord->pvScriptExit > pvMapRecord->pvScriptBlock + iPortedRaiScriptBlockSize))))
    {
#if defined(_DEBUG)
        char *pvHeapBase;
        char *pvHeapBlock;
        size_t uHeapBlockLength;
        int iHeapAllocated;
        int iHeapAnswer;
#endif

        ++iDebugScriptPositionReportCount;
        Log("GENERAL.LOG",
            "SCRPOS site=rai_open rec=%p recstart=%p recexit=%p block=%p size=%d words=%d obj=%p",
            (void *)pvRecord, (void *)pvRecord->pvScriptStart, (void *)pvRecord->pvScriptExit,
            (void *)pvMapRecord->pvScriptBlock, iPortedRaiScriptBlockSize, pvRecord->iScriptWordCount,
            (void *)pvObject);
#if defined(_DEBUG)
        iHeapAnswer = WatcomHeapDiagLocate(pvRecord->pvScriptStart, &pvHeapBase, &pvHeapBlock,
            &uHeapBlockLength, &iHeapAllocated);
        Log("GENERAL.LOG", "SCRHEAP site=rai_open recstart=%p answer=%d miniheap=%p block=%p len=%d alloc=%d",
            (void *)pvRecord->pvScriptStart, iHeapAnswer, (void *)pvHeapBase, (void *)pvHeapBlock,
            (int)uHeapBlockLength, iHeapAllocated);
#endif
    }
#endif

    if (pvRecord->iScriptWordCount != 0)
    {
        if (bCreateNewObject != 0)
        {
            pvObject->iScriptStackOffset = 0;
            pvObject->iScriptStackOffset = 0;
#if defined(PORTED)
            pvObject->pvRuntimeLocalList = AllocateMemory(sizeof(intptr_t) * (size_t)pvRecord->iScriptWordCount);
            OpenTrackRecord(pvObject->pvRuntimeLocalList, "0x%p: runtime locals list", pvObject);
            for (iLocalWord = 0; iLocalWord < pvRecord->iScriptWordCount; iLocalWord++)
            {
                ((intptr_t *)pvObject->pvRuntimeLocalList)[iLocalWord] =
                    pvMapRecord->piLocalVariableBlock[pvRecord->dwLocalVariableOffset / (int)sizeof(void *) + iLocalWord];
            }
#else
            pvObject->pvRuntimeLocalList = AllocateMemory(4 * pvRecord->iScriptWordCount);
            OpenTrackRecord(pvObject->pvRuntimeLocalList, "0x%p: runtime locals list", pvObject);
            memcpy(pvObject->pvRuntimeLocalList, (int *)pvMapRecord->piLocalVariableBlock + pvRecord->dwLocalVariableOffset / 4, 4 * pvRecord->iScriptWordCount);
#endif
            pvObject->bRuntimeLocalCount = (unsigned char)pvRecord->iScriptWordCount;
        }
        else
        {
            pvObject->iScriptStackOffset = pvRecord->dwLocalVariableSourceOffset;
            pvObject->bRuntimeLocalCount = 0;
            pvObject->pvRuntimeLocalList = NULL;
        }
    }
    else
    {
        pvObject->iScriptStackOffset = -1;
        pvObject->bRuntimeLocalCount = 0;
        pvObject->pvRuntimeLocalList = NULL;
    }

    if (pvRecord->iUnknown41 != 0)
    {
        pvObject->iRecordStackOffset = pvRecord->iUnknown49;
    }
    else
    {
        pvObject->iRecordStackOffset = -1;
    }

    pvObject->iSphereScaleHeader = (int16_t)pvRecord->iSphereScaleCount;
    pvObject->pvSphereScaleBlock = NULL;
    if (pvObject->iSphereScaleHeader != 0)
    {
        pvObject->pvSphereScaleBlock = pvRecord->pvFsphere;
        pvScaleEntry = pvObject->pvSphereScaleBlock;
        pbScaleEntry = (unsigned char *)pvScaleEntry;
        for (iScaleEntry = 0; pvObject->iSphereScaleHeader > iScaleEntry; iScaleEntry++)
        {
            if ((pvScaleEntry->bFlags & 4) != 0)
            {
                iFrameIndex = pvScaleEntry->iFrameIndex;
                if (pvObject->pvAnimation[0] <= iFrameIndex || iFrameIndex < 0)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "rai.c");
                    SysExit(60);
                }
                pbScaleEntry[1] = (unsigned char)(pvObject->pvAnimation[iFrameIndex + 1] >> 8);
                pbScaleEntry[2] = (unsigned char)pvObject->pvAnimation[iFrameIndex + 1];
            }
            else
            {
                pbScaleEntry[2] = 0;
                pbScaleEntry[1] = pbScaleEntry[2];
            }
            iScale = (iSystemSphereObjectScale * abs(pvScaleEntry->recSphere.wZ)) >> 8;
            if (iScale < 1)
            {
                iScale = 1;
            }
            pvScaleEntry->wSphereRadius = (int16_t)iScale;
            pvScaleEntry++;
            pbScaleEntry += SPHERE_SCALE_RECORD_SIZE;
        }
    }

    if (pvRecord->pvVcollide != NULL)
    {
        pvObject->pvVcollideEntries = (struct VcollideEntry *)pvRecord->pvVcollide;
        pvObject->iVSphereCount = pvRecord->iVcollideCount;
        OpenTrackRecord(pvObject->pvVcollideEntries, "0x%p: vcollide heap", pvObject);
        pvObject->pvVSphere = (struct SphereRecord *)BuildObjectCopyBlock(pvObject->iVSphereCount);
        OpenTrackRecord(pvObject->pvVSphere, "0x%p: vsphere object", pvObject);
        pvObject->pvVSphere->iNumberOfSpheres = (int16_t)pvObject->iVSphereCount;
    }
    else
    {
        pvObject->pvVcollideEntries = NULL;
        pvObject->iVSphereCount = 0;
        pvObject->pvVSphere = NULL;
    }

    if (pvObject->pvAnimation != NULL && pvRecord->iSizeRecordIndex != -1)
    {
        memcpy(&pvObject->recSize, pvMapRecord->pvSizeBlock + OBJECT_SIZE_RECORD_SIZE * pvRecord->iSizeRecordIndex, OBJECT_SIZE_RECORD_SIZE);
        pvObject->pvSphere = BuildSphereObject(&pvObject->recSize, pvExtraRecord->wSphereScale);
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
        if (pvObject == pvPlayerObject)
        {
            if (pvDefaultSphereObject1A3732 != NULL)
            {
                CloseTrackRecord(pvDefaultSphereObject1A3732, "default_sphere_object");
                FreeMemory(pvDefaultSphereObject1A3732);
            }
            pvDefaultSphereObject1A3732 = BuildSphereObject(&pvObject->recSize, pvExtraRecord->wSphereScale);
            OpenTrackRecord(pvDefaultSphereObject1A3732, "default_sphere_object");
        }
    }
    else if (pvObject->b3DArtObject == 1 && iSphereScale != -1)
    {
        memcpy(&pvObject->recSize, pvMapRecord->pvSizeBlock + OBJECT_SIZE_RECORD_SIZE * pvRecord->iSizeRecordIndex, OBJECT_SIZE_RECORD_SIZE);
        pvObject->pvSphere = BuildSphereObject(&pvObject->recSize, pvExtraRecord->wSphereScale);
        OpenTrackRecord(pvObject->pvSphere, "0x%p: sphere object", pvObject);
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
    }
    else if (pvObject->b3DArtObject == 1)
    {
        pvSizeRecord = ScanObjectSize((struct FmanBuildRecord *)pvObject->pv3DArtFrame);
        memcpy(&pvObject->recSize, pvSizeRecord, OBJECT_SIZE_RECORD_SIZE);
        pvObject->pvSphere = BuildSphereObject(&pvObject->recSize, pvExtraRecord->wSphereScale);
        OpenTrackRecord(pvObject->pvSphere, "0x%p: sphere object", pvObject);
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
    }
    else
    {
        pvObject->recSize.recMax.iX = 12;
        pvObject->recSize.recMin.iX = pvObject->recSize.recMax.iX;
        pvObject->recSize.recMax.iY = 12;
        pvObject->recSize.recMin.iY = pvObject->recSize.recMax.iY;
        pvObject->recSize.recMax.iZ = 12;
        pvObject->recSize.recMin.iZ = pvObject->recSize.recMax.iZ;
        pvObject->recSize.recRadius.iX = 24;
        pvObject->recSize.recRadius.iY = 24;
        pvObject->recSize.recRadius.iZ = 24;
        pvObject->recSize.recCenter.iX = 0;
        pvObject->recSize.recCenter.iY = 0;
        pvObject->recSize.recCenter.iZ = 0;
        pvObject->pvSphere = (struct SphereRecord *)BuildObjectCopyBlock(1);
        OpenTrackRecord(pvObject->pvSphere, "0x%p: sphere object", pvObject);
        pvObject->pvSphere->rgSphere[0].fSize = 12.0f;
        pvObject->pvSphere->rgSphere[0].recCentre.fltX = 0.0f;
        pvObject->pvSphere->rgSphere[0].recCentre.fltY = 0.0f;
        pvObject->pvSphere->rgSphere[0].recCentre.fltZ = 0.0f;
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
    }

    pvObject->iNodeIndex = FindNodeForPosition(pvObject->recPosition.iX >> 8, pvObject->recPosition.iY >> 8, pvObject->recPosition.iZ >> 8);
    pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;

    if (pvObject->pvFamily->Flags.bFlag7A)
    {
        pvObject->pvAnimationBlock = (void *)&pvObject->recAnimation;
        pvObject->recAnimation.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
        pvObject->recAnimation.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
        pvObject->recAnimation.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
        pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, (-(pvObject->recAngle.iY - pvObject->recAppliedAngle.iY)) & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, (-(pvObject->recAngle.iX - pvObject->recAppliedAngle.iX)) & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, (-(pvObject->recAngle.iZ - pvObject->recAppliedAngle.iZ)) & 0x7FF);
    }

    return pvObject;
}

// Address: 0x000A7558
// Address: 0x000A7558
ObjectRecord *OpenRaiAnimation(char *strName, ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiScriptRecord *pvRecord;
    RaiExtraRecord *pvExtraRecord;
    RaiAnimationGroupEntry *pvGroupEntry = NULL;
    AiAnimationRecord *pvAiAnimation;
    AiAnimationGroupRecord *pvAnimationGroup;
    CombatRecord *pvCombat;
    SphereRecord *pvFightSphere;
    ObjectSizeRecord *pvSizeRecord;
    RaiMapRecord *pvMapRecord = pvRaiChain1A6406;
    int iFrameIndex;
    int iFrameScale;
    int iFrameSound;
    int iSphereScale;
    int iSphereIndex;

    pvRecord = FindRAI(strName);
    pvExtraRecord = pvRecord->pvExtra;
    if (pvRecord != NULL)
    {
        pvGroupEntry = pvRecord->pvAnimationGroups;
    }

    if (pvObject->pvAnimation == NULL || pvObject->b3DArtObject == 1)
    {
        return pvObject;
    }

    if (pvObject->pvAiAnimation != NULL)
    {
        FreeMemory(pvObject->pvAiAnimation);
    }

    pvObject->pvAiAnimation = (struct AiAnimationRecord *)AllocateMemory(sizeof(AiAnimationRecord));
    pvAiAnimation = pvObject->pvAiAnimation;
    OpenTrackRecord(pvAiAnimation, "0x%p: anim", pvObject);
    recMapSystemState1A37AE.iTotalObjectBytes += sizeof(AiAnimationRecord);
    memset(pvAiAnimation, 0, sizeof(AiAnimationRecord));
    pvAiAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
    pvAiAnimation->bUnknown12 = (char)pvRecord->iUnknown2D;

    for (; pvGroupEntry->wEntrySize != 0;
         pvGroupEntry = (struct RaiAnimationGroupEntry *)((char *)pvGroupEntry + pvGroupEntry->wEntrySize + 2))
    {
        if ((unsigned short)pvGroupEntry->iGroupIndex >= AI_ANIMATION_GROUP_COUNT)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "rai.c");
            SysExit(61);
        }
        if (pvAiAnimation->rgpAnimationGroup[pvGroupEntry->iGroupIndex] != NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "rai.c");
            SysExit(62);
        }

        pvAnimationGroup = (struct AiAnimationGroupRecord *)AllocateMemory(sizeof(AnimationFrameRecord) * pvGroupEntry->iFrameCount + offsetof(AiAnimationGroupRecord, rgFrame));
        pvAiAnimation->rgpAnimationGroup[pvGroupEntry->iGroupIndex] = pvAnimationGroup;
        OpenTrackRecord(pvAnimationGroup, "0x%p: anim group %d", pvObject, pvGroupEntry->iGroupIndex);
        recMapSystemState1A37AE.iTotalObjectBytes += sizeof(AnimationFrameRecord) * pvGroupEntry->iFrameCount + offsetof(AiAnimationGroupRecord, rgFrame);
        pvAnimationGroup->iFrameCount = pvGroupEntry->wUnknown4;
        pvAnimationGroup->iLastProgramCounter = pvGroupEntry->iFrameCount;
        pvAnimationGroup->bGroupType = pvGroupEntry->bGroupType;
        memcpy(pvAnimationGroup->rgFrame, pvGroupEntry->rgFrameData, sizeof(AnimationFrameRecord) * pvGroupEntry->iFrameCount);

        for (iFrameIndex = 0; pvAnimationGroup->iLastProgramCounter > iFrameIndex; ++iFrameIndex)
        {
            if ((ReadAnimationFrame((unsigned char *)&pvAnimationGroup->rgFrame[iFrameIndex]) & 0xF) != 0)
            {
                continue;
            }

            iAnimationParameter0 = ReadAnimationFrame((unsigned char *)&pvAnimationGroup->rgFrame[iFrameIndex]) >> 4;
            if (pvObject->pvAnimation[0] <= iAnimationParameter0 || iAnimationParameter0 < 0)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "rai.c");
                SysExit(60);
            }

            iFrameScale = (pvObject->pvAnimation[iAnimationParameter0 + 1] >> 8) & 0xFF;
            iFrameSound = pvObject->pvAnimation[iAnimationParameter0 + 1] & 0xFF;
            if (iFrameScale > 0xFF || iFrameSound > 0xFF || iFrameScale < 1 || iFrameSound < 0)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "rai.c");
                SysExit(60);
            }

            WriteAnimationFrame((unsigned char *)&pvAnimationGroup->rgFrame[iFrameIndex], (iFrameScale << 4) | (iFrameSound << 14));
        }
    }

    pvObject->pvCombat = NULL;
    if (pvObject->pvFamily->Flags.bFlag0E != 0)
    {
        iFirstTauntIndex1F0590 = pvExtraRecord->wFirstTauntIndex;
        strFileAccessError = strName;
        BuildCombatRecord(pvObject);
        pvCombat = pvObject->pvCombat;
        memcpy(&pvCombat->recObjectSize, &pvObject->recSize, OBJECT_SIZE_RECORD_SIZE);
        memcpy(&pvCombat->recDefendSize, &pvObject->recSize, OBJECT_SIZE_RECORD_SIZE);
        memcpy(&pvCombat->recFightSize, &pvObject->recSize, OBJECT_SIZE_RECORD_SIZE);
        strFileAccessError = NULL;
        pvCombat->wAttackVertexIndex = pvExtraRecord->wAttackVertexIndex;
        pvCombat->iCombatSphereSize = pvExtraRecord->wCombatSphereSize;
        pvCombat->iCombatSphereSize <<= 8;
        if (pvExtraRecord->wAttackMinRange != 0)
        {
            pvCombat->iAttackMinRange = pvExtraRecord->wAttackMinRange << 8;
        }
        if (pvExtraRecord->wAttackMaxRange != 0)
        {
            pvCombat->iAttackMaxRange = pvExtraRecord->wAttackMaxRange << 8;
        }
        if (pvExtraRecord->wAttackMidRange != 0)
        {
            pvCombat->iIdealRange = pvExtraRecord->wAttackMidRange << 8;
        }

        if (pvRecord->iFightSizeRecordIndex == -1)
        {
            pvCombat->pvFightSphere = NULL;
        }
        else
        {
            pvSizeRecord = (ObjectSizeRecord *)(pvMapRecord->pvSizeBlock + OBJECT_SIZE_RECORD_SIZE * pvRecord->iFightSizeRecordIndex);
            memcpy(&pvCombat->recFightSize, pvSizeRecord, OBJECT_SIZE_RECORD_SIZE);
            pvCombat->pvFightSphere = BuildSphereObject(pvSizeRecord, pvExtraRecord->wSphereScale);
            pvFightSphere = pvCombat->pvFightSphere;
            iSphereScale = pvCombat->recFightSize.recMin.iZ;
            if (iSphereScale < pvCombat->recFightSize.recMax.iZ)
            {
                iSphereScale = pvCombat->recFightSize.recMax.iZ;
            }
            iSphereScale = (iSphereScale * iGameCombatSphereScale) >> 8;
            for (iSphereIndex = 0; pvFightSphere->iNumberOfSpheres > iSphereIndex; ++iSphereIndex)
            {
                pvFightSphere->rgSphere[iSphereIndex].fSize = (float)iSphereScale;
            }
            pvFightSphere->rgSphere[pvFightSphere->iNumberOfSpheres - 1].recCentre.fltY =
                (float)(pvCombat->recFightSize.recMax.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight)
                - pvFightSphere->rgSphere[pvFightSphere->iNumberOfSpheres - 1].fSize;
        }

        if (pvRecord->iDefendSizeRecordIndex == -1)
        {
            pvCombat->pvDefendSphere = NULL;
        }
        else
        {
            pvSizeRecord = (ObjectSizeRecord *)(pvMapRecord->pvSizeBlock + OBJECT_SIZE_RECORD_SIZE * pvRecord->iDefendSizeRecordIndex);
            memcpy(&pvCombat->recDefendSize, pvSizeRecord, OBJECT_SIZE_RECORD_SIZE);
            pvCombat->pvDefendSphere = BuildSphereObject(pvSizeRecord, pvExtraRecord->wSphereScale);
        }

        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
    }

    PlayAnimation(pvObject, 0, FALSE);
    PlayAnimation(pvObject, 0, FALSE);
    pvObject->pv3DArtFrame = NULL;
    FreeMemory(pvObject->pvAnimation);
    pvObject->pvAnimation = NULL;

    return pvObject;
}

// Address: 0x000A72EE
// Address: 0x000A72EE
CodeRecord *SetCodeScriptLinks(char *strName, CodeRecord *pvCode)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiScriptRecord *pvRaiRecord = FirstTimeRAI(strName);

    if (pvCode == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(65);
    }

    pvCode->pvScriptHookBlock = pvRaiRecord->pvHooks;
    pvCode->pvScript = pvRaiRecord->pvScriptStart;
    pvCode->pvScriptDataEnd = pvRaiRecord->pvScriptExit;
    if (pvCode->pvScriptDataEnd != NULL && pvRaiRecord->pvScriptExit != pvRaiRecord->pvScriptStart)
    {
        pvCode->pvScriptDataStart = pvCode->pvScript;
    }
    else
    {
        pvCode->pvScriptDataStart = NULL;
    }

    if (pvRaiRecord->iScriptWordCount != 0)
    {
        pvCode->iScriptStackOffset = pvRaiRecord->dwLocalVariableSourceOffset;
    }
    else
    {
        pvCode->iScriptStackOffset = -1;
    }

    if (pvRaiRecord->iScriptWordCount != 0)
    {
        pvCode->iScriptStackOffset = pvRaiRecord->dwLocalVariableSourceOffset;
    }
    else
    {
        pvCode->iScriptStackOffset = -1;
    }

    if (pvRaiRecord->iUnknown41 != 0)
    {
        pvCode->iRecordStackOffset = pvRaiRecord->iUnknown49;
    }
    else
    {
        pvCode->iRecordStackOffset = -1;
    }

    return pvCode;
}

// Address: 0x000A7CB0
// Address: 0x000A7CB0
char *MakeFxArtPath(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPath = strPathFxArtScratch1A640E;

    if (strFileName == NULL || strlen(strFileName) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rai.c");
        SysExit(128);
    }

    memset(strPath, 0, ART_PATH_SIZE);
    strcpy(strPath, strPathFXART);
    strcat(strPath, GetUppercaseFileNameAndExtension(strFileName));
    ChangeFileExtension(strPath, "3D");
    strupr(strPath);

    return strPath;
}

// Address: 0x000A870D
// Address: 0x000A870D
MapStaticRecord *AppendMapStatic(MapStaticRecord *pvStaticRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recCell;
    recCell.iX = pvStaticRecord->recPosition.iX & 0xFFFF;
    recCell.iZ = pvStaticRecord->recPosition.iZ & 0xFFFF;
    unsigned short *pwCell = rgwMapGridCell + ((recCell.iZ & 0xFE00) >> 2) + (recCell.iX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        SysExit(117);
    }

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    int iGrid = *pwCell;

    if (iGrid >= iMapGridCount || iGrid == 0)
    {
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

    if (pvGrid == NULL)
    {
        return pvStaticRecord;
    }

    pvStaticRecord->pNext = pvGrid->pvStaticChainHead;
    pvStaticRecord->pLast = pvGrid->pvStaticChainHead;
    pvGrid->pvStaticChainHead = pvStaticRecord;

    float *pfltMatrix = (float *)&pvStaticRecord->rgiMatrix1C[0];

    for (int iMatrixIndex = 0; iMatrixIndex < 9; iMatrixIndex++)
    {
        pfltMatrix[iMatrixIndex] = (float)pvStaticRecord->rgiMatrix1C[iMatrixIndex] * fltRaiMatrixScale1930A6;
    }

    return pvStaticRecord;
}

// Address: 0x000A884F
// Address: 0x000A884F
MapFlatRecord *AppendMapFlat(MapFlatRecord *pvFlatRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recCell;
    recCell.iX = pvFlatRecord->recPosition.iX & 0xFFFF;
    recCell.iZ = pvFlatRecord->recPosition.iZ & 0xFFFF;
    unsigned short *pwCell = rgwMapGridCell + ((recCell.iZ & 0xFE00) >> 2) + (recCell.iX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        SysExit(117);
    }

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    int iGrid = *pwCell;

    if (iGrid >= iMapGridCount || iGrid == 0)
    {
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

    if (pvGrid != NULL)
    {
        pvFlatRecord->pNext = pvGrid->pvFlatChainHead;
        pvFlatRecord->pLast = pvGrid->pvFlatChainHead;
        pvGrid->pvFlatChainHead = pvFlatRecord;
        pvFlatRecord->wTextureIndex = (int16_t)LoadFlatPaletteTexture((int)(unsigned short)pvFlatRecord->wFlatColor);
    }

    return pvFlatRecord;
}

// Address: 0x000A8966
// Address: 0x000A8966
MapLightRecord *AppendMapLight(MapLightRecord *pvLightRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recCell;
    recCell.iX = pvLightRecord->recPosition.iX & 0xFFFF;
    recCell.iZ = pvLightRecord->recPosition.iZ & 0xFFFF;
    unsigned short *pwCell = rgwMapGridCell + ((recCell.iZ & 0xFE00) >> 2) + (recCell.iX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        SysExit(117);
    }

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    int iGrid = *pwCell;

    if (iGrid >= iMapGridCount || iGrid == 0)
    {
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

    if (pvGrid != NULL)
    {
        MapChainLink *pChain = (MapChainLink *)pvLightRecord;
        pChain->pNext = (MapChainLink *)pvGrid->pvLightChainHead;
        pChain->pLast = (MapChainLink *)pvGrid->pvLightChainHead;
        pvGrid->pvLightChainHead = pvLightRecord;
    }

    return pvLightRecord;
}

// Address: 0x000A8A63
// Address: 0x000A8A63
void *MapRAIRope(RopeMapMarkerRecord *pvMapRopeRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strLinkName = strMapRopeLinkFileName1930AA;

    if (pvMapRopeRecord->strLinkName[0] != 0)
    {
        strLinkName = strcpy(strMapRopeLinkFileName1930AA, MakeFxArtPath(pvMapRopeRecord->strLinkName));
    }
    else
    {
        strLinkName = NULL;
    }

    Log("RAI.LOG", "MapRAIRope( %p ) Stat %s, static file \"%s\"", pvMapRopeRecord, pvMapRopeRecord->strLinkName, strLinkName);
    Log("RAI.LOG", "MapRAIRope( %p ) Object file is \"%s\"", pvMapRopeRecord, pvMapRopeRecord->strObjectName);

    strcpy(strMapRopeObjectFileName19312C, MakeFxArtPath(pvMapRopeRecord->strObjectName));

    RopeRecord *pvRope = CreateRope(strMapRopeObjectFileName19312C, strLinkName, (int *)&pvMapRopeRecord->recPosition.iX,
        (int)pvMapRopeRecord->wSegmentCount, pvMapRopeRecord->iRopeData, pvMapRopeRecord->iRopeLength,
        pvMapRopeRecord->iRopeFlags);

    pvRope->iAngleY = pvMapRopeRecord->iAngleY;
    pvRope->iRopeSoundEffectSlow = pvMapRopeRecord->iUnknown34;
    pvRope->iRopeSoundEffectMedium = pvMapRopeRecord->iUnknown38;
    pvRope->iRopeSoundEffectFast = pvMapRopeRecord->iUnknown3C;
    pvRope->iUnknown07E = pvMapRopeRecord->iUnknown40;

    if (pvMapRopeRecord->wLinkFlatColor != 0)
    {
        pvRope->wLinkTextureIndex = (int16_t)LoadFlatPaletteTexture((int)(unsigned short)pvMapRopeRecord->wLinkFlatColor);
    }
    else
    {
        pvRope->wLinkTextureIndex = 0;
    }

    pvRope->wUnknown084 = pvMapRopeRecord->wUnknown4A;
    pvRope->iSegmentLength = pvMapRopeRecord->iSegmentLength;

    if (pvMapRopeRecord->bRopeHeightOffsetFlag44 == 0)
    {
        return pvMapRopeRecord;
    }

    pvRope->recPosition.iY -= (recSystemPostCollideHeights1A36F2.iPostCollideHeight << 8)
        + pvRope->iSegmentCount * pvRope->iRopeRadius;

    return pvRope;
}

// Address: 0x000A8BF8
// Address: 0x000A8BF8
CodeRecord *AppendMapCode(unsigned short wCellX, unsigned short wCellZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recCell;
    recCell.iX = (int)wCellX;
    recCell.iZ = (int)wCellZ;
    unsigned short *pwCell = rgwMapGridCell + ((recCell.iZ & 0xFE00) >> 2) + (recCell.iX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        SysExit(117);
    }

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    int iGrid = *pwCell;

    if (iGrid >= iMapGridCount || iGrid == 0)
    {
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

    if (pvGrid == NULL)
    {
        return NULL;
    }

    CodeRecord *pvCode = (CodeRecord *)AllocateMemory(sizeof(CodeRecord));
    memset(pvCode, 0, sizeof(CodeRecord));
    pvCode->iGridIndex = iGrid;
    pvCode->pNext = pvGrid->pvCodeChainHead;
    pvCode->pLast = pvGrid->pvCodeChainHead;
    InitializeCodeRecord(pvCode);
    pvGrid->pvCodeChainHead = pvCode;

    return pvCode;
}

// Address: 0x000A8D12
// Address: 0x000A8D12
ObjectRecord *AppendMapObject(unsigned short wCellX, unsigned short wCellZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recCell;
    recCell.iX = (int)wCellX;
    recCell.iZ = (int)wCellZ;
    unsigned short *pwCell = rgwMapGridCell + ((recCell.iZ & 0xFE00) >> 2) + (recCell.iX >> 9);

    if (pwCell > pwMapGridCellEnd)
    {
        SysExit(117);
    }

    pwMapGridRemapActiveCell1A3796 = NULL;

    if (*pwCell == 0)
    {
        *pwCell = (unsigned short)AllocateMapGrid();
    }

    int iGrid = *pwCell;

    if (iGrid >= iMapGridCount || iGrid == 0)
    {
        SysExit(118);
    }

    MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

    if (pvGrid == NULL)
    {
        return NULL;
    }

    ObjectRecord *pvObject = (ObjectRecord *)AllocateMemory(sizeof(ObjectRecord));
    OpenTrackRecord(pvObject, "0x%p: object", pvObject);
    memset(pvObject, 0, sizeof(ObjectRecord));
    InitObjectRecord(pvObject);
    pvObject->iMapGridIndex = iGrid;
    pvObject->pNext = pvGrid->pvObjectChainHead;

    if (pvGrid->pvObjectChainHead == recMapSystemState1A37AE.pvMapChainHead)
    {
        recMapSystemState1A37AE.pvMapChainHead = pvObject;
    }

    pvGrid->pvObjectChainHead = pvObject;

    return pvObject;
}
