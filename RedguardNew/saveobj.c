
#include "redguard.h"
#include "fileio.h"
#include "saveobj.h"

#include "3dlib.h"
#include "fxtex.h"
#include "log.h"
#include "mapfam.h"
#include "memory.h"
#include "player.h"
#include "rai.h"
#include "savegame.h"
#include "system.h"
#include "world.h"


// Address: 0x001F757C
int iSavedRopeCount1F757C;

// Address: 0x001F7580
int iSavedObjectCount1F7580;

// Address: 0x001F7584
int iSavedGridCount1F7584;

// Address: 0x001F7588
int iSavedShellCount1F7588;

// Address: 0x001F758C
int iUnknown1F758C;

// Address: 0x001F7590
int iSavedActiveObjectCount1F7590;

// Address: 0x001F7594
int iSavedCodeCount1F7594;

// Address: 0x001A63EE
ObjectRecord **pvSavedObjectTable1A63EE;

// Address: 0x001A63F2
CombatRecord **pvSavedCombatTable1A63F2;

// Address: 0x001A63F6
CodeRecord **pvSavedCodeTable1A63F6;

// Address: 0x00192018
char strSavedShellName192018[130];

// Address: 0x001F7460
SavedCodeRecord recSavedCode1F7460;

// Address: 0x001F773E
SavedShellRecord recSavedShell1F773E;

// Address: 0x001F77F8
SavedRopeRecord recSavedRope1F77F8;

// Address: 0x001F7882
SavedObjectRecord recSavedObject1F7882;

// Address: 0x001F7540
SavedPositionBlock recSavedPositionBlock1F7540;

// Address: 0x001F7598
SavedCombatRecord recSavedCombat1F7598;

// Address: 0x00191830
char strSavedObjectName191830[9];

// Address: 0x001A63FA
char *pvSavedObjectName1A63FA = strSavedObjectName191830;

static char *RebaseSavedOffset(int32_t dwSavedOffset, char *pvBlock);

static int32_t MakeSavedOffset(char *pvPointer, char *pvBlock);
static int32_t RopeToSavedId(RopeRecord *pvRope);
static int NodeMapToSavedId(NodeMapRecord *pvNodeMap);
static int CombatToSavedId(CombatRecord *pvCombat);
char *PutSaveObject(ObjectRecord *pvObject, FILE *file);
static char *PutSaveRope(RopeRecord *pvRope, FILE *file);
static char *PutSaveCode(CodeRecord *pvCode, FILE *file);
static char *PutSaveShell(ShellRecord *pvShell, FILE *file);
static int PutSaveMapGrid(FILE *file);
static void ClearSavedMapGridCells(unsigned short *pwCellCopy, int iGridIndex);
static int PutSaveFamilyData(FILE *file);

// Address: 0x000A2159
int PutSaveMap(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMap;
    CombatRecord *pvCombat;
    CodeRecord *pvCode;
    RopeRecord *pvRope;
    ShellRecord *pvShell;
    int iCount;
    int iBlockStart;
    int iBlockEnd;

    recMapSystemState1A37AE.bEntireMapBuilt = FALSE;
    recMapSystemState1A37AE.bSaveGameMapBuild = TRUE;
    BuildEntireMap();
    CountMapChains();
    recMapSystemState1A37AE.bSaveGameMapBuild = FALSE;

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Building object chain", file);
    pvSavedObjectTable1A63EE = (ObjectRecord **)AllocateMemory(sizeof(ObjectRecord *) * (iMapChainObjectCount1DE298 + 1));
    for (iCount = 0, pvMap = recMapSystemState1A37AE.pvMapChainHead; pvMap != NULL; iCount++)
    {
        pvSavedObjectTable1A63EE[iCount] = pvMap;
        pvMap = pvMap->pLast;
    }
    pvSavedObjectTable1A63EE[iCount] = NULL;

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Building combat chain", file);
    pvSavedCombatTable1A63F2 = (CombatRecord **)AllocateMemory(sizeof(CombatRecord *) * (iCombatChainCount1DE2A0 + 1));
    for (iCount = 0, pvCombat = pvCombatChainHead1A4E2D; pvCombat != NULL; iCount++)
    {
        pvSavedCombatTable1A63F2[iCount] = pvCombat;
        pvCombat = pvCombat->pNext;
    }
    pvSavedCombatTable1A63F2[iCount] = NULL;

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Building code chain", file);
    pvSavedCodeTable1A63F6 = (CodeRecord **)AllocateMemory(sizeof(CodeRecord *) * (iCodeChainCount1DE2A8 + 1));
    for (iCount = 0, pvCode = recMapSystemState1A37AE.pvCodeChainHead; pvCode != NULL; iCount++)
    {
        pvSavedCodeTable1A63F6[iCount] = pvCode;
        pvCode = pvCode->pLast;
    }
    pvSavedCodeTable1A63F6[iCount] = NULL;

    iSavedRopeCount1F757C = iRopeChainCount1DE2A4;
    iSavedObjectCount1F7580 = iMapChainObjectCount1DE298;
    iSavedCodeCount1F7594 = iCodeChainCount1DE2A8;

    if (PutSaveMapGrid(file) == FALSE)
    {
        return FALSE;
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Writing object chain", file);
    WriteBlock("SMOB", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    for (pvMap = recMapSystemState1A37AE.pvMapChainHead; pvMap != NULL; pvMap = pvMap->pLast)
    {
        PutSaveObject(pvMap, file);
        if (ferror(file))
        {
            return FALSE;
        }
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);
    if (ferror(file))
    {
        return FALSE;
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Writing rope chain", file);
    WriteBlock("SMRP", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    for (pvRope = pvMapRopeChain1A41D7; pvRope != NULL; pvRope = pvRope->pvMapChainNext)
    {
        PutSaveRope(pvRope, file);
        if (ferror(file))
        {
            return FALSE;
        }
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);
    if (ferror(file))
    {
        return FALSE;
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Writing code chain", file);
    WriteBlock("SMCO", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    for (pvCode = recMapSystemState1A37AE.pvCodeChainHead; pvCode != NULL; pvCode = pvCode->pLast)
    {
        PutSaveCode(pvCode, file);
        if (ferror(file))
        {
            return FALSE;
        }
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);
    if (ferror(file))
    {
        return FALSE;
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Writing shell heap", file);
    pvShell = pvShellChain1A643C;
    iSavedShellCount1F7588 = 0;
    WriteBlock("SMSH", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    WriteFileInt(0, file);
    while (pvShell != NULL)
    {
        PutSaveShell(pvShell, file);
        if (ferror(file))
        {
            return FALSE;
        }
        pvShell = pvShell->pNext;
        iSavedShellCount1F7588++;
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    WriteFileInt(iSavedShellCount1F7588, file);
    fseek(file, 0, SEEK_END);
    if (ferror(file))
    {
        return FALSE;
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Writing camera data", file);
    if (SaveCameraModeChunk(file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "saveobj.c");
        SysExit(80);
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Writing family data", file);
    if (PutSaveFamilyData(file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "saveobj.c");
        SysExit(80);
    }

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) Freeing reference chains", file);
    FreeMemory(pvSavedCodeTable1A63F6);
    pvSavedCodeTable1A63F6 = NULL;
    FreeMemory(pvSavedCombatTable1A63F2);
    pvSavedCombatTable1A63F2 = NULL;
    FreeMemory(pvSavedObjectTable1A63EE);
    pvSavedObjectTable1A63EE = NULL;

    pwMapGridRemapActiveCell1A3796 = NULL;

    Log("GENERAL.LOG", "PutSaveMap( 0x%p ) objects %d, active %d, ropes %d, codes %d",
        file, iSavedObjectCount1F7580, iSavedActiveObjectCount1F7590, iSavedRopeCount1F757C, iSavedCodeCount1F7594);

    return TRUE;
}

// Address: 0x000A2753
int GetSaveMap(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMap;
    CombatRecord *pvCombat;
    CodeRecord *pvCode;
    int iCount;
    int iShellCount;

    recMapSystemState1A37AE.bEntireMapBuilt = FALSE;
    recMapSystemState1A37AE.bSaveGameMapBuild = TRUE;
    BuildEntireMap();
    CountMapChains();
    recMapSystemState1A37AE.bSaveGameMapBuild = FALSE;

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) objects %d, active %d, ropes %d, codes %d",
        file, iSavedObjectCount1F7580, iSavedActiveObjectCount1F7590, iSavedRopeCount1F757C, iSavedCodeCount1F7594);

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Building object chain", file);
    pvSavedObjectTable1A63EE = (ObjectRecord **)AllocateMemory(sizeof(ObjectRecord *) * (iMapChainObjectCount1DE298 + 1));
    for (iCount = 0, pvMap = recMapSystemState1A37AE.pvMapChainHead; pvMap != NULL; iCount++)
    {
        pvSavedObjectTable1A63EE[iCount] = pvMap;
        pvMap = pvMap->pLast;
    }
    pvSavedObjectTable1A63EE[iCount] = NULL;

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Building combat chain", file);
    pvSavedCombatTable1A63F2 = (CombatRecord **)AllocateMemory(sizeof(CombatRecord *) * (iCombatChainCount1DE2A0 + 1));
    for (iCount = 0, pvCombat = pvCombatChainHead1A4E2D; pvCombat != NULL; iCount++)
    {
        pvSavedCombatTable1A63F2[iCount] = pvCombat;
        pvCombat = pvCombat->pNext;
    }
    pvSavedCombatTable1A63F2[iCount] = NULL;

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Building code chain", file);
    pvSavedCodeTable1A63F6 = (CodeRecord **)AllocateMemory(sizeof(CodeRecord *) * (iCodeChainCount1DE2A8 + 1));
    for (iCount = 0, pvCode = recMapSystemState1A37AE.pvCodeChainHead; pvCode != NULL; iCount++)
    {
        pvSavedCodeTable1A63F6[iCount] = pvCode;
        pvCode = pvCode->pLast;
    }
    pvSavedCodeTable1A63F6[iCount] = NULL;

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Closing map objects", file);
    ClearMapGridObjectChains();

    if (iSavedObjectCount1F7580 != 0)
    {
        rewind(file);
        Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Reading objects", file);
        if (FindChunkSize("SMOB", file) == 0)
        {
            return FALSE;
        }
        for (iCount = 0; iCount < iSavedObjectCount1F7580; iCount++)
        {
            GetSaveObject(file);
            if (feof(file))
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "saveobj.c");
                SysExit(79);
            }
        }
    }

    if (iSavedRopeCount1F757C != 0)
    {
        rewind(file);
        Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Reading ropes", file);
        if (FindChunkSize("SMRP", file) == 0)
        {
            return FALSE;
        }
        for (iCount = 0; iCount < iSavedRopeCount1F757C; iCount++)
        {
            GetSaveRope(file);
            if (feof(file))
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "saveobj.c");
                SysExit(79);
            }
        }
    }

    if (iSavedCodeCount1F7594 != 0)
    {
        rewind(file);
        Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Reading codes", file);
        if (FindChunkSize("SMCO", file) == 0)
        {
            return FALSE;
        }
        for (iCount = 0; iCount < iSavedCodeCount1F7594; iCount++)
        {
            GetSaveCode(file);
            if (feof(file))
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "saveobj.c");
                SysExit(79);
            }
        }
    }

    if (iSavedShellCount1F7588 != 0)
    {
        CloseShellSystem();
        OpenShellSystem();
        Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Reading shells", file);
        rewind(file);
        if (FindChunkSize("SMSH", file) == 0)
        {
            return FALSE;
        }
        iShellCount = ReadFileInt(file);
        if (iShellCount != iSavedShellCount1F7588)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "saveobj.c");
            SysExit(101);
        }
        for (iCount = 0; iCount < iShellCount; iCount++)
        {
            GetSaveShell(file);
            if (feof(file))
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "saveobj.c");
                SysExit(79);
            }
        }
    }

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Reading camera data", file);
    if (LoadCameraModeChunk(file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "saveobj.c");
        SysExit(80);
    }

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Reading family data", file);
    if (GetSaveFamilyData(file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "saveobj.c");
        SysExit(80);
    }

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) freeing reference chains", file);
    FreeMemory(pvSavedCodeTable1A63F6);
    pvSavedCodeTable1A63F6 = NULL;
    FreeMemory(pvSavedCombatTable1A63F2);
    pvSavedCombatTable1A63F2 = NULL;
    FreeMemory(pvSavedObjectTable1A63EE);
    pvSavedObjectTable1A63EE = NULL;

    Log("GENERAL.LOG", "GetSaveMap( 0x%p ) Resetting map lists", file);
    recMapSystemState1A37AE.pvMapChainHead = pvActiveObjectChain1A3741;
    recMapSystemState1A37AE.pvStaticChainHead = NULL;
    recMapSystemState1A37AE.pvLightChainHead = NULL;
    recMapSystemState1A37AE.pvFlatChainHead = NULL;
    recMapSystemState1A37AE.pvCodeChainHead = NULL;
    pwMapGridRemapActiveCell1A3796 = NULL;

    return TRUE;
}

// Address: 0x000A2CF4
char *PutSaveObject(ObjectRecord *pvObject, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    RaiMapRecord *pvRai;
    int iSizePosition;
    int iEndPosition;
    int i;

    pvRai = pvRaiChain1A6406;

    WriteFileInt(0, file);
    iSizePosition = ftell(file);

    if (pvObject == pvPlayerObjectA)
    {
        WriteFileInt(-2, file);
    }
    else if (pvObject == pvPlayerObjectB)
    {
        WriteFileInt(-3, file);
    }
    else
    {
        WriteFileInt(pvObject->iId, file);
    }

    WriteFileInt(RopeToSavedId(FindRopeForGate(pvObject->pvGateRecord)), file);

    if (pvObject->bAiType == 8)
    {
        fputc(pvObject->pvFamily->Flags.bFlag6F, file);
    }
    else
    {
        fputc(0, file);
    }

    memcpy(&recSavedObject1F7882.iMapGridIndex, &pvObject->iMapGridIndex, 0x16 - 0x10);
    memcpy(recSavedObject1F7882.rgbUnknown1A, &pvObject->bSlaveId, 0x1C - 0x1A);
    memcpy(&recSavedObject1F7882.bRuntimeLocalCount, &pvObject->bRuntimeLocalCount, 0x21 - 0x20);
    memcpy(recSavedObject1F7882.rgbUnknown39, &pvObject->recAnimation.recPosition,
        (size_t)((char *)&pvObject->recAnimation.pMatrix - (char *)&pvObject->recAnimation.recPosition));
    memcpy(recSavedObject1F7882.rgbUnknown9D, &pvObject->recAnimation.iAnimationFrame78,
        (size_t)((char *)&pvObject->recAnimation.iUnknown90 - (char *)&pvObject->recAnimation.iAnimationFrame78));
    memcpy(recSavedObject1F7882.rgbUnknownB5, &pvObject->recAnimation.iUnknown90,
        (size_t)((char *)&pvObject->pvAnimationBlock - (char *)&pvObject->recAnimation.iUnknown90));
    memcpy(&recSavedObject1F7882.recPosition.iX, &pvObject->recPosition.iX, 0x1A5 - 0xCB);
    memcpy(&recSavedObject1F7882.wUnknown1A9, &pvObject->wUnknown1A9, 0x1AB - 0x1A9);
    memcpy(&recSavedObject1F7882.bRopeId, &pvObject->bRopeId, 0x1D4 - 0x1AF);
    memcpy(&recSavedObject1F7882.bDeepWaterState, &pvObject->bDeepWaterState, 0x1E9 - 0x1DC);
    memcpy(&recSavedObject1F7882.iNodeIndex, &pvObject->iNodeIndex, 0x221 - 0x1ED);
    memcpy(&recSavedObject1F7882.wSphereScaleHeader, &pvObject->iSphereScaleHeader, 0x22F - 0x22D);
    memcpy(recSavedObject1F7882.rgbUnknown233, &pvObject->iVSphereCount, 0x23B - 0x233);
    memcpy(&recSavedObject1F7882.wCharacterAnimationFrame, &pvObject->wCharacterAnimationFrame, 0x25C - 0x24F);
    memcpy(recSavedObject1F7882.rgbUnknown270, &pvObject->bUnknown270, 0x272 - 0x270);
    memcpy(&recSavedObject1F7882.iScriptStackOffset, &pvObject->iScriptStackOffset, 0x27F - 0x276);
#if defined(PORTED)
    for (i = 0; i < SCRIPT_RUN_SLOT_COUNT; i++)
    {
        recSavedObject1F7882.dwScriptRunHandle[i] = (int32_t)pvObject->rgiScriptRunHandle297[i];
    }
    memcpy(recSavedObject1F7882.rgbUnknown2AF, pvObject->rgbScriptRunFrames2AF, 0x30F - 0x2AF);
#else
    memcpy(&recSavedObject1F7882.dwScriptRunHandle[0], pvObject->rgiScriptRunHandle297, 0x30F - 0x297);
#endif

    recSavedObject1F7882.dwUnknown25C = MakeSavedOffset(pvObject->pvAiHookBlock, pvRai->pvHookBlock);
    recSavedObject1F7882.dwScript = MakeSavedOffset(pvObject->pvScript, pvRai->pvScriptBlock);
    recSavedObject1F7882.dwUnknown264 = MakeSavedOffset((char *)pvObject->pbScriptDataStart, pvRai->pvScriptBlock);
    recSavedObject1F7882.dwUnknown268 = MakeSavedOffset((char *)pvObject->pbScriptDataEnd, pvRai->pvScriptBlock);
    recSavedObject1F7882.dwUnknown26C = MakeSavedOffset((char *)pvObject->pvScriptReturnPosition, pvRai->pvScriptBlock);
    for (i = 0; i < 6; i++)
    {
        recSavedObject1F7882.dwStringBlock[i] = MakeSavedOffset((char *)pvObject->pbStringBlock[i], pvRai->pvScriptBlock);
    }

    recSavedObject1F7882.dwNodeMap = NodeMapToSavedId(pvObject->pvNodeMap);
    recSavedObject1F7882.dwNext = ObjectToSavedId(pvObject->pNext);
    recSavedObject1F7882.dwLast = ObjectToSavedId(pvObject->pLast);
    recSavedObject1F7882.dwUnknown08 = ObjectToSavedId(pvObject->pvUnknown08);
    recSavedObject1F7882.dwUnknown0C = ObjectToSavedId(pvObject->pvUnknown0C);
    recSavedObject1F7882.dwUnknown1D4 = ObjectToSavedId(pvObject->pvCollideObject1D4);
    recSavedObject1F7882.dwUnknown1D8 = 0;
    recSavedObject1F7882.dwCombat = CombatToSavedId(pvObject->pvCombat);

    if (pvObject->pvLight != NULL)
    {
        recSavedObject1F7882.dwLight = TRUE;
    }
    else
    {
        recSavedObject1F7882.dwLight = FALSE;
    }

    if (pvObject->pvFlat != NULL)
    {
        recSavedObject1F7882.dwFlat = TRUE;
    }
    else
    {
        recSavedObject1F7882.dwFlat = FALSE;
    }

    if (pvObject->pvAiAnimation != NULL)
    {
        recSavedObject1F7882.dwAiAnimation = TRUE;
    }
    else
    {
        recSavedObject1F7882.dwAiAnimation = FALSE;
    }

    if (pvObject->pvPositionBlock != NULL)
    {
        recSavedObject1F7882.dwPositionBlock = TRUE;
#if defined(PORTED)
        recSavedPositionBlock1F7540.recOffset = pvObject->pvPositionBlock->recOffset;
        recSavedPositionBlock1F7540.recPosition = pvObject->pvPositionBlock->recPosition;
        recSavedPositionBlock1F7540.recTargetPosition = pvObject->pvPositionBlock->recTargetPosition;
        recSavedPositionBlock1F7540.dwScriptRunHandle = (int32_t)pvObject->pvPositionBlock->ptrScriptRunHandle;
        recSavedPositionBlock1F7540.iScriptRunState2C = pvObject->pvPositionBlock->iScriptRunState2C;
        recSavedPositionBlock1F7540.iScriptRunState30 = pvObject->pvPositionBlock->iScriptRunState30;
        recSavedPositionBlock1F7540.wScriptRunState34 = pvObject->pvPositionBlock->wScriptRunState34;
        recSavedPositionBlock1F7540.bScriptRunState36 = pvObject->pvPositionBlock->bScriptRunState36;
        recSavedPositionBlock1F7540.bScriptRunState37 = pvObject->pvPositionBlock->bScriptRunState37;
        recSavedPositionBlock1F7540.iScriptRunFramesElapsed = pvObject->pvPositionBlock->iScriptRunFramesElapsed;
#else
        memcpy(&recSavedPositionBlock1F7540.recOffset, &pvObject->pvPositionBlock->recOffset, 0x3C - 0x04);
#endif
    }
    else
    {
        recSavedObject1F7882.dwPositionBlock = FALSE;
    }

    if (pvObject->pvFamily != NULL)
    {
        recSavedObject1F7882.dwFamily = TRUE;
    }
    else
    {
        recSavedObject1F7882.dwFamily = FALSE;
    }

    if (pvObject->pvRuntimeLocalList != NULL)
    {
        recSavedObject1F7882.dwRuntimeLocalList = TRUE;
    }
    else
    {
        recSavedObject1F7882.dwRuntimeLocalList = FALSE;
    }

    WriteBlock((char *)&recSavedObject1F7882, sizeof(SavedObjectRecord), file);

    if (pvObject->b3DArtObject == 1)
    {
        if (pvObject->pv3DArtFrame != NULL)
        {
            fputc(1, file);
            WriteBlock(GetUppercaseFileName(GetResourceSubBlockName(pvObject->pv3DArtFrame)), 9, file);
        }
        else
        {
            fputc(0, file);
        }
    }

    if (pvObject->pvFamily != NULL)
    {
        WriteBlock((char *)pvObject->pvFamily, 0x100, file);
    }

    if (pvObject->pvLight != NULL)
    {
        WriteBlock((char *)pvObject->pvLight, sizeof(LightBlock), file);
    }

    if (pvObject->pvFlat != NULL)
    {
        WriteBlock((char *)pvObject->pvFlat, sizeof(FlatBlock), file);
    }

    if (pvObject->pvAiAnimation != NULL)
    {
        WriteBlock((char *)pvObject->pvAiAnimation, 0x25, file);
    }

    if (pvObject->pvCombat != NULL)
    {
        pvCombat = pvObject->pvCombat;

        ClearObjectDialogEntry(pvObject);

        memcpy(&recSavedCombat1F7598.iSerial, &pvCombat->iSerial,
            (size_t)((char *)&pvCombat->recLineTop10 - (char *)&pvCombat->iSerial));
        memcpy(recSavedCombat1F7598.rgbUnknown10, &pvCombat->recLineTop10,
            (size_t)((char *)&pvCombat->pvData34 - (char *)&pvCombat->recLineTop10));
        memcpy(&recSavedCombat1F7598.iCombatMode, &pvCombat->iCombatMode,
            (size_t)((char *)&pvCombat->pvFightSphere - (char *)&pvCombat->iCombatMode));
        memcpy(recSavedCombat1F7598.rgbUnknown9B, &pvCombat->recFightSize, 0xCC - 0x9B);
        memcpy(recSavedCombat1F7598.rgbUnknownD0, &pvCombat->recDefendSize, 0x101 - 0xD0);
        memcpy(&recSavedCombat1F7598.iStamina, &pvCombat->iStamina,
            (size_t)((char *)&pvCombat->pvDialogRtxEntry - (char *)&pvCombat->iStamina));
        recSavedCombat1F7598.iDialogEntrySlot = 0;
        memcpy(&recSavedCombat1F7598.iChattiness, &pvCombat->iChattiness,
            (size_t)((char *)&pvCombat->iWeaponTimer + sizeof(int) - (char *)&pvCombat->iChattiness));

        recSavedCombat1F7598.dwNext = CombatToSavedId(pvCombat->pNext);
        recSavedCombat1F7598.dwObject = ObjectToSavedId(pvCombat->pvObject);
        recSavedCombat1F7598.dwUnknown008 = ObjectToSavedId(pvCombat->pvTargetObject);

        WriteBlock((char *)&recSavedCombat1F7598, sizeof(SavedCombatRecord), file);
    }

    if (pvObject->pvGateRecord != NULL)
    {
        WriteFileInt(pvObject->pvGateRecord->iSegmentIndex, file);
        WriteFileInt(pvObject->pvGateRecord->iGateVelocity, file);
    }

    WriteBlock((char *)&pvObject->recAnimation.rgfltMatrix2C[0], 0x24, file);
    WriteBlock((char *)&pvObject->recAnimation.recPosition.fltX, 0xC, file);

    if (pvObject->pvPositionBlock != NULL)
    {
        recSavedPositionBlock1F7540.dwOwner = ObjectToSavedId(pvObject->pvPositionBlock->pvOwner);
        WriteBlock((char *)&recSavedPositionBlock1F7540, sizeof(SavedPositionBlock), file);
    }

    if (pvObject->pvRuntimeLocalList != NULL)
    {
#if defined(PORTED)
        int32_t rgdwRuntimeLocalList[OBJECT_RUNTIME_LOCAL_COUNT_MAX];
        for (i = 0; i < (int)pvObject->bRuntimeLocalCount; i++)
        {
            rgdwRuntimeLocalList[i] = (int32_t)pvObject->pvRuntimeLocalList[i];
        }
        WriteBlock((char *)rgdwRuntimeLocalList, sizeof(int32_t) * (size_t)pvObject->bRuntimeLocalCount, file);
#else
        WriteBlock((char *)pvObject->pvRuntimeLocalList, sizeof(int) * (size_t)pvObject->bRuntimeLocalCount, file);
#endif
    }

    iEndPosition = ftell(file);
    fseek(file, iSizePosition - 4, SEEK_SET);
    WriteFileInt(iEndPosition - iSizePosition, file);
    return (char *)(intptr_t)fseek(file, 0, SEEK_END);
}

// Address: 0x000A320D
ObjectRecord *GetSaveObject(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvRai;
    ObjectRecord *pvObject;
    RopeRecord *pvRope;
    GateRecord *pvGate;
#if defined(PORTED)
    CombatRecord *pvCombat = NULL;
    SavedPositionBlock recSavedPositionBlock;
#endif
    FlatBlock *pvFlat;
    PositionBlock *pvPositionBlock;
    int iRecordSize;
    int iEndOffset;
    int iId;
    int iRopeId;
    int bObjectNotFound;
    unsigned char bFamilyState;
    IntPoint recPosition;
#if defined(PORTED)
    int iSlotIndex;
    int iLocalWord;
#else
    int iStringBlockIndex;
    int iAttackSlotIndex;
    int iDefendSlotIndex;
#endif

    bObjectNotFound = FALSE;
    pvRai = pvRaiChain1A6406;

    iRecordSize = ReadFileInt(file);
    iEndOffset = ftell(file) + iRecordSize;

    iId = ReadFileInt(file);
    iRopeId = ReadFileInt(file);

    if (iId == -2)
    {
        pvObject = pvPlayerObjectA;
    }
    else if (iId == -3)
    {
        pvObject = pvPlayerObjectB;
    }
    else if (iId != 0)
    {
        pvObject = IdToObject(iId);
        if (pvObject == NULL)
        {
            PushLogMode(TRUE);
            Log("GENERAL.LOG", "World %d\n================", recWorldLoadState1A3F58.iWorldNumber);
            Log("GENERAL.LOG", "GetSaveObject( 0x%p ) Can't find object with id %d, rope id %d", file, iId, iRopeId);
            PopLogMode();
            bObjectNotFound = TRUE;
            pvObject = (ObjectRecord *)AllocateMemory(sizeof(ObjectRecord));
            memset(pvObject, 0, sizeof(ObjectRecord));
            pvObject->pvFamily = NULL;
            pvObject->pvLight = NULL;
            pvObject->pvFlat = NULL;
            pvObject->pvPositionBlock = NULL;
            pvObject->pvRuntimeLocalList = NULL;
            iId = 0;
            return NULL;
        }
    }
    else
    {
        pvObject = (ObjectRecord *)AllocateMemory(sizeof(ObjectRecord));
        memset(pvObject, 0, sizeof(ObjectRecord));
        pvObject->pvFamily = NULL;
        pvObject->pvLight = NULL;
        pvObject->pvFlat = NULL;
        pvObject->pvPositionBlock = NULL;
        pvObject->pvRuntimeLocalList = NULL;
    }

    if (fgetc(file) == 2 && bTempSaveGameLoaded1E05A8 == TRUE)
    {
        if (pvObject->bActive == 0)
        {
            pvObject->iMapGridIndex = 0;
            pvObject->pNext = NULL;
            pvObject->pLast = NULL;

            recPosition = pvObject->recPosition;

            if (IsSlave(pvObject) != 0)
            {
                pvObject->recPosition.iX = pvObject->iPositionX2;
                pvObject->recPosition.iY = pvObject->iPositionY2;
                pvObject->recPosition.iZ = pvObject->iPositionZ2;
            }

            RemapObject(pvObject);

            pvObject->recPosition = recPosition;
        }
        fseek(file, iEndOffset, SEEK_SET);
        return pvObject;
    }

    pvRope = IdToRope(iRopeId);
    if (pvRope != NULL)
    {
        pvGate = OpenGate(pvRope, pvObject, 0);
    }
    else
    {
        pvGate = NULL;
    }

    ReadBlock((char *)&recSavedObject1F7882, sizeof(SavedObjectRecord), file);

#if !defined(PORTED)
    recSavedObject1F7882.dwAnimation = (int32_t)pvObject->pvAnimation;
    recSavedObject1F7882.dwNameBlock = (int32_t)pvObject->pvNameBlock;
    recSavedObject1F7882.dwUnknown0C3 = (int32_t)pvObject->pvAnimationBlock;
    recSavedObject1F7882.dwUnknown0C7 = (int32_t)pvObject->pv3DArtFrame;
    recSavedObject1F7882.dwLocation = (int32_t)pvObject->pvLocation;
    recSavedObject1F7882.dwSphere = (int32_t)pvObject->pvSphere;
    recSavedObject1F7882.dwUnknown229 = (int32_t)pvObject->pvSphereScaleBlock;
    recSavedObject1F7882.dwUnknown22F = (int32_t)pvObject->pvVcollideEntries;
    recSavedObject1F7882.dwVSphere = (int32_t)pvObject->pvVSphere;
#endif

    if (pvObject->pvFamily != NULL)
    {
        FreeMemory(pvObject->pvFamily);
    }
    if (pvObject->pvLight != NULL)
    {
        FreeMemory(pvObject->pvLight);
    }
    if (pvObject->pvFlat != NULL)
    {
        FreeMemory(pvObject->pvFlat);
    }
    if (pvObject->pvPositionBlock != NULL)
    {
        FreeMemory(pvObject->pvPositionBlock);
    }
    if (pvObject->pvRuntimeLocalList != NULL)
    {
        FreeMemory(pvObject->pvRuntimeLocalList);
    }

#if defined(PORTED)
    if (recSavedObject1F7882.dwUnknown25C > 0
        && (size_t)recSavedObject1F7882.dwUnknown25C < GetMemoryBlockSize(pvRai->pvHookBlock))
    {
        pvObject->pvAiHookBlock = pvRai->pvHookBlock + recSavedObject1F7882.dwUnknown25C;
    }
    else
    {
        pvObject->pvAiHookBlock = NULL;
    }

    if (recSavedObject1F7882.dwScript > 0
        && (size_t)recSavedObject1F7882.dwScript < GetMemoryBlockSize(pvRai->pvScriptBlock))
    {
        pvObject->pvScript = pvRai->pvScriptBlock + recSavedObject1F7882.dwScript;
    }
    else
    {
        pvObject->pvScript = NULL;
    }

    if (recSavedObject1F7882.dwUnknown264 > 0
        && (size_t)recSavedObject1F7882.dwUnknown264 < GetMemoryBlockSize(pvRai->pvScriptBlock))
    {
        pvObject->pbScriptDataStart = (unsigned char *)pvRai->pvScriptBlock + recSavedObject1F7882.dwUnknown264;
    }
    else
    {
        pvObject->pbScriptDataStart = NULL;
    }

    if (recSavedObject1F7882.dwUnknown268 > 0
        && (size_t)recSavedObject1F7882.dwUnknown268 < GetMemoryBlockSize(pvRai->pvScriptBlock))
    {
        pvObject->pbScriptDataEnd = (unsigned char *)pvRai->pvScriptBlock + recSavedObject1F7882.dwUnknown268;
    }
    else
    {
        pvObject->pbScriptDataEnd = NULL;
    }

    if (recSavedObject1F7882.dwUnknown26C > 0
        && (size_t)recSavedObject1F7882.dwUnknown26C < GetMemoryBlockSize(pvRai->pvScriptBlock))
    {
        pvObject->pvScriptReturnPosition = (unsigned char *)pvRai->pvScriptBlock + recSavedObject1F7882.dwUnknown26C;
    }
    else
    {
        pvObject->pvScriptReturnPosition = NULL;
    }

    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; iSlotIndex++)
    {
        if (recSavedObject1F7882.dwStringBlock[iSlotIndex] > 0
            && (size_t)recSavedObject1F7882.dwStringBlock[iSlotIndex] < GetMemoryBlockSize(pvRai->pvScriptBlock))
        {
            pvObject->pbStringBlock[iSlotIndex] = (unsigned char *)pvRai->pvScriptBlock + recSavedObject1F7882.dwStringBlock[iSlotIndex];
        }
        else
        {
            pvObject->pbStringBlock[iSlotIndex] = NULL;
        }
    }
#else
    if (recSavedObject1F7882.dwUnknown25C != 0)
    {
        recSavedObject1F7882.dwUnknown25C += (int32_t)pvRai->pvHookBlock;
    }

    if (recSavedObject1F7882.dwScript != 0)
    {
        recSavedObject1F7882.dwScript += (int32_t)pvRai->pvScriptBlock;
    }

    if (recSavedObject1F7882.dwUnknown264 != 0)
    {
        recSavedObject1F7882.dwUnknown264 += (int32_t)pvRai->pvScriptBlock;
    }

    if (recSavedObject1F7882.dwUnknown268 != 0)
    {
        recSavedObject1F7882.dwUnknown268 += (int32_t)pvRai->pvScriptBlock;
    }

    if (recSavedObject1F7882.dwUnknown26C != 0)
    {
        recSavedObject1F7882.dwUnknown26C += (int32_t)pvRai->pvScriptBlock;
    }

    for (iStringBlockIndex = 0; iStringBlockIndex < SCRIPT_RUN_SLOT_COUNT; iStringBlockIndex++)
    {
        if (recSavedObject1F7882.dwStringBlock[iStringBlockIndex] != 0)
        {
            recSavedObject1F7882.dwStringBlock[iStringBlockIndex] += (int32_t)pvRai->pvScriptBlock;
        }
    }
#endif

    if (recSavedObject1F7882.b3DArtObject == 1)
    {
        if (fgetc(file) != 0)
        {
            ReadBlock(pvSavedObjectName1A63FA, sizeof(strSavedObjectName191830), file);
#if defined(PORTED)
            pvObject->pv3DArtFrame = GetResourceSubBlockByName(pvSavedObjectName1A63FA);
#else
            recSavedObject1F7882.dwUnknown0C7 = (int32_t)GetResourceSubBlockByName(pvSavedObjectName1A63FA);
#endif
        }
        else
        {
#if defined(PORTED)
            pvObject->pv3DArtFrame = NULL;
#else
            recSavedObject1F7882.dwUnknown0C7 = 0;
#endif
        }
    }

#if defined(PORTED)
    pvObject->pvNodeMap = IdToNodeMap(recSavedObject1F7882.dwNodeMap);
#else
    recSavedObject1F7882.dwNodeMap = (int32_t)IdToNodeMap(recSavedObject1F7882.dwNodeMap);
#endif

    if (iId != 0)
    {
#if defined(PORTED)
        pvObject->pNext = IdToObject(recSavedObject1F7882.dwNext);
        pvObject->pLast = IdToObject(recSavedObject1F7882.dwLast);
#else
        recSavedObject1F7882.dwNext = (int32_t)IdToObject(recSavedObject1F7882.dwNext);
        recSavedObject1F7882.dwLast = (int32_t)IdToObject(recSavedObject1F7882.dwLast);
#endif
    }
    else
    {
#if defined(PORTED)
        pvObject->pNext = NULL;
        pvObject->pLast = NULL;
#endif
        recSavedObject1F7882.iMapGridIndex = 0;
    }

#if defined(PORTED)
    pvObject->pvUnknown08 = IdToObject(recSavedObject1F7882.dwUnknown08);
    pvObject->pvUnknown0C = IdToObject(recSavedObject1F7882.dwUnknown0C);
    pvObject->pvCollideObject1D4 = IdToObject(recSavedObject1F7882.dwUnknown1D4);
    pvObject->pvCollideBlock1D8 = NULL;
#else
    recSavedObject1F7882.dwUnknown08 = (int32_t)IdToObject(recSavedObject1F7882.dwUnknown08);
    recSavedObject1F7882.dwUnknown0C = (int32_t)IdToObject(recSavedObject1F7882.dwUnknown0C);
    recSavedObject1F7882.dwUnknown1D4 = (int32_t)IdToObject(recSavedObject1F7882.dwUnknown1D4);
    recSavedObject1F7882.dwUnknown1D8 = 0;
#endif

#if !defined(PORTED)
    recSavedObject1F7882.dwCombat = (int32_t)pvObject->pvCombat;
#endif

    if (recSavedObject1F7882.dwFamily != 0)
    {
#if defined(PORTED)
        pvObject->pvFamily = (FamilyRecord *)AllocateMemory(0x100);
        ReadBlock((char *)pvObject->pvFamily, 0x100, file);
#else
        recSavedObject1F7882.dwFamily = (int32_t)AllocateMemory(0x100);
        ReadBlock((char *)recSavedObject1F7882.dwFamily, 0x100, file);
#endif
    }

    if (recSavedObject1F7882.dwLight != 0)
    {
#if defined(PORTED)
        pvObject->pvLight = (LightBlock *)AllocateMemory(sizeof(LightBlock));
        ReadBlock((char *)pvObject->pvLight, sizeof(LightBlock), file);
#else
        recSavedObject1F7882.dwLight = (int32_t)AllocateMemory(sizeof(LightBlock));
        ReadBlock((char *)recSavedObject1F7882.dwLight, sizeof(LightBlock), file);
#endif
    }

    if (recSavedObject1F7882.dwFlat != 0)
    {
        pvFlat = (FlatBlock *)AllocateMemory(sizeof(FlatBlock));
        ReadBlock((char *)pvFlat, sizeof(FlatBlock), file);
        pvFlat->wTextureIndex = FindTextureIndexByNumber((int)((unsigned int)pvFlat->wTextureBits >> 7), pvFlat->wTextureBits & 0x7F);
#if defined(PORTED)
        pvObject->pvFlat = pvFlat;
#else
        recSavedObject1F7882.dwFlat = (int32_t)pvFlat;
#endif
    }

    if (recSavedObject1F7882.dwAiAnimation != 0)
    {
        if (pvObject->pvAiAnimation != NULL)
        {
            ReadBlock((char *)pvObject->pvAiAnimation, 0x25, file);
#if !defined(PORTED)
            recSavedObject1F7882.dwAiAnimation = (int32_t)pvObject->pvAiAnimation;
#endif
        }
        else
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "saveobj.c");
            SysExit(95);
            fseek(file, 0x25, SEEK_CUR);
#if defined(PORTED)
            pvObject->pvAiAnimation = NULL;
#else
            recSavedObject1F7882.dwAiAnimation = 0;
#endif
        }
    }

    if (pvObject->pvCombat != NULL)
    {
        if (pvObject->pvCombat == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "saveobj.c");
            SysExit(191);
        }

        ReadBlock((char *)&recSavedCombat1F7598, sizeof(SavedCombatRecord), file);

#if defined(PORTED)
        pvCombat = pvObject->pvCombat;

        pvCombat->pNext = IdToCombat(recSavedCombat1F7598.dwNext);
        pvCombat->pvObject = IdToObject(recSavedCombat1F7598.dwObject);
        pvCombat->pvTargetObject = IdToObject(recSavedCombat1F7598.dwUnknown008);
        recSavedCombat1F7598.bDialogFlags &= ~0x40;
        recSavedCombat1F7598.iDialogEntrySlot = 0;
#else
        recSavedCombat1F7598.dwFightSphere = (int32_t)pvObject->pvCombat->pvFightSphere;
        recSavedCombat1F7598.dwDefendSphere = (int32_t)pvObject->pvCombat->pvDefendSphere;
        recSavedCombat1F7598.dwNext = (int32_t)IdToCombat(recSavedCombat1F7598.dwNext);
        recSavedCombat1F7598.dwObject = (int32_t)IdToObject(recSavedCombat1F7598.dwObject);
        recSavedCombat1F7598.dwUnknown008 = (int32_t)IdToObject(recSavedCombat1F7598.dwUnknown008);
        recSavedCombat1F7598.dwTauntList = (int32_t)pvObject->pvCombat->pvTauntList;
        recSavedCombat1F7598.bDialogFlags &= ~0x40;
        for (iAttackSlotIndex = 0; iAttackSlotIndex < 9; iAttackSlotIndex++)
        {
            recSavedCombat1F7598.dwrgpAttack[iAttackSlotIndex] = (int32_t)pvObject->pvCombat->rgpAttack[iAttackSlotIndex];
        }
        for (iDefendSlotIndex = 0; iDefendSlotIndex < 4; iDefendSlotIndex++)
        {
            recSavedCombat1F7598.dwrgpDefend[iDefendSlotIndex] = (int32_t)pvObject->pvCombat->rgpDefend[iDefendSlotIndex];
        }
        recSavedCombat1F7598.iDialogEntrySlot = 0;
#endif
    }

#if defined(PORTED)
    pvObject->pvGateRecord = pvGate;
#else
    recSavedObject1F7882.dwGateRecord = (int32_t)pvGate;
#endif
    if (pvGate != NULL)
    {
        pvGate->iSegmentIndex = ReadFileInt(file);
        pvGate->iGateVelocity = ReadFileInt(file);
    }

    ReadBlock((char *)&pvObject->recAnimation.rgfltMatrix2C[0], 0x24, file);
    ReadBlock((char *)&pvObject->recAnimation.recPosition.fltX, 0xC, file);

    if (recSavedObject1F7882.dwPositionBlock == 1)
    {
        pvPositionBlock = (PositionBlock *)AllocateMemory(sizeof(PositionBlock));
#if defined(PORTED)
        ReadBlock((char *)&recSavedPositionBlock, sizeof(SavedPositionBlock), file);
        pvPositionBlock->pvOwner = IdToObject(recSavedPositionBlock.dwOwner);
        pvPositionBlock->recOffset = recSavedPositionBlock.recOffset;
        pvPositionBlock->recPosition = recSavedPositionBlock.recPosition;
        pvPositionBlock->recTargetPosition = recSavedPositionBlock.recTargetPosition;
        pvPositionBlock->ptrScriptRunHandle = recSavedPositionBlock.dwScriptRunHandle;
        pvPositionBlock->iScriptRunState2C = recSavedPositionBlock.iScriptRunState2C;
        pvPositionBlock->iScriptRunState30 = recSavedPositionBlock.iScriptRunState30;
        pvPositionBlock->wScriptRunState34 = recSavedPositionBlock.wScriptRunState34;
        pvPositionBlock->bScriptRunState36 = recSavedPositionBlock.bScriptRunState36;
        pvPositionBlock->bScriptRunState37 = recSavedPositionBlock.bScriptRunState37;
        pvPositionBlock->iScriptRunFramesElapsed = recSavedPositionBlock.iScriptRunFramesElapsed;
        pvObject->pvPositionBlock = pvPositionBlock;
#else
        recSavedObject1F7882.dwPositionBlock = (int32_t)pvPositionBlock;
        ReadBlock((char *)pvPositionBlock, sizeof(PositionBlock), file);
        pvPositionBlock->pvOwner = IdToObject((int)pvPositionBlock->pvOwner);
#endif
    }

    if (recSavedObject1F7882.dwRuntimeLocalList != 0)
    {
#if defined(PORTED)
        int32_t rgdwRuntimeLocalList[OBJECT_RUNTIME_LOCAL_COUNT_MAX];
        ReadBlock((char *)rgdwRuntimeLocalList, sizeof(int32_t) * (size_t)recSavedObject1F7882.bRuntimeLocalCount, file);
        pvObject->pvRuntimeLocalList = (intptr_t *)AllocateMemory(sizeof(intptr_t) * (size_t)recSavedObject1F7882.bRuntimeLocalCount);
        for (iLocalWord = 0; iLocalWord < (int)recSavedObject1F7882.bRuntimeLocalCount; iLocalWord++)
        {
            pvObject->pvRuntimeLocalList[iLocalWord] = rgdwRuntimeLocalList[iLocalWord];
        }
#else
        recSavedObject1F7882.dwRuntimeLocalList = (int32_t)AllocateMemory(sizeof(int) * (size_t)recSavedObject1F7882.bRuntimeLocalCount);
        ReadBlock((char *)recSavedObject1F7882.dwRuntimeLocalList, sizeof(int) * (size_t)recSavedObject1F7882.bRuntimeLocalCount, file);
#endif
    }
    else
    {
        recSavedObject1F7882.bRuntimeLocalCount = 0;
    }

#if defined(PORTED)
    memcpy(&pvObject->iMapGridIndex, &recSavedObject1F7882.iMapGridIndex, 0x16 - 0x10);
    memcpy(&pvObject->bSlaveId, recSavedObject1F7882.rgbUnknown1A, 0x1C - 0x1A);
    memcpy(&pvObject->bRuntimeLocalCount, &recSavedObject1F7882.bRuntimeLocalCount, 0x21 - 0x20);
    memcpy(&pvObject->recAnimation.recPosition, recSavedObject1F7882.rgbUnknown39,
        (size_t)((char *)&pvObject->recAnimation.pMatrix - (char *)&pvObject->recAnimation.recPosition));
    memcpy(&pvObject->recAnimation.iAnimationFrame78, recSavedObject1F7882.rgbUnknown9D,
        (size_t)((char *)&pvObject->recAnimation.iUnknown90 - (char *)&pvObject->recAnimation.iAnimationFrame78));
    memcpy(&pvObject->recAnimation.iUnknown90, recSavedObject1F7882.rgbUnknownB5,
        (size_t)((char *)&pvObject->pvAnimationBlock - (char *)&pvObject->recAnimation.iUnknown90));
    memcpy(&pvObject->recPosition.iX, &recSavedObject1F7882.recPosition.iX, 0x1A5 - 0xCB);
    memcpy(&pvObject->wUnknown1A9, &recSavedObject1F7882.wUnknown1A9, 0x1AB - 0x1A9);
    memcpy(&pvObject->bRopeId, &recSavedObject1F7882.bRopeId, 0x1D4 - 0x1AF);
    memcpy(&pvObject->bDeepWaterState, &recSavedObject1F7882.bDeepWaterState, 0x1E9 - 0x1DC);
    memcpy(&pvObject->iNodeIndex, &recSavedObject1F7882.iNodeIndex, 0x221 - 0x1ED);
    memcpy(&pvObject->iSphereScaleHeader, &recSavedObject1F7882.wSphereScaleHeader, 0x22F - 0x22D);
    memcpy(&pvObject->iVSphereCount, recSavedObject1F7882.rgbUnknown233, 0x23B - 0x233);
    memcpy(&pvObject->wCharacterAnimationFrame, &recSavedObject1F7882.wCharacterAnimationFrame, 0x25C - 0x24F);
    memcpy(&pvObject->bUnknown270, recSavedObject1F7882.rgbUnknown270, 0x272 - 0x270);
    memcpy(&pvObject->iScriptStackOffset, &recSavedObject1F7882.iScriptStackOffset, 0x27F - 0x276);
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; iSlotIndex++)
    {
        pvObject->rgiScriptRunHandle297[iSlotIndex] = recSavedObject1F7882.dwScriptRunHandle[iSlotIndex];
    }
    memcpy(pvObject->rgbScriptRunFrames2AF, recSavedObject1F7882.rgbUnknown2AF, 0x30F - 0x2AF);
#else
    memcpy(pvObject, &recSavedObject1F7882, sizeof(ObjectRecord));
#endif

    if (pvObject->pvCombat != NULL)
    {
#if defined(PORTED)
        memcpy(&pvCombat->iSerial, &recSavedCombat1F7598.iSerial,
            (size_t)((char *)&pvCombat->recLineTop10 - (char *)&pvCombat->iSerial));
        memcpy(&pvCombat->recLineTop10, recSavedCombat1F7598.rgbUnknown10,
            (size_t)((char *)&pvCombat->pvData34 - (char *)&pvCombat->recLineTop10));
        memcpy(&pvCombat->iCombatMode, &recSavedCombat1F7598.iCombatMode,
            (size_t)((char *)&pvCombat->pvFightSphere - (char *)&pvCombat->iCombatMode));
        memcpy(&pvCombat->recFightSize, recSavedCombat1F7598.rgbUnknown9B, 0xCC - 0x9B);
        memcpy(&pvCombat->recDefendSize, recSavedCombat1F7598.rgbUnknownD0, 0x101 - 0xD0);
        memcpy(&pvCombat->iStamina, &recSavedCombat1F7598.iStamina,
            (size_t)((char *)&pvCombat->pvDialogRtxEntry - (char *)&pvCombat->iStamina));
        pvCombat->pvDialogRtxEntry = NULL;
        memcpy(&pvCombat->iChattiness, &recSavedCombat1F7598.iChattiness,
            (size_t)((char *)&pvCombat->iWeaponTimer + sizeof(int) - (char *)&pvCombat->iChattiness));
#else
        memcpy(pvObject->pvCombat, &recSavedCombat1F7598, sizeof(CombatRecord));
#endif
    }

    fseek(file, iEndOffset, SEEK_SET);

    if (iId == 0)
    {
        pvObject->iId = 0;
        pvObject->bActive = 0;
    }

    if (pvObject->bActive == 0)
    {
        pvObject->iMapGridIndex = 0;
        pvObject->pNext = NULL;
        pvObject->pLast = NULL;

        recPosition = pvObject->recPosition;

        if (IsSlave(pvObject) != 0)
        {
            pvObject->recPosition.iX = pvObject->iPositionX2;
            pvObject->recPosition.iY = pvObject->iPositionY2;
            pvObject->recPosition.iZ = pvObject->iPositionZ2;
        }

        RemapObject(pvObject);

        pvObject->recPosition = recPosition;
    }

    if (pvObject->bAiType == 8 && bTempSaveGameLoaded1E05A8 == TRUE)
    {
        bFamilyState = pvObject->pvFamily->Flags.bFlag6F;
        if (bFamilyState != 0)
        {
            if (bFamilyState <= 1)
            {
                pvObject->bHidden = 1;
            }
            else if (bFamilyState == 3)
            {
                pvObject->bAiType = 8;
                pvObject->bDead = 1;
                pvObject->bHidden = 1;
                SetObjectFlag1(pvObject);
                SetObjectFlag2(pvObject);
                SetObjectFlag0x10(pvObject);
                SetObjectFlag4(pvObject);
            }
        }
    }

    if (pvObject->b3DArtObject != 0)
    {
        pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
        pvObject->pvAnimationBlock = (void *)&pvObject->recAnimation;
    }
    else
    {
        pvObject->pvAnimationBlock = NULL;
    }

    if (bObjectNotFound != FALSE)
    {
        PushLogMode(TRUE);
        LogObject(pvObject, "GENERAL.LOG");
        Log("GENERAL.LOG", "");
        PopLogMode();
    }

    return pvObject;
}

static char *RebaseSavedOffset(int32_t dwSavedOffset, char *pvBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    if (dwSavedOffset == 0)
    {
        return NULL;
    }
#if defined(PORTED)
    if (dwSavedOffset < 0
        || (size_t)dwSavedOffset >= GetMemoryBlockSize(pvBlock))
    {
        return NULL;
    }
#endif
    return pvBlock + dwSavedOffset;
}

static int32_t MakeSavedOffset(char *pvPointer, char *pvBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPointer == NULL)
    {
        return 0;
    }
#if defined(PORTED)
    if (pvPointer < pvBlock
        || (uintptr_t)(pvPointer - pvBlock) >= GetMemoryBlockSize(pvBlock))
    {
        return 0;
    }
#endif
    return (int32_t)(pvPointer - pvBlock);
}

// Address: 0x000A4156
static char *PutSaveCode(CodeRecord *pvCode, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvRai;
    int i;

    pvRai = pvRaiChain1A6406;

    memcpy(&recSavedCode1F7460.iSerial, &pvCode->iSerial, 0x1F - 0x08);
    recSavedCode1F7460.dwScriptHookBlock = MakeSavedOffset(pvCode->pvScriptHookBlock, pvRai->pvHookBlock);
    recSavedCode1F7460.dwScript = MakeSavedOffset(pvCode->pvScript, pvRai->pvScriptBlock);
    recSavedCode1F7460.dwScriptDataStart = MakeSavedOffset(pvCode->pvScriptDataStart, pvRai->pvScriptBlock);
    recSavedCode1F7460.dwScriptDataEnd = MakeSavedOffset(pvCode->pvScriptDataEnd, pvRai->pvScriptBlock);
    recSavedCode1F7460.dwUnknown2F = MakeSavedOffset(pvCode->pvScriptReturnPosition, pvRai->pvScriptBlock);
    memcpy(&recSavedCode1F7460.bUnknown33, &pvCode->bUnknown33, 0x36 - 0x33);
    memcpy(&recSavedCode1F7460.iScriptStackOffset, &pvCode->iScriptStackOffset, 0x42 - 0x3A);
    for (i = 0; i < 6; i++)
    {
        recSavedCode1F7460.dwStringBlock[i] = MakeSavedOffset(pvCode->pvStringBlock[i], pvRai->pvScriptBlock);
    }
#if defined(PORTED)
    recSavedCode1F7460.iUnknown5A = (int32_t)pvCode->rgiScriptRunHandle297[0];
    recSavedCode1F7460.iUnknown5E = (int32_t)pvCode->rgiScriptRunHandle297[1];
    recSavedCode1F7460.iUnknown62 = (int32_t)pvCode->rgiScriptRunHandle297[2];
    recSavedCode1F7460.iUnknown66 = (int32_t)pvCode->rgiScriptRunHandle297[3];
    recSavedCode1F7460.iUnknown6A = (int32_t)pvCode->rgiScriptRunHandle297[4];
    recSavedCode1F7460.iUnknown6E = (int32_t)pvCode->rgiScriptRunHandle297[5];
    memcpy(recSavedCode1F7460.rgbUnknown72, pvCode->rgbScriptRunFrames2AF,
        (size_t)(sizeof(CodeRecord) - offsetof(CodeRecord, rgbScriptRunFrames2AF)));
#else
    memcpy(&recSavedCode1F7460.iUnknown5A, pvCode->rgiScriptRunHandle297, 0xCC - 0x5A);
#endif

    WriteFileInt(pvCode->iSerial, file);

    return WriteBlock((char *)&recSavedCode1F7460, sizeof(SavedCodeRecord), file);
}

// Address: 0x000A424E
CodeRecord *GetSaveCode(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvRai;
    CodeRecord *pvCode;

    pvRai = pvRaiChain1A6406;
    pvCode = IdToCode(ReadFileInt(file));
    if (pvCode == NULL)
    {
        Log("GENERAL.LOG", "GetSaveCode( 0x%p ) Exit, can't find code object with id %d", file, GetCombatSerial);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "saveobj.c");
        SysExit(96);
        return NULL;
    }

    ReadBlock((char *)&recSavedCode1F7460, sizeof(SavedCodeRecord), file);

    pvCode->pvScriptHookBlock = RebaseSavedOffset(recSavedCode1F7460.dwScriptHookBlock, pvRai->pvHookBlock);
    pvCode->pvScript = RebaseSavedOffset(recSavedCode1F7460.dwScript, pvRai->pvScriptBlock);
    pvCode->pvScriptDataStart = RebaseSavedOffset(recSavedCode1F7460.dwScriptDataStart, pvRai->pvScriptBlock);
    pvCode->pvScriptDataEnd = RebaseSavedOffset(recSavedCode1F7460.dwScriptDataEnd, pvRai->pvScriptBlock);
    pvCode->pvScriptReturnPosition = RebaseSavedOffset(recSavedCode1F7460.dwUnknown2F, pvRai->pvScriptBlock);
    pvCode->pvStringBlock[0] = RebaseSavedOffset(recSavedCode1F7460.dwStringBlock[0], pvRai->pvScriptBlock);
    pvCode->pvStringBlock[1] = RebaseSavedOffset(recSavedCode1F7460.dwStringBlock[1], pvRai->pvScriptBlock);
    pvCode->pvStringBlock[2] = RebaseSavedOffset(recSavedCode1F7460.dwStringBlock[2], pvRai->pvScriptBlock);
    pvCode->pvStringBlock[3] = RebaseSavedOffset(recSavedCode1F7460.dwStringBlock[3], pvRai->pvScriptBlock);
    pvCode->pvStringBlock[4] = RebaseSavedOffset(recSavedCode1F7460.dwStringBlock[4], pvRai->pvScriptBlock);
    pvCode->pvStringBlock[5] = RebaseSavedOffset(recSavedCode1F7460.dwStringBlock[5], pvRai->pvScriptBlock);

    memcpy(&pvCode->iSerial, &recSavedCode1F7460.iSerial, 0x1F - 0x08);
    memcpy(&pvCode->bUnknown33, &recSavedCode1F7460.bUnknown33, 0x36 - 0x33);
    memcpy(&pvCode->iScriptStackOffset, &recSavedCode1F7460.iScriptStackOffset, 0x42 - 0x3A);
#if defined(PORTED)
    pvCode->rgiScriptRunHandle297[0] = recSavedCode1F7460.iUnknown5A;
    pvCode->rgiScriptRunHandle297[1] = recSavedCode1F7460.iUnknown5E;
    pvCode->rgiScriptRunHandle297[2] = recSavedCode1F7460.iUnknown62;
    pvCode->rgiScriptRunHandle297[3] = recSavedCode1F7460.iUnknown66;
    pvCode->rgiScriptRunHandle297[4] = recSavedCode1F7460.iUnknown6A;
    pvCode->rgiScriptRunHandle297[5] = recSavedCode1F7460.iUnknown6E;
    memcpy(pvCode->rgbScriptRunFrames2AF, recSavedCode1F7460.rgbUnknown72,
        (size_t)(sizeof(CodeRecord) - offsetof(CodeRecord, rgbScriptRunFrames2AF)));
#else
    memcpy(pvCode->rgiScriptRunHandle297, &recSavedCode1F7460.iUnknown5A, 0xCC - 0x5A);
#endif

    return pvCode;
}

// Address: 0x000A43C3
static char *PutSaveRope(RopeRecord *pvRope, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    recSavedRope1F77F8.dwMapChainNext = RopeToSavedId(pvRope->pvMapChainNext);
    recSavedRope1F77F8.dwNext = RopeToSavedId(pvRope->pNext);
    recSavedRope1F77F8.dwPrev = RopeToSavedId(pvRope->pPrev);
    memcpy(&recSavedRope1F77F8.bRopeId, &pvRope->bRopeId, 0x0E - 0x0C);
    memcpy(&recSavedRope1F77F8.recPosition, &pvRope->recPosition, 0x52 - 0x12);
    memcpy(&recSavedRope1F77F8.iRopeGateSpeed, &pvRope->iRopeGateSpeed, 0x6E - 0x56);
    memcpy(recSavedRope1F77F8.rgUnknown72, &pvRope->iRopeSoundEffectSlow, 0x8A - 0x72);

    WriteFileInt(pvRope->bRopeId, file);

    return WriteBlock((char *)&recSavedRope1F77F8, sizeof(SavedRopeRecord), file);
}

// Address: 0x000A4442
RopeRecord *GetSaveRope(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    int iId;

    iId = ReadFileInt(file);
    pvRope = IdToRope(iId);
    if (pvRope == NULL)
    {
        PushLogMode(TRUE);
        Log("GENERAL.LOG", "World %d\n================", recWorldLoadState1A3F58.iWorldNumber);
        Log("GENERAL.LOG", "GetSaveRope( 0x%p ) Can't find rope with id %d", file, GetCombatSerial, iRopeIdCounter1A41DB);
        PopLogMode();
        fseek(file, sizeof(SavedRopeRecord), SEEK_CUR);
        return NULL;
    }

    ReadBlock((char *)&recSavedRope1F77F8, sizeof(SavedRopeRecord), file);

    pvRope->pvMapChainNext = IdToRope(recSavedRope1F77F8.dwMapChainNext);
    pvRope->pNext = IdToRope(recSavedRope1F77F8.dwNext);
    pvRope->pPrev = IdToRope(recSavedRope1F77F8.dwPrev);

    if (pvPlayerObject->pvGateRecord == NULL)
    {
        FreeMemory(pvRope->pvGateChainHead);
        pvRope->pvGateChainHead = NULL;
    }

    memcpy(&pvRope->bRopeId, &recSavedRope1F77F8.bRopeId, 0x0E - 0x0C);
    memcpy(&pvRope->recPosition.iX, &recSavedRope1F77F8.recPosition.iX, 0x52 - 0x12);
    memcpy(&pvRope->iRopeGateSpeed, &recSavedRope1F77F8.iRopeGateSpeed, 0x6E - 0x56);
    memcpy(&pvRope->iRopeSoundEffectSlow, recSavedRope1F77F8.rgUnknown72, 0x8A - 0x72);

    return pvRope;
}

// Address: 0x000A4723
static void ClearSavedMapGridCells(unsigned short *pwCellCopy, int iGridIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < MAP_GRID_CELL_COUNT; i++)
    {
        if (*pwCellCopy == iGridIndex)
        {
            *pwCellCopy = 0;
        }
        pwCellCopy++;
    }
}

// Address: 0x000A4583
static int PutSaveMapGrid(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned short *pwCellCopy;
    MapGridRecord *pvGrid;
    ObjectRecord *pvObject;
    int i;
    int iBlockStart;
    int iBlockEnd;

    pwCellCopy = AllocateMemory(MAP_GRID_CELL_ARRAY_SIZE);
    memcpy(pwCellCopy, rgwMapGridCell, MAP_GRID_CELL_ARRAY_SIZE);

    WriteBlock("SMGR", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    WriteFileInt(0, file);
    iSavedGridCount1F7584 = 0;
    if (ferror(file))
    {
        return FALSE;
    }

    for (i = 1; i < iMapGridCount; i++)
    {
        pvGrid = rgpvMapGridChain[i];
        if (pvGrid != NULL)
        {
            pvObject = pvGrid->pvObjectChainHead;
            if (pvObject != NULL)
            {
                while (pvObject != NULL && pvObject->iId == 0)
                {
                    pvObject = pvObject->pNext;
                }
                if (pvObject != NULL)
                {
                    WriteFileInt(i, file);
                    WriteFileInt(ObjectToSavedId(pvObject), file);
                    iSavedGridCount1F7584++;
                }
                else
                {
                    ClearSavedMapGridCells(pwCellCopy, i);
                }
            }
        }
    }

    WriteBlock((char *)pwCellCopy, MAP_GRID_CELL_ARRAY_SIZE, file);
    FreeMemory(pwCellCopy);

    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    WriteFileInt(iSavedGridCount1F7584, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x000A4896
static char *PutSaveShell(ShellRecord *pvShell, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvRai;
    char *pvResult;
#if defined(PORTED)
    int iSlotIndex;
    int iWord;
    int32_t iSavedWord;
#endif

    pvRai = pvRaiChain1A6406;

    memcpy(recSavedShell1F773E.strName, pvShell->strName, sizeof(recSavedShell1F773E.strName));
    memcpy(&recSavedShell1F773E.bFinished, &pvShell->bFinished, 0x0E - 0x0C);
    recSavedShell1F773E.dwUnknown0E = MakeSavedOffset(pvShell->pvScriptHookBlock, pvRai->pvHookBlock);
    recSavedShell1F773E.dwUnknown12 = MakeSavedOffset(pvShell->pvScriptStart, pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown16 = MakeSavedOffset(pvShell->pvScriptPosition, pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown1A = MakeSavedOffset(pvShell->pvScriptExit, pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown1E = MakeSavedOffset(pvShell->pvScriptReturnPosition, pvRai->pvScriptBlock);
    memcpy(recSavedShell1F773E.rgbUnknown22, &pvShell->bScriptRunState, sizeof(recSavedShell1F773E.rgbUnknown22));
    memcpy(&recSavedShell1F773E.iUnknown28, &pvShell->iScriptWordCount, 0x2C - 0x28);
    memcpy(&recSavedShell1F773E.iUnknown2C, &pvShell->iRecordStackOffset, 0x30 - 0x2C);
    recSavedShell1F773E.dwUnknown30 = MakeSavedOffset((char *)pvShell->pvScriptStringBlock[0], pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown34 = MakeSavedOffset((char *)pvShell->pvScriptStringBlock[1], pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown38 = MakeSavedOffset((char *)pvShell->pvScriptStringBlock[2], pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown3C = MakeSavedOffset((char *)pvShell->pvScriptStringBlock[3], pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown40 = MakeSavedOffset((char *)pvShell->pvScriptStringBlock[4], pvRai->pvScriptBlock);
    recSavedShell1F773E.dwUnknown44 = MakeSavedOffset((char *)pvShell->pvScriptStringBlock[5], pvRai->pvScriptBlock);
#if defined(PORTED)
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; iSlotIndex++)
    {
        recSavedShell1F773E.dwScriptRunHandle[iSlotIndex] = (int32_t)pvShell->rgiScriptRunHandle[iSlotIndex];
    }
    memcpy(recSavedShell1F773E.rgbUnknown60, pvShell->rgbScriptRunFrames, sizeof(recSavedShell1F773E.rgbUnknown60));
#else
    memcpy(&recSavedShell1F773E.dwScriptRunHandle[0], &pvShell->rgiScriptRunHandle[0], 0xBA - 0x48);
#endif

    pvResult = WriteBlock(recSavedShell1F773E.strName, sizeof(SavedShellRecord), file);
    if (recSavedShell1F773E.iUnknown28 != 0)
    {
#if defined(PORTED)
        for (iWord = 0; iWord < recSavedShell1F773E.iUnknown28; iWord++)
        {
            iSavedWord = (int32_t)((intptr_t *)pvShell->pvScript)[iWord];
            pvResult = WriteBlock((char *)&iSavedWord, sizeof(int32_t), file);
        }
#else
        pvResult = WriteBlock((char *)pvShell->pvScript, sizeof(int) * (size_t)recSavedShell1F773E.iUnknown28, file);
#endif
    }

    return pvResult;
}

// Address: 0x000A499F
ShellRecord *GetSaveShell(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiMapRecord *pvRai;
    ShellRecord *pvShell;
#if defined(PORTED)
    int iSlotIndex;
    int iWord;
    int32_t iSavedWord;
#endif

    pvRai = pvRaiChain1A6406;
    ReadBlock((char *)&recSavedShell1F773E, sizeof(SavedShellRecord), file);

    memset(strSavedShellName192018, 0, sizeof(strSavedShellName192018));
    memcpy(strSavedShellName192018, recSavedShell1F773E.strName, sizeof(recSavedShell1F773E.strName));

    pvShell = OpenShell(NULL, strSavedShellName192018);

    pvShell->pvScriptHookBlock = RebaseSavedOffset(recSavedShell1F773E.dwUnknown0E, pvRai->pvHookBlock);
    pvShell->pvScriptStart = RebaseSavedOffset(recSavedShell1F773E.dwUnknown12, pvRai->pvScriptBlock);
    pvShell->pvScriptPosition = RebaseSavedOffset(recSavedShell1F773E.dwUnknown16, pvRai->pvScriptBlock);
    pvShell->pvScriptExit = RebaseSavedOffset(recSavedShell1F773E.dwUnknown1A, pvRai->pvScriptBlock);
    pvShell->pvScriptReturnPosition = RebaseSavedOffset(recSavedShell1F773E.dwUnknown1E, pvRai->pvScriptBlock);
    pvShell->pvScriptStringBlock[0] = (unsigned char *)RebaseSavedOffset(recSavedShell1F773E.dwUnknown30, pvRai->pvScriptBlock);
    pvShell->pvScriptStringBlock[1] = (unsigned char *)RebaseSavedOffset(recSavedShell1F773E.dwUnknown34, pvRai->pvScriptBlock);
    pvShell->pvScriptStringBlock[2] = (unsigned char *)RebaseSavedOffset(recSavedShell1F773E.dwUnknown38, pvRai->pvScriptBlock);
    pvShell->pvScriptStringBlock[3] = (unsigned char *)RebaseSavedOffset(recSavedShell1F773E.dwUnknown3C, pvRai->pvScriptBlock);
    pvShell->pvScriptStringBlock[4] = (unsigned char *)RebaseSavedOffset(recSavedShell1F773E.dwUnknown40, pvRai->pvScriptBlock);
    pvShell->pvScriptStringBlock[5] = (unsigned char *)RebaseSavedOffset(recSavedShell1F773E.dwUnknown44, pvRai->pvScriptBlock);

    if (recSavedShell1F773E.iUnknown28 != 0)
    {
#if defined(PORTED)
        for (iWord = 0; iWord < recSavedShell1F773E.iUnknown28; iWord++)
        {
            ReadBlock((char *)&iSavedWord, sizeof(int32_t), file);
            ((intptr_t *)pvShell->pvScript)[iWord] = iSavedWord;
        }
#else
        ReadBlock(pvShell->pvScript, sizeof(int) * (size_t)recSavedShell1F773E.iUnknown28, file);
#endif
    }

    memcpy(pvShell->strName, recSavedShell1F773E.strName, sizeof(recSavedShell1F773E.strName));
    memcpy(&pvShell->bFinished, &recSavedShell1F773E.bFinished, 0x0E - 0x0C);
    memcpy(&pvShell->bScriptRunState, recSavedShell1F773E.rgbUnknown22, sizeof(recSavedShell1F773E.rgbUnknown22));
    memcpy(&pvShell->iScriptWordCount, &recSavedShell1F773E.iUnknown28, 0x2C - 0x28);
    memcpy(&pvShell->iRecordStackOffset, &recSavedShell1F773E.iUnknown2C, 0x30 - 0x2C);
#if defined(PORTED)
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; iSlotIndex++)
    {
        pvShell->rgiScriptRunHandle[iSlotIndex] = recSavedShell1F773E.dwScriptRunHandle[iSlotIndex];
    }
    memcpy(pvShell->rgbScriptRunFrames, recSavedShell1F773E.rgbUnknown60, sizeof(recSavedShell1F773E.rgbUnknown60));
#else
    memcpy(&pvShell->rgiScriptRunHandle[0], &recSavedShell1F773E.dwScriptRunHandle[0], 0xBA - 0x48);
#endif

    return pvShell;
}

// Address: 0x000A4AFB
static int PutSaveFamilyData(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;
    int iBlockStart;
    int iBlockEnd;

    WriteBlock("SMFM", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (ferror(file))
    {
        return FALSE;
    }

    for (i = 0; i < 256; i++)
    {
        WriteFileInt(ObjectToSavedId(pvFamilyMasterTable1F6080[i]), file);
        WriteBlock((char *)&rgFamilyMapPosition1F4880[i], sizeof(FamilyMapPosition), file);
        WriteBlock((char *)&rgFamilyMapFlags1F5480[i], sizeof(FamilyMapFlags), file);
    }

    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x000A4C0A
int GetSaveFamilyData(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (FindChunkSize("SMFM", file) == 0)
    {
        return FALSE;
    }
    if (feof(file))
    {
        return FALSE;
    }
    for (i = 0; i < 256; i++)
    {
        pvFamilyMasterTable1F6080[i] = IdToObject(ReadFileInt(file));
        ReadBlock((char *)&rgFamilyMapPosition1F4880[i], sizeof(FamilyMapPosition), file);
        ReadBlock((char *)&rgFamilyMapFlags1F5480[i], sizeof(FamilyMapFlags), file);
    }
    return feof(file) == 0;
}

// Address: 0x000A3D67
ObjectRecord *IdToObject(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord **ppvTable;

    ppvTable = pvSavedObjectTable1A63EE;
    switch (iId)
    {
    case -1:
    case 0:
        return NULL;
    case -2:
        return pvPlayerObjectA;
    case -3:
        return pvPlayerObjectB;
    }

    for (; *ppvTable != NULL; ppvTable++)
    {
        if ((*ppvTable)->iId == iId)
        {
            return *ppvTable;
        }
    }

    PushLogMode(TRUE);
    Log("GENERAL.LOG", "IdToObject( %d ) Not found", iId);
    PopLogMode();
    return NULL;
}

// Address: 0x000A3E1C
ObjectRecord *FindSavedObjectById(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord **ppvTable;

    ppvTable = pvSavedObjectTable1A63EE;
    switch (iId)
    {
    case -1:
    case 0:
        return NULL;
    case -2:
        return pvPlayerObjectA;
    case -3:
        return pvPlayerObjectB;
    }

    for (; *ppvTable != NULL; ppvTable++)
    {
        if ((*ppvTable)->iId == iId)
        {
            return *ppvTable;
        }
    }
    return NULL;
}

// Address: 0x000A3EA7
int ObjectToSavedId(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL)
    {
        return -1;
    }
    if (pvObject == pvPlayerObjectA)
    {
        return -2;
    }
    if (pvObject == pvPlayerObjectB)
    {
        return -3;
    }
    return pvObject->iId;
}

// Address: 0x000A3F0D
CodeRecord *IdToCode(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    CodeRecord **ppvTable;

    ppvTable = pvSavedCodeTable1A63F6;
    if (iId == -1)
    {
        return NULL;
    }

    for (; *ppvTable != NULL; ppvTable++)
    {
        if ((*ppvTable)->iSerial == iId)
        {
            return *ppvTable;
        }
    }

    PushLogMode(TRUE);
    Log("ERROR.LOG", "Code ID %d not found in savegame\n\nExisting code list:", iId);
    for (ppvTable = pvSavedCodeTable1A63F6; *ppvTable != NULL; ppvTable++)
    {
        Log("ERROR.LOG", "Code ID %d", (*ppvTable)->iSerial);
    }
    PopLogMode();
    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "saveobj.c");
    SysExit(96);
    return NULL;
}

// Address: 0x000A3C16
RopeRecord *IdToRope(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;

    if (iId == 0)
    {
        return NULL;
    }

    for (pvRope = pvRopeChain1A41D3; pvRope != NULL; pvRope = pvRope->pNext)
    {
        if (pvRope->bRopeId == iId)
        {
            return pvRope;
        }
    }
    return NULL;
}

// Address: 0x000A3C7A
static int32_t RopeToSavedId(RopeRecord *pvRope)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvRope == NULL)
    {
        return 0;
    }
    return pvRope->bRopeId;
}

// Address: 0x000A3CB1
NodeMapRecord *IdToNodeMap(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap;

    pvNodeMap = pNodeMapChain1A4F3F;

    if (iId == -1)
    {
        return NULL;
    }

    while (pvNodeMap != NULL)
    {
        if (pvNodeMap->iId == iId)
        {
            return pvNodeMap;
        }

        pvNodeMap = pvNodeMap->pNext;
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "saveobj.c");
    SysExit(94);
    return NULL;
}

// Address: 0x000A3D32
static int NodeMapToSavedId(NodeMapRecord *pvNodeMap)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvNodeMap == NULL)
    {
        return -1;
    }
    return pvNodeMap->iId;
}

// Address: 0x000A4030
CombatRecord *IdToCombat(int iId)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord **ppCombat;

    ppCombat = pvSavedCombatTable1A63F2;

    if (iId == -1)
    {
        return NULL;
    }

    if (pvPlayerObjectB->pvCombat != NULL && pvPlayerObjectB->pvCombat->iSerial == iId)
    {
        return pvPlayerObjectB->pvCombat;
    }

    if (pvPlayerObjectA->pvCombat != NULL && pvPlayerObjectA->pvCombat->iSerial == iId)
    {
        return pvPlayerObjectA->pvCombat;
    }

    while (*ppCombat != NULL)
    {
        if ((*ppCombat)->iSerial == iId)
        {
            return *ppCombat;
        }

        ppCombat++;
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "saveobj.c");
    SysExit(90);
    return NULL;
}

// Address: 0x000A4121
static int CombatToSavedId(CombatRecord *pvCombat)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvCombat == NULL)
    {
        return -1;
    }
    return pvCombat->iSerial;
}
