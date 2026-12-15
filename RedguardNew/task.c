
#include "camera.h"
#include "combat.h"
#include "dialog.h"
#include "item.h"
#include "mapfam.h"
#include "message.h"
#include "mnuinv.h"
#include "object.h"
#include "obtask.h"
#include "pipes.h"
#include "redguard.h"
#include "main.h"
#include "memory.h"
#include "parse.h"
#include "rai.h"
#include "shell.h"
#include "speed.h"
#include "surface.h"
#include "system.h"
#include "task.h"
#include "log.h"
#include "vector.h"

#include "3dfx.h"
#include "3dlib.h"
#include "3dobjman.h"
#include "anchor.h"
#include "animate.h"
#include "andyvid.h"
#include "collide.h"
#include "collide2.h"
#include "codeobj.h"
#include "control.h"
#include "debug.h"
#include "effects.h"
#include "extra.h"
#include "fileio.h"
#include "findedge.h"
#include "flags.h"
#include "flatobj.h"
#include "hooks.h"
#include "gentask.h"
#include "fx.h"
#include "fxtex.h"
#include "hitask.h"
#include "keyboard.h"
#include "library.h"
#include "lightobj.h"
#include "logbook.h"
#include "map.h"
#include "mnumain.h"
#include "mprintf.h"
#include "node.h"
#include "obj_fman.h"
#include "obtask.h"
#include "particle.h"
#include "physics.h"
#include "player.h"
#include "rtx.h"
#include "spheres.h"
#include "weaponai.h"
#include "world.h"
#include "WatcomEmulation.h"

#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#if defined(PORTED)
static const int iAnimationCombatStyleCount =
    sizeof(rgiAnimationGroupCombatStyle1A3366) / sizeof(rgiAnimationGroupCombatStyle1A3366[0]);
#endif

// Address: 0x001F29B4
int iDebugNodeMarker;

// Address: 0x001F29BC
SystemTaskAnimation1F29BC recSystemTaskAnimation1F29BC;

// Address: 0x001F29D8
int iUnknown1F29D8;

// Address: 0x001F0168
IntPoint perhaps_recNodeTravelTarget1F0168;

// Address: 0x001A4E1D
int perhaps_bNodeTravelTargetMark1A4E1D;

// Address: 0x001A4538
const char *const rgstrAiModeNames[] = {
     "AI_NONE",
     "AI_TURN_TO",
     "AI_MOVE_TO",
     "AI_TURN_NEAREST",
     "AI_MOVE_NEAREST",
     "AI_FIND_PLAYER",
     "AI_PLAYER_TURN_TO",
     "AI_PLAYER_MOVE_TO",
     "AI_FIND",
     "AI_IDLE",
     "AI_FIND_LOCATION",
     "AI_MOVE_IN_SIGHT",
     "AI_TURN_TO_JUMP",
     "AI_TURN_TO_CLIMB",
     "AI_ASIDE_WAIT",
     "AI_ASIDE_CHECK",
     "AI_ASIDE_TURN_LEFT",
     "AI_ASIDE_TURN_RIGHT",
     "AI_ASIDE_MOVE",
     "AI_ASIDE_MOVE_WAIT",
     "AI_WAIT_PANIC_END",
     "AI_ARRIVED",
     "AI_TURN_IN_SIGHT",
     "AI_TURN_IN_SIGHT_PANIC",
     "AI_STEP_BACKWARD",
     "AI_WAIT_PANIC",
     "AI_PICK_CHILD",
     "AI_TURN_BACK",
     NULL,
     "ON_UNKNOWN",
     "ON_WATER",
     "ON_DEEP_WATER",
};

// Address: 0x001A45DC
const char *const rgstrAiNodeTravelExitNames[] = {
     "TRV_NO_ERROR",
     "TRV_TASK_NOT_COMPLETED",
     "TRV_DESTINATION_NODE_NOT_FOUND",
     "TRV_DESTINATION_NODE_NOT_FOUND2",
     "TRV_DESTINATION_NOT_IN_SIGHT",
     "TRV_NOT_ON_NODE_MAP",
     "TRV_COLLIDE",
     "TRV_FAIL_SETTING_DESTINATION_NODE",
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
     NULL,
};

// Address: 0x001EFC18
IncompleteSurfaceUnderBlock recSurfaceUnderBlock1EFC18;

// Address: 0x001DEA42
IncompleteSurfaceUnderBlock recPlayerSurfaceUnderBlock1DEA42;

// Address: 0x001EF8EC
IncompleteSurfaceUnderBlock rgrecSurfaceAround1EF8EC[27];

// Address: 0x001EFBFC
int iSurfaceAroundCount1EFBFC;

// Address: 0x001EFABC
ObjectRecord *rgpvPlayerCollideObject1EFABC[PLAYER_COLLIDE_OBJECT_MAX];

// Address: 0x001EFB3C
ObjectRecord *rgpvPlayerCollideStatic1EFB3C[PLAYER_COLLIDE_STATIC_MAX];

// Address: 0x001EFC08
int iUnknown1EFC08;

// Address: 0x001EFC0C
int iPlayerCollideObjectCount1EFC0C;

// Address: 0x001EFC14
int iPlayerCollideStaticCount1EFC14;

// Address: 0x001A2103
TaskScriptRecord1A2103 *pvTaskScriptChain1A2103;

// Address: 0x001A2107
void *pvTaskScriptStack1A2107;

// Address: 0x001A210B
int iTaskScriptStackCount1A210B;

// Address: 0x001A211B
int iTaskScriptStackOffset1A211B;

// Address: 0x001A20FB
intptr_t *piTaskFunctionTable1A20FB;

// Address: 0x001A20FF
int iTaskFunctionCount1A20FF;

// Address: 0x001A210F
void **pvTaskRecordStack1A210F;

// Address: 0x001A2113
char *rgbTaskRecordStackMark1A2113;

// Address: 0x001A2117
int iTaskRecordStackCount1A2117;

// Address: 0x001AF280
int dwTaskScriptSerial1AF280;

// Address: 0x00160000
ObjectRecord *pvScriptRunObject160000;

// Address: 0x00160004
intptr_t (*pfScriptFunction160004)(ObjectRecord *pvObject, ...);

// Address: 0x0016000C
intptr_t ptrScriptRunHandle16000C;

// Address: 0x00160010
int iScriptRunState160010;

// Address: 0x00160014
int iScriptRunState160014;

// Address: 0x00160018
int16_t wScriptRunState160018;

// Address: 0x00160025
static ObjectRecord *pvCallResultObject160025;

// Address: 0x0016001A
unsigned char bScriptRunState16001A;

// Address: 0x0016001B
unsigned char bScriptRunState16001B;

// Address: 0x0016001C
unsigned char bScriptRunState16001C;

// Address: 0x0016001D
ObjectRecord *pvScriptObject16001D;

// Address: 0x0016002D
char rgbScriptArgumentSizes16002D[SCRIPT_ARGUMENT_SIZE_COUNT] = {
    0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50
};

// Address: 0x0016006C
int iScriptRunShellOpen16006C;


// Address: 0x00175728
static char strAiArtName175728[AI_ART_NAME_BUFFER_SIZE];

// Address: 0x001757AA
static char rgbAiHeader1757AA[AI_HEADER_BUFFER_SIZE];

// Address: 0x0002691E
char *GetScriptName(void *pvScript)
{
    LOG_INCOMPLETE_FUNCTION()

    TaskScriptRecord1A2103 *pRecord = pvTaskScriptChain1A2103;

    while (pRecord != NULL)
    {
        if (pRecord->pvScript == pvScript)
        {
            return pRecord->strName;
        }

        pRecord = pRecord->pNext;
    }

    return NULL;
}

// Address: 0x00025557
// Address: 0x00025557
void CloseTaskSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    TaskScriptRecord1A2103 *pRecord = pvTaskScriptChain1A2103;
    TaskScriptRecord1A2103 *pNextRecord;

    Log("GENERAL.LOG", "CloseTaskSystem() Closing the task system");
    if (bRaiSystemOpen1A640A != FALSE)
    {
        FreeMemory(pvTaskScriptChain1A2103);
    }
    else
    {
        while (pRecord != NULL)
        {
            pNextRecord = pRecord->pNext;
            if (pRecord->strName != NULL)
            {
                FreeMemory(pRecord->strName);
            }
            if (pRecord->pvScript != NULL)
            {
                FreeMemory(pRecord->pvScript);
            }
            if (pRecord->pvOffset10 != NULL)
            {
                FreeMemory(pRecord->pvOffset10);
            }
            FreeMemory(pRecord);
            pRecord = pNextRecord;
        }
    }
    pvTaskScriptChain1A2103 = NULL;
    if (piTaskFunctionTable1A20FB != NULL)
    {
        FreeMemory(piTaskFunctionTable1A20FB);
    }
    piTaskFunctionTable1A20FB = NULL;
    iTaskFunctionCount1A20FF = 0;
    if (pvTaskScriptStack1A2107 != NULL && bRaiSystemOpen1A640A == FALSE)
    {
        FreeMemory(pvTaskScriptStack1A2107);
    }
    pvTaskScriptStack1A2107 = NULL;
    iTaskScriptStackCount1A210B = 0;
    FreeTaskRecordStack();
    Log("GENERAL.LOG", "CloseTaskSystem() Finished");
}

// Address: 0x00026C1E
// Address: 0x00026C1E
void FreeTaskRecordStack()
{
    LOG_INCOMPLETE_FUNCTION()

    void **ppRecord = pvTaskRecordStack1A210F;
    char *pbMark = rgbTaskRecordStackMark1A2113;
    int i;

    if (bRaiSystemOpen1A640A == FALSE && pvTaskRecordStack1A210F != NULL)
    {
        for (i = 0; i < iTaskRecordStackCount1A2117; i++)
        {
            char *pbCurrentMark = pbMark++;
            if (*pbCurrentMark == 1)
            {
                void **ppCurrentRecord = ppRecord++;
                FreeMemory(*ppCurrentRecord);
            }
            else
            {
                ppRecord++;
            }
        }
        FreeMemory(pvTaskRecordStack1A210F);
    }
    if (rgbTaskRecordStackMark1A2113 != NULL)
    {
        FreeMemory(rgbTaskRecordStackMark1A2113);
    }
    rgbTaskRecordStackMark1A2113 = NULL;
    pvTaskRecordStack1A210F = NULL;
    iTaskRecordStackCount1A2117 = 0;
    iTaskScriptStackOffset1A211B = 0;
}

// Address: 0x00026A22
// Address: 0x00026A22
void *PushTaskScriptStack(void *pvValue)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvNewStack;

    pvNewStack = AllocateMemory(sizeof(void *) * (iTaskScriptStackCount1A210B + 1));
    if (pvTaskScriptStack1A2107 != NULL)
    {
        memcpy(pvNewStack, pvTaskScriptStack1A2107, sizeof(void *) * iTaskScriptStackCount1A210B);
        FreeMemory(pvTaskScriptStack1A2107);
    }
    ((void **)pvNewStack)[iTaskScriptStackCount1A210B] = pvValue;
    pvTaskScriptStack1A2107 = pvNewStack;
    iTaskScriptStackCount1A210B++;

    return pvNewStack;
}

// Address: 0x00026B5E
// Address: 0x00026B5E
void **AllocTaskRecordStackSlot(int iMark)
{
    LOG_INCOMPLETE_FUNCTION()

    void **pvNewStack;
    char *pvNewMarks;
    void **ppSlot;

    pvNewStack = AllocateMemory(sizeof(void *) * (iTaskRecordStackCount1A2117 + 1));
    pvNewMarks = AllocateMemory(iTaskRecordStackCount1A2117 + 1);
    if (pvTaskRecordStack1A210F != NULL)
    {
        memcpy(pvNewStack, pvTaskRecordStack1A210F, sizeof(void *) * iTaskRecordStackCount1A2117);
        memcpy(pvNewMarks, rgbTaskRecordStackMark1A2113, iTaskRecordStackCount1A2117);
        FreeMemory(pvTaskRecordStack1A210F);
        FreeMemory(rgbTaskRecordStackMark1A2113);
    }
    pvTaskRecordStack1A210F = pvNewStack;
    rgbTaskRecordStackMark1A2113 = pvNewMarks;
    pvNewMarks[iTaskRecordStackCount1A2117] = (char)iMark;
    ppSlot = &pvNewStack[iTaskRecordStackCount1A2117];
    iTaskRecordStackCount1A2117++;
    iTaskScriptStackOffset1A211B += sizeof(void *);

    return ppSlot;
}

// Address: 0x00026A96
// Address: 0x00026A96
char *PushTaskRecordString(char *strRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    void **ppSlot;
    char *strRecordCopy;

    ppSlot = AllocTaskRecordStackSlot(TRUE);
    strRecordCopy = AllocateMemory(strlen(strRecord) + 1);
    strcpy(strRecordCopy, strRecord);
    *ppSlot = strRecordCopy;

    return strRecordCopy;
}

// Address: 0x00026AE1
// Address: 0x00026AE1
char *PushTaskRecordStringDeduped(char *strRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    void **ppRecord;
    char *strExisting;
    void **ppSlot;
    int i;

    ppRecord = pvTaskRecordStack1A210F;
    if (ppRecord != NULL)
    {
        for (i = 0; i < iTaskRecordStackCount1A2117; i++)
        {
            strExisting = *ppRecord++;
            if (strcmp(strExisting, strRecord) == 0)
            {
                ppSlot = AllocTaskRecordStackSlot(FALSE);
                *ppSlot = strExisting;
                return strExisting;
            }
        }
    }

    return PushTaskRecordString(strRecord);
}

// Address: 0x00026F13
// Address: 0x00026F13
char *GetTaskFunctionName(unsigned char *pbScriptPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    intptr_t ptrFunction;
    int iIndex;

    if (pbScriptPosition == NULL)
    {
        return NULL;
    }

    ptrFunction = piTaskFunctionTable1A20FB[*(int16_t *)pbScriptPosition];

    for (iIndex = 1; iIndex < iTaskFunctionCount1A20FF; iIndex++)
    {
        if (rgTaskFunctionName1A211F[iIndex].ptrFunction == ptrFunction)
        {
            return rgTaskFunctionName1A211F[iIndex].strName;
        }
    }

    return NULL;
}

// Address: 0x00025DC5
static void ReadAiFileString(FILE *file, char *strBuffer)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPosition = strBuffer;
    int iChar;

    while ((iChar = fgetc(file)) != 0)
    {
        *strPosition++ = (char)iChar;
    }
    *strPosition = 0;
}

#if defined(SCRIPT_DEBUG)
static int iDiagnosticScriptBlockBoundReportCount = 0;
#endif

// Address: 0x00025675
// Address: 0x00025675
ObjectRecord *OpenAi(char *strFileName, ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    TaskScriptRecord1A2103 *pvScriptRecord;
    ObjectLocationRecord *pvLocation;
    SphereScaleRecord *pvScale;
    FmanBuildRecord *pvFrame;
    int iChunkSize;
    int iDataSize;
    int iCount;
    int iValue;
    int iScale;
    int iFrameIndex;

    if (bRaiSystemOpen1A640A != FALSE)
    {
        return OpenRAIObject(strFileName, pvObject, -1, FALSE);
    }

    Log("GENERAL.LOG", "OpenAi( %s, %p ) Loading AI file", strFileName, pvObject);

    pvScriptRecord = FindScriptRecordByName(strFileName);

    Log("GENERAL.LOG", "OpenAi( %s, %p ) Entry heap check", strFileName, pvObject);
    if (iDebugEnableLogs != 0 && CheckMenuSystem() == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(115);
    }

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(58);
    }

    if (pvObject == NULL)
    {
        pvObject = OpenActiveObject();
        if (pvObject == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "task.c");
            SysExit(65);
        }
    }

    if (FindChunkSize("AIHD", file) == 0)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(59);
    }

    memset(rgbAiHeader1757AA, 0, AI_HEADER_BUFFER_SIZE);
    ReadBlock(rgbAiHeader1757AA, AI_HEADER_RECORD_SIZE, file);
    if (rgbAiHeader1757AA[0] != 0)
    {
        AddLibraryRecord(pvObject, rgbAiHeader1757AA);
    }

    iCount = ReadFileShort(file);
    if (iCount == 1)
    {
        b3DManagerNewObjectLock1A3FBB = (fgetc(file) == AI_ART_LOCK_MARK);
        ReadAiFileString(file, strAiArtName175728);
        if (CountModelFrames(MakeArtPath(strAiArtName175728)) == 1)
        {
            pvObject->b3DArtObject = TRUE;
            pvObject->pv3DArtFrame = GetResourceSubBlockByName(MakeArtPath(strAiArtName175728));
            pvObject->pvAnimation = NULL;
        }
        else
        {
            pvObject->pvAnimation = LoadAnimation(MakeArtPath(strAiArtName175728), pvObject->pvAnimation);
        }
    }
    else
    {
        while (--iCount != -1)
        {
            b3DManagerNewObjectLock1A3FBB = (fgetc(file) == AI_ART_LOCK_MARK);
            ReadAiFileString(file, strAiArtName175728);
            pvObject->pvAnimation = LoadAnimation(MakeArtPath(strAiArtName175728), pvObject->pvAnimation);
        }
    }

    Log("GENERAL.LOG", "OpenAi( %s, %p ) Opening attributes", strFileName, pvObject);

    rewind(file);
    iChunkSize = FindChunkSize("AIAT", file);
    if (iChunkSize == 0)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(59);
    }
    pvObject->pvFamily = AllocateMemory(iChunkSize);
    ReadBlock((char *)pvObject->pvFamily, iChunkSize, file);
    if ((int8_t)pvObject->pvFamily->Flags.bJumpTime <= 0)
    {
        pvObject->pvFamily->Flags.bJumpTime = (unsigned char)recSystemJump1A4CF2.iJumpTime;
    }
    if (pvObject->pvFamily->Flags.bJumpHeight == 0)
    {
        pvObject->pvFamily->Flags.bJumpHeight = (unsigned char)((recSystemJump1A4CF2.iJumpHeight >> 8) & 0xFF);
    }
    recMapSystemState1A37AE.iTotalObjectBytes += iChunkSize;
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
    AddGroupAnchor(pvObject);
    AddUserGroupAnchor(pvObject);

    rewind(file);
    iFrameIndex = 0;
    if (FindChunkSize("AIEX", file) != 0)
    {
        pvObject->wVertexIndex = ReadFileShort(file);
        pvObject->wVertexIndex2 = ReadFileShort(file);
        pvObject->wVertexIndex3 = ReadFileShort(file);
        pvObject->wVertexIndex4 = ReadFileShort(file);
        iFrameIndex = ReadFileShort(file);
    }

    rewind(file);
    if (FindChunkSize("AILC", file) == 0)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(59);
    }
    iCount = ReadFileShort(file);
    AddObjectLocation(pvObject);
    while (--iCount != -1)
    {
        pvLocation = AddObjectLocation(pvObject);
        pvLocation->recPosition.iX += ReadFileInt(file);
        pvLocation->recPosition.iY += ReadFileInt(file);
        pvLocation->recPosition.iZ += ReadFileInt(file);
    }

    rewind(file);
    iChunkSize = FindChunkSize("AIHK", file);
    if (iChunkSize != 0)
    {
        if (pvScriptRecord != NULL)
        {
            pvObject->pvAiHookBlock = pvScriptRecord->pvOffset10;
        }
        else
        {
            pvObject->pvAiHookBlock = AllocateMemory(iChunkSize);
            ReadBlock((char *)pvObject->pvAiHookBlock, iChunkSize, file);
            recMapSystemState1A37AE.iTotalObjectBytes += iChunkSize;
        }
    }

    rewind(file);
    iChunkSize = FindChunkSize("AISC", file);
    iDataSize = iChunkSize - sizeof(int);
    if (iChunkSize == 0)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(59);
    }
    iValue = ReadFileInt(file);
    if (pvScriptRecord != NULL)
    {
        pvObject->pvScript = pvScriptRecord->pvScript;
    }
    else
    {
        pvObject->pvScript = AllocateMemory(iDataSize);
        ReadBlock((char *)pvObject->pvScript, iDataSize, file);
        recMapSystemState1A37AE.iTotalObjectBytes += iDataSize;
    }
    pvObject->pbScriptDataEnd = (unsigned char *)pvObject->pvScript;
    if (iValue != 0)
    {
        pvObject->pbScriptDataEnd = (unsigned char *)pvObject->pbScriptDataEnd + iValue;
        pvObject->pbScriptDataStart = (unsigned char *)pvObject->pvScript;
    }
    else
    {
        pvObject->pbScriptDataStart = NULL;
    }

#if defined(SCRIPT_DEBUG)
    if (pvScriptRecord == NULL
        && iDataSize > 0
        && pvObject->pvScript != NULL
        && iDiagnosticScriptBlockBoundReportCount < 8
        && (iValue < 0 || iValue > iDataSize))
    {
        ++iDiagnosticScriptBlockBoundReportCount;
        Log("GENERAL.LOG",
            "SCRPOS site=map_load obj=%p script=%p value=%d size=%d start=%p end=%p",
            (void *)pvObject, (void *)pvObject->pvScript, iValue, iDataSize,
            (void *)pvObject->pbScriptDataStart, (void *)pvObject->pbScriptDataEnd);
    }
#endif

    rewind(file);
    iChunkSize = FindChunkSize("AIVA", file);
    if (iChunkSize != 0)
    {
        iCount = iChunkSize / (int)sizeof(int);
        pvObject->iScriptStackOffset = (int)(sizeof(void *) * iTaskScriptStackCount1A210B);
        recMapSystemState1A37AE.iTotalObjectBytes += (int)(sizeof(void *) * iCount);
        while (--iCount != -1)
        {
            PushTaskScriptStack((void *)(intptr_t)ReadFileInt(file));
        }
    }
    else
    {
        pvObject->iScriptStackOffset = -1;
    }

    rewind(file);
    if (FindChunkSize("AIST", file) != 0)
    {
        iCount = ReadFileInt(file);
        if (iCount != 0)
        {
            pvObject->iRecordStackOffset = (int)(sizeof(void *) * iTaskRecordStackCount1A2117);
            for (iValue = 0; iValue < iCount; iValue++)
            {
                ReadAiFileString(file, strFormattedBuffer[0]);
                PushTaskRecordStringDeduped(strFormattedBuffer[0]);
            }
        }
        else
        {
            pvObject->iRecordStackOffset = -1;
        }
    }
    else
    {
        pvObject->iRecordStackOffset = -1;
    }

    rewind(file);
    if (FindChunkSize("AISR", file) != 0)
    {
        iCount = ReadFileInt(file);
        if (iCount != 0)
        {
            if (pvObject->iRecordStackOffset == -1)
            {
                pvObject->iRecordStackOffset = (int)(sizeof(void *) * iTaskRecordStackCount1A2117);
            }
            for (iValue = 0; iValue < iCount; iValue++)
            {
                ReadAiFileString(file, strFormattedBuffer[0]);
                PushTaskRecordString(strFormattedBuffer[0]);
            }
        }
    }

    rewind(file);
    if (pvObject->pvAnimation != NULL && FindChunkSize("AISP", file) != 0)
    {
        pvObject->iSphereScaleHeader = (int16_t)ReadFileInt(file);
        iCount = pvObject->iSphereScaleHeader;
        pvObject->pvSphereScaleBlock = AllocateMemory(SPHERE_SCALE_RECORD_SIZE * iCount);
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphereScaleBlock);
        ReadBlock((char *)pvObject->pvSphereScaleBlock, SPHERE_SCALE_RECORD_SIZE * iCount, file);

        pvScale = (SphereScaleRecord *)pvObject->pvSphereScaleBlock;
        for (iValue = 0; iValue < iCount; iValue++)
        {
            if ((pvScale->bFlags & AI_SPHERE_SCALE_FRAME_FLAG) != 0)
            {
                iFrameIndex = pvScale->iFrameIndex;
                if ((unsigned int)pvObject->pvAnimation[0] <= (unsigned int)iFrameIndex)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "task.c");
                    SysExit(60);
                }

                ((unsigned char *)pvScale)[1] = (unsigned char)(pvObject->pvAnimation[iFrameIndex + 1] >> 8);
                ((unsigned char *)pvScale)[2] = (unsigned char)pvObject->pvAnimation[iFrameIndex + 1];
            }
            else
            {
                ((unsigned char *)pvScale)[2] = 0;
                ((unsigned char *)pvScale)[1] = ((unsigned char *)pvScale)[2];
            }

            iScale = (iSystemSphereObjectScale * abs(pvScale->recSphere.wZ)) >> 8;
            if (iScale < 1)
            {
                iScale = 1;
            }
            pvScale->wSphereRadius = (int16_t)iScale;
            pvScale = (SphereScaleRecord *)((char *)pvScale + SPHERE_SCALE_RECORD_SIZE);
        }
    }
    else
    {
        pvObject->iSphereScaleHeader = 0;
        pvObject->pvSphereScaleBlock = NULL;
    }

    if (pvObject->pvAnimation != NULL)
    {
        pvFrame = (FmanBuildRecord *)Man3dBuildFrame(
            pvObject->pvAnimation[iFrameIndex + 1] >> 8,
            pvObject->pvAnimation[iFrameIndex + 1] & 0xFF);
        memcpy(&pvObject->recSize, ScanObjectSize(pvFrame), sizeof(ObjectSizeRecord));
        pvObject->pvSphere = BuildSphereObject(&pvObject->recSize, AI_SPHERE_OBJECT_SCALE);
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
        if (pvObject == pvPlayerObject)
        {
            pvDefaultSphereObject1A3732 = BuildSphereObject(&pvObject->recSize, AI_SPHERE_OBJECT_SCALE);
        }
    }
    else
    {
        if (pvObject->b3DArtObject == TRUE)
        {
            memcpy(&pvObject->recSize, ScanObjectSize((FmanBuildRecord *)pvObject->pv3DArtFrame), sizeof(ObjectSizeRecord));
            pvObject->pvSphere = BuildSphereObject(&pvObject->recSize, AI_SPHERE_OBJECT_SCALE);
        }
        else
        {
            pvObject->recSize.recMin.iX = AI_DEFAULT_SIZE_MIN_MAX;
            pvObject->recSize.recMax.iX = pvObject->recSize.recMin.iX;
            pvObject->recSize.recMin.iY = AI_DEFAULT_SIZE_MIN_MAX;
            pvObject->recSize.recMax.iY = pvObject->recSize.recMin.iY;
            pvObject->recSize.recMin.iZ = AI_DEFAULT_SIZE_MIN_MAX;
            pvObject->recSize.recMax.iZ = pvObject->recSize.recMin.iZ;
            pvObject->recSize.recRadius.iX = AI_DEFAULT_SIZE_RADIUS;
            pvObject->recSize.recRadius.iY = AI_DEFAULT_SIZE_RADIUS;
            pvObject->recSize.recRadius.iZ = AI_DEFAULT_SIZE_RADIUS;
            pvObject->recSize.recCenter.iX = 0;
            pvObject->recSize.recCenter.iY = 0;
            pvObject->recSize.recCenter.iZ = 0;
            pvObject->pvSphere = BuildObjectCopyBlock(1);
            pvObject->pvSphere->rgSphere[0].fSize = (float)AI_DEFAULT_SIZE_MIN_MAX;
            pvObject->pvSphere->rgSphere[0].recCentre.fltX = 0.0f;
            pvObject->pvSphere->rgSphere[0].recCentre.fltY = 0.0f;
            pvObject->pvSphere->rgSphere[0].recCentre.fltZ = 0.0f;
        }
        recMapSystemState1A37AE.iTotalObjectBytes += (int)GetMemoryBlockSize(pvObject->pvSphere);
    }

    CloseFile(file);

    if (iDebugEnableLogs != 0 && CheckMenuSystem() == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(115);
    }

    Log("GENERAL.LOG", "OpenAi( %s, %p ) Finished", strFileName, pvObject);

    pvObject->iNodeIndex = FindNodeForPosition(pvObject->recPosition.iX >> 8, pvObject->recPosition.iY >> 8, pvObject->recPosition.iZ >> 8);
    pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;

    if (pvScriptRecord == NULL)
    {
        AddScriptRecord(strFileName, pvObject->pvScript, pvObject->pvAiHookBlock);
    }

    return pvObject;
}

// Address: 0x000252C9
// Address: 0x000252C9
void OpenTaskSystem(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPosition;
    char *strKey;
    intptr_t *piFunction;
    int iFunctionCount;
    int iNameIndex;

    Log("GENERAL.LOG", "OpenTaskSystem(%s) Open the task system equates", strFileName);

    CloseTaskSystem();

    if (ParseOpenFile(strFileName) == NULL)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(69);
    }

    strPosition = ParseFindSection("functions");
    if (strPosition == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "task.c");
        SysExit(70);
    }

    iFunctionCount = 0;
    while (*strPosition != '[' && *strPosition != 0)
    {
        strPosition = ParseNextLine(strPosition);
        iFunctionCount++;
    }

    piTaskFunctionTable1A20FB = AllocateMemory(sizeof(intptr_t) * (iFunctionCount + 1));
    memset(piTaskFunctionTable1A20FB, 0, sizeof(intptr_t) * (iFunctionCount + 1));
    iTaskFunctionCount1A20FF = iFunctionCount + 1;

    Log("GENERAL.LOG", "OpenTaskSystem(%s) Building the task function table", strFileName);

    strPosition = ParseFindSection("functions");
    piFunction = piTaskFunctionTable1A20FB + 1;
    for (int ptrFunction = 1; ptrFunction <= iFunctionCount; ptrFunction++)
    {
        strKey = ParseReadKey(strPosition);
        if (strcmp(strKey, TASK_SYSTEM_TASK_KEYWORD) == 0
            || strcmp(strKey, TASK_SYSTEM_FUNCTION_KEYWORD) == 0
            || strcmp(strKey, TASK_SYSTEM_MULTITASK_KEYWORD) == 0)
        {
            strPosition = ParseReadValue(strPosition);
            strKey = ParseReadKey(strPosition);
        }

        for (iNameIndex = 0; ; iNameIndex++)
        {
            if (rgTaskFunctionName1A211F[iNameIndex].strName == NULL)
            {
                strcpy(strAccessString1, strKey);
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "task.c");
                SysExit(71);
            }
            if (strcmp(strKey, rgTaskFunctionName1A211F[iNameIndex].strName) == 0)
            {
                break;
            }
        }

        *piFunction = rgTaskFunctionName1A211F[iNameIndex].ptrFunction;
        piFunction++;
        strPosition = ParseNextLine(strPosition);
    }

    ParseCloseFile();

    dwTaskScriptSerial1AF280 = 0;

    Log("GENERAL.LOG", "OpenTaskSystem(%s) Finished", strFileName);
}

// Address: 0x000267DA
// Address: 0x000267DA
TaskScriptRecord1A2103 *AddScriptRecord(char *strName, void *pvScript, void *pvThirdValue)
{
    LOG_INCOMPLETE_FUNCTION()

    TaskScriptRecord1A2103 *pvRecord;

    pvRecord = AllocateMemory(sizeof(TaskScriptRecord1A2103));

    pvRecord->strName = AllocateMemory(strlen(strName) + 1);
    strcpy(pvRecord->strName, strName);
    strlwr(pvRecord->strName);

    pvRecord->pvScript = pvScript;
    pvRecord->pvOffset10 = pvThirdValue;
    pvRecord->iUseCount = 0;

    pvRecord->pNext = pvTaskScriptChain1A2103;
    pvRecord->iSerial = dwTaskScriptSerial1AF280;
    dwTaskScriptSerial1AF280++;

    pvTaskScriptChain1A2103 = pvRecord;

    return pvRecord;
}

// Address: 0x00026872
// Address: 0x00026872
TaskScriptRecord1A2103 *FindScriptRecordByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    TaskScriptRecord1A2103 *pvRecord;

    for (pvRecord = pvTaskScriptChain1A2103; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (stricmp(pvRecord->strName, strName) == 0)
        {
            pvRecord->iUseCount++;
            return pvRecord;
        }
    }

    return NULL;
}

extern intptr_t rtx(ObjectRecord *pvObject, int iLabel);  // Address: 0x0004901B
extern intptr_t rtxp(ObjectRecord *pvObject, int iLabel);  // Address: 0x0004910B
extern intptr_t rtxanim(ObjectRecord *pvObject, int iLabel, int iThirdAnimationGroup, int iFirstAnimationGroup, int iSecondAnimationGroup);  // Address: 0x000491C4
extern intptr_t rtxpanim(ObjectRecord *pvUnusedObject, int iLabel, int iThirdAnimationGroup, int iFirstAnimationGroup, int iSecondAnimationGroup);  // Address: 0x000493C2
// Address: 0x000C6986
// Address: 0x000C6B8B
// Address: 0x000C6BEA
// Address: 0x000C6CA8
// Address: 0x00046867
// Address: 0x000468F1
// Address: 0x00046A6E
// Address: 0x0004B265
// Address: 0x0004B306
// Address: 0x0004B3EA
// Address: 0x0004B422
// Address: 0x00046C18
// Address: 0x00045B7B
// Address: 0x00046F0A
// Address: 0x000498EA
extern intptr_t endmysounds(ObjectRecord *pvObject);  // Address: 0x0004984E
// Address: 0x0004979D
// Address: 0x00047021
// Address: 0x000471DD
// Address: 0x0004720A
// Address: 0x00047233
// Address: 0x000473B2
// Address: 0x0004750D
// Address: 0x0006C373
// Address: 0x0006C3C8
// Address: 0x0006C421
// Address: 0x0004A738
// Address: 0x00045158
// Address: 0x0004AAE9
// Address: 0x0004AD4A
// Address: 0x00047672
// Address: 0x00047637
// Address: 0x000476DA
// Address: 0x00047809
// Address: 0x0004783B
// Address: 0x00047260
// Address: 0x00045B15
// Address: 0x000507AF
// Address: 0x00047975
// Address: 0x000479A6
// Address: 0x000479D7
// Address: 0x00047A02
// Address: 0x000817E8
// Address: 0x0006B969
// Address: 0x00081A6C
// Address: 0x00081AAC
// Address: 0x00047927
// Address: 0x0004500D
// Address: 0x00080215
extern intptr_t turntopos(ObjectRecord *pvObject, int iX, int iZ);  // Address: 0x0007F976
extern intptr_t atpos(ObjectRecord *pvObject, int iX, int iY, int iZ);  // Address: 0x0007FD00
extern intptr_t turntoangle(ObjectRecord *pvObject, int iBaseAngle);  // Address: 0x0007F9E7
// Address: 0x00080A58
// Address: 0x000465F7
// Address: 0x000480C6
// Address: 0x00048098
// Address: 0x000480EB
// Address: 0x0004823A
// Address: 0x00048397
// Address: 0x00048500
// Address: 0x00048689
// Address: 0x00048725
// Address: 0x000486CB
// Address: 0x00030466
// Address: 0x000304AC
// Address: 0x000304E7
// Address: 0x000495BC
// Address: 0x0004964E
// Address: 0x00031318
// Address: 0x000313EF
extern intptr_t PlayerCollide(ObjectRecord *pvObject);  // Address: 0x0006429E
extern intptr_t PlayerCollideStatic(ObjectRecord *pvObject);  // Address: 0x00064230
extern intptr_t zapobject(struct ObjectRecord *pvObject, int iHealthAmount);  // Address: 0x000423FE
extern intptr_t movenodemarker(ObjectRecord *pvObject, int iMarker, int iMode);  // Address: 0x00070D54
extern intptr_t movenodelocation(ObjectRecord *pvObject, int iFlags, int iMode);  // Address: 0x00070DC8
extern intptr_t movenodeposition(ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ, int iMode);  // Address: 0x00070E2D
extern intptr_t atnodemarker(ObjectRecord *pvObject, int iMarker, int iDistance);  // Address: 0x00071CE5
extern intptr_t atnodelocation(ObjectRecord *pvObject, int iFlags, int iDistance);  // Address: 0x00071D72
extern intptr_t atnodeposition(ObjectRecord *pvObject, int iX, int iY, int iZ, int iDistance);  // Address: 0x00071E1B
extern int StartCharacterFallMeasure(ObjectRecord *pvObject);  // Address: 0x00069FB7
extern int MoveToNodeInSight(ObjectRecord *pvObject, int iNodeIndex, int iFlag);  // Address: 0x0006D2D8
extern int MoveObjectInSightToPosition(ObjectRecord *pvObject, int iX, int iZ, int iMode);  // Address: 0x0006D3EC
extern int MoveToNodeBackwardInSight(ObjectRecord *pvObject, int iNodeIndex, int iMode);  // Address: 0x0006D362
extern int MoveObjectBackwardInSightToPosition(ObjectRecord *pvObject, int iX, int iZ, int iMode);  // Address: 0x0006D5F2
extern int StepCharacterForwardWithMoveCommandTowardsPosition(ObjectRecord *pvObject, int iX, int iZ);  // Address: 0x0006D669
extern int StepCharacterBackwardWithMoveCommandTowardsPosition(ObjectRecord *pvObject, int iX, int iZ);  // Address: 0x0006D7BD
extern intptr_t movemarker(ObjectRecord *pvObject, int iMarker, int iMode);  // Address: 0x00072579
extern intptr_t movelocation(ObjectRecord *pvObject, int iFlags, int iMode);  // Address: 0x000725ED
extern intptr_t moveposition(ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ, int iMode);  // Address: 0x0007218F

// Address: 0x001A211F
TaskFunctionEntry rgTaskFunctionName1A211F[380] =
{
    { "srotatebyaxis", (intptr_t)srotatebyaxis },
    { "srotate", (intptr_t)srotate },
    { "srotatetoaxis", (intptr_t)srotatetoaxis },
    { "smove", (intptr_t)smove },
    { "smovealongaxis", (intptr_t)smovealongaxis },
    { "smovebyaxis", (intptr_t)smovebyaxis },
    { "disarm", (intptr_t)disarm },
    { "swordai", (intptr_t)swordai },
    { "projectileai", (intptr_t)projectileai },
    { "chargeweapon", (intptr_t)chargeweapon },
    { "cameratestobstruction", (intptr_t)cameratestobstruction },
    { "cameracontroller", (intptr_t)cameracontroller },
    { "headerhook", (intptr_t)headerhook },
    { "showobjworld", (intptr_t)showobjworld },
    { "showobjworldpan", (intptr_t)showobjworldpan },
    { "showobj", (intptr_t)showobj },
    { "showobjloc", (intptr_t)showobjloc },
    { "showobjrot", (intptr_t)showobjrot },
    { "showobjpan", (intptr_t)showobjpan },
    { "showobjpanloc", (intptr_t)showobjpanloc },
    { "lookobj", (intptr_t)lookobj },
    { "showplayer", (intptr_t)showplayer },
    { "showplayerpan", (intptr_t)showplayerpan },
    { "lookcyrus", (intptr_t)lookcyrus },
    { "showcyrus", (intptr_t)showcyrus },
    { "showcyrusloc", (intptr_t)showcyrusloc },
    { "showcyruspan", (intptr_t)showcyruspan },
    { "showcyruspanloc", (intptr_t)showcyruspanloc },
    { "updateplayerviewattrib", (intptr_t)UpdatePlayerViewAttrib },
    { "camerareportpos", (intptr_t)camerareportpos },
    { "menunew", (intptr_t)menunew },
    { "menuadditem", (intptr_t)AddMenuItem },
    { "menuproc", (intptr_t)menuproc },
    { "menuselection", (intptr_t)menuselection },
    { "menubegin", (intptr_t)menubegin },
    { "menuend", (intptr_t)menuend },
    { "rtx", (intptr_t)rtx },
    { "rtxanim", (intptr_t)rtxanim },
    { "rtxpanim", (intptr_t)rtxpanim },
    { "rtxp", (intptr_t)rtxp },
    { "dialogbegin", (intptr_t)dialogbegin },
    { "dialogend", (intptr_t)dialogend },
    { "lockoutplayer", (intptr_t)LockoutPlayer },
    { "playerdistance", (intptr_t)playerdistance },
    { "acurateplayerdistance", (intptr_t)acurateplayerdistance },
    { "playermain", (intptr_t)playermain },
    { "waitontasks", (intptr_t)waitontasks },
    { "waitnonmulti", (intptr_t)waitnonmulti },
    { "countnonmulti", (intptr_t)countnonmulti },
    { "waitondialog", (intptr_t)waitondialog },
    { "spacepressed", (intptr_t)spacepressed },
    { "printparms", (intptr_t)printparms },
    { "logparms", (intptr_t)logparms },
    { "printstringparm", (intptr_t)printstringparm },
    { "printsingleparm", (intptr_t)printsingleparm },
    { "testtask", (intptr_t)testtask },
    { "playanimation", (intptr_t)PlayAnimation },
    { "rotatebyaxis", (intptr_t)rotatebyaxis },
    { "rotate", (intptr_t)rotate },
    { "rotatetoaxis", (intptr_t)rotatetoaxis },
    { "wait", (intptr_t)wait },
    { "distancefromstart", (intptr_t)distancefromstart },
    { "movebyaxis", (intptr_t)movebyaxis },
    { "move", (intptr_t)move },
    { "movealongaxis", (intptr_t)movealongaxis },
    { "moveobjectaxis", (intptr_t)moveobjectaxis },
    { "light", (intptr_t)Light },
    { "lightradius", (intptr_t)LightRadius },
    { "lightintensity", (intptr_t)LightIntensity },
    { "lightoff", (intptr_t)LightOff },
    { "lightoffset", (intptr_t)LightOffset },
    { "lightflicker", (intptr_t)LightFlicker },
    { "flickerlight", (intptr_t)FlickerLight },
    { "lightflickeroff", (intptr_t)LightFlickerOff },
    { "lightsize", (intptr_t)LightSize },
    { "lightsizeoff", (intptr_t)LightSizeOff },
    { "fxphase", (intptr_t)fxphase },
    { "fxflickeronoff", (intptr_t)fxflickeronoff },
    { "fxflickerdim", (intptr_t)fxflickerdim },
    { "fxlightsize", (intptr_t)fxlightsize },
    { "flat", (intptr_t)flat },
    { "flatsettexture", (intptr_t)FlatSetTexture },
    { "flatoff", (intptr_t)FlatOff },
    { "flatoffset", (intptr_t)FlatOffset },
    { "flatanimate", (intptr_t)FlatAnimate },
    { "flatstop", (intptr_t)FlatStop },
    { "flatlikestatic", (intptr_t)FlatLikeStatic },
    { "getattribute", (intptr_t)GetAttribute },
    { "setattribute", (intptr_t)SetAttribute },
    { "killme", (intptr_t)killme },
    { "resurrect", (intptr_t)resurrect },
    { "movetolocation", (intptr_t)movetolocation },
    { "wandertolocation", (intptr_t)wandertolocation },
    { "inrectangle", (intptr_t)inrectangle },
    { "incircle", (intptr_t)incircle },
    { "lighttorch", (intptr_t)LightTorch },
    { "unlighttorch", (intptr_t)UnlightTorch },
    { "loadstatic", (intptr_t)loadstatic },
    { "unloadstatic", (intptr_t)unloadstatic },
    { "movetomarker", (intptr_t)movetomarker },
    { "setobjectlocation", (intptr_t)setobjectlocation },
    { "sound", (intptr_t)sound },
    { "flatsound", (intptr_t)flatsound },
    { "ambientsound", (intptr_t)ambientsound },
    { "endsound", (intptr_t)endsound },
    { "endmysounds", (intptr_t)endmysounds },
    { "endmysound", (intptr_t)endmysound },
    { "stopallsounds", (intptr_t)StopAllSoundHandles },
    { "ambientrtx", (intptr_t)ambientrtx },
    { "setglobalflag", (intptr_t)setglobalflag },
    { "testglobalflag", (intptr_t)testglobalflag },
    { "resetglobalflag", (intptr_t)resetglobalflag },
    { "faceplayer", (intptr_t)faceplayer },
    { "faceplayerinertia", (intptr_t)faceplayerinertia },
    { "faceangle", (intptr_t)faceangle },
    { "facepos", (intptr_t)facepos },
    { "faceobject", (intptr_t)faceobject },
    { "offsetlocation", (intptr_t)offsetlocation },
    { "distancetolocation", (intptr_t)distancetolocation },
    { "showbitmap", (intptr_t)showbitmap },
    { "unshowbitmap", (intptr_t)unshowbitmap },
    { "jump", (intptr_t)jump },
    { "walkforward", (intptr_t)WalkForward },
    { "walkbackward", (intptr_t)WalkBackward },
    { "moveforward", (intptr_t)MoveForward },
    { "movebackward", (intptr_t)MoveBackward },
    { "moveleft", (intptr_t)MoveLeft },
    { "moveright", (intptr_t)MoveRight },
    { "showme", (intptr_t)showme },
    { "hideme", (intptr_t)hideme },
    { "rnd", (intptr_t)rnd },
    { "quickrnd", (intptr_t)quickrnd },
    { "myid", (intptr_t)myid },
    { "facelocation", (intptr_t)facelocation },
    { "distancefromlocation", (intptr_t)distancefromlocation },
    { "loadworld", (intptr_t)loadworld },
    { "setaitype", (intptr_t)setaitype },
    { "setaimode", (intptr_t)setaimode },
    { "myaitype", (intptr_t)myaitype },
    { "myaimode", (intptr_t)myaimode },
    { "wander", (intptr_t)wander },
    { "gotolocation", (intptr_t)gotolocation },
    { "guard", (intptr_t)guard },
    { "animal", (intptr_t)animal },
    { "playerhanging", (intptr_t)playerhanging },
    { "truefunction", (intptr_t)truefunction },
    { "playerinsight", (intptr_t)playerinsight },
    { "turntopos", (intptr_t)turntopos },
    { "atpos", (intptr_t)atpos },
    { "turntoangle", (intptr_t)turntoangle },
    { "movepos", (intptr_t)movepos },
    { "setstartposition", (intptr_t)setstartposition },
    { "getframepassed", (intptr_t)getframepassed },
    { "speedscale", (intptr_t)speedscale },
    { "inkey", (intptr_t)inkey },
    { "presskey", (intptr_t)presskey },
    { "activate", (intptr_t)activate },
    { "torchactivate", (intptr_t)torchactivate },
    { "deactivate", (intptr_t)deactivate },
    { "pipeanimation", (intptr_t)pipeanimation },
    { "waitpanic", (intptr_t)waitpanic },
    { "releaseanimation", (intptr_t)releaseanimation },
    { "holdanimation", (intptr_t)holdanimation },
    { "pauseanimation", (intptr_t)pauseanimation },
    { "setaction", (intptr_t)setaction },
    { "resetaction", (intptr_t)resetaction },
    { "resetallaction", (intptr_t)ResetAllAction },
    { "pushanimation", (intptr_t)pushanimation },
    { "pushcontrolanimation", (intptr_t)pushcontrolanimation },
    { "waitanimframe", (intptr_t)waitanimframe },
    { "waitplayeranimframe", (intptr_t)waitplayeranimframe },
    { "killmytasks", (intptr_t)ClearCameraRecordFields },
    { "objectlineup", (intptr_t)objectlineup },
    { "objectparallellineup", (intptr_t)objectparallellineup },
    { "objectpickuplineup", (intptr_t)objectpickuplineup },
    { "lineup", (intptr_t)lineup },
    { "waitlineup", (intptr_t)waitlineup },
    { "moveaboveme", (intptr_t)moveaboveme },
    { "viewgxa", (intptr_t)viewgxa },
    { "animategxa", (intptr_t)animategxa },
    { "offset", (intptr_t)offset },
    { "unoffset", (intptr_t)unoffset },
    { "bounceobject", (intptr_t)bounceobject },
    { "scriptparticles", (intptr_t)scriptparticles },
    { "enableobject", (intptr_t)ClearObjectFlag8 },
    { "disableobject", (intptr_t)SetObjectFlag8 },
    { "enabletasks", (intptr_t)ClearObjectFlag4 },
    { "disabletasks", (intptr_t)SetObjectFlag4 },
    { "enablescript", (intptr_t)ClearObjectFlag1 },
    { "disablescript", (intptr_t)SetObjectFlag1 },
    { "enablehook", (intptr_t)ClearObjectFlag2 },
    { "disablehook", (intptr_t)SetObjectFlag2 },
    { "enablecombat", (intptr_t)ClearObjectFlag0x10 },
    { "disablecombat", (intptr_t)SetObjectFlag0x10 },
    { "begincombat", (intptr_t)begincombat },
    { "endcombat", (intptr_t)endcombat },
    { "isfighting", (intptr_t)isfighting },
    { "isdead", (intptr_t)IsDead },
    { "adjusthealth", (intptr_t)adjusthealth },
    { "sethealth", (intptr_t)SetHealth },
    { "health", (intptr_t)health },
    { "adjuststrength", (intptr_t)adjuststrength },
    { "setstrength", (intptr_t)setstrength },
    { "strength", (intptr_t)strength },
    { "adjustarmor", (intptr_t)adjustarmor },
    { "setarmor", (intptr_t)setarmor },
    { "armor", (intptr_t)armor },
    { "shoot", (intptr_t)shoot },
    { "shootplayer", (intptr_t)shootplayer },
    { "replenishhealth", (intptr_t)replenishhealth },
    { "setrotation", (intptr_t)setrotation },
    { "setposition", (intptr_t)setposition },
    { "resetrotation", (intptr_t)resetrotation },
    { "resetposition", (intptr_t)resetposition },
    { "reloadrotation", (intptr_t)reloadrotation },
    { "reloadposition", (intptr_t)reloadposition },
    { "setlocation", (intptr_t)setlocation },
    { "attachme", (intptr_t)attachme },
    { "detachme", (intptr_t)detachme },
    { "detachslaves", (intptr_t)detachslaves },
    { "killslaves", (intptr_t)killslaves },
    { "hideslaves", (intptr_t)hideslaves },
    { "showslaves", (intptr_t)showslaves },
    { "enableslaves", (intptr_t)enableslaves },
    { "disableslaves", (intptr_t)disableslaves },
    { "isslave", (intptr_t)IsSlave },
    { "ismaster", (intptr_t)IsMaster },
    { "fixslaveangle", (intptr_t)fixslaveangle },
    { "playermoved", (intptr_t)playermoved },
    { "playerturned", (intptr_t)playerturned },
    { "playerturneddirection", (intptr_t)playerturneddirection },
    { "playermovementspeed", (intptr_t)playermovementspeed },
    { "getmovementspeed", (intptr_t)GetMovementSpeed },
    { "playerhealth", (intptr_t)playerhealth },
    { "playerstatus", (intptr_t)playerstatus },
    { "getmyattr", (intptr_t)getmyattr },
    { "setmyattr", (intptr_t)setmyattr },
    { "playercollide", (intptr_t)PlayerCollide },
    { "playerstand", (intptr_t)playerstand },
    { "playerarmed", (intptr_t)playerarmed },
    { "playerfacing", (intptr_t)playerfacing },
    { "playerfacing", (intptr_t)playerfacing },
    { "playerarctan", (intptr_t)playerarctan },
    { "playerarc", (intptr_t)playerarc },
    { "playerlooking", (intptr_t)playerlooking },
    { "playertilt", (intptr_t)playertilt },
    { "playertiltrevx", (intptr_t)playertiltrevx },
    { "playersnap", (intptr_t)playersnap },
    { "playerlineup", (intptr_t)playerlineup },
    { "playerparallellineup", (intptr_t)playerparallellineup },
    { "playerpickuplineup", (intptr_t)playerpickuplineup },
    { "moveplayeraboveme", (intptr_t)moveplayeraboveme },
    { "pushplayer", (intptr_t)pushplayer },
    { "popplayer", (intptr_t)popplayer },
    { "playerfaceobj", (intptr_t)playerfaceobj },
    { "playeronscape", (intptr_t)playeronscape },
    { "playercollidestatic", (intptr_t)PlayerCollideStatic },
    { "playeroffset", (intptr_t)playeroffset },
    { "playeroffsettask", (intptr_t)playeroffsettask },
    { "collideplayerweapon", (intptr_t)collideplayerweapon },
    { "wongame", (intptr_t)wongame },
    { "mainloopexit", (intptr_t)mainloopexit },
    { "playerfacetalk", (intptr_t)playerfacetalk },
    { "playerforcetalk", (intptr_t)playerforcetalk },
    { "pointat", (intptr_t)pointat },
    { "zapplayer", (intptr_t)zapplayer },
    { "zapplayernokill", (intptr_t)zapplayernokill },
    { "zapobject", (intptr_t)zapobject },
    { "zapobjectnokill", (intptr_t)zapobjectnokill },
    { "sendmessage", (intptr_t)sendmessage },
    { "receivemessage", (intptr_t)receivemessage },
    { "ismessagewaiting", (intptr_t)ismessagewaiting },
    { "getmessagesender", (intptr_t)getmessagesender },
    { "getmessagesenderid", (intptr_t)getmessagesenderid },
    { "replysender", (intptr_t)replysender },
    { "deletemessage", (intptr_t)deletemessage },
    { "sendbroadcast", (intptr_t)sendbroadcast },
    { "receivebroadcast", (intptr_t)receivebroadcast },
    { "deletebroadcast", (intptr_t)deletebroadcast },
    { "isbroadcastwaiting", (intptr_t)isbroadcastwaiting },
    { "getbroadcastsender", (intptr_t)getbroadcastsender },
    { "getbroadcastsenderid", (intptr_t)getbroadcastsenderid },
    { "replybroadcastsender", (intptr_t)replybroadcastsender },
    { "resetgroupsync", (intptr_t)resetgroupsync },
    { "resetusersync", (intptr_t)resetusersync },
    { "syncwithgroup", (intptr_t)syncwithgroup },
    { "syncwithuser", (intptr_t)syncwithuser },
    { "changegroup", (intptr_t)changegroup },
    { "changeuser", (intptr_t)changeuser },
    { "pipemygroup", (intptr_t)pipemygroup },
    { "pipegroup", (intptr_t)pipegroup },
    { "pipeuser", (intptr_t)pipeuser },
    { "pipemasters", (intptr_t)pipemasters },
    { "pipeslaves", (intptr_t)pipeslaves },
    { "pipearoundme", (intptr_t)pipearoundme },
    { "pipearoundpos", (intptr_t)pipearoundpos },
    { "pipehidden", (intptr_t)pipehidden },
    { "movenodemarker", (intptr_t)movenodemarker },
    { "movenodelocation", (intptr_t)movenodelocation },
    { "movenodeposition", (intptr_t)movenodeposition },
    { "atnodemarker", (intptr_t)atnodemarker },
    { "atnodelocation", (intptr_t)atnodelocation },
    { "atnodeposition", (intptr_t)atnodeposition },
    { "disablenodemaps", (intptr_t)disablenodemaps },
    { "enablenodemaps", (intptr_t)enablenodemaps },
    { "movemarker", (intptr_t)movemarker },
    { "movelocation", (intptr_t)movelocation },
    { "moveposition", (intptr_t)moveposition },
    { "openshell", (intptr_t)OpenShell },
    { "countaishells", (intptr_t)countaishells },
    { "findaishell", (intptr_t)findaishell },
    { "drawsword", (intptr_t)DrawSword },
    { "sheathsword", (intptr_t)SheathSword },
    { "checkplayerweapon", (intptr_t)CheckPlayerWeapon },
    { "selectitem", (intptr_t)SelectItem },
    { "handitem", (intptr_t)handitem },
    { "haveitem", (intptr_t)HaveItem },
    { "removeitem", (intptr_t)RemoveItem },
    { "itemused", (intptr_t)itemused },
    { "pushitem", (intptr_t)pushitem },
    { "popitem", (intptr_t)popitem },
    { "additem", (intptr_t)AddItem },
    { "subitem", (intptr_t)subitem },
    { "dropitem", (intptr_t)DropItem },
    { "useitem", (intptr_t)UseItem },
    { "showitem", (intptr_t)showitem },
    { "showitemnortx", (intptr_t)showitemnortx },
    { "queuemovie", (intptr_t)queuemovie },
    { "displayhandmodel", (intptr_t)displayhandmodel },
    { "displayhanditem", (intptr_t)displayhanditem },
    { "displayhiltmodel", (intptr_t)displayhiltmodel },
    { "displayhiltitem", (intptr_t)displayhiltitem },
    { "activeitem", (intptr_t)ActiveItem },
    { "popallitems", (intptr_t)popallitems },
    { "pushallitems", (intptr_t)pushallitems },
    { "dropallitems", (intptr_t)dropallitems },
    { "addlog", (intptr_t)addlog },
    { "isonedge", (intptr_t)IsOnEdge },
    { "isholdingweapon", (intptr_t)IsHoldingWeapon },
    { "issheathingsword", (intptr_t)IsSheathingSword },
    { "isdrawingsword", (intptr_t)IsDrawingSword },
    { "isdrawingorsheathing", (intptr_t)IsDrawingOrSheathing },
    { "iscarryingweapon", (intptr_t)iscarryingweapon },
    { "iscombatcapable", (intptr_t)IsCombatCapable },
    { "isshellscript", (intptr_t)isshellscript },
    { "iswithinview", (intptr_t)iswithinview },
    { "iswithinmap", (intptr_t)iswithinmap },
    { "isinair", (intptr_t)IsInAir },
    { "islightingorunlighting", (intptr_t)IsLightingOrUnlighting },
    { "isunlightingtorch", (intptr_t)IsUnlightingTorch },
    { "islightingtorch", (intptr_t)IsLightingTorch },
    { "isinlava", (intptr_t)IsInLava },
    { "isindeepwater", (intptr_t)IsInDeepWater },
    { "isinwater", (intptr_t)IsInWater },
    { "isbouncing", (intptr_t)IsBouncing },
    { "addflateffect", (intptr_t)AddFlatEffect },
    { "addlighteffect", (intptr_t)AddLightEffect },
    { "golemsteam", (intptr_t)golemsteam },
    { "dragonbreath", (intptr_t)dragonbreathtask },
    { "dragonbreathtask", (intptr_t)dragonbreathtask },
    { "xresetcamera", (intptr_t)xresetcamera },
    { "setpotion", (intptr_t)setpotion },
    { "getpotion", (intptr_t)getpotion },
    { "spare0parm0", (intptr_t)spare0parm0 },
    { "spare1parm0", (intptr_t)spare1parm0 },
    { "spare0parm1", (intptr_t)spare0parm1 },
    { "spare1parm1", (intptr_t)spare1parm1 },
    { "spare0parm2", (intptr_t)spare0parm2 },
    { "spare1parm2", (intptr_t)spare1parm2 },
    { "spare0parm3", (intptr_t)spare0parm3 },
    { "spare1parm3", (intptr_t)spare1parm3 },
    { "spare0parm4", (intptr_t)spare0parm4 },
    { "spare1parm4", (intptr_t)spare1parm4 },
    { "spare0parm5", (intptr_t)spare0parm5 },
    { "spare1parm5", (intptr_t)spare1parm5 },
    { "spare0parm6", (intptr_t)spare0parm6 },
    { "spare1parm6", (intptr_t)spare1parm6 },
    { "spare0parm7", (intptr_t)spare0parm7 },
    { "spare1parm7", (intptr_t)spare1parm7 },
    { NULL, 0 },
};

// Address: 0x00083442
// Address: 0x00083442
intptr_t srotatebyaxis(ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDelta;

    if (iScriptRunFramesElapsed == 0)
    {
        if (iAxis == 1)
        {
            ptrScriptRunHandle16000C = pvObject->recAngle.iY;
        }
        else if (iAxis == 2)
        {
            ptrScriptRunHandle16000C = pvObject->recAngle.iZ;
        }
        else
        {
            ptrScriptRunHandle16000C = pvObject->recAngle.iX;
        }
    }

    if (iAngle >= 0)
    {
        iDelta = (iScriptRunFramesElapsed * ((iAngle << 8) / iFrames)) >> 8;
    }
    else
    {
        iDelta = -((iScriptRunFramesElapsed * ((abs(iAngle) << 8) / iFrames)) >> 8);
    }

    if (iAxis == 1)
    {
        pvObject->recAngle.iY = (int)((iDelta + ptrScriptRunHandle16000C) & 0x7FF);
    }
    else if (iAxis == 2)
    {
        pvObject->recAngle.iZ = (int)((iDelta + ptrScriptRunHandle16000C) & 0x7FF);
    }
    else
    {
        pvObject->recAngle.iX = (int)((iDelta + ptrScriptRunHandle16000C) & 0x7FF);
    }

    if (iFrames - 1 <= iScriptRunFramesElapsed)
    {
        if (iAxis == 1)
        {
            pvObject->recAngle.iY = (int)((iAngle + ptrScriptRunHandle16000C) & 0x7FF);
        }
        else if (iAxis == 2)
        {
            pvObject->recAngle.iZ = (int)((iAngle + ptrScriptRunHandle16000C) & 0x7FF);
        }
        else
        {
            pvObject->recAngle.iX = (int)((iAngle + ptrScriptRunHandle16000C) & 0x7FF);
        }
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x000835E9
// Address: 0x000835E9
intptr_t srotate(ObjectRecord *pvObject, int iAngleX, int iAngleY, int iAngleZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iAngleX != 0)
    {
        if (iAngleX >= 0)
        {
            pvObject->recAngle.iX += (iScriptRunFramesElapsed * ((iAngleX << 8) / iFrames)) >> 8;
        }
        else
        {
            pvObject->recAngle.iX += -((iScriptRunFramesElapsed * ((abs(iAngleX) << 8) / iFrames)) >> 8);
        }
    }
    if (iAngleY != 0)
    {
        if (iAngleY >= 0)
        {
            pvObject->recAngle.iY += (iScriptRunFramesElapsed * ((iAngleY << 8) / iFrames)) >> 8;
        }
        else
        {
            pvObject->recAngle.iY += -((iScriptRunFramesElapsed * ((abs(iAngleY) << 8) / iFrames)) >> 8);
        }
    }
    if (iAngleZ != 0)
    {
        if (iAngleZ >= 0)
        {
            pvObject->recAngle.iZ += (iScriptRunFramesElapsed * ((iAngleZ << 8) / iFrames)) >> 8;
        }
        else
        {
            pvObject->recAngle.iZ += -((iScriptRunFramesElapsed * ((abs(iAngleZ) << 8) / iFrames)) >> 8);
        }
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00083735
// Address: 0x00083735
intptr_t srotatetoaxis(ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDelta;

    if (iScriptRunFramesElapsed == 0)
    {
        if (iAxis == 1)
        {
            ptrScriptRunHandle16000C = pvObject->recAngle.iY;
        }
        else if (iAxis == 2)
        {
            ptrScriptRunHandle16000C = pvObject->recAngle.iZ;
        }
        else
        {
            ptrScriptRunHandle16000C = pvObject->recAngle.iX;
        }
    }

    iDelta = (int)(iAngle - ptrScriptRunHandle16000C);
    if (iDelta >= -1024)
    {
        if (iDelta > 1024)
        {
            iDelta = -(iDelta & 0x3FF);
        }
    }
    else
    {
        iDelta &= 0x7FF;
    }

    iDelta = (iScriptRunFramesElapsed * ((iDelta << 8) / (iFrames - 1))) >> 8;

    if (iAxis == 1)
    {
        pvObject->recAngle.iY = (int)((iDelta + ptrScriptRunHandle16000C) & 0x7FF);
    }
    else if (iAxis == 2)
    {
        pvObject->recAngle.iZ = (int)((iDelta + ptrScriptRunHandle16000C) & 0x7FF);
    }
    else
    {
        pvObject->recAngle.iX = (int)((iDelta + ptrScriptRunHandle16000C) & 0x7FF);
    }

    if (iFrames - 1 <= iScriptRunFramesElapsed)
    {
        if (iAxis == 1)
        {
            pvObject->recAngle.iY = iAngle & 0x7FF;
        }
        else if (iAxis == 2)
        {
            pvObject->recAngle.iZ = iAngle & 0x7FF;
        }
        else
        {
            pvObject->recAngle.iX = iAngle & 0x7FF;
        }
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00083A12
// Address: 0x00083A12
intptr_t smove(ObjectRecord *pvObject, int iDeltaX, int iDeltaY, int iDeltaZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iDeltaX != 0)
    {
        pvObject->recPosition.iX += ((iDeltaX << 8) / iFrames) >> 8;
    }
    if (iDeltaY != 0)
    {
        pvObject->recPosition.iY += ((iDeltaY << 8) / iFrames) >> 8;
    }
    if (iDeltaZ != 0)
    {
        pvObject->recPosition.iZ += ((iDeltaZ << 8) / iFrames) >> 8;
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00083AB6
// Address: 0x00083AB6
intptr_t smovealongaxis(ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recMove;
    int iStep;

    iStep = ((iDelta << 8) / ((iFrames << 8) / recFrameTimingState1EEBF4.iFrameStepPublished)) >> 8;

    if (iAxis != 0)
    {
        recMove.iX = 0;
        if (iAxis == 1)
        {
            recMove.iY = iStep;
            recMove.iZ = 0;
        }
        else
        {
            recMove.iY = 0;
            recMove.iZ = iStep;
        }
    }
    else
    {
        recMove.iX = iStep;
        recMove.iY = 0;
        recMove.iZ = 0;
    }

    RotateVectorByCameraMatrix((int *)&recMove, (int *)&pvObject->recAngle);

    pvObject->recPosition.iX += recMove.iX;
    pvObject->recPosition.iY += recMove.iY;
    pvObject->recPosition.iZ += recMove.iZ;

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x000838C0
// Address: 0x000838C0
intptr_t smovebyaxis(ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStep;

    if (iScriptRunFramesElapsed == 0 && ptrScriptRunHandle16000C == 0)
    {
        if (iAxis == 1)
        {
            ptrScriptRunHandle16000C = pvObject->recPosition.iY;
        }
        else if (iAxis == 2)
        {
            ptrScriptRunHandle16000C = pvObject->recPosition.iZ;
        }
        else
        {
            ptrScriptRunHandle16000C = pvObject->recPosition.iX;
        }
    }

    iStep = (iScriptRunFramesElapsed * ((iDelta << 8) / iFrames)) >> 8;

    if (iAxis == 1)
    {
        pvObject->recPosition.iY = (int)(ptrScriptRunHandle16000C + iStep);
    }
    else if (iAxis == 2)
    {
        pvObject->recPosition.iZ = (int)(ptrScriptRunHandle16000C + iStep);
    }
    else
    {
        pvObject->recPosition.iX = (int)(ptrScriptRunHandle16000C + iStep);
    }

    if (iFrames - 1 <= iScriptRunFramesElapsed)
    {
        if (iAxis == 1)
        {
            pvObject->recPosition.iY = (int)(iDelta + ptrScriptRunHandle16000C);
        }
        else if (iAxis == 2)
        {
            pvObject->recPosition.iZ = (int)(iDelta + ptrScriptRunHandle16000C);
        }
        else
        {
            pvObject->recPosition.iX = (int)(iDelta + ptrScriptRunHandle16000C);
        }
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x0004A399
// Address: 0x0004A399
intptr_t chargeweapon(ObjectRecord *pvObject, short bChargeWeapon)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bChargeWeapon == 1)
    {
        AddItem(pvObject, 75, 1);
        pvObject->pvFamily->Flags.bWeaponItemKey = 75;
        RemoveItem(pvObject, 1);
        return SelectItem(pvObject, 75);
    }
    else
    {
        AddItem(pvObject, 1, 1);
        pvObject->pvFamily->Flags.bWeaponItemKey = 1;
        RemoveItem(pvObject, 75);
        return SelectItem(pvObject, 1);
    }
}

// Address: 0x0004A42F
// Address: 0x0004A42F
int IsWeaponCharged(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bWeaponItemKey == 75;
}

// Address: 0x0004901B
// Address: 0x0004901B
intptr_t rtx(ObjectRecord *pvObject, int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvRtxEntry;

    if (bSceneTransition1A419C != 0)
    {
        return FALSE;
    }

    if (DistanceObjectToCameraPosition(pvObject) <= iDialogMaxDistance)
    {
        if (iScriptRunFramesElapsed == 0 && iScriptRunState160010 == 0)
        {
            pvRtxEntry = GetRtxEntryWithSound(iLabel);
            if (pvRtxEntry != NULL)
            {
                if ((uint16_t)dwDialogFlags == 1)
                {
                    pvRtxEntry = GetRtxEntryWithSound(iLabel);
                }
                else
                {
                    StopSoundHandle((int)ptrScriptRunHandle16000C);
                }

                SetSamplePan(pvRtxEntry->wSoundHandle, 64);
                iScriptRunState160010 = OpenDialogLineForSpeaker(pvObject, pvRtxEntry);
                ptrScriptRunHandle16000C = pvRtxEntry->wSoundHandle;
            }
        }

        return GetDialogLineInUseFlag(iScriptRunState160010);
    }

    if (iScriptRunState160010 != 0)
    {
        StopSoundHandle((int)ptrScriptRunHandle16000C);

        ClearDialogLinesBySoundHandle((RtxEntry *)ptrScriptRunHandle16000C);
    }

    return FALSE;
}

// Address: 0x0004910B
// Address: 0x0004910B
intptr_t rtxp(ObjectRecord *pvObject, int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvRtxEntry;

    if (bSceneTransition1A419C != 0)
    {
        return FALSE;
    }

    if (iScriptRunFramesElapsed == 0 && iScriptRunState160010 == 0)
    {
        iScriptRunState160010 = 1;
        pvRtxEntry = GetRtx(iLabel);
        if (pvRtxEntry != NULL)
        {
            if ((uint16_t)dwDialogFlags == 1)
            {
                pvRtxEntry = GetRtxEntryWithSound(iLabel);
            }
            else
            {
                StopSoundHandle((int)ptrScriptRunHandle16000C);
            }

            SetSamplePan(pvRtxEntry->wSoundHandle, 64);
            OpenDialogLineForPlayer(pvObject, pvRtxEntry);
            ptrScriptRunHandle16000C = pvRtxEntry->wSoundHandle;
        }
    }

    return GetDialogLineInUseFlag(0);
}

// Address: 0x000491C4
// Address: 0x000491C4
intptr_t rtxanim(ObjectRecord *pvObject, int iLabel, int iThirdAnimationGroup, int iFirstAnimationGroup, int iSecondAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    int rgAnimationGroup[3];
    RtxEntry *pvRtxEntry;
    int iAnimationIndex = 0;
#if defined(PORTED)
    int iLineIndex = 0;
#else
    int iLineIndex;
#endif

    if (bSceneTransition1A419C != 0)
    {
        return FALSE;
    }

    if (DistanceObjectToCameraPosition(pvObject) <= iDialogMaxDistance)
    {
        rgAnimationGroup[0] = iFirstAnimationGroup;
        rgAnimationGroup[1] = iSecondAnimationGroup;
        rgAnimationGroup[2] = iThirdAnimationGroup;

        if (iScriptRunFramesElapsed != 0 || iScriptRunState160010 != 0)
        {
            iAnimationIndex = iScriptRunState160010 >> 16;
            iLineIndex = iScriptRunState160010 & 0xFFFF;
        }
        else
        {
            pvRtxEntry = GetRtx(iLabel);
            if (pvRtxEntry != NULL)
            {
                iAnimationIndex = 0;
                PlayAnimation(pvObject, rgAnimationGroup[0], 0);
                pvObject->pvAiAnimation->bCommandCounter = 1;

                if ((uint16_t)dwDialogFlags == 1)
                {
                    pvRtxEntry = GetRtxEntryWithSound(iLabel);
                }
                else
                {
                    StopSoundHandle((int)ptrScriptRunHandle16000C);
                }

                SetSamplePan(pvRtxEntry->wSoundHandle, 64);
                iLineIndex = OpenDialogLineForSpeaker(pvObject, pvRtxEntry);
                ptrScriptRunHandle16000C = pvRtxEntry->wSoundHandle;
            }
        }

        if (GetAiAnimationGroup(pvObject) != rgAnimationGroup[iAnimationIndex] && GetDialogLineInUseFlag(iLineIndex) == 1)
        {
            iAnimationIndex++;
            if (iAnimationIndex >= 3)
            {
                iAnimationIndex = 0;
            }

            PlayAnimation(pvObject, rgAnimationGroup[iAnimationIndex], 0);
            pvObject->pvAiAnimation->bCommandCounter = 1;
        }

        iScriptRunState160010 = iLineIndex | (iAnimationIndex << 16);

        if (GetDialogLineInUseFlag(iLineIndex) != 0 || GetAiAnimationGroup(pvObject) == rgAnimationGroup[iAnimationIndex])
        {
            pvRtxEntry1A4231 = NULL;
            return TRUE;
        }

        perhaps_dwItemFlag1EA9E8 = 0;
        return FALSE;
    }

    if (iScriptRunState160010 != 0)
    {
        StopSoundHandle((int)ptrScriptRunHandle16000C);

        ClearDialogLinesBySoundHandle((RtxEntry *)ptrScriptRunHandle16000C);
    }

    return FALSE;
}

// Address: 0x000493C2
// Address: 0x000493C2
intptr_t rtxpanim(ObjectRecord *pvUnusedObject, int iLabel, int iThirdAnimationGroup, int iFirstAnimationGroup, int iSecondAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    int rgAnimationGroup[3];
    RtxEntry *pvRtxEntry;
    int iAnimationIndex = 0;
#if defined(PORTED)
    int iLineIndex = 0;
#else
    int iLineIndex;
#endif

    if (bSceneTransition1A419C != 0)
    {
        return FALSE;
    }

    if (DistanceObjectToCameraPosition(pvPlayerObject) <= iDialogMaxDistance)
    {
        rgAnimationGroup[0] = iFirstAnimationGroup;
        rgAnimationGroup[1] = iSecondAnimationGroup;
        rgAnimationGroup[2] = iThirdAnimationGroup;

        if (iScriptRunFramesElapsed != 0 || iScriptRunState160010 != 0)
        {
            iAnimationIndex = iScriptRunState160010 >> 16;
            iLineIndex = iScriptRunState160010 & 0xFFFF;
        }
        else
        {
            pvRtxEntry = GetRtx(iLabel);
            if (pvRtxEntry != NULL)
            {
                iAnimationIndex = 0;
                PlayAnimation(pvPlayerObject, rgAnimationGroup[0], 0);
                pvPlayerObject->pvAiAnimation->bCommandCounter = 1;

                if ((uint16_t)dwDialogFlags == 1)
                {
                    pvRtxEntry = GetRtxEntryWithSound(iLabel);
                }
                else
                {
                    StopSoundHandle((int)ptrScriptRunHandle16000C);
                }

                SetSamplePan(pvRtxEntry->wSoundHandle, 64);
                iLineIndex = OpenDialogLineForSpeaker(pvPlayerObject, pvRtxEntry);
                ptrScriptRunHandle16000C = pvRtxEntry->wSoundHandle;
            }
        }

        if (GetAiAnimationGroup(pvPlayerObject) != rgAnimationGroup[iAnimationIndex] && GetDialogLineInUseFlag(iLineIndex) == 1)
        {
            iAnimationIndex++;
            if (iAnimationIndex >= 3)
            {
                iAnimationIndex = 0;
            }

            PlayAnimation(pvPlayerObject, rgAnimationGroup[iAnimationIndex], 0);
            pvPlayerObject->pvAiAnimation->bCommandCounter = 1;
        }

        iScriptRunState160010 = iLineIndex | (iAnimationIndex << 16);

        if (GetDialogLineInUseFlag(iLineIndex) != 0 || GetAiAnimationGroup(pvPlayerObject) == rgAnimationGroup[iAnimationIndex])
        {
            return TRUE;
        }

        return FALSE;
    }

    if (iScriptRunState160010 != 0)
    {
        StopSoundHandle((int)ptrScriptRunHandle16000C);

        ClearDialogLinesBySoundHandle((RtxEntry *)ptrScriptRunHandle16000C);
    }

    return FALSE;
}

// Address: 0x0016397A
// Address: 0x0016397A
intptr_t waitontasks(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFreeRuns = 0;
    int iSlot;

    for (iSlot = 0; iSlot < SCRIPT_RUN_SLOT_COUNT; iSlot++)
    {
        if (pvObject->pbStringBlock[iSlot] != NULL && pvObject->rgbScriptRunFlags2B5[iSlot] == 0)
        {
            iFreeRuns++;
        }
    }

    return iFreeRuns > 1;
}

// Address: 0x001639BE
// Address: 0x001639BE
intptr_t waitnonmulti(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char bRunFrames = 0;
    int iSlot;

    for (iSlot = 0; iSlot < SCRIPT_RUN_SLOT_COUNT; iSlot++)
    {
        if (pvObject->pbStringBlock[iSlot] != NULL && pvObject->rgbScriptRunFlags2B5[iSlot] == 0)
        {
            bRunFrames += pvObject->rgbScriptRunFrames2AF[iSlot];
        }
    }

    return bRunFrames > 1;
}

// Address: 0x00163A0F
// Address: 0x00163A0F
intptr_t countnonmulti(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char bRunFrames = 0;
    int iSlot;

    for (iSlot = 0; iSlot < SCRIPT_RUN_SLOT_COUNT; iSlot++)
    {
        if (pvObject->pbStringBlock[iSlot] != NULL && pvObject->rgbScriptRunFlags2B5[iSlot] == 0)
        {
            bRunFrames += pvObject->rgbScriptRunFrames2AF[iSlot];
        }
    }

    return 1;
}

// Address: 0x0009C208
// Address: 0x0009C208
intptr_t waitondialog()
{
    LOG_INCOMPLETE_FUNCTION()

    int bLineInUse = FALSE;
    int iLine;

    for (iLine = 0; iLine < iDialogMaxLines; iLine++)
    {
        if (pvDialogLines[iLine].bInUse == 1)
        {
            bLineInUse = TRUE;
        }
    }

    return bLineInUse;
}

// Address: 0x00045C24
// Address: 0x00045C24
intptr_t spacepressed()
{
    LOG_INCOMPLETE_FUNCTION()

    return recKeyboardData2055C0.rgKeyState[57] != 0;
}

// Address: 0x00048865
// Address: 0x00048865
intptr_t printparms(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
               int iParameter4, int iParameter5, int iParameter6, int iParameter7, int iParameter8)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pstrScriptName;
    char *pstrText;
    int iLine;

    pstrScriptName = GetScriptName(pvObject->pvScript);

    if (pstrScriptName == NULL)
    {
        pstrScriptName = "Unknown script";
    }

    pstrText = FormattedString("%s %d, %d, %d, %d, %d, %d, %d, %d",
                               pstrScriptName, iParameter1, iParameter2, iParameter3, iParameter4,
                               iParameter5, iParameter6, iParameter7, iParameter8);

    for (iLine = 0; iLine < DEBUG_TEXT_LINE_COUNT; iLine++)
    {
        if (rgstrDebugTextLines1EAAAC[iLine][0] == '\0')
        {
            strncpy(rgstrDebugTextLines1EAAAC[iLine], pstrText, DEBUG_TEXT_LINE_LENGTH - 1);
            return 0;
        }
    }

    return 0;
}

// Address: 0x000487EC
// Address: 0x000487EC
intptr_t logparms(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
             int iParameter4, int iParameter5, int iParameter6, int iParameter7, int iParameter8)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pstrScriptName;

    pstrScriptName = GetScriptName(pvObject->pvScript);

    if (pstrScriptName == NULL)
    {
        pstrScriptName = "Unknown script";
    }

    RtxPrintMessage("  %s|3%d, %d, %d, %d, %d, %d, %d, %d",
                    pstrScriptName, iParameter1, iParameter2, iParameter3, iParameter4,
                    iParameter5, iParameter6, iParameter7, iParameter8);

    return 0;
}

// Address: 0x000489C7
// Address: 0x000489C7
intptr_t printstringparm(ObjectRecord *pvObject, char *pstrText)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pstrScriptName;
    char *pstrLine;
    int iLine;

    pstrScriptName = GetScriptName(pvObject->pvScript);
    if (pstrScriptName == NULL)
    {
        pstrScriptName = "Unknown script";
    }

    pstrLine = FormattedString("%s %s", pstrScriptName, pstrText);

    for (iLine = 0; iLine < DEBUG_TEXT_LINE_COUNT; iLine++)
    {
        if (rgstrDebugTextLines1EAAAC[iLine][0] == '\0')
        {
            strncpy(rgstrDebugTextLines1EAAAC[iLine], pstrLine, DEBUG_TEXT_LINE_LENGTH - 1);
            return 0;
        }
    }

    return 0;
}

// Address: 0x00048926
// Address: 0x00048926
intptr_t printsingleparm(ObjectRecord *pvObject, int iParameter1)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pstrScriptName;
    char *pstrLine;
    int iLine;

    pstrScriptName = GetScriptName(pvObject->pvScript);
    if (pstrScriptName == NULL)
    {
        pstrScriptName = "Unknown script";
    }

    pstrLine = FormattedString("%s %d", pstrScriptName, iParameter1);

    for (iLine = 0; iLine < DEBUG_TEXT_LINE_COUNT; iLine++)
    {
        if (rgstrDebugTextLines1EAAAC[iLine][0] == '\0')
        {
            strncpy(rgstrDebugTextLines1EAAAC[iLine], pstrLine, DEBUG_TEXT_LINE_LENGTH - 1);
            return 0;
        }
    }

    return 0;
}

// Address: 0x0004B35E
// Address: 0x0004B35E
intptr_t testtask(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piObjectPosition;
    int *piPlayerPosition;

    piObjectPosition = GetMapPositionBlock(pvObject);
    piPlayerPosition = GetMapPositionBlock(pvPlayerObject);

    if (Distance(piObjectPosition[0] - piPlayerPosition[0],
                 piObjectPosition[1] - piPlayerPosition[1],
                 piObjectPosition[2] - piPlayerPosition[2]) > 131072)
    {
        MoveNodePositionWithScriptState(pvObject, piPlayerPosition[0], piPlayerPosition[1], piPlayerPosition[2], 0);
    }

    return 1;
}

// Address: 0x0004500D
// Address: 0x0004500D
intptr_t truefunction(int iValue, int iSubtrahend)
{
    LOG_INCOMPLETE_FUNCTION()

    iValue = iValue - iSubtrahend;

    return TRUE;
}

// Address: 0x00045C5B
// Address: 0x00045C5B
intptr_t rotatebyaxis(ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piAngle;
    int iFrameStep;

    if (iFrames == 0 || iAngle == 0)
    {
        return 0;
    }

    if (iAxis == 0)
    {
        piAngle = &pvObject->recAngle.iX;
    }
    else if (iAxis == 1)
    {
        piAngle = &pvObject->recAngle.iY;
    }
    else
    {
        piAngle = &pvObject->recAngle.iZ;
    }

    if (ptrScriptRunHandle16000C == 0 && iScriptRunFramesElapsed == 0)
    {
        ptrScriptRunHandle16000C = ((*piAngle + iAngle) & 0x7FF) << 8;
        iScriptRunState160010 = *piAngle << 8;
    }

    iFrameStep = (recFrameTimingState1EEBF4.iFrameStepPublished * ((iAngle << 8) / iFrames)) >> 8;
    if (iFrameStep == 0 && recFrameRateState1A461C.iFrameStep != 0)
    {
        if (ptrScriptRunHandle16000C >= 0)
        {
            iFrameStep = recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            iFrameStep = -recFrameRateState1A461C.iFrameStep;
        }
    }

    if (abs(AbsDiffClamp2048(*piAngle, (int)(ptrScriptRunHandle16000C >> 8))) > abs(iFrameStep >> 8))
    {
        iScriptRunState160010 += iFrameStep;
        *piAngle = (iScriptRunState160010 >> 8) & 0x7FF;
        return 1;
    }

    *piAngle = (int)(ptrScriptRunHandle16000C >> 8);
    return 0;
}

// Address: 0x00045DA7
// Address: 0x00045DA7
intptr_t rotate(ObjectRecord *pvObject, int iAngleX, int iAngleY, int iAngleZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iAngleX != 0)
    {
        if (iAngleX >= 0)
        {
            iAngleX = (iScriptRunFramesElapsed * ((iAngleX << 8) / iFrames)) >> 8;
        }
        else
        {
            iAngleX = -((iScriptRunFramesElapsed * ((abs(iAngleX) << 8) / iFrames)) >> 8);
        }
        pvObject->recAngle.iX += iAngleX;
    }
    if (iAngleY != 0)
    {
        if (iAngleY >= 0)
        {
            iAngleY = (iScriptRunFramesElapsed * ((iAngleY << 8) / iFrames)) >> 8;
        }
        else
        {
            iAngleY = -((iScriptRunFramesElapsed * ((abs(iAngleY) << 8) / iFrames)) >> 8);
        }
        pvObject->recAngle.iY += iAngleY;
    }
    if (iAngleZ != 0)
    {
        if (iAngleZ >= 0)
        {
            iAngleZ = (iScriptRunFramesElapsed * ((iAngleZ << 8) / iFrames)) >> 8;
        }
        else
        {
            iAngleZ = -((iScriptRunFramesElapsed * ((abs(iAngleZ) << 8) / iFrames)) >> 8);
        }
        pvObject->recAngle.iZ += iAngleZ;
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00045EF3
// Address: 0x00045EF3
intptr_t rotatetoaxis(ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piAngle;
    int iAngleB;
    int iFrameStep;

    if (iFrames == 0)
    {
        return 0;
    }

    iAngleB = iAngle & 0x7FF;

    if (iAxis == 0)
    {
        piAngle = &pvObject->recAngle.iX;
    }
    else if (iAxis == 1)
    {
        piAngle = &pvObject->recAngle.iY;
    }
    else
    {
        piAngle = &pvObject->recAngle.iZ;
    }

    if (ptrScriptRunHandle16000C == 0 && iScriptRunFramesElapsed == 0)
    {
        ptrScriptRunHandle16000C = AbsDiffClamp2048(*piAngle, iAngleB) << 8;
        iScriptRunState160010 = *piAngle << 8;
    }

    iFrameStep = (int)((recFrameTimingState1EEBF4.iFrameStepPublished * (ptrScriptRunHandle16000C / iFrames)) >> 8);
    if (iFrameStep == 0 && recFrameRateState1A461C.iFrameStep != 0)
    {
        if (ptrScriptRunHandle16000C >= 0)
        {
            iFrameStep = recFrameRateState1A461C.iFrameStep << 8;
        }
        else
        {
            iFrameStep = -(recFrameRateState1A461C.iFrameStep << 8);
        }
    }

    if (abs(AbsDiffClamp2048(*piAngle, iAngleB)) > abs(iFrameStep >> 8))
    {
        iScriptRunState160010 += iFrameStep;
        *piAngle = (iScriptRunState160010 >> 8) & 0x7FF;
        return 1;
    }

    *piAngle = iAngleB;
    return 0;
}

// Address: 0x00046045
// Address: 0x00046045
intptr_t wait(ObjectRecord *pvObject, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x0004607F
// Address: 0x0004607F
intptr_t distancefromstart(ObjectRecord *pvObject, int iAxis)
{
    LOG_INCOMPLETE_FUNCTION()

    switch (iAxis)
    {
        case 0:
            return (pvObject->recLocation.iX - pvObject->recPosition.iX) >> 8;
        case 1:
            return (pvObject->recLocation.iY - pvObject->recPosition.iY) >> 8;
        case 2:
            return (pvObject->recLocation.iZ - pvObject->recPosition.iZ) >> 8;
    }

    return 0;
}

// Address: 0x00046104
// Address: 0x00046104
intptr_t movebyaxis(ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPosition;
    int iStep;

    if (iDelta == 0 || iFrames == 0)
    {
        return 0;
    }

    if (iAxis == 0)
    {
        piPosition = &pvObject->recPosition.iX;
    }
    else if (iAxis == 1)
    {
        piPosition = &pvObject->recPosition.iY;
    }
    else
    {
        piPosition = &pvObject->recPosition.iZ;
    }

    if (ptrScriptRunHandle16000C == 0)
    {
        ptrScriptRunHandle16000C = iDelta + *piPosition;
    }

    iStep = ((iDelta / iFrames) >> 8) * recFrameTimingState1EEBF4.iFrameStepPublished;

    if (iStep < 0)
    {
        if (*piPosition + iStep <= ptrScriptRunHandle16000C)
        {
            *piPosition = (int)ptrScriptRunHandle16000C;
            return 0;
        }
        *piPosition += iStep;
    }
    else if (iStep > 0)
    {
        if (*piPosition + iStep >= ptrScriptRunHandle16000C)
        {
            *piPosition = (int)ptrScriptRunHandle16000C;
            return 0;
        }
        *piPosition += iStep;
    }

    if (iFrames - 1 > iScriptRunFramesElapsed)
    {
        return 1;
    }

    *piPosition = (int)ptrScriptRunHandle16000C;
    return 0;
}

// Address: 0x0004622B
// Address: 0x0004622B
intptr_t move(ObjectRecord *pvObject, int iDeltaX, int iDeltaY, int iDeltaZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iDeltaX != 0)
    {
        iDeltaX = recFrameRateState1A461C.iFrameStep * iDeltaX;
    }
    if (iDeltaY != 0)
    {
        iDeltaY = recFrameRateState1A461C.iFrameStep * iDeltaY;
    }
    if (iDeltaZ != 0)
    {
        iDeltaZ = recFrameRateState1A461C.iFrameStep * iDeltaZ;
    }

    pvObject->recPosition.iX += iDeltaX;
    pvObject->recPosition.iY += iDeltaY;
    pvObject->recPosition.iZ += iDeltaZ;

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x000462C6
// Address: 0x000462C6
intptr_t movealongaxis(ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recMove;
    int iStep;

    if (iDelta == 0 || iFrames == 0)
    {
        return 0;
    }

    if (iScriptRunFramesElapsed == 0)
    {
        ptrScriptRunHandle16000C = iDelta;
        iScriptRunState160010 = 0;
    }

    iStep = ((iDelta / iFrames) >> 8) * recFrameTimingState1EEBF4.iFrameStepPublished;
    iScriptRunState160010 += iStep;

    if (iStep < 0)
    {
        if (iScriptRunState160010 <= ptrScriptRunHandle16000C)
        {
            return 0;
        }
    }
    else if (iStep > 0 && iScriptRunState160010 >= ptrScriptRunHandle16000C)
    {
        return 0;
    }

    recMove.iX = 0;
    recMove.iY = 0;
    recMove.iZ = 0;
    if (iAxis == 0)
    {
        recMove.iX = iStep;
    }
    else if (iAxis == 1)
    {
        recMove.iY = iStep;
    }
    else if (iAxis == 2)
    {
        recMove.iZ = iStep;
    }

    if (pvObject->pvFamily->Flags.bFlag24 != 0 || pvObject->bUnknown0C2 == 0)
    {
        RotateVectorByObjectAnglesMatrix(&recMove.iX, (int *)&pvObject->recAngle);
    }
    else
    {
        RotateVectorByMatrix(&recMove.iX, &recMove.iY, &recMove.iZ, &pvObject->recAnimation.rgfltMatrix2C[0]);
    }

    pvObject->recPosition.iX += recMove.iX;
    pvObject->recPosition.iY += recMove.iY;
    pvObject->recPosition.iZ += recMove.iZ;
    AddObjectToMapRemapQueue(pvObject);

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00046455
// Address: 0x00046455
intptr_t moveobjectaxis(ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recMove;
    int iStep;

    if (iDelta == 0 || iFrames == 0)
    {
        return 0;
    }

    if (iScriptRunFramesElapsed == 0)
    {
        ptrScriptRunHandle16000C = iDelta;
        iScriptRunState160010 = 0;
    }

    iStep = ((iDelta / iFrames) >> 8) * recFrameTimingState1EEBF4.iFrameStepPublished;
    iScriptRunState160010 += iStep;

    if (iStep < 0)
    {
        if (iScriptRunState160010 <= ptrScriptRunHandle16000C)
        {
            return 0;
        }
    }
    else if (iStep > 0 && iScriptRunState160010 >= ptrScriptRunHandle16000C)
    {
        return 0;
    }

    recMove.iX = 0;
    recMove.iY = 0;
    recMove.iZ = 0;
    if (iAxis == 0)
    {
        recMove.iX = iStep;
    }
    else if (iAxis == 1)
    {
        recMove.iY = iStep;
    }
    else if (iAxis == 2)
    {
        recMove.iZ = iStep;
    }

    if (iAxis != 2 || IsSlave(pvObject) != 0 || pvObject->recAngle.iX != 0 || pvObject->recAngle.iZ != 0)
    {
        RotateVectorByMatrix(&recMove.iX, &recMove.iY, &recMove.iZ, &pvObject->recAnimation.rgfltMatrix2C[0]);
        pvObject->recPosition.iX += recMove.iX;
        pvObject->recPosition.iY += recMove.iY;
        pvObject->recPosition.iZ += recMove.iZ;
    }
    else
    {
        OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, pvObject->recAngle.iY, recMove.iZ);
    }

    AddObjectToMapRemapQueue(pvObject);

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x000465F7
// Address: 0x000465F7
intptr_t setstartposition(ObjectRecord *pvObject, int bSetPositionX, int bSetPositionY, int bSetPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSetPositionX)
    {
        pvObject->recPosition.iX = pvObject->recLocation.iX;
    }

    if (bSetPositionY)
    {
        pvObject->recPosition.iY = pvObject->recLocation.iY;
    }

    if (bSetPositionZ)
    {
        pvObject->recPosition.iZ = pvObject->recLocation.iZ;
    }

    return FALSE;
}

// Address: 0x000467C4
// Address: 0x000467C4
intptr_t killme(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ClearNodeTags(pvObject);
    pvObject->pv3DArtFrame = NULL;

    if (pvObject->pvLight != NULL)
    {
        FreeMemory(pvObject->pvLight);
    }
    pvObject->pvLight = NULL;

    if (pvObject->pvFlat != NULL)
    {
        FreeMemory(pvObject->pvFlat);
    }
    pvObject->pvFlat = NULL;

    pvObject->bDead = TRUE;
    pvObject->bAiType = 8;

    endmysounds(pvObject);

    return 0;
}

// Address: 0x00045B7B
// Address: 0x00045B7B
intptr_t setobjectlocation(ObjectRecord *pvObject, int iLocation, int bSetX, int bSetY, int bSetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);

    if (bSetX != FALSE)
    {
        pvObject->recPosition.iX = piLocation->iX;
    }

    if (bSetY != FALSE)
    {
        pvObject->recPosition.iY = piLocation->iY;
    }

    if (bSetZ != FALSE)
    {
        pvObject->recPosition.iZ = piLocation->iZ;
    }

    AddObjectToMapRemapQueue(pvObject);

    return FALSE;
}

// Address: 0x00046F0A

// Address: 0x000498EA
// Address: 0x000498EA
intptr_t endsound(ObjectRecord *pvObject, int iEffectNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    intptr_t pvSoundOwner = (intptr_t) pvObject;
    int iHandle;

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return FALSE;
    }

    if (bShellOpen1A6448 != FALSE)
    {
        pvSoundOwner = ptrShellSoundOwner1A6440;
    }
    else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
    {
        pvSoundOwner = (intptr_t) pvRunningCodeRecord1A5A1E;
    }

    for (iHandle = 0; iHandle < SOUND_HANDLE_COUNT; iHandle++)
    {
        if (GetSoundStatus(iHandle) == SMP_PLAYING && GetSampleHandleUserData(iHandle, 7) == iEffectNumber)
        {
            StopSoundHandle(iHandle);
        }
    }

    return FALSE;
}

// Address: 0x0004984E
// Address: 0x0004984E
intptr_t endmysounds(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    intptr_t pvSoundOwner = (intptr_t) pvObject;
    int iHandle;

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return FALSE;
    }

    if (bShellOpen1A6448 != FALSE)
    {
        pvSoundOwner = ptrShellSoundOwner1A6440;
    }
    else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
    {
        pvSoundOwner = (intptr_t) pvRunningCodeRecord1A5A1E;
    }

    for (iHandle = 0; iHandle < SOUND_HANDLE_COUNT; iHandle++)
    {
        if (GetSoundStatus(iHandle) == SMP_PLAYING && GetSampleHandleUserData(iHandle, 0) == pvSoundOwner)
        {
            StopSoundHandle(iHandle);
        }
    }

    return FALSE;
}

// Address: 0x0004979D
// Address: 0x0004979D
intptr_t endmysound(ObjectRecord *pvObject, int iEffectNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    intptr_t pvSoundOwner = (intptr_t) pvObject;
    int iHandle;

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return FALSE;
    }

    if (bShellOpen1A6448 != FALSE)
    {
        pvSoundOwner = ptrShellSoundOwner1A6440;
    }
    else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
    {
        pvSoundOwner = (intptr_t) pvRunningCodeRecord1A5A1E;
    }

    for (iHandle = 0; iHandle < SOUND_HANDLE_COUNT; iHandle++)
    {
        if (GetSoundStatus(iHandle) == SMP_PLAYING
            && GetSampleHandleUserData(iHandle, 7) == iEffectNumber
            && GetSampleHandleUserData(iHandle, 0) == pvSoundOwner)
        {
            StopSoundHandle(iHandle);
        }
    }

    return FALSE;
}

// Address: 0x000471DD
// Address: 0x000471DD
intptr_t setglobalflag(ObjectRecord *pvObject, int iFlagIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    SetFlag(iFlagIndex);

    return FALSE;
}

// Address: 0x0004720A
// Address: 0x0004720A
intptr_t testglobalflag(ObjectRecord *pvObject, int iFlagIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return TestFlag(iFlagIndex);
}

// Address: 0x00047233
// Address: 0x00047233
intptr_t resetglobalflag(ObjectRecord *pvObject, int iFlagIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ResetFlag(iFlagIndex);

    return FALSE;
}

// Address: 0x000473B2
// Address: 0x000473B2
intptr_t faceplayer(ObjectRecord *pvObject, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPlayerAngle;
    int iAngleDelta;
    int iFrameSteps;
    int iAngleStep;

    iPlayerAngle = AngleFromPositionDelta(pvPlayerObject->recPosition.iX - pvObject->recPosition.iX,
                                          pvPlayerObject->recPosition.iZ - pvObject->recPosition.iZ);
    iAngleDelta = (-pvObject->recAngle.iY - iPlayerAngle) & 0x7FF;

    if (iAngleDelta == 0)
    {
        return FALSE;
    }

    if (iAngleDelta <= 0x400)
    {
        iFrameSteps = abs(iScriptRunFramesElapsed - iFrames);

        if (iFrameSteps == 0)
        {
            iFrameSteps = 1;
        }

        iAngleStep = ((iAngleDelta << 8) / iFrameSteps) >> 8;

        if (iAngleStep == 0)
        {
            return FALSE;
        }

        pvObject->recAngle.iY += iAngleStep;
    }
    else
    {
        iAngleDelta = (-iAngleDelta - 0x400) & 0x3FF;
        iFrameSteps = abs(iScriptRunFramesElapsed - iFrames);

        if (iFrameSteps == 0)
        {
            iFrameSteps = 1;
        }

        iAngleStep = ((iAngleDelta << 8) / iFrameSteps) >> 8;

        if (iAngleStep == 0)
        {
            return FALSE;
        }

        pvObject->recAngle.iY -= iAngleStep;
    }

    pvObject->recAngle.iY &= 0x7FF;

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x0004750D
// Address: 0x0004750D
intptr_t faceplayerinertia(ObjectRecord *pvObject, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPlayerAngle;
    int iAngleDelta;
    int iAngleStep;

    iPlayerAngle = AngleFromPositionDelta(pvPlayerObject->recPosition.iX - pvObject->recPosition.iX,
                                          pvPlayerObject->recPosition.iZ - pvObject->recPosition.iZ);
    iAngleDelta = (-pvObject->recAngle.iY - iPlayerAngle) & 0x7FF;

    if (iAngleDelta == 0)
    {
        return FALSE;
    }

    if (iAngleDelta <= 0x400)
    {
        iAngleStep = ((iAngleDelta << 8) / iFrames - iScriptRunFramesElapsed) >> 8;

        if (iAngleStep == 0)
        {
            return FALSE;
        }

        pvObject->recAngle.iY += iAngleStep;
    }
    else
    {
        iAngleDelta = (-iAngleDelta - 0x400) & 0x3FF;
        iAngleStep = ((iAngleDelta << 8) / iFrames - iScriptRunFramesElapsed) >> 8;

        if (iAngleStep == 0)
        {
            return FALSE;
        }

        pvObject->recAngle.iY -= iAngleStep;
    }

    pvObject->recAngle.iY &= 0x7FF;

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00047260
// Address: 0x00047260
intptr_t facelocation(ObjectRecord *pvObject, int iLocation, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    int iLocationAngle;
    int iAngleDelta;
    int iFrameSteps;
    int iAngleStep;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);
    iLocationAngle = AngleFromPositionDelta(piLocation->iX - pvObject->recPosition.iX,
                                           piLocation->iZ - pvObject->recPosition.iZ);
    iAngleDelta = (-pvObject->recAngle.iY - iLocationAngle) & 0x7FF;

    if (iAngleDelta == 0)
    {
        return FALSE;
    }

    if (iAngleDelta <= 0x400)
    {
        iFrameSteps = abs(iScriptRunFramesElapsed - iFrames);

        if (iFrameSteps == 0)
        {
            iFrameSteps = 1;
        }

        iAngleStep = ((iAngleDelta << 8) / iFrameSteps) >> 8;

        if (iAngleStep == 0)
        {
            return FALSE;
        }

        pvObject->recAngle.iY += iAngleStep;
    }
    else
    {
        iAngleDelta = (-iAngleDelta - 0x400) & 0x3FF;
        iFrameSteps = abs(iScriptRunFramesElapsed - iFrames);

        if (iFrameSteps == 0)
        {
            iFrameSteps = 1;
        }

        iAngleStep = ((iAngleDelta << 8) / iFrameSteps) >> 8;

        if (iAngleStep == 0)
        {
            return FALSE;
        }

        pvObject->recAngle.iY -= iAngleStep;
    }

    return iFrames - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00047637
// Address: 0x00047637
intptr_t hideme(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bHidden = TRUE;
    pvObject->pvAnimationBlock = NULL;

    return FALSE;
}

// Address: 0x00047672
// Address: 0x00047672
intptr_t showme(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bHidden = FALSE;

    if (pvObject->b3DArtObject != 0)
    {
        pvObject->pvAnimationBlock = &pvObject->recAnimation;
        pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;

        SetObjectAnimationPosition(pvObject);
        SetObjectAnimationOrientation(pvObject);
    }

    return FALSE;
}

// Address: 0x000476DA
// Address: 0x000476DA
intptr_t rnd(ObjectRecord *pvUnusedObject, int iRange)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRandomValue;

    iRandomValue = rand_();

    if (iRange <= 2)
    {
        iRandomValue &= 1;
    }
    else if (iRange <= 4)
    {
        iRandomValue &= 3;
    }
    else if (iRange <= 8)
    {
        iRandomValue &= 7;
    }
    else if (iRange <= 16)
    {
        iRandomValue &= 0x0F;
    }
    else if (iRange <= 32)
    {
        iRandomValue &= 0x1F;
    }
    else if (iRange <= 64)
    {
        iRandomValue &= 0x3F;
    }
    else if (iRange <= 128)
    {
        iRandomValue &= 0x7F;
    }
    else if (iRange <= 256)
    {
        iRandomValue &= 0xFF;
    }
    else if (iRange <= 512)
    {
        iRandomValue &= 0x1FF;
    }
    else if (iRange <= 1024)
    {
        iRandomValue &= 0x3FF;
    }
    else if (iRange <= 2048)
    {
        iRandomValue &= 0x7FF;
    }
    else if (iRange <= 4096)
    {
        iRandomValue &= 0xFFF;
    }
    else if (iRange <= 8192)
    {
        iRandomValue &= 0x1FFF;
    }
    else if (iRange <= 16384)
    {
        iRandomValue &= 0x3FFF;
    }

    while (iRandomValue >= iRange)
    {
        iRandomValue = abs(iRandomValue - iRange);
    }

    return iRandomValue;
}

// Address: 0x00047809
// Address: 0x00047809
intptr_t quickrnd(ObjectRecord *pvUnusedObject, int iRange)
{
    LOG_INCOMPLETE_FUNCTION()

    return iRange & rand_();
}

// Address: 0x0004783B
// Address: 0x0004783B
intptr_t myid(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->iId;
}

// Address: 0x00047927
// Address: 0x00047927
intptr_t playerhanging(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvPlayerObject->bWeaponState == WEAPON_STATE_UNKNOWN_15
        && perhaps_pvHangingEdgeAnimation1A63C7 == pvObject->pvAnimationBlock;
}

// Address: 0x00047975
// Address: 0x00047975
intptr_t setaitype(ObjectRecord *pvObject, unsigned char bAiType)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bAiType = bAiType;

    return FALSE;
}

// Address: 0x000479A6
// Address: 0x000479A6
intptr_t setaimode(ObjectRecord *pvObject, unsigned char bAiMode)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bAiMode = bAiMode;

    return FALSE;
}

// Address: 0x000479D7
// Address: 0x000479D7
intptr_t myaitype(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->bAiType;
}

// Address: 0x00047A02
// Address: 0x00047A02
intptr_t myaimode(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->bAiMode;
}

// Address: 0x00048098
// Address: 0x00048098
intptr_t speedscale(ObjectRecord *pvUnusedObject, int iSpeed)
{
    LOG_INCOMPLETE_FUNCTION()

    return (iSpeed * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
}

// Address: 0x000480C6
// Address: 0x000480C6
intptr_t getframepassed()
{
    LOG_INCOMPLETE_FUNCTION()

    return recFrameRateState1A461C.iFrameStep;
}

// Address: 0x000480EB
// Address: 0x000480EB
intptr_t inkey(ObjectRecord *pvUnusedObject, int iKeySpec)
{
    LOG_INCOMPLETE_FUNCTION()

    int bShift;
    int bControl;
    int bAlt;
    int bScanCode;
    int iIndex;

    bScanCode = GetScanCodeForCharacter((unsigned char)iKeySpec) & 0xFF;

    bShift = FALSE;
    bControl = FALSE;
    bAlt = FALSE;

    if (bScanCode == 0)
    {
        return FALSE;
    }

    for (iIndex = 0; iIndex < 3; iIndex++)
    {
        iKeySpec >>= 8;

        if (tolower((unsigned char)iKeySpec) == 's')
        {
            bShift = TRUE;
        }
        else if (tolower((unsigned char)iKeySpec) == 'c')
        {
            bControl = TRUE;
        }
        else if (tolower((unsigned char)iKeySpec) == 'a')
        {
            bAlt = TRUE;
        }
    }

    if (bControl && recKeyboardData2055C0.rgKeyState[KEY_SCAN_CONTROL_LEFT] == 0)
    {
        return FALSE;
    }

    if (bShift && recKeyboardData2055C0.rgKeyState[KEY_SCAN_SHIFT_LEFT] == 0 && recKeyboardData2055C0.rgKeyState[KEY_SCAN_SHIFT_RIGHT] == 0)
    {
        return FALSE;
    }

    if (bAlt && recKeyboardData2055C0.rgKeyState[KEY_SCAN_ALT_LEFT] == 0)
    {
        return FALSE;
    }

    return recKeyboardData2055C0.rgKeyState[bScanCode] != 0 || byte_2057D0 == bScanCode;
}

// Address: 0x0004823A
// Address: 0x0004823A
intptr_t presskey(ObjectRecord *pvUnusedObject, int iKeySpec)
{
    LOG_INCOMPLETE_FUNCTION()

    int bShift;
    int bControl;
    int bAlt;
    int bScanCode;
    int iIndex;

    bScanCode = GetScanCodeForCharacter((unsigned char)iKeySpec) & 0xFF;

    bShift = FALSE;
    bControl = FALSE;
    bAlt = FALSE;

    if (bScanCode == 0)
    {
        return FALSE;
    }

    for (iIndex = 0; iIndex < 3; iIndex++)
    {
        iKeySpec >>= 8;

        if (tolower((unsigned char)iKeySpec) == 's')
        {
            bShift = TRUE;
        }
        else if (tolower((unsigned char)iKeySpec) == 'c')
        {
            bControl = TRUE;
        }
        else if (tolower((unsigned char)iKeySpec) == 'a')
        {
            bAlt = TRUE;
        }
    }

    if (bControl && recKeyboardData2055C0.rgKeyState[KEY_SCAN_CONTROL_LEFT] == 0)
    {
        return FALSE;
    }

    if (bShift && recKeyboardData2055C0.rgKeyState[KEY_SCAN_SHIFT_LEFT] == 0 && recKeyboardData2055C0.rgKeyState[KEY_SCAN_SHIFT_RIGHT] == 0)
    {
        return FALSE;
    }

    if (bAlt && recKeyboardData2055C0.rgKeyState[KEY_SCAN_ALT_LEFT] == 0)
    {
        return FALSE;
    }

    if (recKeyboardData2055C0.rgKeyState[bScanCode] == 0 && byte_2057D0 != bScanCode)
    {
        return FALSE;
    }

    recKeyboardData2055C0.rgKeyState[bScanCode] = 0;

    return TRUE;
}

// Address: 0x00048397
// Address: 0x00048397
intptr_t activate(ObjectRecord *pvObject, int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    if (GetPlayerLockoutFlag() == 1)
    {
        return FALSE;
    }

    if (IsMenuOpen9AF2D() == 1 || pvObject->pvGateRecord != NULL || IsOnEdge(pvObject) != 0)
    {
        return FALSE;
    }

    if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed == 1 && pvObject->pvFamily->Flags.bFlag6A == 0)
    {
        return FALSE;
    }

    if (pvPlayerStateObject1A3899 != NULL && pvPlayerStateObject1A3899 != pvObject)
    {
        return FALSE;
    }

    if (pvRtxEntry1A4231 != NULL || IsHoldingWeapon(pvPlayerObject) == 1 || IsDrawingOrSheathing(pvPlayerObject) == 1)
    {
        return FALSE;
    }

    if (iPerhapsPlayerLineupResult1A38C5 != 0 || dwActivateCooldown1EA9E4 != 0 || pvPlayerObject->bTorchBurn != 0)
    {
        return FALSE;
    }

    pvRtxEntry1A4231 = GetRtx(iLabel);
    if (pvRtxEntry1A4231 == NULL)
    {
        return FALSE;
    }

    if (recControlKeys1AF260.iCommandKeyDState == 0)
    {
        return FALSE;
    }

    iPlayerState1A3881 = 1;
    pvPlayerStateObject1A3899 = pvObject;

    dwActivateCooldown1EA9E4 = 22;

    return TRUE;
}

// Address: 0x00048500
// Address: 0x00048500
intptr_t torchactivate(ObjectRecord *pvObject, int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPlayerObject->bTorchBurn == 0)
    {
        return FALSE;
    }

    if (GetPlayerLockoutFlag() == 1)
    {
        return FALSE;
    }

    if (IsMenuOpen9AF2D() == 1 || pvObject->pvGateRecord != NULL || IsOnEdge(pvObject) != 0)
    {
        return FALSE;
    }

    if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed == 1 && pvObject->pvFamily->Flags.bFlag6A == 0)
    {
        return FALSE;
    }

    if (pvPlayerStateObject1A3899 != NULL && pvPlayerStateObject1A3899 != pvObject)
    {
        return FALSE;
    }

    if (pvRtxEntry1A4231 != NULL || IsHoldingWeapon(pvPlayerObject) == 1 || IsDrawingOrSheathing(pvPlayerObject) == 1)
    {
        return FALSE;
    }

    if (iPerhapsPlayerLineupResult1A38C5 != 0 || dwActivateCooldown1EA9E4 != 0)
    {
        return FALSE;
    }

    pvRtxEntry1A4231 = GetRtx(iLabel);
    if (pvRtxEntry1A4231 == NULL)
    {
        return FALSE;
    }

    if (recControlKeys1AF260.iCommandKeyDState == 0)
    {
        return FALSE;
    }

    iPlayerState1A3881 = 1;
    pvPlayerStateObject1A3899 = pvObject;

    dwActivateCooldown1EA9E4 = 22;

    return TRUE;
}

// Address: 0x00048689
// Address: 0x00048689
intptr_t deactivate(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPlayerStateObject1A3899 == pvObject)
    {
        pvPlayerStateObject1A3899 = NULL;
    }

    dwActivateCooldown1EA9E4 = 0;

    return FALSE;
}

// Address: 0x000507AF
// Address: 0x000507AF
void loadworld(ObjectRecord *pvUnusedObject, int iWorldNumber, int iMarkerNumber, int iLoadFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    recWorldLoadState1A3F58.iNextWorldNumber = iWorldNumber;
    recWorldLoadState1A3F58.iNextMarkerNumber = iMarkerNumber;
    recWorldLoadState1A3F58.iNextLoadFlags = iLoadFlags;
}

// Address: 0x0006C373
// Address: 0x0006C373
intptr_t faceangle(ObjectRecord *pvObject, int iBaseAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bTurnSpeed != 0 && turntoangle(pvObject, iBaseAngle) != FALSE;
}

// Address: 0x0006C3C8
// Address: 0x0006C3C8
intptr_t facepos(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bTurnSpeed != 0 && turntopos(pvObject, iX, iZ) != FALSE;
}

// Address: 0x0006C421
// Address: 0x0006C421
intptr_t faceobject(ObjectRecord *pvObject, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bTurnSpeed != 0 &&
           TurnObjectToFaceObject(pvObject, pvTarget) != FALSE;
}

// Address: 0x0004A738
// Address: 0x0004A738
intptr_t offsetlocation(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iOffsetX, int iOffsetY, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piTargetPosition;
    int *piPosition;

    piTargetPosition = GetMapPositionBlock(pvTarget);
    piPosition = GetMapPositionBlock(pvObject);

    RotateVectorByMatrix(&iOffsetX, &iOffsetY, &iOffsetZ, pvTarget->recAnimation.rgfltMatrix2C);

    pvObject->recPosition.iX = iOffsetX + piTargetPosition[0];
    pvObject->recPosition.iY = iOffsetY + piTargetPosition[1];
    pvObject->recPosition.iZ = iOffsetZ + piTargetPosition[2];

    return FALSE;
}

// Address: 0x00045158
// Address: 0x00045158
intptr_t distancetolocation(ObjectRecord *pvObject, int iLocation)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    int *piPosition;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);
    piPosition = GetMapPositionBlock(pvObject);

    return Distance(piPosition[0] - piLocation->iX, piPosition[1] - piLocation->iY, piPosition[2] - piLocation->iZ);
}

// Address: 0x00045B15
// Address: 0x00045B15
intptr_t distancefromlocation(ObjectRecord *pvObject, int iLocation)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);

    return Distance(piLocation->iX - pvObject->recPosition.iX,
                    piLocation->iY - pvObject->recPosition.iY,
                    piLocation->iZ - pvObject->recPosition.iZ);
}

// Address: 0x0004AAE9
// Address: 0x0004AD4A

// Address: 0x000695CC
// Address: 0x000695CC
intptr_t jump(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if ((pvObject != pvPlayerObject || iPlayerState1DE9E8 == 0)
        && IsCharacterKnockedDown(pvObject) == 0
        && IsInDeepWater(pvObject) == 0
        && pvObject->pvGateRecord == NULL
        && pvObject->bJumpState == 0
        && pvObject->bFallFlag == 0
        && pvObject->bSlideFlag == 0
        && (pvObject->bWeaponState == 0 || pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        && (pvObject != pvPlayerObject
            || pvObject->pvFamily->Flags.bPlayerSheathed != 1
            || (IsInWater(pvObject) == 0 && IsInDeepWater(pvObject) == 0)))
    {
        pvObject->bUnknown107 = 0;

        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            WeaponState15Handler9D7C9(pvObject);
        }
        else if (GrabStandingItem(pvObject) == 0)
        {
            pvObject->iJumpTargetY1C2 = pvObject->recPosition.iY;
            pvObject->bJumpTimer1C6 = 0;
            pvObject->iMoveDistance1C7 = 0;

            if (pvObject->bUnknown1B0 != 0)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP_OFF_ROPE;
                SetAiAnimation(pvObject, ANIM_ROPE_JUMP, 0);
            }
            else if (GetAiAnimationGroup(pvObject) == ANIM_RUN)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP_RIGHT;
                PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START, 0);
            }
            else if (GetAiAnimationGroup(pvObject) == ANIM_RUN_TORCH)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP_RIGHT;
                PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START_TORCH, 0);
            }
            else if (GetAiAnimationGroup(pvObject) == ANIM_RUN_BACKWARD)
            {
                if (pvObject == pvPlayerObject)
                {
                    iPlayerState1DE9E8 = 6;
                }
                pvObject->bJumpState = JUMP_STATE_JUMP_BACKWARD;
                pvObject->recUnknown168.iY = pvObject->recAngle.iY;
                PlayAnimation(pvObject, ANIM_JUMP_BACKWARD, 0);
            }
            else if (GetAiAnimationGroup(pvObject) == ANIM_WALK_BACKWARD_TORCH)
            {
                if (pvObject == pvPlayerObject)
                {
                    iPlayerState1DE9E8 = 6;
                }
                pvObject->bJumpState = JUMP_STATE_JUMP_BACKWARD;
                pvObject->recUnknown168.iY = pvObject->recAngle.iY;
                PlayAnimation(pvObject, ANIM_JUMP_BACKWARD_TORCH, 0);
            }
            else if (GetAiAnimationGroup(pvObject) == ANIM_FIGHT_RUN)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP_RIGHT;
                pvObject->recUnknown168.iY = pvObject->recAngle.iY;
                PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START, 0);
            }
            else if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP;
                PlayAnimation(pvObject, ANIM_FIGHT_JUMP_START, 0);
            }
            else
            {
                pvObject->bJumpState = JUMP_STATE_JUMP;
                if (pvObject->bTorchBurn != 0)
                {
                    PlayAnimation(pvObject, ANIM_JUMP_START_TORCH, 0);
                }
                else
                {
                    PlayAnimation(pvObject, ANIM_JUMP_START, 0);
                }
            }

            pvObject->bTravelDirection = 2;
        }
    }

    return 0;
}

// Address: 0x000699C0
// Address: 0x000699C0
int StartDirectionJump699C0(ObjectRecord *pvObject, int iMoveMode)
{
    LOG_INCOMPLETE_FUNCTION()

    if ((pvObject != pvPlayerObject || iPlayerState1DE9E8 == 0)
        && IsCharacterKnockedDown(pvObject) == 0
        && IsInDeepWater(pvObject) == 0
        && pvObject->pvGateRecord == NULL
        && pvObject->bJumpState == 0
        && pvObject->bFallFlag == 0
        && pvObject->bSlideFlag == 0
        && (pvObject->bWeaponState == 0 || pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        && (pvObject != pvPlayerObject
            || pvObject->pvFamily->Flags.bPlayerSheathed != 1
            || (IsInWater(pvObject) == 0 && IsInDeepWater(pvObject) == 0)))
    {
        pvObject->bUnknown107 = 0;

        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            WeaponState15Handler9D7C9(pvObject);
        }
        else if (GrabStandingItem(pvObject) == 0)
        {
            pvObject->iJumpTargetY1C2 = pvObject->recPosition.iY;
            pvObject->bJumpTimer1C6 = 0;
            pvObject->iMoveDistance1C7 = 0;

            if (pvObject->bUnknown1B0 != 0)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP_OFF_ROPE;
                SetAiAnimation(pvObject, ANIM_ROPE_JUMP, 0);
            }
            else
            {
                switch (iMoveMode)
                {
                    case 2:
                        pvObject->bJumpState = JUMP_STATE_JUMP_RIGHT;
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START, 0);
                        }
                        pvObject->bTravelDirection = 2;
                        break;

                    case 3:
                    case 7:
                        if (pvObject == pvPlayerObject)
                        {
                            iPlayerState1DE9E8 = 6;
                        }
                        pvObject->bJumpState = JUMP_STATE_JUMP_BACKWARD;
                        pvObject->recUnknown168.iY = pvObject->recAngle.iY;
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_BACKWARD_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_BACKWARD, 0);
                        }
                        break;

                    case 6:
                        if (pvObject == pvPlayerObject)
                        {
                            iPlayerState1DE9E8 = 6;
                        }
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_START_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_START, 0);
                        }
                        pvObject->bJumpState = JUMP_STATE_JUMP_FORWARD;
                        pvObject->bTravelDirection = 2;
                        break;

                    default:
                        if (pvObject == pvPlayerObject)
                        {
                            iPlayerState1DE9E8 = 6;
                        }
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_START_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_JUMP_START, 0);
                        }
                        pvObject->bJumpState = JUMP_STATE_JUMP;
                        break;
                }
            }
        }
    }

    return 0;
}

// Address: 0x00069D6E
// Address: 0x00069D6E
void StartJumpAnimation69D6E(ObjectRecord *pvObject, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    if ((pvObject != pvPlayerObject || iPlayerState1DE9E8 == 0)
        && pvObject->pvGateRecord == NULL
        && pvObject->bJumpState == 0
        && pvObject->bFallFlag == 0
        && pvObject->bSlideFlag == 0
        && (pvObject->bWeaponState == 0 || pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        && (pvObject != pvPlayerObject
            || pvObject->pvFamily->Flags.bPlayerSheathed != 1
            || (IsInWater(pvObject) == 0 && IsInDeepWater(pvObject) == 0)))
    {
        pvObject->bUnknown107 = 0;

        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            WeaponState15Handler9D7C9(pvObject);
        }
        else if (GrabStandingItem(pvObject) == 0)
        {
            pvObject->iJumpTargetY1C2 = pvObject->recPosition.iY;
            pvObject->bJumpTimer1C6 = 0;
            pvObject->iMoveDistance1C7 = 0;

            if (pvObject->bUnknown1B0 != 0)
            {
                pvObject->bJumpState = JUMP_STATE_JUMP_OFF_ROPE;
                SetAiAnimation(pvObject, ANIM_ROPE_JUMP, 0);
            }
            else if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN)
            {
                if (iMode == 9)
                {
                    pvObject->bJumpState = 9;
                    PlayAnimation(pvObject, ANIM_JUMP_LEFT_START, 0);
                }
                else
                {
                    pvObject->bJumpState = 8;
                    PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START, 0);
                }
            }
            else if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_TORCH)
            {
                if (iMode == 9)
                {
                    pvObject->bJumpState = 9;
                    PlayAnimation(pvObject, ANIM_JUMP_LEFT_START_TORCH, 0);
                }
                else
                {
                    pvObject->bJumpState = 8;
                    PlayAnimation(pvObject, ANIM_JUMP_RIGHT_START_TORCH, 0);
                }
            }
            else
            {
                pvObject->bJumpState = 1;
                PlayAnimation(pvObject,
                    pvObject->bTorchBurn != 0 ? ANIM_JUMP_START_TORCH : ANIM_JUMP_START, 0);
            }

            pvObject->bTravelDirection = 2;
        }
    }
}

// Address: 0x0006B2DE
// Address: 0x0006B2DE
intptr_t WalkForward(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnimationGroup;
    int iSpeedByte;
    int iSpeed;
    int iHeading;
    int iRunCounter;

    if (IsInDeepWater(pvObject))
    {
        return MoveForward(pvObject, iScriptDepth);
    }

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject == pvPlayerObject && iPlayerState1A3875 == 1 && pvObject->bJumpState == 0
        && pvObject->bFallFlag == 0)
    {
        return 0;
    }

    if (pvObject->bJumpState != 0 || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0)
    {
        return 0;
    }

    if (!IsWalkStepClear(pvObject))
    {
        return 0;
    }

    pvObject->bTravelDirection = 6;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        iAnimationGroup = ANIM_FIGHT_RUN;
        iSpeedByte = pvObject->pvFamily->Flags.bDrawnWalkSpeed;
    }
    else
    {
        if (pvObject->bTorchBurn != 0)
        {
            iAnimationGroup = ANIM_WALK_FORWARD_TORCH;
        }
        else
        {
            iAnimationGroup = ANIM_WALK;
        }

        iSpeedByte = pvObject->pvFamily->Flags.bWalkSpeed;
    }

    if (!AiAnimationGroupIsLoaded(pvObject, iAnimationGroup))
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    PlayAnimation(pvObject, iAnimationGroup, 0);

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
        && pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    bCharacterMovedForward1A4DFB = 1;

    iHeading = pvObject->recAngle.iY & 0x7FF;
    iSpeed = iSpeedByte << 8;

    if (iSpeed == 0)
    {
        iSpeed = (int)pvObject->pvFamily->Flags.bMoveSpeed >> 1;
    }

    iRunCounter = (pvObject->bMoveState >> 4) & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0xCF;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 4);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iHeading, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}

// Address: 0x0006B5FD
// Address: 0x0006B5FD
intptr_t WalkBackward(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnimationGroup;
    int iSpeedByte;
    int iSpeed;
    int iHeading;
    int iRunCounter;

    if (IsInDeepWater(pvObject))
    {
        return MoveBackward(pvObject, iScriptDepth);
    }

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject == pvPlayerObject && iPlayerState1A3875 == 1 && pvObject->bJumpState == 0
        && pvObject->bFallFlag == 0)
    {
        return 0;
    }

    if ((pvObject->bWeaponState != 0 && pvObject->bWeaponState != WEAPON_STATE_UNKNOWN_15)
        || pvObject->bJumpState != 0 || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0)
    {
        return 0;
    }

    if (IsBackStepClear(pvObject) == 0)
    {
        return 0;
    }

    pvObject->bTravelDirection = 7;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        iAnimationGroup = ANIM_FIGHT_BACKWARD;
        iSpeedByte = pvObject->pvFamily->Flags.bDrawnBackwardSpeed;
    }
    else
    {
        if (pvObject->bTorchBurn != 0)
        {
            iAnimationGroup = ANIM_WALK_BACKWARD_TORCH;
        }
        else
        {
            iAnimationGroup = ANIM_WALK_BACKWARD;
        }

        iSpeedByte = pvObject->pvFamily->Flags.bBackwardSpeed;
    }

    if (AiAnimationGroupIsLoaded(pvObject, iAnimationGroup) == 0)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    PlayAnimation(pvObject, iAnimationGroup, 0);

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
        && pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    bCharacterMovedBackward1A4DFC = TRUE;

    iHeading = (pvObject->recAngle.iY + 1024) & 0x7FF;
    iSpeed = iSpeedByte << 8;

    if (iSpeed == 0)
    {
        iSpeed = (int)pvObject->pvFamily->Flags.bBackwardRunSpeed >> 1;
    }

    iRunCounter = (pvObject->bMoveState >> 6) & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0x3F;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 6);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iHeading, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00068347
// Address: 0x00068347
int ScaleSpeedByFamilyType(ObjectRecord *pvObject, int iSpeed, int iRunCounter)
{
    LOG_INCOMPLETE_FUNCTION()

    switch (pvObject->pvFamily->Flags.bMoveSpeedType)
    {
        case 0:
            return iSpeed;

        case 1:
            switch (iRunCounter)
            {
                case 0:
                    return iSpeed >> 2;

                case 1:
                    return iSpeed / 3;

                case 2:
                    return iSpeed >> 1;
            }
            return iSpeed;

        case 2:
            switch (iRunCounter)
            {
                case 0:
                    return 0;

                case 1:
                    return (85 * iSpeed) >> 8;

                case 2:
                    return (170 * iSpeed) >> 8;
            }
            return iSpeed;

        case 3:
            if (iRunCounter >= 2)
            {
                return iSpeed >> 1;
            }
            return 0;
    }

    return iSpeed;
}

// Address: 0x00068455
// Address: 0x00068455
int RunCombatMoveForwardMeasure(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnimationGroup;
    int iSpeedByte;
    int iSpeed;
    int iRunCounter;

    if (pvObject->pvGateRecord != NULL || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0
        || pvObject->bWeaponState != 0
        || pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        return 0;
    }

    iRunCounter = (pvObject->bMoveState >> 4) & 3;
    if (iRunCounter < 3 && !IsForwardStepClear(pvObject))
    {
        return 0;
    }

    pvObject->bTravelDirection = 2;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        if (GetCombatField038(pvObject) == 4)
        {
            iAnimationGroup = ANIM_ATTACK_LUNGE;
            iSpeedByte = pvObject->pvFamily->Flags.bSidestepSpeed;
        }
        else
        {
            iAnimationGroup = ANIM_FIGHT_FORW;
            iSpeedByte = pvObject->pvFamily->Flags.bDrawnMoveSpeed;
        }
    }
    else
    {
        if (IsInDeepWater(pvObject))
        {
            iAnimationGroup = ANIM_SWIM_FORWARD;
        }
        else if (pvObject->bTorchBurn != 0)
        {
            iAnimationGroup = ANIM_RUN_TORCH;
        }
        else
        {
            iAnimationGroup = ANIM_RUN;
        }

        iSpeedByte = pvObject->pvFamily->Flags.bMoveSpeed;
    }

    PlayAnimation(pvObject, iAnimationGroup, 0);

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
        && pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    bCharacterMovedForward1A4DFB = 1;

    iSpeed = iSpeedByte << 8;

    if (IsInDeepWater(pvObject))
    {
        iSpeed >>= 1;
    }

    iRunCounter = (pvObject->bMoveState >> 4) & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0xCF;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 4);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        return (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
    }

    return iSpeed;
}

// Address: 0x0006872A
// Address: 0x0006872A
intptr_t MoveForward(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnimationGroup;
    int iSpeedByte;
    int iSpeed;
    int iHeading;
    int iRunCounter;

    if (pvObject->pvGateRecord != NULL || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0)
    {
        return 0;
    }

    iRunCounter = (pvObject->bMoveState >> 4) & 3;
    if (iRunCounter < 3 && !IsForwardStepClear(pvObject))
    {
        return 0;
    }

    pvObject->bTravelDirection = 2;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        if (GetCombatField038(pvObject) != COMBAT_MODE_NONE)
        {
            return 0;
        }

        iAnimationGroup = ANIM_FIGHT_FORW;
        iSpeedByte = pvObject->pvFamily->Flags.bDrawnMoveSpeed;
    }
    else
    {
        if (IsInDeepWater(pvObject))
        {
            if (!CanMoveForwardThroughDeepWater(pvObject))
            {
                return 0;
            }

            iAnimationGroup = ANIM_SWIM_FORWARD;
        }
        else if (pvObject->bTorchBurn != 0)
        {
            iAnimationGroup = ANIM_RUN_TORCH;
        }
        else
        {
            iAnimationGroup = ANIM_RUN;
        }

        iSpeedByte = pvObject->pvFamily->Flags.bMoveSpeed;
    }

    if (!AiAnimationGroupIsLoaded(pvObject, iAnimationGroup))
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    PlayAnimation(pvObject, iAnimationGroup, 0);

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
        && pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    bCharacterMovedForward1A4DFB = 1;

    iHeading = pvObject->recAngle.iY;
    iSpeed = iSpeedByte << 8;

    if (IsInDeepWater(pvObject))
    {
        iSpeed >>= 1;
    }

    iRunCounter = (pvObject->bMoveState >> 4) & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0xCF;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 4);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iHeading, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}

// Address: 0x0006E4AB
// Address: 0x0006E4AB
int IsForwardStepClear(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStepPosition;

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject->bAiType == 7 && (pvObject->pvFamily->Flags.bFlag01 & 1) == 0)
    {
        return 1;
    }

    recStepPosition.iZ = (recFrameTimingState1EEBF4.iFrameStepPublished * ((int)pvObject->pvFamily->Flags.bMoveSpeed << 8)) >> 9;
    recStepPosition.iY = 0;
    recStepPosition.iX = 0;
    RotateVectorByMatrix(&recStepPosition.iX, &recStepPosition.iY, &recStepPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recStepPosition.iX += pvObject->recPosition.iX;
    recStepPosition.iY += pvObject->recPosition.iY;
    recStepPosition.iZ += pvObject->recPosition.iZ;

    if (IsPositionCollided(pvObject, &recStepPosition.iX) != 1)
    {
        return 1;
    }

    pvObject->bMoveFlag1CE |= 2;
    return 0;
}

// Address: 0x0006E0E2
// Address: 0x0006E0E2
int IsWalkStepClear(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStepPosition;

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject->bAiType == 7 && (pvObject->pvFamily->Flags.bFlag01 & 1) == 0)
    {
        return 1;
    }

    recStepPosition.iZ = ((int)pvObject->pvFamily->Flags.bWalkSpeed << 8) + (pvObject->recSize.recMax.iZ << 8);
    recStepPosition.iY = 0;
    recStepPosition.iX = 0;
    RotateVectorByMatrix(&recStepPosition.iX, &recStepPosition.iY, &recStepPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recStepPosition.iX += pvObject->recPosition.iX;
    recStepPosition.iZ += pvObject->recPosition.iZ;
    recStepPosition.iY = pvObject->recPosition.iY;

    if (StepSphereIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ)
        && IsPositionCollided(pvObject, &recStepPosition.iX) != 1
        && StepPostCollideIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ))
    {
        return 1;
    }

    pvObject->bMoveFlag1CD |= 0x80;
    return 0;
}

// Address: 0x0006DE73
// Address: 0x0006DE73
int IsLeftStepClear(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStepPosition;

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject->bAiType == 7 && (pvObject->pvFamily->Flags.bFlag01 & 1) == 0)
    {
        return 1;
    }

    recStepPosition.iZ = 0;
    recStepPosition.iY = 0;
    recStepPosition.iX = ((int)pvObject->pvFamily->Flags.bStrafeSpeed << 8) + (pvObject->recSize.recMin.iX << 8);
    recStepPosition.iX = -recStepPosition.iX;
    RotateVectorByMatrix(&recStepPosition.iX, &recStepPosition.iY, &recStepPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recStepPosition.iX += pvObject->recPosition.iX;
    recStepPosition.iZ += pvObject->recPosition.iZ;
    recStepPosition.iY = pvObject->recPosition.iY;

    if (StepSphereIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ)
        && IsPositionCollided(pvObject, &recStepPosition.iX) != 1
        && StepPostCollideIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ))
    {
        return 1;
    }

    pvObject->bMoveFlag1CD |= 0x20;
    return 0;
}

// Address: 0x0006DFAC
// Address: 0x0006DFAC
int IsRightStepClear(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStepPosition;

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject->bAiType == 7 && (pvObject->pvFamily->Flags.bFlag01 & 1) == 0)
    {
        return 1;
    }

    recStepPosition.iZ = 0;
    recStepPosition.iY = 0;
    recStepPosition.iX = ((int)pvObject->pvFamily->Flags.bStrafeSpeed << 8) + (pvObject->recSize.recMax.iX << 8);
    RotateVectorByMatrix(&recStepPosition.iX, &recStepPosition.iY, &recStepPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recStepPosition.iX += pvObject->recPosition.iX;
    recStepPosition.iZ += pvObject->recPosition.iZ;
    recStepPosition.iY = pvObject->recPosition.iY;

    if (StepSphereIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ)
        && IsPositionCollided(pvObject, &recStepPosition.iX) != 1
        && StepPostCollideIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ))
    {
        return 1;
    }

    pvObject->bMoveFlag1CD |= 0x40;
    return 0;
}

// Address: 0x0006E372
// Address: 0x0006E372
int IsBackStepClear(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStepPosition;

    if (pvObject->pvGateRecord != NULL)
    {
        return 0;
    }

    if (pvObject->bAiType == 7 && (pvObject->pvFamily->Flags.bFlag01 & 1) == 0)
    {
        return 1;
    }

    recStepPosition.iX = 0;
    recStepPosition.iY = 0;
    recStepPosition.iZ = ((int)pvObject->pvFamily->Flags.bBackwardSpeed << 8) + (pvObject->recSize.recMin.iZ << 8);
    recStepPosition.iZ = -recStepPosition.iZ;
    RotateVectorByMatrix(&recStepPosition.iX, &recStepPosition.iY, &recStepPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recStepPosition.iX += pvObject->recPosition.iX;
    recStepPosition.iZ += pvObject->recPosition.iZ;
    recStepPosition.iY = pvObject->recPosition.iY;

    if (StepSphereIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ)
        && IsPositionCollided(pvObject, &recStepPosition.iX) != 1
        && StepPostCollideIsClear(pvObject, recStepPosition.iX, recStepPosition.iY, recStepPosition.iZ))
    {
        return 1;
    }

    pvObject->bMoveFlag1CE |= 1;
    return 0;
}

// Address: 0x0006EE3E
// Address: 0x0006EE3E
int CanMoveForwardThroughDeepWater(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStepPosition;
    int iSurface;

    if (!IsInDeepWater(pvObject))
    {
        return 1;
    }

    recStepPosition.iZ = 0;
    recStepPosition.iX = 0;

    switch (pvObject->bTravelDirection)
    {
        case 2:
        case 6:
            recStepPosition.iZ = 16384;
            break;

        case 3:
        case 7:
            recStepPosition.iZ = -16384;
            break;

        case 4:
            recStepPosition.iX = -16384;
            break;

        case 5:
            recStepPosition.iX = 16384;
            break;

        default:
            recStepPosition.iZ = 16384;
            break;
    }

    recStepPosition.iY = 0;
    RotateVectorByMatrix(&recStepPosition.iX, &recStepPosition.iY, &recStepPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recStepPosition.iX = (pvObject->recPosition.iX + recStepPosition.iX) >> 8;
    recStepPosition.iZ = (pvObject->recPosition.iZ + recStepPosition.iZ) >> 8;

    iSurface = ReadSurfaceAtPoint(recStepPosition.iX, recStepPosition.iZ);

    if (iSurface == 256 || iSurfaceState1FA8C0 != 10)
    {
        return 1;
    }

    return ClassifyScapeSlope(ScapeRayFromPoint(recStepPosition.iX, recStepPosition.iZ)) != 2;
}

// Address: 0x0006B155
// Address: 0x0006B155
int MoveCharacterInDirection(ObjectRecord *pvObject, char bDirectionCode, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;

    switch (bDirectionCode & 0x7F)
    {
        case 2:
        case 6:
        case 8:
        case 9:
        case 24:
            pvObject->bTravelDirection = 2;
            bCharacterMovedForward1A4DFB = TRUE;
            iAngle = pvObject->recAngle.iY & 0x7FF;
            pvObject->bMoveState |= 0x30;
            break;

        case 3:
        case 7:
            pvObject->bTravelDirection = 3;
            bCharacterMovedBackward1A4DFC = TRUE;
            iAngle = (pvObject->recAngle.iY + 1024) & 0x7FF;
            pvObject->bMoveState |= 0xC0;
            break;

        case 4:
            pvObject->bTravelDirection = 4;
            bCharacterMovedLeft1A4DF9 = TRUE;
            iAngle = (pvObject->recAngle.iY + 512) & 0x7FF;
            pvObject->bMoveState |= 0x03;
            break;

        case 5:
            pvObject->bTravelDirection = 5;
            bCharacterMovedRight1A4DFA = TRUE;
            iAngle = (pvObject->recAngle.iY - 512) & 0x7FF;
            pvObject->bMoveState |= 0x0C;
            break;

        default:
            return 0;
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        if (IsInDeepWater(pvObject))
        {
            iDistance >>= 1;
        }

        if (iDistance > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iDistance);
        }
    }

    return 0;
}

// Address: 0x0006E8FD
// Address: 0x0006E8FD
void BeginBounceAction(ObjectRecord *pvObject, ObjectRecord *pvActor)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL || pvActor == NULL)
    {
        return;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_START || pvObject->bWeaponState == WEAPON_STATE_BOUNCING_ARC)
    {
        return;
    }

    if (IsOnEdge(pvObject) || IsInDeepWater(pvObject))
    {
        return;
    }

    if (pvActor->pvFamily->Flags.bFlag62 == 0 || pvActor->pvAiAnimation == NULL
        || pvActor->pvAiAnimation->rgpAnimationGroup[ANIM_MISC1] == NULL)
    {
        return;
    }

    pvObject->pvUnknown0C = pvActor;
    PlayAnimation(pvActor, ANIM_MISC1, 0);
    pvObject->bFallFlag = 0;
    pvObject->bJumpState = 0;
    pvObject->bSlideFlag = 0;
    ResetAllAction(pvObject);
    pvObject->bWeaponState = WEAPON_STATE_BOUNCING_START;

    if (IsHoldingWeapon(pvObject))
    {
        PlayAnimation(pvObject, ANIM_FIGHT_LAND, 0);
    }
    else if (pvObject->bTorchBurn != 0)
    {
        PlayAnimation(pvObject, ANIM_LAND_TORCH, 0);
    }
    else
    {
        PlayAnimation(pvObject, ANIM_LAND, 0);
    }
}

// Address: 0x0006EA23
// Address: 0x0006EA23
int StepBounceAction(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvActor;
    int iHalfLastProgramCounter;
    int iVerticalDeceleration;
    int iDistance;

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FIRST + 4 || pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FIRST + 3)
    {
        return 1;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_LAST)
    {
        return 0;
    }

    pvActor = pvObject->pvUnknown0C;
    if (pvActor == NULL || pvActor->pvAiAnimation == NULL
        || pvActor->pvAiAnimation->rgpAnimationGroup[ANIM_MISC1] == NULL
        || pvActor->pvFamily->Flags.bFlag62 == 0)
    {
        pvObject->pvUnknown0C = NULL;
        pvObject->bWeaponState = 0;
        return 0;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_START)
    {
        iHalfLastProgramCounter = pvActor->pvAiAnimation->rgpAnimationGroup[ANIM_MISC1]->iLastProgramCounter / 2;
        if (pvActor->pvAiAnimation->iCurrentAnimation == ANIM_MISC1
            && pvActor->pvAiAnimation->bAnimationRanOut == 0
            && pvActor->pvAiAnimation->iProgramCounter < iHalfLastProgramCounter)
        {
            pvObject->bFallFlag = 0;
            pvObject->bJumpState = 0;
            pvObject->bSlideFlag = 0;
            ResetAllAction(pvObject);
            return 1;
        }

        pvObject->bWeaponState = WEAPON_STATE_BOUNCING_ARC;
        pvObject->iJumpTargetY1C2 = pvObject->pvFamily->Flags.bJumpHeight;
        pvObject->iJumpTargetY1C2 *= rgaiSwingRamp1A4BDA[0];
        pvObject->iJumpTargetY1C2 *= 16;
    }

    if (pvObject == pvPlayerObject && pvActor->pvFamily->Flags.bFlag64 != 0)
    {
        pvObject->recAngle.iY = (pvObject->recAngle.iY
                                 - (((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iRight) >> 8)
                                     - ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iLeft) >> 8)))
                                & 0x7FF;
    }

    iDistance = (128 - pvActor->pvFamily->Flags.bFlag63) << 8;
    iDistance = iDistance / 3;
    iDistance = (recFrameTimingState1EEBF4.iFrameStepPublished * iDistance) >> 8;
    OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, pvObject->recAngle.iY, iDistance);

    iVerticalDeceleration = 16 * (256 - pvActor->pvFamily->Flags.bFlag62);

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_ARC)
    {
        pvObject->recPosition.iY -= (recFrameTimingState1EEBF4.iFrameStepPublished * pvObject->iJumpTargetY1C2) >> 8;
        pvObject->iJumpTargetY1C2 -= (recFrameTimingState1EEBF4.iFrameStepPublished * iVerticalDeceleration) >> 8;
        if (pvObject->iJumpTargetY1C2 > 0)
        {
            if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
            {
                PlayAnimation(pvObject, ANIM_FIGHT_JUMP, 0);
            }
            else if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_TORCH, 0);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP, 0);
            }

            pvObject->bFallFlag = 0;
            pvObject->bJumpState = 0;
            pvObject->bSlideFlag = 0;
            ResetAllAction(pvObject);
            return 1;
        }

        pvObject->iJumpTargetY1C2 = pvObject->pvFamily->Flags.bJumpHeight * dwJumpHeightScale1A4C52
                                    + pvObject->recPosition.iY;
        pvObject->bJumpTimer1C6 = 30;
        pvObject->bFallFlag = 1;
        if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
        {
            if (GetAiAnimationGroup(pvObject) != ANIM_FIGHT_FALL_ATTACK)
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
        pvObject->bWeaponState = WEAPON_STATE_BOUNCING_FALL;
    }

    if (pvObject->bFallFlag == 0)
    {
        pvObject->bWeaponState = 0;
        pvObject->pvUnknown0C = NULL;
    }

    return 0;
}

// Address: 0x0006EF7D
// Address: 0x0006EF7D
intptr_t bounceobject(ObjectRecord *pvObject, int iDeceleration, int iSpeed, int bTurnFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvScriptObject;
    int iVerticalDeceleration;
    int iDistance;

    pvScriptObject = pvScriptObject16001D;

    if (ptrScriptRunHandle16000C == 0)
    {
        ptrScriptRunHandle16000C = 1;
        if (pvObject == NULL
            || pvScriptObject == NULL
            || pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FIRST + 3
            || pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FIRST + 4
            || IsOnEdge(pvObject) != 0
            || IsInDeepWater(pvObject) != 0)
        {
            return 0;
        }

        if (iDeceleration == 0)
        {
            return 0;
        }

        pvObject->bFallFlag = 0;
        pvObject->bJumpState = 0;
        pvObject->bSlideFlag = 0;
        ResetAllAction(pvObject);
        pvObject->bWeaponState = WEAPON_STATE_BOUNCING_FIRST + 3;
        if (IsHoldingWeapon(pvObject) != 0)
        {
            PlayAnimation(pvObject, ANIM_FIGHT_LAND, 0);
        }
        else if (pvObject->bTorchBurn != 0)
        {
            PlayAnimation(pvObject, ANIM_LAND_TORCH, 0);
        }
        else
        {
            PlayAnimation(pvObject, ANIM_LAND, 0);
        }
    }

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FIRST + 3)
    {
        if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_FIGHT_LAND
            && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_LAND_TORCH
            && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_LAND)
        {
            pvObject->bFallFlag = 0;
            pvObject->bJumpState = 0;
            pvObject->bSlideFlag = 0;
            ResetAllAction(pvObject);
            return 1;
        }

        pvObject->bWeaponState = WEAPON_STATE_BOUNCING_FIRST + 4;
        pvObject->iJumpTargetY1C2 = pvObject->pvFamily->Flags.bJumpHeight;
        pvObject->iJumpTargetY1C2 *= rgaiSwingRamp1A4BDA[0];
        pvObject->iJumpTargetY1C2 *= 16;
    }

    if (pvObject == pvPlayerObject && bTurnFlag != 0)
    {
        pvObject->recAngle.iY = (pvObject->recAngle.iY
                                 - (((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iRight) >> 8)
                                     - ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iLeft) >> 8)))
                                & 0x7FF;
    }

    iDistance = (128 - iSpeed) << 8;
    iDistance = iDistance / 3;
    iDistance = (recFrameTimingState1EEBF4.iFrameStepPublished * iDistance) >> 8;
    OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, pvObject->recAngle.iY, iDistance);

    iVerticalDeceleration = 16 * (256 - iDeceleration);

    if (pvObject->bWeaponState == WEAPON_STATE_BOUNCING_FIRST + 4)
    {
        pvObject->recPosition.iY -= (recFrameTimingState1EEBF4.iFrameStepPublished * pvObject->iJumpTargetY1C2) >> 8;
        pvObject->iJumpTargetY1C2 -= (recFrameTimingState1EEBF4.iFrameStepPublished * iVerticalDeceleration) >> 8;
        if (pvObject->iJumpTargetY1C2 > 0)
        {
            if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
            {
                PlayAnimation(pvObject, ANIM_FIGHT_JUMP, 0);
            }
            else if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_JUMP_TORCH, 0);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_JUMP, 0);
            }

            pvObject->bFallFlag = 0;
            pvObject->bJumpState = 0;
            pvObject->bSlideFlag = 0;
            ResetAllAction(pvObject);
        }
        else
        {
            pvObject->iJumpTargetY1C2 = pvObject->pvFamily->Flags.bJumpHeight * dwJumpHeightScale1A4C52
                                        + pvObject->recPosition.iY;
            pvObject->bJumpTimer1C6 = 30;
            pvObject->bFallFlag = 1;
            if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
            {
                if (GetAiAnimationGroup(pvObject) != ANIM_FIGHT_FALL_ATTACK)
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

            pvObject->bWeaponState = WEAPON_STATE_BOUNCING_LAST;
        }

        return 1;
    }

    if (pvObject->bFallFlag != 0)
    {
        return 1;
    }

    pvObject->bWeaponState = 0;
    return 0;
}


// Address: 0x00065683
// Address: 0x00065683
int IsPositionCollided(ObjectRecord *pvObject, int *piPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPostCollideHeight;
    int iHeadY;
    IntPoint recSegmentStart;
    IntPoint recSegmentEnd;
    IntPoint recBlockSegmentStart;
    IntPoint recBlockSegmentEnd;
    int bSecondSegment;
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
    int *piMapPositionBlock;
    IntPoint *precScapeRay;
    CollisionList *pvList;

    if ((pvObject->pvFamily->Flags.bFlag01 & 2) == 0
        || (pvObject == pvPlayerObject && iPlayerState1DE9EC != 0))
    {
        return 0;
    }

    iPostCollideHeight = recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    iHeadY = pvObject->recSize.recMax.iY + (piPosition[1] >> 8);
    recSegmentStart.iX = piPosition[0] >> 8;
    recSegmentStart.iY = iHeadY - iPostCollideHeight;
    recSegmentStart.iZ = piPosition[2] >> 8;
    recSegmentEnd.iX = recSegmentStart.iX;
    recSegmentEnd.iY = iHeadY + iPostCollideHeight;
    recSegmentEnd.iZ = recSegmentStart.iZ;

    piMapPositionBlock = GetMapPositionBlock(pvObject);
    if (piPosition[0] != piMapPositionBlock[0] || piPosition[2] != piMapPositionBlock[2])
    {
        recBlockSegmentStart.iX = piMapPositionBlock[0] >> 8;
        recBlockSegmentStart.iY = iHeadY - iPostCollideHeight;
        recBlockSegmentStart.iZ = piMapPositionBlock[2] >> 8;
        recBlockSegmentEnd.iX = recBlockSegmentStart.iX;
        recBlockSegmentEnd.iY = iHeadY + iPostCollideHeight;
        recBlockSegmentEnd.iZ = recBlockSegmentStart.iZ;
        bSecondSegment = 1;
    }
    else
    {
        bSecondSegment = 0;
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
            iHitDistance = abs(iFirstHitY - iHeadY);
            iSlopeClass = (int)(fltScapeHeight2009B4 - (float)iHeadY);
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
                iHitDistance = abs(iSecondHitY - iHeadY);
                iSlopeClass = (int)(fltScapeHeight2009B4 - (float)iHeadY);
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

    if (iSecondDistance == 9999999 && iFirstDistance == 9999999)
    {
        return 0;
    }

    iFirstSlopeClass = ClassifyScapeSlope(&recFirstNormal);
    iSecondSlopeClass = ClassifyScapeSlope(&recSecondNormal);
    if (iFirstSlopeClass == 4 && iSecondSlopeClass == 4)
    {
        return 0;
    }

    if (iFirstSlopeClass == 2 && iSecondSlopeClass == 2)
    {
        return 1;
    }

    return iFirstSlopeClass == 2;
}

// Address: 0x00063C05
// Address: 0x00063C05
int IsSegmentClear(int *piPositionStart, int *piPositionEnd)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSegmentStart;
    IntPoint recSegmentEnd;
    CollisionList *pvList;
    int iListIndex;

    recSegmentStart.iX = piPositionStart[0] >> 8;
    recSegmentStart.iY = piPositionStart[1] >> 8;
    recSegmentStart.iZ = piPositionStart[2] >> 8;
    recSegmentEnd.iX = piPositionEnd[0] >> 8;
    recSegmentEnd.iY = piPositionEnd[1] >> 8;
    recSegmentEnd.iZ = piPositionEnd[2] >> 8;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSegmentStart.iX, &recSegmentEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            return FALSE;
        }
    }

    return TRUE;
}

// Address: 0x00065B30
// Address: 0x00065B30
void StepObjectOntoWorldSurface(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPointZX recPosition;
    int iScapeHeight;
    int iHeadHeight;
    int *piMapPositionBlock;

    if (bWorldSystemOpen1A3671 == 0)
    {
        return;
    }

    piMapPositionBlock = GetMapPositionBlock(pvObject);
    recPosition.fltZ = (float)(piMapPositionBlock[2] >> 8);
    recPosition.fltX = (float)(piMapPositionBlock[0] >> 8);
    iScapeHeight = (int)ScapeHeightAtPoint(recPosition.fltX, recPosition.fltZ);
    iHeadHeight = (piMapPositionBlock[1] >> 8) + pvObject->recSize.recMax.iY;
    if (iScapeHeight < iHeadHeight
        && abs(iHeadHeight - iScapeHeight) > recSystemPostCollideHeights1A36F2.iPostCollideHeight >> 1)
    {
        pvObject->recPosition.iX = pvObject->iPositionX3;
        pvObject->recPosition.iY = pvObject->iPositionY3;
        pvObject->recPosition.iZ = pvObject->iPositionZ3;
        pvObject->bMoveState = 0;
        LandObject(pvObject);
    }
}

// Address: 0x0006607A
// Address: 0x0006607A
int GetHeadingAngleToTargetPosition(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPositionBlock;
    int *piMapTargetPositionBlock;

    piMapPositionBlock = GetMapPositionBlock(pvObject);
    piMapTargetPositionBlock = GetMapTargetPositionBlock(pvObject);
    if (piMapPositionBlock[0] == piMapTargetPositionBlock[0]
        && piMapPositionBlock[2] == piMapTargetPositionBlock[2])
    {
        return GetAngleTripleOfObject(pvObject)->iY;
    }

    return -AngleFromPositionDelta(piMapPositionBlock[0] - piMapTargetPositionBlock[0],
        piMapPositionBlock[2] - piMapTargetPositionBlock[2]) & 0x7FF;
}

// Address: 0x00066515
// Address: 0x00066515
int IsObjectPushoutNeeded(ObjectRecord *pvObject, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord recSphereRecord;
    IntPoint recPosition;
    int bCollided;
    int iListIndex;
    CollisionList *pvList;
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
        return FALSE;
    }

    recPosition.iX = 0;
    recPosition.iY = (pvObject->recSize.recMax.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight
        - iDistance) << 8;
    recPosition.iZ = -14336;
    RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, pvObject->recAnimation.rgfltMatrix2C);

    recSphereRecord.recAngle.iZ = 0;
    recSphereRecord.recAngle.iY = 0;
    recSphereRecord.recAngle.iX = 0;
    recSphereRecord.iNumberOfSpheres = 1;
    recSphereRecord.rgSphere[0].fSize = (float)iDistance;
    recSphereRecord.rgSphere[0].recCentre.fltZ = 0.0f;
    recSphereRecord.rgSphere[0].recCentre.fltY = 0.0f;
    recSphereRecord.rgSphere[0].recCentre.fltX = 0.0f;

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

    bCollided = FALSE;
    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSphereRecord, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            bCollided = TRUE;
            break;
        }
    }

    if (bCollided == 0)
    {
        return FALSE;
    }

    if (pvObject == pvPlayerObject)
    {
        DebugPrint5E89E("PLAYER PUSHOUT CHECK");
    }

    return TRUE;
}

// Address: 0x00063AEA
// Address: 0x00063AEA
int StepSphereIsClear(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSphereRecord;
    CollisionList *pvList;
    int iListIndex;

    pvSphereRecord = GetCollideSphereOfObject(pvObject);
    pvSphereRecord->recPosition.fltX = (float)(iPositionX >> 8);
    pvSphereRecord->recPosition.fltY = (float)(iPositionY >> 8);
    pvSphereRecord->recPosition.fltZ = (float)(iPositionZ >> 8);
    pvSphereRecord->recAngle = pvObject->recAngle;
    BuildCameraMatrix(pvSphereRecord->recAngle.iX, pvSphereRecord->recAngle.iY, pvSphereRecord->recAngle.iZ,
        rgfltCollisionMatrix2BF95C);
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            pvSphereRecord, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            return 0;
        }
    }

    return 1;
}

// Address: 0x000612BD
// Address: 0x000612BD
int GetJumpRiseHeight(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHeight = (iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4 + 2) * rgaiSwingRamp1A4BDA[0]
                  * pvObject->pvFamily->Flags.bJumpHeight;
    int iHeightLimit = (recSystemPostCollideHeights1A36F2.iPostCollideHeight << 9) - 256;

    if (iHeight > iHeightLimit)
    {
        return iHeightLimit;
    }

    return iHeight;
}

// Address: 0x000611D2
// Address: 0x000611D2
void ApplyJumpHeightMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHeight;
    int iHeightLimit = (recSystemPostCollideHeights1A36F2.iPostCollideHeight << 9) - 256;

    if (pvObject->b3DArtObject == FALSE && pvObject->pvAiAnimation != NULL
        && pvObject->pvAiAnimation->bUnknownB != 0)
    {
        return;
    }

    if (pvObject->bJumpTimer1C6 > 0)
    {
        iHeight = -(rgaiSwingRamp1A4BDA[pvObject->bJumpTimer1C6] * pvObject->pvFamily->Flags.bJumpHeight);

        if (iHeight > iHeightLimit)
        {
            iHeight = iHeightLimit;
        }

        iHeight += pvObject->iJumpTargetY1C2;
        pvObject->bJumpTimer1C6 -= iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4;
        pvObject->recPosition.iY = iHeight;
    }
    else
    {
        pvObject->recPosition.iY += GetJumpRiseHeight(pvObject);
    }
}

// Address: 0x000610B2
// Address: 0x000610B2
void ApplyArtObjectJumpHeightMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->b3DArtObject != FALSE || pvObject->pvAiAnimation == NULL
        || pvObject->pvAiAnimation->bUnknownB == 0)
    {
        pvObject->recPosition.iY = pvObject->iJumpTargetY1C2
            - rgaiSwingRamp1A4BDA[pvObject->bJumpTimer1C6] * pvObject->pvFamily->Flags.bJumpHeight;
        pvObject->bJumpTimer1C6 += iUnknown1A4D02 + recFrameRateState1A461C.iUnknown4;

        if (rgaiSwingRamp1A4BDA[pvObject->bJumpTimer1C6] >= 256)
        {
            pvObject->bFallFlag = pvObject->bJumpState;

            if ((pvObject->bJumpState & 0x80) != 0 && pvObject->bTorchBurn == 0)
            {
                SetAiAnimation(pvObject, ANIM_FALL_UP_ARMS, 0);
            }

            pvObject->bJumpState = 0;
        }
    }
}

// Address: 0x00047A2D
// Address: 0x00047A2D
void StartPannedSoundEffect(int *piPosition, int iEffectNumber, int iVolumeBase, int iRateOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPan = GetSoundPan(piPosition);
    int iVolumeOffset = GetSoundVolume(piPosition, iVolumeBase);
    int iHandle;

    if (iVolumeOffset == 0)
    {
        return;
    }

    iHandle = GetSoundEffectHandle(iEffectNumber, iRateOffset, iVolumeOffset, iPan);
    SetSampleVolume(iHandle, iVolumeOffset);
    SetSamplePan(iHandle, iPan);
}

// Address: 0x00047AA5
// Address: 0x00047AA5
int StartPannedSoundEffectAndAnswerHandle(int *piPosition, int iEffectNumber, int iVolumeBase, int iRateOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPan = GetSoundPan(piPosition);
    int iVolumeOffset = GetSoundVolume(piPosition, iVolumeBase);
    int iHandle;

    if (iVolumeOffset == 0)
    {
        return -1;
    }

    SetFirstSoundEffectHandle(4);
    iHandle = GetSoundEffectHandle(iEffectNumber, iRateOffset, iVolumeOffset, iPan);
    SetFirstSoundEffectHandle(SOUND_EFFECT_SEARCH_START_INDEX);
    SetSampleVolume(iHandle, iVolumeOffset);
    SetSamplePan(iHandle, iPan);

    return iHandle;
}

// Address: 0x0004524E
// Address: 0x0004524E
int GetMapDistanceBetweenObjects(ObjectRecord *pvObjectA, ObjectRecord *pvObjectB)
{
    LOG_INCOMPLETE_FUNCTION()

    int *precPositionB = GetMapPositionBlock(pvObjectB);
    int *precPositionA = GetMapPositionBlock(pvObjectA);

    return Distance(precPositionB[0] - precPositionA[0], precPositionB[1] - precPositionA[1],
                    precPositionB[2] - precPositionA[2]);
}

// Address: 0x000452B2
// Address: 0x000452B2
int GetMapPlanDistanceBetweenObjects(ObjectRecord *pvObjectA, ObjectRecord *pvObjectB)
{
    LOG_INCOMPLETE_FUNCTION()

    int *precPositionB = GetMapPositionBlock(pvObjectB);
    int *precPositionA = GetMapPositionBlock(pvObjectA);

    return Distance(precPositionB[0] - precPositionA[0], 0, precPositionB[2] - precPositionA[2]);
}

// Address: 0x00061335
// Address: 0x00061335
void SurfaceAround(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSphereRecord;
    CollisionList *pvList;
    IncompleteSurfaceUnderBlock *pvSurfaceRecord;
    int iNumberOfSpheres;
    int iListIndex;
    int iEntryIndex;

    pvSurfaceRecord = rgrecSurfaceAround1EF8EC;
    pvSphereRecord = GetCollideSphereOfObject(pvObject);
    Log("GENERAL.LOG", "SurfaceAround( %p ) Entry", pvObject);
    iNumberOfSpheres = pvSphereRecord->iNumberOfSpheres;
    StoreMapPositionOfObject(pvObject);
    iSurfaceAroundCount1EFBFC = 0;

    if (pvSphereRecord != NULL)
    {
        BuildCameraMatrix(pvSphereRecord->recAngle.iX, pvSphereRecord->recAngle.iY, pvSphereRecord->recAngle.iZ,
            rgfltCollisionMatrix2BF95C);
        pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

        for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
        {
            if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
            {
                continue;
            }

            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                pvSphereRecord, 0);
            if (pvList == NULL || pvList == (CollisionList *)-1)
            {
                continue;
            }

            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                pvSurfaceRecord->ptrSurfaceBlock = rgptrCollisionListIndex1DDCD8[iListIndex];
                pvSurfaceRecord->recSurfaceNormal = pvList->rgEntry[iEntryIndex].recNormal;
                pvSurfaceRecord->bSurfaceReadClass = rgbPreCollideType1DD8D8[iListIndex];
                pvSurfaceRecord->bSurfaceSlopeClass = (unsigned char)ClassifyScapeSlope(&pvSurfaceRecord->recSurfaceNormal);
                pvSurfaceRecord->ptrPreCollideFirstObject = (intptr_t)rgpvPreCollideFirstObject1DD998[iListIndex];

                if (pvObject == pvPlayerObject)
                {
                    AddPlayerCollideObject(rgpvPreCollideFirstObject1DD998[iListIndex]);
                    AddPlayerCollideStaticObject(rgpvPreCollideFirstObject1DD998[iListIndex]);
                }

                pvSurfaceRecord++;
                iSurfaceAroundCount1EFBFC++;
                if (iSurfaceAroundCount1EFBFC >= 16)
                {
                    pvSphereRecord->iNumberOfSpheres = (short)iNumberOfSpheres;
                    Log("GENERAL.LOG", "SurfaceAround( %p ) Exit, maximum surfaces reached", pvObject);
                    return;
                }
            }
        }
    }

    if (iUnknown1A4D2B == 1)
    {
        pvSurfaceRecord->ptrSurfaceBlock = 0;
        pvSurfaceRecord->recSurfaceNormal.iX = recUnknownTriple1EFBEC.iUnknown0;
        pvSurfaceRecord->recSurfaceNormal.iY = recUnknownTriple1EFBEC.iUnknown4;
        pvSurfaceRecord->recSurfaceNormal.iZ = recUnknownTriple1EFBEC.iUnknown8;
        pvSurfaceRecord->bSurfaceReadClass = 0x40;
        pvSurfaceRecord->bSurfaceSlopeClass = 1;
        pvSurfaceRecord->ptrPreCollideFirstObject = 0;
        pvSurfaceRecord++;
        iSurfaceAroundCount1EFBFC++;
    }

    Log("GENERAL.LOG", "SurfaceAround( %p ) Exit, total of %d surfaces collected", pvObject,
        iSurfaceAroundCount1EFBFC);
}

// Address: 0x00061582
// Address: 0x00061582
int SurfaceUnder(ObjectRecord *pvObject, int iHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    int bDeepWaterState;
    int iSurfaceType;
    IntPoint *precTowardPosition;
    int iRandom;

    bDeepWaterState = pvObject->bDeepWaterState;
    MarkSurfaceSlopeUnder(pvObject);
    if (recCollide2MeasureState1A4D47.iLandMark != 0)
    {
        pvObject->recPosition.iX = pvObject->iPositionX3;
        pvObject->recPosition.iY = pvObject->iPositionY3;
        pvObject->recPosition.iZ = pvObject->iPositionZ3;
        pvObject->bMoveState = 0;
        LandObject(pvObject);
    }

    Log("GENERAL.LOG", "SurfaceUnder( %p, %d ) Entry", pvObject, iHeight);
    iUnknown1EFBF8 = iHeight;
    iSurfaceType = MeasureSurfaceUnder(pvObject, iHeight);
    Log("GENERAL.LOG", "SurfaceUnder( %p, %d ) Exit, final surface type %d", pvObject, iHeight, iSurfaceType);

    if (pvObject == pvPlayerObject)
    {
        recPlayerSurfaceUnderBlock1DEA42 = recSurfaceUnderBlock1EFC18;
        if ((recSurfaceUnderBlock1EFC18.bFlag01C & 4) != 0)
        {
            iPlayerState1DE9EC = 12;
        }
    }

    if ((pvObject->pvFamily->Flags.bFlag01 & 4) == 0)
    {
        return iSurfaceType;
    }

    if (ReadObjectSurfaceState(pvObject, &recSurfaceUnderBlock1EFC18) == bDeepWaterState
        || pvObject != pvPlayerObject)
    {
        return iSurfaceType;
    }

    if (IsInWater(pvObject) || (bDeepWaterState >= 1 && bDeepWaterState <= 4))
    {
        if (IsInDeepWater(pvObject) != 0)
        {
            SetAiAnimation(pvObject, (pvObject->bTravelDirection == 6 || pvObject->bTravelDirection == 2) ? 142 : 143, 0);
        }
        else if (bDeepWaterState == 4 || bDeepWaterState == 2)
        {
            if (pvObject->bTravelDirection == 6 || pvObject->bTravelDirection == 2)
            {
                SetAiAnimation(pvObject, pvObject->bTorchBurn ? 30 : 18, 0);
            }
            else
            {
                SetAiAnimation(pvObject, pvObject->bTorchBurn ? 23 : 19, 0);
            }
        }

        precTowardPosition = OffsetPositionTowardCamera(&pvObject->recPosition, 2048);
        AddFlatEffect(pvObject,
                      precTowardPosition->iX,
                      recSurfaceUnderBlock1EFC18.iSurfaceHeight + (pvObject->recSize.recMax.iY << 8) + 1536,
                      precTowardPosition->iZ,
                      0,
                      9472,
                      1);
        iRandom = GetLimitedRandomNumber(64) - 32;
        if (IsInWater(pvObject) && (bDeepWaterState < 1 || bDeepWaterState > 4 || IsInDeepWater(pvObject) != 0))
        {
            sound(pvObject, 71, 0, iRandom);
        }
        else
        {
            sound(pvObject, 70, 0, iRandom);
        }
    }
    else if (IsInLava(pvObject) || bDeepWaterState == 5)
    {
        precTowardPosition = OffsetPositionTowardCamera(&pvObject->recPosition, 2048);
        AddFlatEffect(pvObject,
                      precTowardPosition->iX,
                      recSurfaceUnderBlock1EFC18.iSurfaceHeight + (pvObject->recSize.recMax.iY << 8) + 1536,
                      precTowardPosition->iZ,
                      0,
                      9600,
                      1);
    }

    return iSurfaceType;
}

// Address: 0x000618B8
// Address: 0x000618B8
int MeasureSurfaceUnder(ObjectRecord *pvObject, int iHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSegmentStart;
    IntPoint recSegmentEnd;
    SphereRecord recSphereRecord;
    CollisionList *pvList;
    int iHeadHeight;
    int iBestDistance;
    unsigned int dwHitDistance;
    int iHitHeight;
    int iSlopeClass;
    int iCentreHeight;
    int iListIndex;
    int iEntryIndex;
    IntPoint *precScapeRay;
#if defined(PORTED)
    int *pvColorKeySource;
    int iColorKey;
#endif

    iHeadHeight = pvObject->recSize.recMax.iY;
    iBestDistance = 0x10000;
    StoreMapPositionOfObject(pvObject);
    recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_NONE;
    recSegmentStart.iX = recMapPosition1BB28C.iX;
    recSegmentEnd.iX = recMapPosition1BB28C.iX;
    recSegmentStart.iZ = recMapPosition1BB28C.iZ;
    recSegmentEnd.iZ = recMapPosition1BB28C.iZ;
    recSegmentStart.iY = recMapPosition1BB28C.iY + iHeadHeight - iHeight;
    recSegmentEnd.iY = recMapPosition1BB28C.iY + iHeadHeight + iHeight;

    if (bWorldSystemOpen1A3671 != 0)
    {
        precScapeRay = ScapeRayFromPoint(recSegmentStart.iX, recSegmentStart.iZ);
        if ((float)recSegmentStart.iY > fltScapeHeight2009B4
            || (float)recSegmentEnd.iY >= fltScapeHeight2009B4)
        {
            if ((float)recSegmentStart.iY > fltScapeHeight2009B4)
            {
                iBestDistance = 0xFFFF;
            }
            else
            {
                iBestDistance = ((int)fltScapeHeight2009B4 - recSegmentStart.iY) * (0x1000000 / (2 * iHeight)) >> 8;
            }

            iHitHeight = (int)fltScapeHeight2009B4;
            recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = 0;
            recSurfaceUnderBlock1EFC18.recSurfaceNormal.iX = precScapeRay->iX;
            recSurfaceUnderBlock1EFC18.recSurfaceNormal.iY = precScapeRay->iY;
            recSurfaceUnderBlock1EFC18.recSurfaceNormal.iZ = precScapeRay->iZ;
            recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_OBJECT_POSITION;
            recSurfaceUnderBlock1EFC18.bFlag01C = 0;
            recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = (unsigned char)ClassifyScapeSlope(precScapeRay);
            recSurfaceUnderBlock1EFC18.wSurfaceColorKey = (int16_t)ReadWorldSurfaceCellAtPoint(recSegmentStart.iX,
                recSegmentStart.iZ);
            if (recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass == 2 && (pvObject->pvFamily->Flags.bFlag01 & 2) == 0)
            {
                recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = 4;
            }
        }
    }

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSegmentStart.iX, &recSegmentEnd.iX, 0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
        {
            iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
            if (iSlopeClass != 4 && iSlopeClass != 2)
            {
                continue;
            }

            dwHitDistance = pvList->rgEntry[iEntryIndex].dwDistance;
            if (dwHitDistance > (unsigned int)iBestDistance)
            {
                continue;
            }

            iBestDistance = (int)dwHitDistance;
            iHitHeight = pvList->rgEntry[iEntryIndex].recPosition.iY;
            recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = rgptrCollisionListIndex1DDCD8[iListIndex];
            recSurfaceUnderBlock1EFC18.recSurfaceNormal = pvList->rgEntry[iEntryIndex].recNormal;
            recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_MEASURED_HEIGHT;
            recSurfaceUnderBlock1EFC18.bFlag01C = rgbPreCollideFirstFlag1DD958[iListIndex];
            recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = (unsigned char)iSlopeClass;
#if defined(PORTED)
            pvColorKeySource = (int *)(intptr_t)pvList->rgEntry[iEntryIndex].recNormal.iX + 1;
            if ((uintptr_t)pvColorKeySource < (uintptr_t)&rec3dfxTextureList2CA2C4.rgRecords[0]
                || (uintptr_t)pvColorKeySource > (uintptr_t)&rec3dfxTextureList2CA2C4.rgRecords[FXTEX_RECORD_COUNT - 1])
            {
                iColorKey = 0;
            }
            else
            {
                iColorKey = GetTextureRecordPaletteColorKey(*pvColorKeySource);
            }
            recSurfaceUnderBlock1EFC18.wSurfaceColorKey = (int16_t)iColorKey;
#else
            recSurfaceUnderBlock1EFC18.wSurfaceColorKey = (int16_t)GetTextureRecordPaletteColorKey(
                *(int *)((char *)(intptr_t)pvList->rgEntry[iEntryIndex].recNormal.iX + 2));
#endif
            if (recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass == 2 && (pvObject->pvFamily->Flags.bFlag01 & 2) == 0)
            {
                recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = 4;
            }

            if (pvObject == pvPlayerObject)
            {
                AddPlayerCollideObject(rgpvPreCollideFirstObject1DD998[iListIndex]);
            }

            pvObject->pvCollideObject1D4 = rgpvPreCollideFirstObject1DD998[iListIndex];
            pvObject->pvCollideBlock1D8 = (struct ObjectRecord *)rgptrCollisionListIndex1DDCD8[iListIndex
                + COLLISION_PRECOLLIDE_MAX];
        }
    }

    iUnknown1A4D17 = 0;
    iUnknown1A4D1B = 0;

    if (iBestDistance != 0x10000)
    {
        recSurfaceUnderBlock1EFC18.iSurfaceHeight = iSystemStandingHeight + ((iHitHeight - iHeadHeight) << 8);
        return recSurfaceUnderBlock1EFC18.iSurfaceHeight;
    }

    if (pvObject != pvPlayerObject)
    {
        recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = 0;
        recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_NONE;
        recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = 0;
        recSurfaceUnderBlock1EFC18.iSurfaceHeight = 0xF8000000;
        return 0xF8000000;
    }

    recSphereRecord.recPosition.fltX = (float)((pvObject->recPosition.iX >> 8) + pvObject->recSize.recCenter.iX);
    recSphereRecord.recPosition.fltZ = (float)((pvObject->recPosition.iZ >> 8) + pvObject->recSize.recCenter.iZ);
    recSphereRecord.recAngle.iZ = 0;
    recSphereRecord.recAngle.iY = 0;
    recSphereRecord.recAngle.iX = 0;
    recSphereRecord.iNumberOfSpheres = 1;

    if (pvObject == pvPlayerObject)
    {
        iCentreHeight = (pvObject->recPosition.iY >> 8) + pvObject->recSize.recCenter.iY
            + pvObject->recSize.recMax.iY - 3;
        recSphereRecord.recPosition.fltY = (float)iCentreHeight;
        if (iPlayerState1DE9EC != 0)
        {
            recSphereRecord.rgSphere[0].fSize = 14.0f;
        }
        else
        {
            recSphereRecord.rgSphere[0].fSize = 10.0f;
        }
    }
    else
    {
        iCentreHeight = (pvObject->recPosition.iY >> 8) + pvObject->recSize.recCenter.iY
            + pvObject->recSize.recMax.iY - 10;
        recSphereRecord.recPosition.fltY = (float)iCentreHeight;
        recSphereRecord.rgSphere[0].fSize = 20.0f;
    }

    recSphereRecord.rgSphere[0].recCentre.fltZ = 0.0f;
    recSphereRecord.rgSphere[0].recCentre.fltY = 0.0f;
    recSphereRecord.rgSphere[0].recCentre.fltX = 0.0f;

    rgfltCollisionMatrix2BF95C[0] = 1.0f;
    rgfltCollisionMatrix2BF95C[1] = 0.0f;
    rgfltCollisionMatrix2BF95C[2] = 0.0f;
    rgfltCollisionMatrix2BF95C[3] = 0.0f;
    rgfltCollisionMatrix2BF95C[4] = 1.0f;
    rgfltCollisionMatrix2BF95C[5] = 0.0f;
    rgfltCollisionMatrix2BF95C[6] = 0.0f;
    rgfltCollisionMatrix2BF95C[7] = 0.0f;
    rgfltCollisionMatrix2BF95C[8] = 1.0f;
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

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
            iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
            if (iSlopeClass == 1)
            {
                continue;
            }

            recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = rgptrCollisionListIndex1DDCD8[iListIndex];
            recSurfaceUnderBlock1EFC18.recSurfaceNormal = pvList->rgEntry[iEntryIndex].recNormal;
            recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_MEASURED_HEIGHT;
            recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = (unsigned char)iSlopeClass;
            recSurfaceUnderBlock1EFC18.bFlag01C = rgbPreCollideFirstFlag1DD958[iListIndex];
            if (recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass == 2 && (pvObject->pvFamily->Flags.bFlag01 & 2) == 0)
            {
                recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = 4;
            }

            recSurfaceUnderBlock1EFC18.iSurfaceHeight = pvObject->recPosition.iY;
            pvObject->pvCollideObject1D4 = rgpvPreCollideFirstObject1DD998[iListIndex];
            pvObject->pvCollideBlock1D8 = (struct ObjectRecord *)rgptrCollisionListIndex1DDCD8[iListIndex
                + COLLISION_PRECOLLIDE_MAX];
#if defined(PORTED)
            pvColorKeySource = (int *)(intptr_t)pvList->rgEntry[iEntryIndex].recNormal.iX + 1;
            if ((uintptr_t)pvColorKeySource < (uintptr_t)&rec3dfxTextureList2CA2C4.rgRecords[0]
                || (uintptr_t)pvColorKeySource > (uintptr_t)&rec3dfxTextureList2CA2C4.rgRecords[FXTEX_RECORD_COUNT - 1])
            {
                iColorKey = 0;
            }
            else
            {
                iColorKey = GetTextureRecordPaletteColorKey(*pvColorKeySource);
            }
            recSurfaceUnderBlock1EFC18.wSurfaceColorKey = (int16_t)iColorKey;
#else
            recSurfaceUnderBlock1EFC18.wSurfaceColorKey = (int16_t)GetTextureRecordPaletteColorKey(
                *(int *)((char *)(intptr_t)pvList->rgEntry[iEntryIndex].recNormal.iX + 2));
#endif
            return pvObject->recPosition.iY;
        }
    }

    if (iBestDistance == 0x10000)
    {
        recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = 0;
        recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_NONE;
        recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = 0;
        recSurfaceUnderBlock1EFC18.iSurfaceHeight = 0xF8000000;
    }
    else
    {
        recSurfaceUnderBlock1EFC18.iSurfaceHeight = iSystemStandingHeight + ((iHitHeight - iHeadHeight) << 8);
    }

    return recSurfaceUnderBlock1EFC18.iSurfaceHeight;
}

// Address: 0x00064EE6
// Address: 0x00064EE6
int IsModelStepClear(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord recSphere;
    CollisionList *pvList;
    int iSurfaceHeight;
    int iListIndex;
    int iHitIndex;

    if (pvObject->b3DArtObject == 0)
    {
        return StepSphereIsClear(pvObject, pvObject->recPosition.iX, pvObject->recPosition.iY,
            pvObject->recPosition.iZ);
    }

    recSphere.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
    recSphere.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
    recSphere.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
    recSphere.recAngle = pvObject->recAngle;
    recSphere.iNumberOfSpheres = 1;
    recSphere.rgSphere[0].fSize = pvObject->pv3DArtFrame->fRadius;
    recSphere.rgSphere[0].recCentre.fltX = 0.0f;
    recSphere.rgSphere[0].recCentre.fltY = 0.0f;
    recSphere.rgSphere[0].recCentre.fltZ = 0.0f;
    BuildCameraMatrix(recSphere.recAngle.iX, recSphere.recAngle.iY, recSphere.recAngle.iZ,
        rgfltCollisionMatrix2BF95C);
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSphere, 0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iHitIndex = 0; iHitIndex < pvList->iHitCount; iHitIndex++)
        {
            if (ClassifyScapeSlope(&pvList->rgEntry[iHitIndex].recNormal) != 4)
            {
                return FALSE;
            }
        }
    }

    iSurfaceHeight = SurfaceUnder(pvObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight);
    if (iSurfaceHeight != 0xF8000000 && recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass != 2
        && bStandsOnLava1A6E0A != 1)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x001A4C52
// Address: 0x001A4C52
int dwJumpHeightScale1A4C52 = 256;

// Address: 0x00064725
// Address: 0x00064725
void LandObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        return;
    }

    if (IsBouncing(pvObject) != FALSE || pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE)
    {
        pvObject->bJumpState = 1;
        pvObject->bWeaponState = 0;
        memset(&pvObject->iUnknown15C, 0, 12);
    }

    if (pvObject->bJumpState != 0)
    {
        pvObject->bMoveFlag1CE |= 0x10;
        pvObject->bFallFlag = (unsigned char)((pvObject->bJumpState & 0x80) | 1);
        pvObject->bJumpState = 0;
        pvObject->iJumpTargetY1C2 = pvObject->pvFamily->Flags.bJumpHeight * dwJumpHeightScale1A4C52
            + pvObject->recPosition.iY;
        pvObject->bJumpTimer1C6 = 30;
        if ((pvObject->bFallFlag & 0x80) == 0)
        {
            if (IsHoldingWeapon(pvObject) != FALSE)
            {
                if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_FIGHT_FALL_ATTACK)
                {
                    SetAiAnimation(pvObject, ANIM_FIGHT_FALL, 0);
                }
            }
            else
            {
                SetAiAnimation(pvObject, ANIM_FALL, 0);
            }
        }
        else
        {
            SetAiAnimation(pvObject, ANIM_FALL_UP_ARMS, 0);
        }
    }
    else if (pvObject->bFallFlag != 0)
    {
        pvObject->bMoveFlag1CE |= 0x20;
        pvObject->bFallFlag = (unsigned char)((pvObject->bFallFlag & 0x80) | 1);
    }
}

// Address: 0x00064094
// Address: 0x00064094
int StepPostCollideIsClear(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSavedPosition;
    int iSurfaceType;

    recSavedPosition = pvObject->recPosition;
    pvObject->recPosition.iX = iPositionX;
    pvObject->recPosition.iY = iPositionY;
    pvObject->recPosition.iZ = iPositionZ;
    iSurfaceType = SurfaceUnder(pvObject, recSystemPostCollideHeights1A36F2.iPostCollideHeight);
    pvObject->recPosition = recSavedPosition;

    if ((pvObject->pvFamily->Flags.bFlag01 & 2) != 0 && recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass == 2)
    {
        return FALSE;
    }

    if (iSurfaceType == 0xF8000000 || bStandsOnLava1A6E0A == 1)
    {
        return FALSE;
    }

    return TRUE;
}

// Address: 0x0006414C
// Address: 0x0006414C
void AddPlayerCollideObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iListIndex;

    if (pvObject == NULL || iPlayerCollideObjectCount1EFC0C > 16)
    {
        return;
    }

    for (iListIndex = 0; iListIndex < iPlayerCollideObjectCount1EFC0C; iListIndex++)
    {
        if (rgpvPlayerCollideObject1EFABC[iListIndex] == pvObject)
        {
            return;
        }
    }

    rgpvPlayerCollideObject1EFABC[iPlayerCollideObjectCount1EFC0C] = pvObject;
    iPlayerCollideObjectCount1EFC0C++;
}

// Address: 0x000641BE
// Address: 0x000641BE
void AddPlayerCollideStaticObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iListIndex;

    if (pvObject == NULL || iPlayerCollideStaticCount1EFC14 > 32)
    {
        return;
    }

    for (iListIndex = 0; iListIndex < iPlayerCollideStaticCount1EFC14; iListIndex++)
    {
        if (rgpvPlayerCollideStatic1EFB3C[iListIndex] == pvObject)
        {
            return;
        }
    }

    rgpvPlayerCollideStatic1EFB3C[iPlayerCollideStaticCount1EFC14] = pvObject;
    iPlayerCollideStaticCount1EFC14++;
}

// Address: 0x00068A0D
// Address: 0x00068A0D
intptr_t MoveBackward(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iSpeed;
    int iAnimationGroup;
    int iSpeedByte;
    int iRunCounter;

    if (pvObject->pvGateRecord != NULL || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0
        || (pvObject->bWeaponState != 0 && pvObject->bWeaponState != WEAPON_STATE_UNKNOWN_15))
    {
        return 0;
    }

    pvObject->bTravelDirection = 7;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        if (IsObjectPushoutNeeded(pvObject, 30) != 0)
        {
            return 0;
        }

        iAnimationGroup = ANIM_FIGHT_BACKWARD;
        iSpeedByte = pvObject->pvFamily->Flags.bBackwardWalkSpeed;
    }
    else
    {
        if (IsInDeepWater(pvObject))
        {
            iAnimationGroup = ANIM_SWIM_BACKWARD;
        }
        else if (pvObject->bTorchBurn != 0)
        {
            iAnimationGroup = ANIM_WALK_BACKWARD_TORCH;
        }
        else
        {
            iAnimationGroup = ANIM_RUN_BACKWARD;
        }

        iSpeedByte = pvObject->pvFamily->Flags.bBackwardRunSpeed;
    }

    if (AiAnimationGroupIsLoaded(pvObject, iAnimationGroup) == 0)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    PlayAnimation(pvObject, iAnimationGroup, 0);

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
        && pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return iScriptDepth - 1 > iScriptRunFramesElapsed;
    }

    bCharacterMovedBackward1A4DFC = TRUE;

    iAngle = (pvObject->recAngle.iY + 1024) & 0x7FF;
    iSpeed = iSpeedByte << 8;

    iRunCounter = (pvObject->bMoveState >> 6) & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0x3F;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 6);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00068CEC
// Address: 0x00068CEC
intptr_t MoveLeft(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iSpeed;
    int iTurnStep;
    int iRunCounter;

    if (pvObject->pvGateRecord != NULL || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0
        || (pvObject->bWeaponState != 0 && pvObject->bWeaponState != WEAPON_STATE_UNKNOWN_15))
    {
        return 0;
    }

    pvObject->bTravelDirection = 4;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        if (GetAiAnimationGroup(pvObject) == ANIM_FIGHT_CIRCLE_LEFT
            || GetAiAnimationGroup(pvObject) == ANIM_FIGHT_CIRCLE_RIGHT
            || AiAnimationGroupIsLoaded(pvObject, ANIM_FIGHT_CIRCLE_LEFT) == 0)
        {
            return 0;
        }

        PlayAnimation(pvObject, ANIM_FIGHT_CIRCLE_LEFT, 0);
        bCharacterMovedLeft1A4DF9 = TRUE;
        iSpeed = pvObject->pvFamily->Flags.bDrawnStrafeSpeed << 8;

        iTurnStep = (recFrameTimingState1EEBF4.iFrameStepPublished * pvObject->pvFamily->Flags.bDrawnStrafeTurnSpeed) >> 8;
        pvObject->recAngle.iY = (pvObject->recAngle.iY - iTurnStep) & 0x7FF;
        iAngle = (pvObject->recAngle.iY + 512) & 0x7FF;
    }
    else
    {
        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            if (IsHangableEdgeLeftOfObject(pvObject) == 0)
            {
                return 0;
            }

            PlayAnimation(pvObject, ANIM_SHIMMY_LEFT_LEDGE, 0);

            if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
                && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SHIMMY_LEFT_LEDGE)
            {
                return iScriptDepth - 1 > iScriptRunFramesElapsed;
            }
        }
        else
        {
            if (IsLeftStepClear(pvObject) == 0)
            {
                return 0;
            }

            if (IsInDeepWater(pvObject))
            {
                if (CanMoveForwardThroughDeepWater(pvObject) == 0)
                {
                    return 0;
                }

                PlayAnimation(pvObject, ANIM_SWIM_BACKWARD, 0);
            }
            else if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_STEP_LEFT_TORCH, 0);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_STEP_LEFT, 0);
            }

            if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
                && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_STEP_LEFT
                && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_STEP_LEFT_TORCH)
            {
                return iScriptDepth - 1 > iScriptRunFramesElapsed;
            }
        }

        bCharacterMovedLeft1A4DF9 = TRUE;
        iAngle = (pvObject->recAngle.iY + 512) & 0x7FF;
        iSpeed = pvObject->pvFamily->Flags.bStrafeSpeed << 8;
    }

    iRunCounter = pvObject->bMoveState & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0xFC;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)(iRunCounter + 1);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}

// Address: 0x00069179
// Address: 0x00069179
intptr_t MoveRight(ObjectRecord *pvObject, int iScriptDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iSpeed;
    int iTurnStep;
    int iRunCounter;

    if (pvObject->pvGateRecord != NULL || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0 || pvObject->bSlideFlag != 0
        || (pvObject->bWeaponState != 0 && pvObject->bWeaponState != WEAPON_STATE_UNKNOWN_15))
    {
        return 0;
    }

    pvObject->bTravelDirection = 5;

    if (IsHoldingWeapon(pvObject) || GetDialogWeaponDrawnFlag(pvObject))
    {
        if (GetAiAnimationGroup(pvObject) == ANIM_FIGHT_CIRCLE_LEFT
            || GetAiAnimationGroup(pvObject) == ANIM_FIGHT_CIRCLE_RIGHT
            || AiAnimationGroupIsLoaded(pvObject, ANIM_FIGHT_CIRCLE_RIGHT) == 0)
        {
            return 0;
        }

        PlayAnimation(pvObject, ANIM_FIGHT_CIRCLE_RIGHT, 0);
        bCharacterMovedRight1A4DFA = TRUE;
        iSpeed = pvObject->pvFamily->Flags.bDrawnStrafeSpeed << 8;

        iTurnStep = (recFrameTimingState1EEBF4.iFrameStepPublished * pvObject->pvFamily->Flags.bDrawnStrafeTurnSpeed) >> 8;
        pvObject->recAngle.iY = (pvObject->recAngle.iY + iTurnStep) & 0x7FF;
        iAngle = (pvObject->recAngle.iY - 512) & 0x7FF;
    }
    else
    {
        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            if (IsHangableEdgeRightOfObject(pvObject) == 0)
            {
                return 0;
            }

            PlayAnimation(pvObject, ANIM_SHIMMY_RIGHT_LEDGE, 0);

            if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
                && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SHIMMY_RIGHT_LEDGE)
            {
                return iScriptDepth - 1 > iScriptRunFramesElapsed;
            }
        }
        else
        {
            if (IsRightStepClear(pvObject) == 0)
            {
                return 0;
            }

            if (IsInDeepWater(pvObject))
            {
                if (CanMoveForwardThroughDeepWater(pvObject) == 0)
                {
                    return 0;
                }

                PlayAnimation(pvObject, ANIM_SWIM_BACKWARD, 0);
            }
            else if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_STEP_RIGHT_TORCH, 0);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_STEP_RIGHT, 0);
            }

            if (recSystemTaskAnimation1F29BC.iAnimationSystem == 1
                && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_STEP_RIGHT
                && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_STEP_RIGHT_TORCH)
            {
                return iScriptDepth - 1 > iScriptRunFramesElapsed;
            }
        }

        bCharacterMovedRight1A4DFA = TRUE;
        iAngle = (pvObject->recAngle.iY - 512) & 0x7FF;
        iSpeed = pvObject->pvFamily->Flags.bStrafeSpeed << 8;
    }

    iRunCounter = (pvObject->bMoveState >> 2) & 3;
    if (iRunCounter < 3)
    {
        pvObject->bMoveState &= (char)0xF3;
        iSpeed = ScaleSpeedByFamilyType(pvObject, iSpeed, iRunCounter);
        pvObject->bMoveState |= (char)((iRunCounter + 1) << 2);
    }

    if (pvObject->pvAiAnimation->bUnknownB == 0)
    {
        iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;

        if (IsOnEdge(pvObject) != 0)
        {
            iSpeed += 255;
        }

        if (iSpeed > 0)
        {
            OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, iAngle, iSpeed);
        }
    }

    return iScriptDepth - 1 > iScriptRunFramesElapsed;
}





// Address: 0x000817E8
intptr_t wander(ObjectRecord *pvObject, int iRange, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPositionBlock;
    IntPoint recMapCell;
    IntPoint recLocationCell;
    IntPoint recLocation;
    IntPoint *pvNodePosition;
    int iFrameStep;
    int iTravelDistance;

    ValidateObjectNodeMap(pvObject);
    pvObject->pvFamily->Flags.bFlag5E = TRUE;

    if (pvObject->iNodeIndex1F9 == -1)
    {
        ClearPositionBlockScriptRunState(pvObject);

        iRange >>= 8;

        piMapPositionBlock = GetMapPositionBlock(pvObject);
        recMapCell.iX = piMapPositionBlock[0] / 256;
        recMapCell.iY = piMapPositionBlock[1] / 256;
        recMapCell.iZ = piMapPositionBlock[2] / 256;
        recLocationCell.iX = pvObject->recLocation.iX / 256;
        recLocationCell.iY = pvObject->recLocation.iY / 256;
        recLocationCell.iZ = pvObject->recLocation.iZ / 256;

        do
        {
            recLocation.iX = iRange - GetLimitedRandomNumber(2 * iRange) + recLocationCell.iX;
            recLocation.iY = recLocationCell.iY;
            recLocation.iZ = iRange - GetLimitedRandomNumber(2 * iRange) + recLocationCell.iZ;
        }
        while (Distance(recMapCell.iX - recLocation.iX, 0, recMapCell.iZ - recLocation.iZ) <= iRange >> 1);

        pvObject->iNodeIndex1F9 = FindNodeForPosition(recLocation.iX, recLocation.iY, recLocation.iZ);
        pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
    }

    if (pvObject->iNodeIndex1F9 == -1)
    {
        if (pvObject->iNodeIndex1F9 == pvObject->iNodeIndex)
        {
            pvObject->iNodeIndex1F9 = -1;
        }
    }
    else if (IsObjectAtNodeWithinStep(pvObject, pvObject->iNodeIndex1F9, iMode) == 1)
    {
        pvObject->iNodeIndex1F9 = -1;
    }
    else
    {
        pvNodePosition = GetNodePosition(pvObject, pvObject->iNodeIndex1F9);
        RestorePositionBlockScriptRunState(pvObject);

        if (movenodeposition(pvObject, pvNodePosition->iX, pvNodePosition->iY, pvNodePosition->iZ, iMode))
        {
            SavePositionBlockScriptRunState(pvObject);
        }
        else
        {
            pvObject->iNodeIndex1F9 = -1;
        }
    }

    iFrameStep = (8192 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
    iTravelDistance = Distance(pvObject->recPosition.iX - pvObject->iPositionX3, 0,
                               pvObject->recPosition.iZ - pvObject->iPositionZ3);

    if (iTravelDistance > iFrameStep)
    {
        pvObject->recPosition.iX = pvObject->iPositionX3;
        pvObject->recPosition.iY = pvObject->iPositionY3;
        pvObject->recPosition.iZ = pvObject->iPositionZ3;
    }

    return iTravelDistance;
}

// Address: 0x0006B969
// Address: 0x0006B969
intptr_t gotolocation(ObjectRecord *pvObject, int iLocation)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);
    if (atpos(pvObject, piLocation->iX, piLocation->iY, piLocation->iZ) == 1)
    {
        pvObject->bAiType = 0;
        return FALSE;
    }

    pvObject->bAiType = 4;
    pvObject->iAiVariable1 = iLocation;
    StepAiDelayByAiType(pvObject);
    return pvObject->iAiVariable1 != -1;
}

// Address: 0x00081A6C
intptr_t guard(ObjectRecord *pvObject, int iUnused2, int iUnused3, int iUnused4)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iUnused2;
    (void)iUnused3;
    (void)iUnused4;

    pvObject->bAiType = 0;
    MoveObjectToRandomNodeWithinRange(pvObject, NODE_COMBAT_SIGHT_RANGE, 0);

    return FALSE;
}

// Address: 0x00081AAC
intptr_t animal(ObjectRecord *pvUnusedObject, int iUnused2, int iUnused3)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvUnusedObject;
    (void)iUnused2;
    (void)iUnused3;

    return FALSE;
}


// Address: 0x0007F8EC
// Address: 0x0007F8EC
int TurnObjectToFaceObject(ObjectRecord *pvObject, ObjectRecord *pvTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFaceAngle;

    if (MoveObjectToPositionWithinMovementStep(pvObject, pvTarget->recPosition.iX, pvTarget->recPosition.iZ))
    {
        return 0;
    }

    iFaceAngle = -AngleFromPositionDelta(pvTarget->recPosition.iX - pvObject->recPosition.iX,
                                         pvTarget->recPosition.iZ - pvObject->recPosition.iZ)
                 & 0x7FF;

    return (int)turntoangle(pvObject, iFaceAngle);
}

// Address: 0x0007F976
// Address: 0x0007F976
intptr_t turntopos(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTargetAngle;

    if (MoveObjectToPositionWithinMovementStep(pvObject, iX, iZ) != FALSE)
    {
        return FALSE;
    }

    iTargetAngle = -AngleFromPositionDelta(iX - pvObject->recPosition.iX, iZ - pvObject->recPosition.iZ)
                   & 0x7FF;

    return turntoangle(pvObject, iTargetAngle);
}

// Address: 0x0007FD00
// Address: 0x0007FD00
intptr_t atpos(ObjectRecord *pvObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDistance;

    iX >>= 8;
    iY >>= 8;
    iZ >>= 8;

    iDistance = Distance(iX - (pvObject->recPosition.iX >> 8),
                         iY - ((pvObject->recPosition.iY >> 8) + pvObject->recSize.recMax.iY),
                         iZ - (pvObject->recPosition.iZ >> 8));

    if ((384 * GetMovementSpeed(pvObject)) >> 8 <= iDistance)
    {
        return FALSE;
    }

    pvObject->recPosition.iX = iX << 8;
    pvObject->recPosition.iZ = iZ << 8;
    pvObject->recPosition.iY = iY << 8;

    AddObjectToMapRemapQueue(pvObject);

    return TRUE;
}

// Address: 0x0007F9E7
// Address: 0x0007F9E7
intptr_t turntoangle(ObjectRecord *pvObject, int iBaseAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSpeed;
    int iAngleDelta;

    if (iBaseAngle == pvObject->recAngle.iY)
    {
        return FALSE;
    }

    if (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
    {
        iSpeed = pvObject->pvFamily->Flags.bDrawnTurnSpeed;
    }
    else
    {
        iSpeed = pvObject->pvFamily->Flags.bTurnSpeed;
    }

    iSpeed = (recFrameTimingState1EEBF4.iFrameStepPublished * iSpeed) >> 8;
    if (iSpeed < 8)
    {
        iSpeed = 8;
    }

    iAngleDelta = -AngleDifference(pvObject->recAngle.iY, iBaseAngle);
    if (iAngleDelta == 0 || abs(iAngleDelta) <= iSpeed)
    {
        pvObject->recAngle.iY = iBaseAngle & 0x7FF;

        if (pvObject == pvPlayerObject)
        {
            reloadrotation(pvObject);
        }

        return FALSE;
    }

    if (iAngleDelta < 0)
    {
        iSpeed = -iSpeed;
    }

    if (pvObject->pvAiAnimation != NULL)
    {
        if (IsHoldingWeapon(pvObject) != 0
            && (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0))
        {
            if (iAngleDelta > 0)
            {
                PlayAnimation(pvObject, ANIM_FIGHT_TURN_LEFT, FALSE);
            }
            else if (iAngleDelta < 0)
            {
                PlayAnimation(pvObject, ANIM_FIGHT_TURN_RIGHT, FALSE);
            }
        }
        else if (iAngleDelta > 0)
        {
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_TURN_LEFT_TORCH, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_TURN_LEFT, FALSE);
            }
        }
        else if (iAngleDelta < 0)
        {
            if (pvObject->bTorchBurn != 0)
            {
                PlayAnimation(pvObject, ANIM_TURN_RIGHT_TORCH, FALSE);
            }
            else
            {
                PlayAnimation(pvObject, ANIM_TURN_RIGHT, FALSE);
            }
        }
    }

    pvObject->recAngle.iY = (pvObject->recAngle.iY + iSpeed) & 0x7FF;

    if (pvObject == pvPlayerObject)
    {
        reloadrotation(pvObject);
    }

    return iAngleDelta;
}

// Address: 0x0007FDD9
// Address: 0x0007FDD9
int MoveObjectToPositionWithinMovementStep(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMovementStep = (int)GetMovementSpeed(pvObject) + 1;
    int iDistance = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);

    iMovementStep = (recFrameTimingState1EEBF4.iFrameStepPublished * (iMovementStep << 8)) >> 8;

    if (iDistance > iMovementStep)
    {
        return FALSE;
    }

    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;
    AddObjectToMapRemapQueue(pvObject);

    return TRUE;
}

// Address: 0x0007FE72
// Address: 0x0007FE72
int MoveObjectToPositionWithinFrameMovementStep(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStepDistance = 2 * (int)GetMovementSpeed(pvObject) - 1;
    int iDistance = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);

    iStepDistance = (recFrameTimingState1EEBF4.iFrameStepPublished * (iStepDistance << 8)) >> 8;

    if (iDistance > iStepDistance)
    {
        return FALSE;
    }

    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;
    AddObjectToMapRemapQueue(pvObject);

    return TRUE;
}

// Address: 0x00080A58
// Address: 0x00080A58
intptr_t movepos(ObjectRecord *pvObject, int iX, int iUnused, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPositionBlock = GetMapPositionBlock(pvObject);
    int iMovementStep;

    if (pvObject->bAiType == 7)
    {
        return TRUE;
    }

    iMovementStep = (int)GetMovementSpeed(pvObject) << 8;
    if (iMovementStep == 0)
    {
        return TRUE;
    }

    iMovementStep = (recFrameTimingState1EEBF4.iFrameStepPublished * (iMovementStep + iMovementStep - 1)) >> 8;

    if (iMovementStep <= 0)
    {
        return TRUE;
    }

    return Distance(iX - piPositionBlock[0], 0, iZ - piPositionBlock[2]) > iMovementStep;
}

// Address: 0x00048725
// Address: 0x00048725
intptr_t pipeanimation(ObjectRecord *pvObject, int iAnimationGroup, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    if (ptrScriptRunHandle16000C == 0)
    {
        iScriptRunState160010 += recFrameRateState1A461C.iFrameStep;
        if (iScriptRunState160010 > 36)
        {
            return FALSE;
        }

        PlayAnimation(pvObject, iAnimationGroup, bFlag);
        if (pvObject->pvAiAnimation->iCurrentAnimation == iAnimationGroup)
        {
            pvObject->pvAiAnimation->iNextAnimation = pvObject->iAnimationGroup;
            ptrScriptRunHandle16000C = 1;
            iScriptRunState160010 = 0;
        }

        return TRUE;
    }

    iScriptRunState160010 += recFrameRateState1A461C.iFrameStep;
    if (iScriptRunState160010 > 120)
    {
        return FALSE;
    }

    return waitpanic(pvObject);
}

// Address: 0x000486CB
// Address: 0x000486CB
intptr_t waitpanic(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->b3DArtObject != 0)
    {
        return FALSE;
    }

    return pvObject->pvAiAnimation->iCurrentAnimation != pvObject->iAnimationGroup;
}

// Address: 0x00030466
// Address: 0x00030466
struct AiAnimationRecord *releaseanimation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    struct AiAnimationRecord *pvAnimationRecord;

    if (pvObject == NULL)
    {
        return NULL;
    }

    pvAnimationRecord = pvObject->pvAiAnimation;
    if (pvAnimationRecord == NULL)
    {
        return NULL;
    }

    if (pvAnimationRecord->bFrameDelay == (char)0xFF)
    {
        pvAnimationRecord->bFrameDelay = 0;
    }

    return pvAnimationRecord;
}

// Address: 0x000304AC
// Address: 0x000304AC
struct AiAnimationRecord *holdanimation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    struct AiAnimationRecord *pvAnimationRecord;

    if (pvObject == NULL)
    {
        return NULL;
    }

    pvAnimationRecord = pvObject->pvAiAnimation;
    if (pvAnimationRecord == NULL)
    {
        return NULL;
    }

    pvAnimationRecord->bFrameDelay = (char)0xFF;
    return pvAnimationRecord;
}

// Address: 0x000304E7
// Address: 0x000304E7
struct AiAnimationRecord *pauseanimation(ObjectRecord *pvObject, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    struct AiAnimationRecord *pvAnimationRecord;

    if (pvObject == NULL)
    {
        return NULL;
    }

    pvAnimationRecord = pvObject->pvAiAnimation;
    if (pvAnimationRecord == NULL)
    {
        return NULL;
    }

    pvAnimationRecord->bFrameDelay = bFlag;
    return pvAnimationRecord;
}

// Address: 0x0009AA5D
// Address: 0x0009AA5D
void setaction(ObjectRecord *pvObject, int iActionMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRunCounterFull;

    iRunCounterFull = 0;

    if ((pvObject->iAction & iActionMode) != 0)
    {
        return;
    }

    if ((pvObject->iActionFlag & iActionMode) != 0)
    {
        return;
    }

    if (iActionMode != 1 && iActionMode != 2)
    {
        return;
    }

    if ((pvObject->pvAiAnimation->iCurrentAnimation >= 65 && pvObject->pvAiAnimation->iCurrentAnimation <= 74)
        || pvObject->bJumpState != 0
        || pvObject->bFallFlag != 0)
    {
        pvObject->iActionFlag &= ~3;
        pvObject->iAction &= ~3;
        return;
    }

    if (pvObject->pvFamily->Flags.bMoveSpeedType != 0)
    {
        if (((pvObject->bMoveState >> 4) & 3) == 3)
        {
            iRunCounterFull = 1;
        }
    }
    else
    {
        iRunCounterFull = 1;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation == 67
        || pvObject->pvAiAnimation->iCurrentAnimation == 69
        || (iRunCounterFull == 1 && pvObject->pvAiAnimation->iCurrentAnimation == 18
            && pvObject->pvAiAnimation->bAnimationRanOut == 0))
    {
        pvObject->iActionFlag |= 3;
        pvObject->bUnknown1BE = 0;
        return;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation == 68
        || pvObject->pvAiAnimation->iCurrentAnimation == 70
        || (iRunCounterFull == 1 && pvObject->pvAiAnimation->iCurrentAnimation == 30
            && pvObject->pvAiAnimation->bAnimationRanOut == 0))
    {
        pvObject->iActionFlag |= 3;
        pvObject->bUnknown1BE = 0;
        return;
    }

    jump(pvObject);
}

// Address: 0x000495BC
// Address: 0x000495BC
intptr_t pushanimation(ObjectRecord *pvObject, int iAnimationGroup, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    if (ptrScriptRunHandle16000C != 0)
    {
        return pvObject->pvAiAnimation->iCurrentAnimation == iAnimationGroup;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        PlayAnimation(pvObject, iAnimationGroup, FALSE);
        return TRUE;
    }

    ptrScriptRunHandle16000C = 1;
    pvObject->pvAiAnimation->bCommandCounter = bFlag;
    return TRUE;
}

// Address: 0x0004964E
// Address: 0x0004964E
intptr_t pushcontrolanimation(ObjectRecord *pvObject, int iAnimationGroup, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSteerStep;

    if (ptrScriptRunHandle16000C == 0)
    {
        if (pvObject->pvAiAnimation->iCurrentAnimation == iAnimationGroup)
        {
            ptrScriptRunHandle16000C = 1;
            pvObject->pvAiAnimation->bCommandCounter = bFlag;
        }
        else
        {
            PlayAnimation(pvObject, iAnimationGroup, FALSE);
        }

        return TRUE;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return FALSE;
    }

    iSteerStep = ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iRight) >> 8)
               - ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iLeft) >> 8);
    pvObject->recAngle.iY = (pvObject->recAngle.iY - iSteerStep) & 0x7FF;
    return TRUE;
}

// Address: 0x00031318
// Address: 0x00031318
intptr_t waitanimframe(ObjectRecord *pvObject, int iAnimationGroup, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL || pvObject->pvAiAnimation == NULL)
    {
        return FALSE;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup
        && pvObject->pvAiAnimation->iNextAnimation != iAnimationGroup)
    {
        return FALSE;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup
        && pvObject->pvAiAnimation->iNextAnimation == iAnimationGroup)
    {
        return TRUE;
    }

    if (pvObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return TRUE;
    }

    return (unsigned char)pvObject->pvAiAnimation->bFramesPlayed < iFrame;
}

// Address: 0x000313EF
// Address: 0x000313EF
intptr_t waitplayeranimframe(ObjectRecord *pvUnusedObject, int iAnimationGroup, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPlayerObject == NULL || pvPlayerObject->pvAiAnimation == NULL)
    {
        return FALSE;
    }

    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup
        && pvPlayerObject->pvAiAnimation->iNextAnimation != iAnimationGroup)
    {
        return FALSE;
    }

    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup
        && pvPlayerObject->pvAiAnimation->iNextAnimation == iAnimationGroup)
    {
        return TRUE;
    }

    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation != iAnimationGroup)
    {
        return TRUE;
    }

    return (unsigned char)pvPlayerObject->pvAiAnimation->bFramesPlayed < iFrame;
}

// Address: 0x00072E69
// Address: 0x00072E69
void begincombat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject != pvPlayerObject)
    {
        SetObjectFlag2(pvObject);
    }

    if (pvObject->bAiType != 6)
    {
        pvObject->bAiType = 6;

        if (pvObject->pvFamily->Flags.bWeaponItemKey != 0)
        {
            if (AiAnimationGroupIsLoaded(pvObject, ANIM_DRAW_SWORD) != 0)
            {
                if (pvObject->bWeaponDrawn == 0)
                {
                    DrawSword(pvObject);
                    SetAiAnimation(pvObject, ANIM_DRAW_SWORD, FALSE);
                }
            }
            else
            {
                HandOverWeapon(pvObject);
                pvObject->bWeaponDrawn = TRUE;
                pvObject->bWeaponState = 0;
            }
        }
        else
        {
            pvObject->bWeaponDrawn = TRUE;
            pvObject->bWeaponState = 0;
        }

        SetDialogWeaponDrawnFlag(pvObject, TRUE);
        RunObjectTauntOfType(pvObject, TAUNT_TYPE_ENTER_COMBAT);
    }
}

// Address: 0x00072FCB
// Address: 0x00072FCB
void endcombat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SheathSword(pvObject);
    pvObject->bAiType = 1;
    pvObject->bAiMode = FALSE;
    ClearObjectFlag2(pvObject);
    SetDialogWeaponDrawnFlag(pvObject, FALSE);
    SetCombatField145(pvObject, 0);
}

// Address: 0x0004A126
// Address: 0x0004A126
intptr_t isfighting(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;

    if (FindNearestEngagedAttackerOfObject(pvObject, &pvAttacker) != 1)
    {
        return FALSE;
    }

    return GetMapPlanDistanceBetweenObjects(pvObject, pvAttacker) < iInCombatThreshold;
}

// Address: 0x00049EAB
// Address: 0x00049EAB
void adjusthealth(ObjectRecord *pvObject, int iHealthAmount, int bKillAllowed)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == pvPlayerObject && perhaps_iPlayerFrameTimer1A4DBD <= 25)
    {
        perhaps_iPlayerFrameTimer1A4DBD = 25;
    }

    if (pvObject == pvPlayerObject)
    {
        if (pvObject == pvScriptObject16001D)
        {
            if (bKillAllowed != FALSE)
            {
                zapplayer(NULL, iHealthAmount);
            }
            else
            {
                zapplayernokill(NULL, iHealthAmount);
            }
        }
        else if (bKillAllowed != FALSE)
        {
            zapplayer(pvScriptObject16001D, iHealthAmount);
        }
        else
        {
            zapplayernokill(pvScriptObject16001D, iHealthAmount);
        }
    }
    else if (bKillAllowed == 1)
    {
        zapobject(pvObject, iHealthAmount);
    }
    else
    {
        zapobjectnokill(pvObject, iHealthAmount);
    }
}

// Address: 0x00049F5D
// Address: 0x00049F5D
intptr_t SetHealth(ObjectRecord *pvObject, int iHealth)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == pvPlayerObject && perhaps_iPlayerFrameTimer1A4DBD <= 25)
    {
        perhaps_iPlayerFrameTimer1A4DBD = 25;
    }

    return zapobject(pvObject, iHealth - pvObject->pvFamily->Flags.bHealth);
}

// Address: 0x00049E7D
// Address: 0x00049E7D
intptr_t health(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bHealth;
}

// Address: 0x0004A026
// Address: 0x0004A026
intptr_t adjuststrength(ObjectRecord *pvObject, int iAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iStrength += iAmount;

    return iAmount;
}

// Address: 0x0004A050
// Address: 0x0004A050
intptr_t setstrength(ObjectRecord *pvObject, int iAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iStrength = iAmount;

    return iAmount;
}

// Address: 0x0004A07A
// Address: 0x0004A07A
intptr_t strength(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iStrength;
}

// Address: 0x0004A0A6
// Address: 0x0004A0A6
intptr_t adjustarmor(ObjectRecord *pvObject, int iAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iArmor += iAmount;

    return iAmount;
}

// Address: 0x0004A0D0
// Address: 0x0004A0D0
intptr_t setarmor(ObjectRecord *pvObject, int iAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvCombat->iArmor = iAmount;

    return iAmount;
}

// Address: 0x0004A0FA
// Address: 0x0004A0FA
intptr_t armor(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvCombat->iArmor;
}

// Address: 0x0004A177
// Address: 0x0004A177
intptr_t shoot(ObjectRecord *pvObject, char *strFileName, int iOffsetX, int iOffsetY, int iOffsetZ, int iAngleX, int iAngleY, int iAngleZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSpawnedObject;
    IntPoint recOffset;
    IntPoint recAngles;

    recOffset.iX = iOffsetX;
    recOffset.iY = iOffsetY;
    recOffset.iZ = iOffsetZ;
    RotateVectorByAngles((int *)&recOffset, (int *)&pvObject->recAngle);
    recOffset.iX += pvObject->recPosition.iX;
    recOffset.iY += pvObject->recPosition.iY;
    recOffset.iZ += pvObject->recPosition.iZ;
    recAngles.iX = iAngleX;
    recAngles.iY = iAngleY;
    recAngles.iZ = iAngleZ;
    pvSpawnedObject = SpawnObjectFromScriptFile(strFileName, 0, (int *)&recOffset, (int *)&recAngles);
    pvSpawnedObject->pvUnknown08 = pvObject;
    pvSpawnedObject->recPosition.iY = recOffset.iY;
    AddVectors((int *)&pvSpawnedObject->recAngle, (int *)&recAngles, (int *)&pvObject->recAngle);

    return 0;
}

// Address: 0x0004A23A
// Address: 0x0004A23A
intptr_t shootplayer(ObjectRecord *pvObject, char *strFileName, int iOffsetX, int iOffsetY, int iOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSpawnedObject;
    IntPoint recOffset;
    IntPoint recDirection;
    IntPoint recAngles;

    recOffset.iX = iOffsetX;
    recOffset.iY = iOffsetY;
    recOffset.iZ = iOffsetZ;
    RotateVectorByAngles((int *)&recOffset, (int *)&pvObject->recAngle);
    recOffset.iX += pvObject->recPosition.iX;
    recOffset.iY += pvObject->recPosition.iY;
    recOffset.iZ += pvObject->recPosition.iZ;
    recDirection.iX = pvPlayerObject->recPosition.iX - recOffset.iX;
    recDirection.iY = pvPlayerObject->recPosition.iY - recOffset.iY;
    recDirection.iZ = pvPlayerObject->recPosition.iZ - recOffset.iZ;
    recAngles = *GetAngleTripleFromDirection(&recDirection);
    recAngles.iY = -AngleFromPositionDelta(recDirection.iX, recDirection.iZ) & 0x7FF;
    pvSpawnedObject = SpawnObjectFromScriptFile(strFileName, 0, (int *)&recOffset, (int *)&recAngles);
    pvSpawnedObject->pvUnknown08 = pvObject;
    pvSpawnedObject->recPosition.iY = recOffset.iY;
    pvSpawnedObject->recAngle = recAngles;

    return 0;
}

// Address: 0x00049FBD
// Address: 0x00049FBD
intptr_t replenishhealth(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvFamily->Flags.bHealth >= 100)
    {
        return FALSE;
    }

    if (pvObject == pvPlayerObject && perhaps_iPlayerFrameTimer1A4DBD <= 25)
    {
        perhaps_iPlayerFrameTimer1A4DBD = 25;
    }

    pvObject->pvFamily->Flags.bHealth = 100;

    return TRUE;
}

// Address: 0x00048A68
// Address: 0x00048A68
void setrotation(ObjectRecord *pvObject, int iAngleX, int iAngleY, int iAngleZ)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->recAngle.iX = iAngleX & 0x7FF;
    pvObject->recAngle.iY = iAngleY & 0x7FF;
    pvObject->recAngle.iZ = iAngleZ & 0x7FF;

    memcpy(&pvObject->recAppliedAngle.iX, &pvObject->recAngle.iX, sizeof(IntPoint));

    if (pvObject->pvFamily->Flags.bFlag1C == 1)
    {
        BuildCameraMatrix(pvObject->recAngle.iX, pvObject->recAngle.iY, pvObject->recAngle.iZ,
                          pvObject->recAnimation.rgfltMatrix2C);
    }
    else
    {
        SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iY) & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iX) & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);
    }
}

// Address: 0x00048D98
// Address: 0x00048D98
void setposition(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recCameraDelta;

    if (pvObject == pvPlayerObject)
    {
        recCameraDelta.iX = pvObject->recPosition.iX - recCameraState1DE95C.recSceneState.recPosition.iX;
        recCameraDelta.iY = pvObject->recPosition.iY - recCameraState1DE95C.recSceneState.recPosition.iY;
        recCameraDelta.iZ = pvObject->recPosition.iZ - recCameraState1DE95C.recSceneState.recPosition.iZ;
    }

    pvObject->recPosition.iX = iPositionX;
    pvObject->recPosition.iY = iPositionY;
    pvObject->recPosition.iZ = iPositionZ;

    memcpy(&pvObject->iPositionX3, &pvObject->recPosition.iX, sizeof(IntPoint));

    if (pvObject == pvPlayerObject)
    {
        recCameraState1DE95C.recSceneState.recPosition.iX = pvObject->recPosition.iX - recCameraDelta.iX;
        recCameraState1DE95C.recSceneState.recPosition.iY = pvObject->recPosition.iY - recCameraDelta.iY;
        recCameraState1DE95C.recSceneState.recPosition.iZ = pvObject->recPosition.iZ - recCameraDelta.iZ;
    }

    AddObjectToMapRemapQueue(pvObject);
}

// Address: 0x00048B73
// Address: 0x00048B73
void resetrotation(ObjectRecord *pvObject, int bResetAngleX, int bResetAngleY, int bResetAngleZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bResetAngleX != 0)
    {
        pvObject->recAngle.iX = pvObject->recStartAngle.iX;
    }
    if (bResetAngleY != 0)
    {
        pvObject->recAngle.iY = pvObject->recStartAngle.iY;
    }
    if (bResetAngleZ != 0)
    {
        pvObject->recAngle.iZ = pvObject->recStartAngle.iZ;
    }

    memcpy(&pvObject->recAppliedAngle.iX, &pvObject->recAngle.iX, sizeof(IntPoint));

    if (pvObject->pvFamily->Flags.bFlag1C == 1)
    {
        BuildCameraMatrix(pvObject->recAngle.iX, pvObject->recAngle.iY, pvObject->recAngle.iZ,
                          pvObject->recAnimation.rgfltMatrix2C);
    }
    else
    {
        SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iY) & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iX) & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);
    }
}

// Address: 0x00048C8D
// Address: 0x00048C8D
void resetposition(ObjectRecord *pvObject, int bResetPositionX, int bResetPositionY, int bResetPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recCameraDelta;

    if (pvObject == pvPlayerObject)
    {
        recCameraDelta.iX = pvObject->recPosition.iX - recCameraState1DE95C.recSceneState.recPosition.iX;
        recCameraDelta.iY = pvObject->recPosition.iY - recCameraState1DE95C.recSceneState.recPosition.iY;
        recCameraDelta.iZ = pvObject->recPosition.iZ - recCameraState1DE95C.recSceneState.recPosition.iZ;
    }

    if (bResetPositionX != 0)
    {
        pvObject->recPosition.iX = pvObject->recLocation.iX;
    }
    if (bResetPositionY != 0)
    {
        pvObject->recPosition.iY = pvObject->recLocation.iY;
    }
    if (bResetPositionZ != 0)
    {
        pvObject->recPosition.iZ = pvObject->recLocation.iZ;
    }

    memcpy(&pvObject->iPositionX3, &pvObject->recPosition.iX, sizeof(IntPoint));

    if (pvObject == pvPlayerObject)
    {
        recCameraState1DE95C.recSceneState.recPosition.iX = pvObject->recPosition.iX - recCameraDelta.iX;
        recCameraState1DE95C.recSceneState.recPosition.iY = pvObject->recPosition.iY - recCameraDelta.iY;
        recCameraState1DE95C.recSceneState.recPosition.iZ = pvObject->recPosition.iZ - recCameraDelta.iZ;
    }

    AddObjectToMapRemapQueue(pvObject);
}

// Address: 0x00048F4C
// Address: 0x00048F4C
void reloadrotation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvFamily->Flags.bFlag1C == 1)
    {
        BuildCameraMatrix(pvObject->recAngle.iX, pvObject->recAngle.iY, pvObject->recAngle.iZ,
                          pvObject->recAnimation.rgfltMatrix2C);
    }
    else
    {
        SetIdentityMatrix(pvObject->recAnimation.rgfltMatrix2C);
        RotateMatrixY(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iY) & 0x7FF);
        RotateMatrixX(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iX) & 0x7FF);
        RotateMatrixZ(pvObject->recAnimation.rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);
    }

    memcpy(&pvObject->recAppliedAngle.iX, &pvObject->recAngle.iX, sizeof(IntPoint));
}

// Address: 0x00048ECB
// Address: 0x00048ECB
void reloadposition(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    memcpy(&pvObject->iPositionX3, &pvObject->recPosition.iX, sizeof(IntPoint));

    pvObject->recAnimation.recPosition.fltX = (float)(pvObject->recPosition.iX >> 8);
    pvObject->recAnimation.recPosition.fltY = (float)(pvObject->recPosition.iY >> 8);
    pvObject->recAnimation.recPosition.fltZ = (float)(pvObject->recPosition.iZ >> 8);
}

// Address: 0x00048E7F
// Address: 0x00048E7F
void setlocation(ObjectRecord *pvObject, int iLocation)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;

    piLocation = FindObjectLocation3ACFF(pvObject, iLocation);
    setposition(pvObject, piLocation->iX, piLocation->iY, piLocation->iZ);
}

// Address: 0x00047B31
// Address: 0x00047B31
intptr_t playermoved()
{
    LOG_INCOMPLETE_FUNCTION()

    return ObjectPositionDiffersFromThirdPosition(pvPlayerObject);
}

// Address: 0x00047B5B
// Address: 0x00047B5B
intptr_t playerturned()
{
    LOG_INCOMPLETE_FUNCTION()

    return ObjectAnimationAngleDiffersFromAppliedAngle(pvPlayerObject);
}

// Address: 0x00047B85
// Address: 0x00047B85
intptr_t playerturneddirection()
{
    LOG_INCOMPLETE_FUNCTION()

    return ObjectAnimationTurnDirection(pvPlayerObject);
}

// Address: 0x00047BAF
// Address: 0x00047BAF
intptr_t playermovementspeed()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPlayerObject->pvAiAnimation == NULL || pvPlayerObject->pvFamily == NULL)
    {
        return 0;
    }

    switch (pvPlayerObject->pvAiAnimation->iCurrentAnimation)
    {
        case ANIM_RUN:
            return pvPlayerObject->pvFamily->Flags.bMoveSpeed;

        case ANIM_RUN_BACKWARD:
            return pvPlayerObject->pvFamily->Flags.bBackwardRunSpeed;

        case ANIM_WALK:
        case ANIM_WALK_FORWARD_TORCH:
            return pvPlayerObject->pvFamily->Flags.bWalkSpeed;

        case ANIM_WALK_BACKWARD:
        case ANIM_WALK_BACKWARD_TORCH:
            return pvPlayerObject->pvFamily->Flags.bBackwardSpeed;

        case ANIM_STEP_LEFT:
        case ANIM_STEP_LEFT_TORCH:
        case ANIM_STEP_RIGHT:
        case ANIM_STEP_RIGHT_TORCH:
            return pvPlayerObject->pvFamily->Flags.bStrafeSpeed;

        case ANIM_RUN_TORCH:
            return pvPlayerObject->pvFamily->Flags.bMoveSpeed;
    }

    return 0;
}

// Address: 0x00080B0D
// Address: 0x00080B0D
intptr_t GetMovementSpeed(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvAiAnimation == NULL || pvObject->pvFamily == NULL)
    {
        return 0;
    }

    switch (pvObject->pvAiAnimation->iCurrentAnimation)
    {
        case ANIM_RUN:
            return pvObject->pvFamily->Flags.bMoveSpeed;

        case ANIM_RUN_BACKWARD:
            return pvObject->pvFamily->Flags.bBackwardRunSpeed;

        case ANIM_WALK:
        case ANIM_WALK_FORWARD_TORCH:
            return pvObject->pvFamily->Flags.bWalkSpeed;

        case ANIM_WALK_BACKWARD:
        case ANIM_WALK_BACKWARD_TORCH:
            return pvObject->pvFamily->Flags.bBackwardSpeed;

        case ANIM_STEP_LEFT:
        case ANIM_STEP_LEFT_TORCH:
        case ANIM_STEP_RIGHT:
        case ANIM_STEP_RIGHT_TORCH:
            return pvObject->pvFamily->Flags.bStrafeSpeed;

        case ANIM_RUN_TORCH:
            return pvObject->pvFamily->Flags.bMoveSpeed;

        case ANIM_FIGHT_RUN:
            return pvObject->pvFamily->Flags.bDrawnWalkSpeed;

        case ANIM_FIGHT_FORW:
        case ANIM_FIGHT_BACKWARD:
            return pvObject->pvFamily->Flags.bDrawnMoveSpeed;

        case ANIM_SWIM_FORWARD:
            return pvObject->pvFamily->Flags.bMoveSpeed;

        case ANIM_SWIM_BACKWARD:
            return pvObject->pvFamily->Flags.bBackwardRunSpeed;
    }

    return 0;
}

// Address: 0x00080C7F
// Address: 0x00080C7F
int FindLowestFamilyMoveSpeed(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int rgSpeedFlagOffset[8] = { 8, 19, 17, 12, 9, 13, 10, -1 };
    int iLowestSpeed = 999;
    int iSpeed;
    int i;

    for (i = 0; rgSpeedFlagOffset[i] >= 0; i++)
    {
        iSpeed = pvObject->pvFamily->rgFlag[rgSpeedFlagOffset[i]];

        if (iSpeed != 0)
        {
            if (iSpeed < iLowestSpeed)
            {
                iLowestSpeed = iSpeed;
            }
        }
    }

    if (iLowestSpeed == 999)
    {
        return 8;
    }

    return iLowestSpeed;
}

// Address: 0x00047F4E
// Address: 0x00047F4E
intptr_t playerhealth()
{
    LOG_INCOMPLETE_FUNCTION()

    return pvPlayerObject->pvFamily->Flags.bHealth;
}

// Address: 0x00047CAD
// Address: 0x00047CAD
intptr_t playerstatus()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPlayerObject->bJumpState == 1)
    {
        return 1;
    }
    if (pvPlayerObject->bJumpState == 2)
    {
        return 2;
    }
    if (pvPlayerObject->bJumpState == 8)
    {
        return 3;
    }
    if (pvPlayerObject->bJumpState == 3)
    {
        return 4;
    }

    if (pvPlayerObject->bFallFlag == 2)
    {
        return 5;
    }
    if (pvPlayerObject->bFallFlag == 8)
    {
        return 6;
    }
    if (pvPlayerObject->bFallFlag == 3)
    {
        return 7;
    }

    if (pvPlayerObject->bSlideFlag != 0)
    {
        return 8;
    }

    if (pvPlayerObject->bWeaponState == WEAPON_STATE_ON_EDGE_FIRST)
    {
        return 9;
    }
    if (pvPlayerObject->bWeaponState == WEAPON_STATE_ON_EDGE_FIRST + 1)
    {
        return 10;
    }
    if (pvPlayerObject->bWeaponState == WEAPON_STATE_DRAWING)
    {
        return 11;
    }
    if (pvPlayerObject->bWeaponState == WEAPON_STATE_SHEATHING)
    {
        return 12;
    }
    if (pvPlayerObject->bWeaponState == WEAPON_STATE_ON_EDGE_FIRST)
    {
        return 13;
    }
    if (pvPlayerObject->bWeaponState == WEAPON_STATE_ON_EDGE_FIRST + 1)
    {
        return 14;
    }

    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN
        || pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_TORCH)
    {
        return 15;
    }
    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_BACKWARD
        || pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_WALK_BACKWARD_TORCH)
    {
        return 16;
    }
    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_STEP_LEFT
        || pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_STEP_LEFT_TORCH)
    {
        return 17;
    }
    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_STEP_RIGHT
        || pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_STEP_RIGHT_TORCH)
    {
        return 18;
    }
    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_WALK
        || pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_WALK_FORWARD_TORCH)
    {
        return 19;
    }
    if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == ANIM_WALK_BACKWARD)
    {
        return 20;
    }

    if (ObjectPositionDiffersFromThirdPosition(pvPlayerObject) != 0)
    {
        return 21;
    }

    return 0;
}

// Address: 0x00047FA8
// Address: 0x00047FA8
intptr_t getmyattr(ObjectRecord *pvObject, int iFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvFamily != NULL && iFlag >= 0 && iFlag < FAMILY_RECORD_SIZE)
    {
        return pvObject->pvFamily->rgFlag[iFlag];
    }

    return 0;
}

// Address: 0x00048003
// Address: 0x00048003
intptr_t setmyattr(ObjectRecord *pvObject, int iFlag, unsigned char bValue)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->pvFamily != NULL && iFlag >= 0 && iFlag < FAMILY_RECORD_SIZE)
    {
        if (iFlag == 44 && pvObject->pvCombat != NULL && pvObject->bDead != 0)
        {
            pvObject->pvCombat->iDeadPanicGroup = bValue;
        }

        pvObject->pvFamily->rgFlag[iFlag] = bValue;
    }

    return 0;
}

// Address: 0x0006429E
// Address: 0x0006429E
intptr_t PlayerCollide(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iListIndex;

    if (pvPlayerObject->pvCollideObject1D4 == pvObject)
    {
        return TRUE;
    }

    if (iPlayerCollideObjectCount1EFC0C == 0)
    {
        return FALSE;
    }

    for (iListIndex = 0; ; iListIndex++)
    {
        if (iListIndex >= iPlayerCollideObjectCount1EFC0C)
        {
            return FALSE;
        }

        if (rgpvPlayerCollideObject1EFABC[iListIndex] == pvObject)
        {
            break;
        }
    }

    return TRUE;
}

// Address: 0x00064325
// Address: 0x00064325
intptr_t playerstand(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvPlayerObject->pvCollideObject1D4 == pvObject;
}

// Address: 0x00047F7E
// Address: 0x00047F7E
intptr_t playerarmed()
{
    LOG_INCOMPLETE_FUNCTION()

    return IsHoldingWeapon(pvPlayerObject);
}

// Address: 0x00064230
// Address: 0x00064230
intptr_t PlayerCollideStatic(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iListIndex;

    if (iPlayerCollideStaticCount1EFC14 == 0)
    {
        return FALSE;
    }

    for (iListIndex = 0; ; iListIndex++)
    {
        if (iListIndex >= iPlayerCollideStaticCount1EFC14)
        {
            return FALSE;
        }

        if (rgpvPlayerCollideStatic1EFB3C[iListIndex] == pvObject)
        {
            break;
        }
    }

    return TRUE;
}


// Address: 0x00070D54
// Address: 0x00070D54
intptr_t movenodemarker(ObjectRecord *pvObject, int iMarker, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    MapMarkerRecord *pvMarker;
    IntPoint recTarget;

    pvMarker = GetMapMarker(iMarker);
    recTarget.iX = pvMarker->recPosition.iX << 8;
    recTarget.iY = (pvMarker->recPosition.iY - pvObject->recSize.recMin.iY) << 8;
    recTarget.iZ = pvMarker->recPosition.iZ << 8;

    return movenodeposition(pvObject, recTarget.iX, recTarget.iY, recTarget.iZ, iMode);
}

// Address: 0x00070DC8
// Address: 0x00070DC8
intptr_t movenodelocation(ObjectRecord *pvObject, int iFlags, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    IntPoint recTarget;

    piLocation = FindObjectLocation3ACFF(pvObject, iFlags);
    recTarget.iX = piLocation->iX;
    recTarget.iY = piLocation->iY;
    recTarget.iZ = piLocation->iZ;

    return movenodeposition(pvObject, recTarget.iX, recTarget.iY, recTarget.iZ, iMode);
}

// Address: 0x0003A065
void nop_3A065()
{
    LOG_INCOMPLETE_FUNCTION()
}

// Address: 0x0003A07F
void nop_3A07F()
{
    LOG_INCOMPLETE_FUNCTION()
}

// Address: 0x00072102
 // Address: 0x00072102
int NodeTravelExit(ObjectRecord *pvObject, int iTravelResult)
{
    LOG_INCOMPLETE_FUNCTION()

    nop_3A07F();
    bScriptRunState16001C = (unsigned char)iTravelResult;
    ClearNodeTags(pvObject);
    if (pvObject->bAiType == 7)
    {
        pvObject->bAiType = 0;
    }
    pvObject->pvFamily->Flags.bFlag01 = 13;
    if (pvObject == pvDebugMonitorObject1A642A && iTravelResult != 0)
    {
        DebugPrint5E89E("Monitor Object node exit %s", rgstrAiNodeTravelExitNames[iTravelResult]);
    }
    return FALSE;
}

// Address: 0x00070E2D
// Address: 0x00070E2D
intptr_t movenodeposition(ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMapRecord *pvNodeMap;
    IntPoint *pvDestinationNodePosition;
    NodeRecord *pvDestinationNode;
    IntPoint recXYZ;
    int iRandom;
    int iInsight;
    int iMoveFlags;
    IntPoint recObject;
    IntPoint recNode;
    int iFoundNode;
    int iRouteNode;
    int iRoute;
    int iRouteIndex;

    ValidateObjectNodeMap(pvObject);

    if (iScriptRunState160010 != 0)
    {
        if ((unsigned int)iScriptRunState160010 >= (unsigned int)recFrameRateState1A461C.iFrameStep)
        {
            iScriptRunState160010 -= recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            iScriptRunState160010 = 0;
        }
        return TRUE;
    }

    if ((pvObject->bMoveFlag1CE & 4) != 0 && bScriptRunState16001A != AI_TURN_BACK && pvObject->wUnknown1D2 != 1)
    {
        DebugPrint5E89E("MoveNodePosition: ID %d hit by ID %d", pvObject->iId, pvObject->wUnknown1D2);
        iRandom = rand_() & 3;
        if (iRandom == 1)
        {
            pvObject->iDestinationNodeIndex = pvObject->iPreviousDestinationNodeIndex;
            bScriptRunState16001A = AI_TURN_BACK;
        }
        if (iRandom == 2)
        {
            iScriptRunState160010 = 36;
            return TRUE;
        }
    }

    pvNodeMap = pvObject->pvNodeMap;
    if ((signed char)pvObject->bMoveFlag1CD >= 0 || pvObject->iDestinationNodeIndex == -1 || pvNodeMap == NULL)
    {
        bScriptRunState16001B = 0;
    }
    else if (++bScriptRunState16001B > 8)
    {
        bScriptRunState16001A = AI_STEP_BACKWARD;
    }

    if (IsObjectTurnedAwayFromPlayer(pvObject) == FALSE && bScriptRunState16001A != AI_TURN_BACK)
    {
        pvObject->iDestinationNodeIndex = pvObject->iPreviousDestinationNodeIndex;
        bScriptRunState16001A = AI_TURN_BACK;
    }

    recXYZ.iX = iTargetX >> 8;
    recXYZ.iY = iTargetY >> 8;
    recXYZ.iZ = iTargetZ >> 8;
    perhaps_recNodeTravelTarget1F0168.iX = iTargetX;
    perhaps_recNodeTravelTarget1F0168.iY = iTargetY;
    perhaps_recNodeTravelTarget1F0168.iZ = iTargetZ;
    perhaps_bNodeTravelTargetMark1A4E1D = 1;

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        if (pvObject->iDestinationNodeIndex == -1)
        {
            iMoveFlags = pvObject->iMoveFlags1CD;
            recObject.iX = pvObject->recPosition.iX >> 8;
            recObject.iY = pvObject->recPosition.iY >> 8;
            recObject.iZ = pvObject->recPosition.iZ >> 8;
            iInsight = IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ);
            DebugPrint5E89E("destination (%d,%d,%d) insight %d, object (%d,%d,%d), dnode (--,--,--), lc %d",
                            recXYZ.iX, recXYZ.iY, recXYZ.iZ, iInsight, recObject.iX, recObject.iY, recObject.iZ, iMoveFlags);
        }
        else
        {
            pvDestinationNodePosition = GetNodePosition(pvObject, pvObject->iDestinationNodeIndex);
            iMoveFlags = pvObject->iMoveFlags1CD;
            recNode.iX = pvDestinationNodePosition->iX >> 8;
            recNode.iY = pvDestinationNodePosition->iY >> 8;
            recNode.iZ = pvDestinationNodePosition->iZ >> 8;
            recObject.iX = pvObject->recPosition.iX >> 8;
            recObject.iY = pvObject->recPosition.iY >> 8;
            recObject.iZ = pvObject->recPosition.iZ >> 8;
            iInsight = IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ);
            DebugPrint5E89E("destination (%d,%d,%d) insight %d, object (%d,%d,%d), dnode (%d,%d,%d), lc %d",
                            recXYZ.iX, recXYZ.iY, recXYZ.iZ, iInsight, recObject.iX, recObject.iY, recObject.iZ, recNode.iX, recNode.iY, recNode.iZ, iMoveFlags);
        }
        DebugPrint5E89E("ai_mode %s, ai_var1 %d, ai_length %d, ai_delay %d",
                        rgstrAiModeNames[bScriptRunState16001A], wScriptRunState160018, iScriptRunState160014, bScriptRunState16001B);
        DebugPrint5E89E("time %d, node %d, dnode %d", iScriptRunFramesElapsed, pvObject->iNodeIndex, pvObject->iDestinationNodeIndex);
    }

    if (iDebugDisplayNodes != 0)
    {
        ShowMarkerB829A(recXYZ.iX, recXYZ.iY, AI_TARGET_MARKER_MODE, recXYZ.iZ, -1, 1, 256);
    }

    if (iDebugDisplayMonitorNodeMarkers != 0 && pvObject == pvDebugMonitorObject1A642A)
    {
        ShowMarkerB829A(recXYZ.iX, recXYZ.iY, AI_TARGET_MARKER_MODE, recXYZ.iZ, -1, 1, 256);
    }

    if (pvObject->bFallFlag != 0 || pvObject->bJumpState != 0)
    {
        pvObject->pvFamily->Flags.bFlag01 = 13;
        bScriptRunState16001A = pvObject->iDestinationNodeIndex != -1;
        pvObject->bAiType = 7;
        return TRUE;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        WeaponState15EdgePass9D6D6(pvObject);
        pvObject->pvFamily->Flags.bFlag01 = 13;
        bScriptRunState16001A = pvObject->iDestinationNodeIndex != -1;
        pvObject->bAiType = 7;
        return TRUE;
    }

    if (bScriptRunState16001A != AI_MOVE_IN_SIGHT && bScriptRunState16001A != AI_TURN_IN_SIGHT)
    {
        if (AtNodePos(pvObject, iTargetX, iTargetZ, iMode) != FALSE)
        {
            pvObject->recPosition.iX = iTargetX;
            pvObject->recPosition.iZ = iTargetZ;
            if (EnsureAiAnimationGroup(pvObject) == FALSE)
            {
                RunAnimationCommands(pvObject);
                return TRUE;
            }
            return NodeTravelExit(pvObject, TRV_NO_ERROR);
        }
    }

    if (bScriptRunState16001A != AI_ARRIVED && bScriptRunState16001A != AI_MOVE_IN_SIGHT)
    {
        pvNodeMap = pvObject->pvNodeMap;
        if (pvNodeMap == NULL)
        {
            bScriptRunState16001A = AI_NONE;
            if (FindNodeForPosition(recXYZ.iX, recXYZ.iY, recXYZ.iZ) == -1)
            {
                ClearNodeTags(pvObject);
                pvObject->pvFamily->Flags.bFlag01 = 13;
                if (pvObject->bAiType == 7)
                {
                    pvObject->bAiType = 0;
                }
                bScriptRunState16001C = TRV_NOT_ON_NODE_MAP;
                return FALSE;
            }
            pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
            pvNodeMap = pvObject->pvNodeMap;
        }
    }

    pvObject->pvFamily->Flags.bFlag01 = 12;

    if ((iDebugDisplayNodes != 0 || (iDebugDisplayMonitorNodeMarkers != 0 && pvObject == pvDebugMonitorObject1A642A))
        && pvObject->iDestinationNodeIndex != -1 && pvNodeMap != NULL)
    {
        pvDestinationNode = pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];
        ShowMarkerB829A((unsigned short)pvDestinationNode->recPosition.wX, pvDestinationNode->recPosition.wY - 16, AI_DESTINATION_NODE_MARKER_MODE,
                        (unsigned short)pvDestinationNode->recPosition.wZ, -1, 1, 256);
    }

    if ((pvObject->bUnknown1CF & 1) != 0)
    {
        ClearNodeTags(pvObject);
        if (pvObject->bUnknown1D1 >= 0x10)
        {
            if (bScriptRunState16001A != AI_WAIT_PANIC && bScriptRunState16001A != AI_STEP_BACKWARD)
            {
                bScriptRunState16001A = AI_STEP_BACKWARD;
            }
        }
        else
        {
            pvObject->recPosition.iX = pvObject->recUnknown108.iX;
            pvObject->recPosition.iY = pvObject->recUnknown108.iY;
            pvObject->recPosition.iZ = pvObject->recUnknown108.iZ;
        }
    }
    else if ((pvObject->wMoveFlags1CD & 0xA82) != 0)
    {
        ClearNodeTags(pvObject);
        bScriptRunState16001A = AI_NONE;
    }

    switch (bScriptRunState16001A)
    {
        case AI_NONE:
            ClearNodeTags(pvObject);
            nop_3A07F();
            if (pvObject->iNodeIndex == -1)
            {
                ClearNodeTags(pvObject);
                if (FindDestinationNodeNearObject(pvObject) != FALSE)
                {
                    bScriptRunState16001A = AI_TURN_TO;
                }
            }
            else
            {
                SetCurrentNode(pvObject, pvObject->iNodeIndex);
                bScriptRunState16001A = AI_FIND;
            }
            break;

        case AI_TURN_TO:
        case AI_TURN_BACK:
            if (pvObject->iDestinationNodeIndex == -1)
            {
                goto NoDestinationNode;
            }
            if (MoveObjectToNodeWithinMovementStep(pvObject, pvObject->iDestinationNodeIndex) == TRUE)
            {
                if (EnsureAiAnimationGroup(pvObject) != FALSE)
                {
                    goto SetFoundNode;
                }
                goto StopAnimation;
            }
            if (TurnToNode(pvObject, pvObject->iDestinationNodeIndex) == FALSE)
            {
                nop_3A07F();
                bScriptRunState16001A = AI_MOVE_TO;
                if (pvObject->pvFamily->Flags.bFlag5A != 0)
                {
                    if (GetLimitedRandomNumber(pvObject->pvFamily->Flags.bFlag5A) == 0)
                    {
                        bScriptRunState16001A = AI_IDLE;
                        wScriptRunState160018 = (int16_t)((rand_() & 0x7F) + 16);
                    }
                }
            }
            break;

        case AI_MOVE_TO:
            if (pvObject->iDestinationNodeIndex == -1)
            {
                goto NoDestinationNode;
            }
            if (pvObject->pvAiAnimation->bAnimationRanOut == 0)
            {
                TurnToNode(pvObject, pvObject->iDestinationNodeIndex);
            }
            if (MoveToNodeInSight(pvObject, pvObject->iDestinationNodeIndex, 0) == FALSE)
            {
                if (pvObject == pvDebugMonitorObject1A642A)
                {
                    DebugPrint5E89E("At node");
                }
                RunAnimationCommands(pvObject);
                if (EnsureAiAnimationGroup(pvObject) != FALSE)
                {
                    if (IsObjectAtNodeWithinStep(pvObject, pvObject->iDestinationNodeIndex, 0) != FALSE)
                    {
                        SetCurrentNode(pvObject, pvObject->iDestinationNodeIndex);
                        bScriptRunState16001A = AI_FIND;
                        if (pvObject == pvDebugMonitorObject1A642A)
                        {
                            DebugPrint5E89E("At node OK");
                        }
                    }
                    else
                    {
                        bScriptRunState16001A = AI_NONE;
                    }
                }
            }
            break;

        case AI_FIND:
            nop_3A065();
            if (pvObject->iNodeIndex == -1)
            {
                if (pvObject == pvDebugMonitorObject1A642A)
                {
                    DebugPrint5E89E("Monitor object: no current node");
                }
                goto NoDestinationNode;
            }
            iFoundNode = FindNearestNodeInNodeMap(pvNodeMap, recXYZ.iX, recXYZ.iY, recXYZ.iZ);
            if (iFoundNode == -1)
            {
                return NodeTravelExit(pvObject, TRV_DESTINATION_NODE_NOT_FOUND);
            }
            if (pvCurrentNodeMap1A4F43 == pvObject->pvNodeMap)
            {
                if (iFoundNode == pvObject->iNodeIndex)
                {
                    if (pvObject == pvDebugMonitorObject1A642A)
                    {
                        DebugPrint5E89E("Monitor object: Already at destination node");
                    }
                    ClearNodeTags(pvObject);
                    if (pvObject->pvFamily->Flags.bFlag5F != 0)
                    {
                        bScriptRunState16001A = AI_ARRIVED;
                    }
                    else
                    {
                        if (IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ) == FALSE)
                        {
                            return NodeTravelExit(pvObject, TRV_DESTINATION_NOT_IN_SIGHT);
                        }
                        bScriptRunState16001A = AI_TURN_IN_SIGHT;
                    }
                }
                else
                {
                    iRouteNode = iFoundNode;
                    if (iDebugDisplayMonitorNodeLogs != 0 && pvObject == pvDebugMonitorObject1A642A)
                    {
                        iNodePathTrace1A4F3B = 1;
                    }
                    iRoute = BreadthFirstRouteSearch(pvObject->pvNodeMap, pvObject->iNodeIndex, iRouteNode,
                                                     (unsigned char)pvObject->iId,
                                                     pvObject->pvFamily->Flags.bFlag5C, pvObject->pvFamily->Flags.bFlag5B);
                    if (pvObject == pvDebugMonitorObject1A642A)
                    {
                        DebugPrint5E89E("Monitor object: AI_FIND node %d, dnode %d, pre %d, post %d",
                                        pvObject->iNodeIndex, pvObject->iDestinationNodeIndex, iRouteNode, iRoute);
                    }
                    if (iRoute == -1)
                    {
                        return NodeTravelExit(pvObject, TRV_DESTINATION_NODE_NOT_FOUND2);
                    }
                    if (SetDestinationNode(pvObject, iRoute) == FALSE)
                    {
                        return NodeTravelExit(pvObject, TRV_FAIL_SETTING_DESTINATION_NODE);
                    }
                    if (iNodePathNeedsJump1A4F47 != 0)
                    {
                        bScriptRunState16001A = AI_TURN_TO_JUMP;
                    }
                    else
                    {
                        bScriptRunState16001A = AI_TURN_TO;
                    }
                }
                break;
            }
            if (pvObject == pvDebugMonitorObject1A642A)
            {
                DebugPrint5E89E("Monitor object: last node map is not the current, current 0x%p, last 0x%p",
                                pvObject->pvNodeMap, pvCurrentNodeMap1A4F43);
            }
            ClearNodeTags(pvObject);
            pvObject->pvNodeMap = pvCurrentNodeMap1A4F43;
            bScriptRunState16001A = AI_FIND;
            return TRUE;

        case AI_IDLE:
            if ((unsigned int)wScriptRunState160018 >= (unsigned int)recFrameRateState1A461C.iFrameStep)
            {
                wScriptRunState160018 -= (int16_t)recFrameRateState1A461C.iFrameStep;
            }
            else
            {
                wScriptRunState160018 = 0;
            }
            if (wScriptRunState160018 != 0 && IsHoldingWeapon(pvObject) == FALSE)
            {
                if (pvObject->pvAiAnimation->iCurrentAnimation == pvObject->iAnimationGroup
                    && (rand_() & 0x1F) == 0x1F)
                {
                    do
                    {
                        iRandom = rand_() & 3;
                    } while (iRandom > 2);
                    PlayAnimation(pvObject, iRandom + 1, 0);
                }
            }
            else
            {
                bScriptRunState16001A = AI_MOVE_TO;
            }
            break;

        case AI_MOVE_IN_SIGHT:
            ClearNodeTags(pvObject);
            if (pvObject->pvFamily->Flags.bFlag5F != 0)
            {
                bScriptRunState16001A = AI_ARRIVED;
                break;
            }
            if (IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ) == FALSE)
            {
                bScriptRunState16001A = AI_NONE;
                break;
            }
            pvObject->pvFamily->Flags.bFlag01 = 13;
            if (pvObject->bSlideFlag != 0)
            {
                bScriptRunState16001A = AI_NONE;
            }
            if (MoveObjectInSightToPosition(pvObject, iTargetX, iTargetZ, iMode) != FALSE)
            {
                if (pvObject->pvAiAnimation->bAnimationRanOut == 0)
                {
                    turntopos(pvObject, iTargetX, iTargetZ);
                }
                AddObjectToMapRemapQueue(pvObject);
                if (IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ) == FALSE)
                {
                    bScriptRunState16001A = AI_NONE;
                }
                break;
            }
            return NodeTravelExit(pvObject, TRV_NO_ERROR);

        case AI_TURN_TO_JUMP:
            if (pvObject->iDestinationNodeIndex == -1)
            {
                goto NoDestinationNode;
            }
            if (IsObjectAtNodeWithinStep(pvObject, pvObject->iDestinationNodeIndex, iMode) == TRUE)
            {
                goto SetFoundNode;
            }
            if (TurnToNode(pvObject, pvObject->iDestinationNodeIndex) == FALSE)
            {
                StartCharacterFallMeasure(pvObject);
            }
            break;

        case AI_ARRIVED:
            if (EnsureAiAnimationGroup(pvObject) == FALSE)
            {
                return TRUE;
            }
            return NodeTravelExit(pvObject, TRV_NO_ERROR);

        case AI_TURN_IN_SIGHT:
            ClearNodeTags(pvObject);
            if (pvObject->pvFamily->Flags.bFlag5F != 0)
            {
                bScriptRunState16001A = AI_ARRIVED;
            }
            else if (turntopos(pvObject, iTargetX, iTargetZ) == FALSE)
            {
                bScriptRunState16001A = AI_MOVE_IN_SIGHT;
            }
            break;

        case AI_STEP_BACKWARD:
            ClearNodeTags(pvObject);
            if (pvObject->pvFamily->Flags.bFlag5D != 0)
            {
                MoveBackward(pvObject, 1);
            }
            else
            {
                WalkBackward(pvObject, 1);
            }
            bScriptRunState16001A = AI_WAIT_PANIC;
            break;

        case AI_WAIT_PANIC:
            if (pvObject->pvAiAnimation->iCurrentAnimation == pvObject->iAnimationGroup)
            {
                bScriptRunState16001A = AI_NONE;
            }
            break;

        case AI_PICK_CHILD:
            if (EnsureAiAnimationGroup(pvObject) != FALSE)
            {
                bScriptRunState16001A = AI_TURN_TO;
                pvDestinationNode = pvNodeMap->rgpvNodes[pvObject->iDestinationNodeIndex];
                for (iRouteIndex = 0; iRouteIndex < 10; iRouteIndex++)
                {
                    iRandom = GetLimitedRandomNumber(pvDestinationNode->bRouteCount);
                    if (SetDestinationNode(pvObject, pvDestinationNode->rgRoutes[iRandom].iNodeIndex) != FALSE)
                    {
                        break;
                    }
                }
                break;
            }
            goto StopAnimation;

        default:
            bScriptRunState16001A = AI_NONE;
            break;

        SetFoundNode:
            SetCurrentNode(pvObject, pvObject->iDestinationNodeIndex);
            bScriptRunState16001A = AI_FIND;
            break;

        StopAnimation:
            RunAnimationCommands(pvObject);
            break;

        NoDestinationNode:
            ClearNodeTags(pvObject);
            bScriptRunState16001A = AI_NONE;
            break;
    }

    pvObject->bAiType = 7;
    AddObjectToMapRemapQueue(pvObject);
    return TRUE;
}

// Address: 0x00069FB7
// Address: 0x00069FB7
int StartCharacterFallMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if ((pvObject != pvPlayerObject || iPlayerState1DE9E8 == 0)
        && IsCharacterKnockedDown(pvObject) == 0
        && IsInDeepWater(pvObject) == 0
        && pvObject->pvGateRecord == NULL
        && pvObject->bJumpState == 0
        && pvObject->bFallFlag == 0
        && pvObject->bSlideFlag == 0
        && (pvObject->bWeaponState == 0 || pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        && (pvObject != pvPlayerObject
            || pvObject->pvFamily->Flags.bPlayerSheathed != 1
            || (IsInWater(pvObject) == 0 && IsInDeepWater(pvObject) == 0)))
    {
        pvObject->bUnknown107 = FALSE;

        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            WeaponState15Handler9D7C9(pvObject);
            return 0;
        }

        if (GrabStandingItem(pvObject) != 0)
        {
            return 0;
        }

        if (pvObject == pvPlayerObject)
        {
            iPlayerState1DE9E8 = 6;
        }

        pvObject->iJumpTargetY1C2 = pvObject->recPosition.iY;
        pvObject->bJumpTimer1C6 = 0;
        pvObject->iMoveDistance1C7 = 0;
        pvObject->bJumpState = JUMP_STATE_JUMP_FORWARD;

        if (pvObject->bTorchBurn != 0)
        {
            PlayAnimation(pvObject, ANIM_JUMP_START_TORCH, 0);
        }
        else
        {
            PlayAnimation(pvObject, ANIM_JUMP_START, 0);
        }
    }

    return 0;
}

// Address: 0x0006D2D8
// Address: 0x0006D2D8
int MoveToNodeInSight(ObjectRecord *pvObject, int iNodeIndex, int iFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvNode;

    if (iNodeIndex == -1 || pvObject->pvNodeMap == NULL)
    {
        return FALSE;
    }

    pvNode = pvObject->pvNodeMap->rgpvNodes[iNodeIndex];

    return MoveObjectInSightToPosition(pvObject, (unsigned short)pvNode->recPosition.wX << 8,
                                                  (unsigned short)pvNode->recPosition.wZ << 8, iFlag);
}

// Address: 0x0006D362
// Address: 0x0006D362
int MoveToNodeBackwardInSight(ObjectRecord *pvObject, int iNodeIndex, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeRecord *pvNode;

    if (iNodeIndex == -1 || pvObject->pvNodeMap == NULL)
    {
        return FALSE;
    }

    pvNode = pvObject->pvNodeMap->rgpvNodes[iNodeIndex];

    return MoveObjectBackwardInSightToPosition(pvObject, (unsigned short)pvNode->recPosition.wX << 8,
        (unsigned short)pvNode->recPosition.wZ << 8, iMode);
}

// Address: 0x0006D3EC
// Address: 0x0006D3EC
int MoveObjectInSightToPosition(ObjectRecord *pvObject, int iX, int iZ, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord recSavedAiAnimation;
    IntPoint recOldPosition;
    int *piPositionBlock;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    int iTargetAngle;

    piPositionBlock = GetMapPositionBlock(pvObject);

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;

    if (AtNodePos(pvObject, iX, iZ, iMode) != FALSE)
    {
        pvObject->recPosition.iX = iX;
        pvObject->recPosition.iZ = iZ;

        if (EnsureAiAnimationGroup(pvObject) != FALSE)
        {
            return FALSE;
        }

        pvObject->pvAiAnimation->bAnimationRanOut = TRUE;
        RunAnimationCommands(pvObject);
        return TRUE;
    }

    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));

    if (pvObject->pvFamily->Flags.bFlag5D != 0)
    {
        MoveForward(pvObject, 1);
    }
    else
    {
        WalkForward(pvObject, 1);
    }

    iTargetAngle = -AngleFromPositionDelta(iX - piPositionBlock[0], iZ - piPositionBlock[2]) & 0x7FF;
    iTargetAngle = -(iTargetAngle - pvObject->recAngle.iY) & 0x7FF;

    if (iTargetAngle > 1792 || iTargetAngle < 256)
    {
        return TRUE;
    }

    bCharacterMovedForward1A4DFB = FALSE;

    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    if (EnsureAiAnimationGroup(pvObject) != FALSE)
    {
        return FALSE;
    }

    RunAnimationCommands(pvObject);
    pvObject->pvAiAnimation->bAnimationRanOut = TRUE;
    return TRUE;
}

// Address: 0x0006D5F2
// Address: 0x0006D5F2
int MoveObjectBackwardInSightToPosition(ObjectRecord *pvObject, int iX, int iZ, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    if (AtNodePos(pvObject, iX, iZ, iMode) != FALSE)
    {
        return FALSE;
    }

    if (pvObject->pvFamily->Flags.bFlag5D != 0)
    {
        return StepCharacterBackwardWithMoveCommandTowardsPosition(pvObject, iX, iZ);
    }

    return StepCharacterBackwardTowardsPosition(pvObject, iX, iZ);
}

// Address: 0x0006D669
// Address: 0x0006D669
int StepCharacterForwardWithMoveCommandTowardsPosition(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    AiAnimationRecord recSavedAiAnimation;
    int *piPositionBlock;
    int iTargetAngle;
    int iAngleDelta;

    piPositionBlock = GetMapPositionBlock(pvObject);

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;
    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));
    MoveForward(pvObject, 1);

    iTargetAngle = -AngleFromPositionDelta(iX - piPositionBlock[0], iZ - piPositionBlock[2]) & 0x7FF;
    iAngleDelta = (pvObject->recAngle.iY - iTargetAngle) & 0x7FF;

    if (iAngleDelta > 1792 || iAngleDelta < 256)
    {
        return TRUE;
    }

    bCharacterMovedForward1A4DFB = FALSE;
    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    return FALSE;
}

// Address: 0x0006D7BD
// Address: 0x0006D7BD
int StepCharacterBackwardWithMoveCommandTowardsPosition(ObjectRecord *pvObject, int iX, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recOldPosition;
    char bOldMoveState;
    int wOldAnimationFrame;
    int wOldAnimationHandle;
    AiAnimationRecord recSavedAiAnimation;
    int iOldDistance;

    iOldDistance = Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ);

    recOldPosition = pvObject->recPosition;
    bOldMoveState = pvObject->bMoveState;
    wOldAnimationFrame = pvObject->wCharacterAnimationFrame;
    wOldAnimationHandle = pvObject->wCharacterAnimationHandle;
    memcpy(&recSavedAiAnimation, pvObject->pvAiAnimation, sizeof(AiAnimationRecord));
    MoveBackward(pvObject, 1);

    if (Distance(pvObject->recPosition.iX - iX, 0, pvObject->recPosition.iZ - iZ) <= iOldDistance)
    {
        return TRUE;
    }

    bCharacterMovedBackward1A4DFC = FALSE;
    pvObject->recPosition = recOldPosition;
    pvObject->bMoveState = bOldMoveState;
    memcpy(pvObject->pvAiAnimation, &recSavedAiAnimation, sizeof(AiAnimationRecord));
    pvObject->wCharacterAnimationFrame = wOldAnimationFrame;
    pvObject->wCharacterAnimationHandle = wOldAnimationHandle;
    pvObject->recPosition.iX = iX;
    pvObject->recPosition.iZ = iZ;

    return FALSE;
}

// Address: 0x00071CE5
// Address: 0x00071CE5
intptr_t atnodemarker(ObjectRecord *pvObject, int iMarker, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    MapMarkerRecord *pvMarker;
    IntPoint recMarker;

    pvMarker = GetMapMarker(iMarker);
    recMarker.iX = pvMarker->recPosition.iX << 8;
    recMarker.iY = pvMarker->recPosition.iY << 8;
    recMarker.iZ = pvMarker->recPosition.iZ << 8;

    return Distance(recMarker.iX - pvObject->recPosition.iX, recMarker.iY - pvObject->recPosition.iY,
                    recMarker.iZ - pvObject->recPosition.iZ) <= iDistance;
}

// Address: 0x00071D72
// Address: 0x00071D72
intptr_t atnodelocation(ObjectRecord *pvObject, int iFlags, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    int iRadius;

    piLocation = FindObjectLocation3ACFF(pvObject, iFlags);
    iRadius = pvObject->recSize.recRadius.iY / 2;

    return abs(piLocation->iY - pvObject->recPosition.iY) >> 8 <= iRadius
        && Distance(piLocation->iX - pvObject->recPosition.iX, 0, piLocation->iZ - pvObject->recPosition.iZ) <= iDistance;
}

// Address: 0x00071E1B
// Address: 0x00071E1B
intptr_t atnodeposition(ObjectRecord *pvObject, int iX, int iY, int iZ, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    return Distance(iX - pvObject->recPosition.iX, iY - pvObject->recPosition.iY,
                    iZ - pvObject->recPosition.iZ) <= iDistance;
}

// Address: 0x00071E7D
// Address: 0x00071E7D
void SaveObjectScriptRunState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    iScriptRunState160014 = pvObject->iAiLength;
    wScriptRunState160018 = pvObject->iAiVariable1;
    bScriptRunState16001A = pvObject->bAiMode;
    bScriptRunState16001B = pvObject->bAiDelay;
}

// Address: 0x00071ED1
// Address: 0x00071ED1
void RestoreObjectScriptRunState(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->iAiLength = iScriptRunState160014;
    pvObject->iAiVariable1 = wScriptRunState160018;
    pvObject->bAiMode = bScriptRunState16001A;
    pvObject->bAiDelay = bScriptRunState16001B;
}

// Address: 0x0007205D
// Address: 0x0007205D
int MoveNodePositionWithScriptState(ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;
    int iTooFarDistance;

    SaveObjectScriptRunState(pvObject);
    iResult = (int)movenodeposition(pvObject, iTargetX, iTargetY, iTargetZ, iMode);
    RestoreObjectScriptRunState(pvObject);

    iTooFarDistance = (8192 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
    if (Distance(pvObject->recPosition.iX - pvObject->iPositionX3, 0, pvObject->recPosition.iZ - pvObject->iPositionZ3) > iTooFarDistance)
    {
        pvObject->recPosition.iX = pvObject->iPositionX3;
        pvObject->recPosition.iY = pvObject->iPositionY3;
        pvObject->recPosition.iZ = pvObject->iPositionZ3;
    }

    return iResult;
}

// Address: 0x0007218F
// Address: 0x0007218F
intptr_t moveposition(ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recXYZ;
    int iInsight;
    int iRandom;

    ClearNodeTags(pvObject);
    recXYZ.iX = iTargetX >> 8;
    recXYZ.iY = iTargetY >> 8;
    recXYZ.iZ = iTargetZ >> 8;

    if (pvObject == pvDebugMonitorObject1A642A)
    {
        iInsight = IsPositionInObjectSight(pvObject, iTargetX, iTargetY, iTargetZ);
        DebugPrint5E89E("destination (%d,%d,%d) insight %d, object (%d,%d,%d) lc %d",
                        recXYZ.iX, recXYZ.iY, recXYZ.iZ, iInsight, pvObject->recPosition.iX >> 8, pvObject->recPosition.iY >> 8,
                        pvObject->recPosition.iZ >> 8, pvObject->iMoveFlags1CD);
        DebugPrint5E89E("ai_mode %s, ai_var1 %d, ai_length %d, ai_delay %d",
                        rgstrAiModeNames[bScriptRunState16001A], iScriptRunState160014 >> 16, iScriptRunState160014,
                        bScriptRunState16001B);
        DebugPrint5E89E("time %d, node %d, dnode %d", iScriptRunFramesElapsed, pvObject->iNodeIndex, pvObject->iDestinationNodeIndex);
    }

    if (iDebugDisplayNodes != 0 || (iDebugDisplayMonitorNodeMarkers != 0 && pvObject == pvDebugMonitorObject1A642A))
    {
        ShowMarkerB829A(recXYZ.iX, recXYZ.iY, AI_TARGET_MARKER_MODE, recXYZ.iZ, -1, 1, 256);
    }

    if (pvObject->bFallFlag != 0 || pvObject->bJumpState != 0)
    {
        pvObject->pvFamily->Flags.bFlag01 = 13;
        bScriptRunState16001A = AI_NONE;
        pvObject->bAiType = 7;
        return TRUE;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        WeaponState15EdgePass9D6D6(pvObject);
        pvObject->pvFamily->Flags.bFlag01 = 13;
        bScriptRunState16001A = AI_NONE;
        pvObject->bAiType = 7;
        return TRUE;
    }

    if (bScriptRunState16001A != AI_MOVE_IN_SIGHT && bScriptRunState16001A != AI_TURN_IN_SIGHT)
    {
        if (AtNodePos(pvObject, iTargetX, iTargetZ, iMode) != FALSE)
        {
            SetAiAnimation(pvObject, pvObject->iAnimationGroup, 0);
            return NodeTravelExit(pvObject, TRV_NO_ERROR);
        }
    }

    pvObject->pvFamily->Flags.bFlag01 = 12;

    switch (bScriptRunState16001A)
    {
        case AI_NONE:
            nop_3A07F();
            bScriptRunState16001A = AI_TURN_IN_SIGHT;
            break;

        case AI_IDLE:
            if ((unsigned int)(iScriptRunState160014 >> 16) >= (unsigned int)recFrameRateState1A461C.iFrameStep)
            {
                wScriptRunState160018 -= (int16_t)recFrameRateState1A461C.iFrameStep;
            }
            else
            {
                wScriptRunState160018 = 0;
            }
            if (wScriptRunState160018 == 0)
            {
                bScriptRunState16001A = AI_MOVE_TO;
            }
            else if (IsHoldingWeapon(pvObject) != 0)
            {
                bScriptRunState16001A = AI_MOVE_TO;
            }
            else if (pvObject->pvAiAnimation->iCurrentAnimation == pvObject->iAnimationGroup && (rand_() & 0x1F) == 0x1F)
            {
                do
                {
                    iRandom = rand_() & 3;
                } while (iRandom > 2);
                PlayAnimation(pvObject, iRandom + 1, 0);
            }
            break;

        case AI_MOVE_IN_SIGHT:
            pvObject->pvFamily->Flags.bFlag01 = 13;
            if (pvObject->bSlideFlag != 0)
            {
                bScriptRunState16001A = AI_NONE;
            }
            if (MoveObjectInSightToPosition(pvObject, iTargetX, iTargetZ, iMode) == FALSE)
            {
                return NodeTravelExit(pvObject, TRV_NO_ERROR);
            }
            if (pvObject->pvAiAnimation->bAnimationRanOut == 0)
            {
                turntopos(pvObject, iTargetX, iTargetZ);
            }
            AddObjectToMapRemapQueue(pvObject);
            break;

        case AI_ARRIVED:
            nop_3A065();
            if (EnsureAiAnimationGroup(pvObject) == FALSE)
            {
                return TRUE;
            }
            return NodeTravelExit(pvObject, TRV_NO_ERROR);

        case AI_TURN_IN_SIGHT:
            if (turntopos(pvObject, iTargetX, iTargetZ) == FALSE)
            {
                bScriptRunState16001A = AI_MOVE_IN_SIGHT;
            }
            break;

        default:
            bScriptRunState16001A = AI_NONE;
            break;
    }

    pvObject->bAiType = 7;
    return TRUE;
}

// Address: 0x00072579
// Address: 0x00072579
intptr_t movemarker(ObjectRecord *pvObject, int iMarker, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    MapMarkerRecord *pvMarker;
    IntPoint recTarget;

    pvMarker = GetMapMarker(iMarker);
    recTarget.iX = pvMarker->recPosition.iX << 8;
    recTarget.iY = (pvMarker->recPosition.iY - pvObject->recSize.recMin.iY) << 8;
    recTarget.iZ = pvMarker->recPosition.iZ << 8;

    return moveposition(pvObject, recTarget.iX, recTarget.iY, recTarget.iZ, iMode);
}

// Address: 0x000725ED
// Address: 0x000725ED
intptr_t movelocation(ObjectRecord *pvObject, int iFlags, int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *piLocation;
    IntPoint recTarget;

    piLocation = FindObjectLocation3ACFF(pvObject, iFlags);
    recTarget.iX = piLocation->iX;
    recTarget.iY = piLocation->iY;
    recTarget.iZ = piLocation->iZ;

    return moveposition(pvObject, recTarget.iX, recTarget.iY, recTarget.iZ, iMode);
}

// Address: 0x00040291
intptr_t xresetcamera(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recAngleTemp;

    LockoutPlayer(pvPlayerObject, 0);
    ClearCameraRecordFields(pvPlayerObject);
    ClearObjectFlag2(pvPlayerObject);
    ClearObjectFlag0x10(pvPlayerObject);
    ClearObjectFlag1(pvPlayerObject);
    ClearObjectFlag4(pvPlayerObject);
    ClearObjectFlag8(pvPlayerObject);
    SetIdentityMatrix(pvPlayerObject->recAnimation.rgfltMatrix2C);
    RotateMatrixY(pvPlayerObject->recAnimation.rgfltMatrix2C, (-pvPlayerObject->recAngle.iY) & 0x7FF);
    RotateMatrixX(pvPlayerObject->recAnimation.rgfltMatrix2C, (-pvPlayerObject->recAngle.iX) & 0x7FF);
    RotateMatrixZ(pvPlayerObject->recAnimation.rgfltMatrix2C, (-pvPlayerObject->recAngle.iZ) & 0x7FF);
    memcpy(&pvPlayerObject->recAppliedAngle.iX, &pvPlayerObject->recAngle.iX, sizeof(IntPoint));
    memcpy(&recAngleTemp, &pvPlayerObject->recAppliedAngle.iX, sizeof(IntPoint));
    memcpy(&pvPlayerObject->recStartAngle.iX, &recAngleTemp, sizeof(IntPoint));
    bCameraScriptActive1A3845 = FALSE;
    dwCameraScriptDepth1A3847 = 0;
    ClearCameraRecordFields(pvCameraObject1A3839);
    ClearObjectFlag2(pvCameraObject1A3839);
    ClearObjectFlag0x10(pvCameraObject1A3839);
    ClearObjectFlag1(pvCameraObject1A3839);
    ClearObjectFlag4(pvCameraObject1A3839);
    ClearObjectFlag8(pvCameraObject1A3839);
    ApplyCameraParameters();
    return 0;
}

// Address: 0x0004ADE4
// Address: 0x0004ADE4
intptr_t spare0parm0(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AE16
// Address: 0x0004AE16
intptr_t spare1parm0(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AE48
// Address: 0x0004AE48
intptr_t spare0parm1(ObjectRecord *pvObject, int iParameter1)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AE7B
// Address: 0x0004AE7B
intptr_t spare1parm1(ObjectRecord *pvObject, int iParameter1)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AEAE
// Address: 0x0004AEAE
intptr_t spare0parm2(ObjectRecord *pvObject, int iParameter1, int iParameter2)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AEE2
// Address: 0x0004AEE2
intptr_t spare1parm2(ObjectRecord *pvObject, int iParameter1, int iParameter2)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AF16
// Address: 0x0004AF16
intptr_t spare0parm3(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AF4B
// Address: 0x0004AF4B
intptr_t spare1parm3(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AF80
// Address: 0x0004AF80
intptr_t spare0parm4(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AFB7
// Address: 0x0004AFB7
intptr_t spare1parm4(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004AFEE
// Address: 0x0004AFEE
intptr_t spare0parm5(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004B025
// Address: 0x0004B025
intptr_t spare1parm5(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004B05C
// Address: 0x0004B05C
intptr_t spare0parm6(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004B093
// Address: 0x0004B093
intptr_t spare1parm6(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004B0CA
// Address: 0x0004B0CA
intptr_t spare0parm7(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6, int iParameter7)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}

// Address: 0x0004B101
// Address: 0x0004B101
intptr_t spare1parm7(ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6, int iParameter7)
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E("0x%p Spare function");

    return 0;
}
// Address: 0x0006387D
void RestoreObjectAfterWorldLoad6387D(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSegmentStart;
    IntPoint recSegmentEnd;
    CollisionList *pvList;
    int iBestWeight;
    int iBestHeight;
    int iScapeHeight;
    int iHitDistance;
    int iSlopeClass;
    int iListIndex;
    int iEntryIndex;

    iBestWeight = 65536;
    StoreMapPositionOfObject(pvObject);
    bMapChainFlaggedObjectsOnly1A37AA = TRUE;
    BuildMapChainAtPosition(pvObject->recPosition.iX >> 8, pvObject->recPosition.iZ >> 8, 0);
    bMapChainFlaggedObjectsOnly1A37AA = FALSE;
    if (bTempSaveGameLoaded1E05A8 == 0)
    {
        NewScene();
        MapFamilyFrame();
        UpdateGroupSystem9C878();
        Maintain3DManager5365E();
        RenderMapList();
        pvObject->iPositionX3 = pvObject->recPosition.iX;
        pvObject->iPositionY3 = pvObject->recPosition.iY;
        pvObject->iPositionZ3 = pvObject->recPosition.iZ;
        CloneObjectCollideSphere3AFF8(pvObject);
    }
    BuildPreCollide(&pvObject->recPosition, 1000, pvObject->pvAnimationBlock);
    recSegmentStart.iX = recMapPosition1BB28C.iX;
    recSegmentEnd.iX = recSegmentStart.iX;
    recSegmentStart.iZ = recMapPosition1BB28C.iZ;
    recSegmentEnd.iZ = recSegmentStart.iZ;
    recSegmentStart.iY = pvObject->recSize.recMax.iY + recMapPosition1BB28C.iY - 500;
    recSegmentEnd.iY = pvObject->recSize.recMax.iY + recMapPosition1BB28C.iY + 500;
    if (bWorldSystemOpen1A3671 != 0)
    {
#if defined(PORTED)
        iScapeHeight = (int)nearbyint(ScapeHeightAtPoint((float)recMapPosition1BB28C.iX, (float)recMapPosition1BB28C.iZ));
#else
        iScapeHeight = (int)ScapeHeightAtPoint((float)recMapPosition1BB28C.iX, (float)recMapPosition1BB28C.iZ);
#endif
        if (iScapeHeight > recSegmentStart.iY && iScapeHeight < recSegmentEnd.iY)
        {
            iBestWeight = abs(16384 - ((8388 * abs(iScapeHeight - recSegmentStart.iY)) >> 8));
            iBestHeight = iScapeHeight;
        }
    }
    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSegmentStart.iX, &recSegmentEnd.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                if (iSlopeClass == 4 || iSlopeClass == 2)
                {
                    iHitDistance = abs(16384 - (int)pvList->rgEntry[iEntryIndex].dwDistance);
                    if (iHitDistance < iBestWeight)
                    {
                        iBestWeight = iHitDistance;
                        iBestHeight = pvList->rgEntry[iEntryIndex].recPosition.iY;
                    }
                }
            }
        }
    }
    if (iBestWeight != 65536)
    {
        iBestHeight = ((iBestHeight - pvObject->recSize.recMax.iY) << 8) + iSystemStandingHeight;
        pvObject->recPosition.iY = iBestHeight;
    }
}




// Address: 0x001FA3C8
RECORD_SIZE_CHECK(ShowItemRequest1FA3C8SizeCheck, ShowItemRequest1FA3C8, 0x14, 20);

// Address: 0x001FA3C8
ShowItemRequest1FA3C8 recShowItemRequest1FA3C8;

// Address: 0x001637F3
int HasFreeScriptStringBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlockIndex;

    for (iBlockIndex = 0; iBlockIndex < SCRIPT_RUN_SLOT_COUNT; ++iBlockIndex)
    {
        if (pvObject->pbStringBlock[iBlockIndex] != NULL
            && pvObject->rgbScriptRunFlags2B5[iBlockIndex] == 0)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x0016382C
static unsigned char HasRunnableScriptStringBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlockIndex;

    for (iBlockIndex = 0; iBlockIndex < SCRIPT_RUN_SLOT_COUNT; ++iBlockIndex)
    {
        if (pvObject->rgbScriptRunFrames2AF[iBlockIndex] != 0
            && pvObject->pbStringBlock[iBlockIndex] != NULL
            && pvObject->pbStringBlock[iBlockIndex] <= pvObject->pbScriptDataStart
            && pvObject->rgbScriptRunFlags2B5[iBlockIndex] == 0)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x001631CB
#define SCRIPT_STATEMENT_FIRST 0
#define SCRIPT_STATEMENT_STEP_OVER_CALL 0
#define SCRIPT_STATEMENT_STEP_OVER_CALL_REPEAT 1
#define SCRIPT_STATEMENT_RUN_FUNCTION 2
#define SCRIPT_STATEMENT_CONDITION 3
#define SCRIPT_STATEMENT_JUMP 4
#define SCRIPT_STATEMENT_JUMP_AND_RELEASE_SYNC 5
#define SCRIPT_STATEMENT_SET_FLAG 6
#define SCRIPT_STATEMENT_END_OF_SCRIPT 7
#define SCRIPT_STATEMENT_CALL_STATEMENT 8
#define SCRIPT_STATEMENT_END_OF_SCRIPT_ALT 9
#define SCRIPT_STATEMENT_SET_SCRIPT_STACK 10
#define SCRIPT_STATEMENT_INCREMENT_FLAG 11
#define SCRIPT_STATEMENT_DECREMENT_FLAG 12
#define SCRIPT_STATEMENT_INCREMENT_SCRIPT_STACK 13
#define SCRIPT_STATEMENT_DECREMENT_SCRIPT_STACK 14
#define SCRIPT_STATEMENT_INCREMENT_OBJECT_VARIABLE 15
#define SCRIPT_STATEMENT_DECREMENT_OBJECT_VARIABLE 16
#define SCRIPT_STATEMENT_CALL_JUMP 17
#define SCRIPT_STATEMENT_RETURN_TO_SAVED_POSITION 18
#define SCRIPT_STATEMENT_RETURN_FROM_SCRIPT 19
#define SCRIPT_STATEMENT_SET_OBJECT_VARIABLE 20
#define SCRIPT_STATEMENT_NOP_21 21
#define SCRIPT_STATEMENT_NOP_22 22
#define SCRIPT_STATEMENT_SET_BYTE_25B 23
#define SCRIPT_STATEMENT_SET_SCRIPT_DATA_END 24
#define SCRIPT_STATEMENT_STEP_OVER_CALL_ON_OBJECT 25
#define SCRIPT_STATEMENT_RUN_FUNCTION_ON_OBJECT 26
#define SCRIPT_STATEMENT_CLEAR_STRING_BLOCK_RUN 27
#define SCRIPT_STATEMENT_SET_STRING_BLOCK_BUSY 28
#define SCRIPT_STATEMENT_CLEAR_STRING_BLOCK_BUSY 29
#define SCRIPT_STATEMENT_CONDITIONAL_SKIP 30
#define SCRIPT_STATEMENT_LAST 30

#define SCRIPT_EXPRESSION_OPERATOR_COUNT 10
#define SCRIPT_EXPRESSION_OPERATOR_FIRST 1
#define SCRIPT_EXPRESSION_OPERATOR_ADD 1
#define SCRIPT_EXPRESSION_OPERATOR_SUBTRACT 2
#define SCRIPT_EXPRESSION_OPERATOR_MULTIPLY 3
#define SCRIPT_EXPRESSION_OPERATOR_DIVIDE 4
#define SCRIPT_EXPRESSION_OPERATOR_SHIFT_LEFT 5
#define SCRIPT_EXPRESSION_OPERATOR_SHIFT_RIGHT 6
#define SCRIPT_EXPRESSION_OPERATOR_AND 7
#define SCRIPT_EXPRESSION_OPERATOR_OR 8
#define SCRIPT_EXPRESSION_OPERATOR_XOR 9
#define SCRIPT_EXPRESSION_OPERATOR_LAST 9

#define SCRIPT_OPERAND_TYPE_FUNCTION 2
#define SCRIPT_OPERAND_TYPE_FLAG_VALUE 6
#define SCRIPT_OPERAND_TYPE_INT_LITERAL 7
#define SCRIPT_OPERAND_TYPE_VARIABLE 20
#define SCRIPT_OPERAND_TYPE_FUNCTION_ON_OBJECT 26

#define SCRIPT_OPERAND_STEP_UP 10
#define SCRIPT_OPERAND_STEP_DOWN 11

#define SCRIPT_COMPARISON_FIRST 0
#define SCRIPT_COMPARISON_EQUAL 0
#define SCRIPT_COMPARISON_NOT_EQUAL 1
#define SCRIPT_COMPARISON_LESS 2
#define SCRIPT_COMPARISON_GREATER 3
#define SCRIPT_COMPARISON_LESS_OR_EQUAL 4
#define SCRIPT_COMPARISON_GREATER_OR_EQUAL 5
#define SCRIPT_COMPARISON_LAST 5

#define SCRIPT_CONDITION_OPERATOR_END 0
#define SCRIPT_CONDITION_OPERATOR_AND 1

#define SCRIPT_CONDITION_TARGET_SIZE 4

static ObjectRecord *RunObjectTaskScript(ObjectRecord *pvObject);
static void RunScriptProgram(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char HasRunnableScriptStringBlock(ObjectRecord *pvObject);
static unsigned char RunObjectScriptStringBlocks(ObjectRecord *pvObject);
static intptr_t ReadScriptParameter(ObjectRecord *pvObject, unsigned char *pbParameter);
static intptr_t ReadScriptObjectVariableParameter(ObjectRecord *pvObject, unsigned char *pbParameter);
static ObjectRecord *ResolveScriptObjectParameter(ObjectRecord *pvObject, unsigned char **ppbParameter);
static int StepOverScriptCall(ObjectRecord *pvObject, unsigned char **ppbScript);
static int FindScriptStringBlock(ObjectRecord *pvObject, unsigned char *pbScript);
static void SetScriptStringBlockRun(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *ClearScriptStringBlockRunAtPosition(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *SetScriptStringBlockBusyAtPosition(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *ClearScriptStringBlockBusyAtPosition(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *EvaluateScriptCondition(ObjectRecord *pvObject, unsigned char *pbScript);
static int EvaluateScriptConditionValue(ObjectRecord *pvObject, unsigned char **ppbScript);
static intptr_t ReadScriptConditionValueOperand(ObjectRecord *pvObject, unsigned char **ppbScript);
static unsigned char *IncrementFlagValueByScriptIndex(unsigned char *pbScript);
static unsigned char *DecrementFlagValueByScriptIndex(unsigned char *pbScript);
static unsigned char *IncrementScriptStackValue(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *DecrementScriptStackValue(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *SetFlagValueFromScriptValue(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *SetObjectVariableValueFromScriptValue(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *IncrementObjectVariableValueByScriptIndex(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *DecrementObjectVariableValueByScriptIndex(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *SetScriptStackValueFromScriptValue(ObjectRecord *pvObject, unsigned char *pbScript);
static intptr_t ReadScriptExpressionValue(ObjectRecord *pvObject, unsigned char **ppbScript);
static intptr_t ScriptExpressionOperatorAdd(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorSubtract(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorMultiply(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorDivide(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorShiftLeft(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorShiftRight(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorAnd(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorOr(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ScriptExpressionOperatorXor(intptr_t ptrLeft, intptr_t ptrRight);
static intptr_t ReadScriptExpressionOperand(ObjectRecord *pvObject, unsigned char **ppbScript);
static void ApplyScriptOperandStep(intptr_t *pptrValue, unsigned char **ppbScript);
static unsigned char *ResolveScriptJumpTarget(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *SkipScriptStatementByRunState(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *SetScriptReturnPositionAndJumpTarget(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *RunScriptFunctionAndStepOver(ObjectRecord *pvObject, unsigned char *pbScript);
static unsigned char *RunScriptCallStatement(ObjectRecord *pvObject, unsigned char *pbScript);
static void RestoreScriptRunState(ObjectRecord *pvObject, int iSlotCountdown);
static void SaveScriptRunState(ObjectRecord *pvObject, int iSlotCountdown);
#if defined(_DEBUG)
static int IsTracedScriptObject(ObjectRecord *pvObject);
#endif

#if defined(SCRIPT_DEBUG)
static int iDiagnosticLongRunReportCount = 0;

static int iDiagnosticHalfPointerReportCount = 0;

static int iDiagnosticSlotsFullReportCount = 0;

static int iDebugConditionWalkTrace = 0;

static int iDebugConditionWalkLogCount = 0;
#endif

// Address: 0x001637EF
static ObjectRecord *pvScriptStepObject = NULL;

// Address: 0x00163AC9
static ObjectRecord *pvScriptSlotObject = NULL;

// Address: 0x00163B25
static ObjectRecord *pvScriptConditionObject = NULL;

// Address: 0x00163E39
static ObjectRecord *pvScriptConditionValueObject = NULL;

typedef intptr_t (*SCRIPT_EXPRESSION_OPERATOR)(intptr_t ptrLeft, intptr_t ptrRight);

// Address: 0x0016409C
SCRIPT_EXPRESSION_OPERATOR rgpfnScriptExpressionOperators16409C[SCRIPT_EXPRESSION_OPERATOR_COUNT] = {
    NULL,
    ScriptExpressionOperatorAdd,
    ScriptExpressionOperatorSubtract,
    ScriptExpressionOperatorMultiply,
    ScriptExpressionOperatorDivide,
    ScriptExpressionOperatorShiftLeft,
    ScriptExpressionOperatorShiftRight,
    ScriptExpressionOperatorAnd,
    ScriptExpressionOperatorOr,
    ScriptExpressionOperatorXor
};

// Address: 0x00163442
static int StepOverScriptCall(ObjectRecord *pvObject, unsigned char **ppbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbScript = *ppbScript;

    if (FindScriptStringBlock(pvObject, pbScript) != FALSE)
    {
#if defined(PORTED)
        *ppbScript = &pbScript[(pbScript[3] >= 0 && pbScript[3] < SCRIPT_ARGUMENT_SIZE_COUNT
                                ? rgbScriptArgumentSizes16002D[pbScript[3]] : 0) + 4];
#else
        *ppbScript = &pbScript[rgbScriptArgumentSizes16002D[pbScript[3]] + 4];
#endif
        return FALSE;
    }

    *ppbScript = RunScriptFunctionAndStepOver(pvObject, pbScript + 1);

    if (pvObject == NULL)
    {
        return FALSE;
    }

    SetScriptStringBlockRun(pvObject, pbScript);
    return TRUE;
}

// Address: 0x00163883
static int FindScriptStringBlock(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlotIndex;

    pbScript += 1;
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; ++iSlotIndex)
    {
        if (pvObject->pbStringBlock[iSlotIndex] == pbScript)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x001638B2
static unsigned char *ClearScriptStringBlockRunAtPosition(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char **ppbStringBlock;
    unsigned char *pbFrameCount;
    unsigned char *pbRunFlag;
    unsigned char *pbRunPosition;
    int iSlotIndex;

    pbRunPosition = (unsigned char *)((char *)pvObject->pvScript + *(int *)pbScript) + 1;
    ppbStringBlock = &pvObject->pbStringBlock[0];
    pbFrameCount = &pvObject->rgbScriptRunFrames2AF[0];
    pbRunFlag = &pvObject->rgbScriptRunFlags2B5[0];
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; ++iSlotIndex)
    {
        if (*ppbStringBlock == pbRunPosition)
        {
            *ppbStringBlock = NULL;
            *pbFrameCount = 0;
            *pbRunFlag = 0;
        }
        ++ppbStringBlock;
        ++pbFrameCount;
        ++pbRunFlag;
    }

    return &pbScript[4];
}

// Address: 0x00163902
static unsigned char *SetScriptStringBlockBusyAtPosition(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char **ppbStringBlock;
    unsigned char *pbRunFlag;
    unsigned char *pbRunPosition;
    int iSlotIndex;

    pbRunPosition = (unsigned char *)((char *)pvObject->pvScript + *(int *)pbScript) + 1;
    ppbStringBlock = &pvObject->pbStringBlock[0];
    pbRunFlag = &pvObject->rgbScriptRunFlags2B5[0];
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; ++iSlotIndex)
    {
        if (*ppbStringBlock == pbRunPosition)
        {
            *pbRunFlag = TRUE;
        }
        ++ppbStringBlock;
        ++pbRunFlag;
    }

    return &pbScript[4];
}

// Address: 0x0016393E
static unsigned char *ClearScriptStringBlockBusyAtPosition(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char **ppbStringBlock;
    unsigned char *pbRunFlag;
    unsigned char *pbRunPosition;
    int iSlotIndex;

    pbRunPosition = (unsigned char *)((char *)pvObject->pvScript + *(int *)pbScript) + 1;
    ppbStringBlock = &pvObject->pbStringBlock[0];
    pbRunFlag = &pvObject->rgbScriptRunFlags2B5[0];
    for (iSlotIndex = 0; iSlotIndex < SCRIPT_RUN_SLOT_COUNT; ++iSlotIndex)
    {
        if (*ppbStringBlock == pbRunPosition)
        {
            *pbRunFlag = FALSE;
        }
        ++ppbStringBlock;
        ++pbRunFlag;
    }

    return &pbScript[4];
}

// Address: 0x00163A55
static void SetScriptStringBlockRun(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char **ppbStringBlock;
    unsigned char *pbFrameCount;
    int16_t *pwRunCounter;
    unsigned char bType;
    int iSlotCountdown;

    pvScriptSlotObject = pvObject;
    ppbStringBlock = &pvObject->pbStringBlock[0];
    pbFrameCount = &pvObject->rgbScriptRunFrames2AF[0];
    pwRunCounter = &pvObject->rgwScriptRunCounter2BB[0];
    iSlotCountdown = SCRIPT_RUN_SLOT_COUNT;
    while (*ppbStringBlock != NULL)
    {
        ++ppbStringBlock;
        ++pbFrameCount;
        ++pwRunCounter;
        --iSlotCountdown;
        if (iSlotCountdown == 0)
        {
#if defined(SCRIPT_DEBUG)
            if (iDiagnosticSlotsFullReportCount < 8)
            {
                ++iDiagnosticSlotsFullReportCount;
                Log("STARTUP.LOG", "DIAG string block slots full, object %p script %p, data start %p, slots %p %p %p %p %p %p, frames %d %d %d %d %d %d, flags %d %d %d %d %d %d",
                    pvObject, pvObject->pvScript, pvObject->pbScriptDataStart,
                    pvObject->pbStringBlock[0], pvObject->pbStringBlock[1], pvObject->pbStringBlock[2],
                    pvObject->pbStringBlock[3], pvObject->pbStringBlock[4], pvObject->pbStringBlock[5],
                    pvObject->rgbScriptRunFrames2AF[0], pvObject->rgbScriptRunFrames2AF[1],
                    pvObject->rgbScriptRunFrames2AF[2], pvObject->rgbScriptRunFrames2AF[3],
                    pvObject->rgbScriptRunFrames2AF[4], pvObject->rgbScriptRunFrames2AF[5],
                    pvObject->rgbScriptRunFlags2B5[0], pvObject->rgbScriptRunFlags2B5[1],
                    pvObject->rgbScriptRunFlags2B5[2], pvObject->rgbScriptRunFlags2B5[3],
                    pvObject->rgbScriptRunFlags2B5[4], pvObject->rgbScriptRunFlags2B5[5]);
            }
#endif
            return;
        }
    }

    SaveScriptRunState(pvScriptSlotObject, iSlotCountdown);
    bType = *pbScript;
    pbScript += 1;
    *ppbStringBlock = pbScript;
    *pwRunCounter = 1;
    if (bType == 1)
    {
        *pbFrameCount = 0;
    }
    else
    {
        *pbFrameCount = 1;
    }

    *(pbFrameCount + 6) = 0;
}

// Address: 0x00163ACD
// Address: 0x00163ACD
static unsigned char *EvaluateScriptCondition(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition;
    int iCondition;
    int iOperator;

    pbPosition = pbScript;
    pvScriptConditionObject = pvObject;
#if defined(SCRIPT_DEBUG)
    if (iDebugConditionWalkTrace != 0 && iDebugConditionWalkLogCount < 120)
    {
        ++iDebugConditionWalkLogCount;
        Log("GENERAL.LOG", "CONDWALK begin pos=%p", (void *)pbPosition);
    }
#endif
    iCondition = EvaluateScriptConditionValue(pvScriptConditionObject, &pbPosition);

    while (TRUE)
    {
        iOperator = *pbPosition;
        pbPosition += 1;
#if defined(SCRIPT_DEBUG)
        if (iDebugConditionWalkTrace != 0 && iDebugConditionWalkLogCount < 120)
        {
            ++iDebugConditionWalkLogCount;
            Log("GENERAL.LOG", "CONDWALK operator pos=%p operator=%d", (void *)pbPosition, iOperator);
        }
#endif
        if (iOperator == SCRIPT_CONDITION_OPERATOR_END)
        {
            break;
        }

        if (iOperator == SCRIPT_CONDITION_OPERATOR_AND)
        {
            iCondition &= EvaluateScriptConditionValue(pvScriptConditionObject, &pbPosition);
        }
        else
        {
            iCondition |= EvaluateScriptConditionValue(pvScriptConditionObject, &pbPosition);
        }
    }

#if defined(SCRIPT_DEBUG)
    if (iDebugConditionWalkTrace != 0 && iDebugConditionWalkLogCount < 120)
    {
        ++iDebugConditionWalkLogCount;
        Log("GENERAL.LOG", "CONDWALK end pos=%p condition=%d target=%d",
            (void *)pbPosition, iCondition, *(int *)pbPosition);
    }
#endif

    if (iCondition == FALSE)
    {
        return (unsigned char *)((char *)pvScriptConditionObject->pvScript + *(int *)pbPosition);
    }

    return pbPosition + SCRIPT_CONDITION_TARGET_SIZE;
}

// Address: 0x00163B29
#pragma warning(push)
#pragma warning(disable : 4715)
// Address: 0x00163B29
static int EvaluateScriptConditionValue(ObjectRecord *pvObject, unsigned char **ppbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition;
    int iComparison;
    intptr_t ptrLeftValue;
    intptr_t ptrRightValue;

    pbPosition = *ppbScript;
    pvScriptConditionValueObject = pvObject;
    ptrLeftValue = ReadScriptConditionValueOperand(pvScriptConditionValueObject, &pbPosition);

    iComparison = *pbPosition;
    pbPosition += 1;
#if defined(SCRIPT_DEBUG)
    if (iDebugConditionWalkTrace != 0 && iDebugConditionWalkLogCount < 120)
    {
        ++iDebugConditionWalkLogCount;
        Log("GENERAL.LOG", "CONDWALK comparison pos=%p code=%d", (void *)pbPosition, iComparison);
    }
#endif

    ptrRightValue = ReadScriptConditionValueOperand(pvScriptConditionValueObject, &pbPosition);

    *ppbScript = pbPosition;

    switch (iComparison)
    {
        case SCRIPT_COMPARISON_EQUAL:
            return ptrLeftValue == ptrRightValue;

        case SCRIPT_COMPARISON_NOT_EQUAL:
            return ptrLeftValue != ptrRightValue;

        case SCRIPT_COMPARISON_LESS:
            return ptrLeftValue < ptrRightValue;

        case SCRIPT_COMPARISON_GREATER:
            return ptrLeftValue > ptrRightValue;

        case SCRIPT_COMPARISON_LESS_OR_EQUAL:
            return ptrLeftValue <= ptrRightValue;

        case SCRIPT_COMPARISON_GREATER_OR_EQUAL:
            return ptrLeftValue >= ptrRightValue;
    }

}
#pragma warning(pop)

static intptr_t ReadScriptConditionValueOperand(ObjectRecord *pvObject, unsigned char **ppbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition;
    intptr_t ptrValue;
    int iKind;
    int iIndex;
    int *piFlagValue;
    intptr_t *piValue;
    ObjectRecord *pvVariableObject;
    ObjectRecord *pvRunObject;
#if defined(SCRIPT_DEBUG)
    unsigned char *pbDiagnosticOperandStart;
#endif

    pbPosition = *ppbScript;
    iKind = *pbPosition;
    pbPosition += 1;
#if defined(SCRIPT_DEBUG)
    pbDiagnosticOperandStart = pbPosition;
#endif

    switch (iKind)
    {
        case SCRIPT_OPERAND_TYPE_VARIABLE:
            pvVariableObject = ResolveScriptObjectParameter(pvObject, &pbPosition);
            iIndex = *(uint16_t *)pbPosition;
            pbPosition += 2;
            ptrValue = ReadObjectVariableValue(pvVariableObject, iIndex);
            if (*pbPosition == SCRIPT_OPERAND_STEP_UP)
            {
                ptrValue += 1;
                pbPosition += 1;
            }
            else if (*pbPosition == SCRIPT_OPERAND_STEP_DOWN)
            {
                ptrValue -= 1;
                pbPosition += 1;
            }
            else
            {
                pbPosition += 1;
                break;
            }

            WriteObjectVariableValue(pvVariableObject, iIndex, ptrValue);
            break;

        case SCRIPT_OPERAND_TYPE_FUNCTION:
            ptrValue = RunScriptFunction(pvScriptConditionValueObject, pbPosition);
#if defined(PORTED)
            pbPosition = &pbPosition[(pbPosition[2] >= 0 && pbPosition[2] < SCRIPT_ARGUMENT_SIZE_COUNT
                                      ? rgbScriptArgumentSizes16002D[pbPosition[2]] : 0) + 3];
#else
            pbPosition = &pbPosition[rgbScriptArgumentSizes16002D[pbPosition[2]] + 3];
#endif
            break;

        case SCRIPT_OPERAND_TYPE_FUNCTION_ON_OBJECT:
            pvRunObject = ResolveScriptObjectParameter(pvObject, &pbPosition);
            ptrValue = RunScriptFunction(pvRunObject, pbPosition);
#if defined(PORTED)
            pbPosition = &pbPosition[(pbPosition[2] >= 0 && pbPosition[2] < SCRIPT_ARGUMENT_SIZE_COUNT
                                      ? rgbScriptArgumentSizes16002D[pbPosition[2]] : 0) + 3];
#else
            pbPosition = &pbPosition[rgbScriptArgumentSizes16002D[pbPosition[2]] + 3];
#endif
            break;

        case SCRIPT_OPERAND_TYPE_INT_LITERAL:
            ptrValue = *(int *)pbPosition;
            pbPosition += 4;
            break;

        case SCRIPT_OPERAND_TYPE_FLAG_VALUE:
            iIndex = *(uint16_t *)pbPosition;
            pbPosition += 2;
            piFlagValue = &recFlagSystemState1A38E4.rgpiNames[iIndex];
            ptrValue = *piFlagValue;
            if (*pbPosition != 0)
            {
                if (*pbPosition == SCRIPT_OPERAND_STEP_UP)
                {
                    ptrValue += 1;
                }
                else
                {
                    ptrValue -= 1;
                }
                *piFlagValue = (int)ptrValue;
            }
            pbPosition += 1;
            break;

        default:
            iIndex = *pbPosition;
            pbPosition += 1;
            piValue = (intptr_t *)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iIndex + pvObject->iScriptStackOffset);
            ptrValue = *piValue;
            if (*pbPosition != 0)
            {
                if (*pbPosition == SCRIPT_OPERAND_STEP_UP)
                {
                    ptrValue += 1;
                }
                else
                {
                    ptrValue -= 1;
                }
                *piValue = ptrValue;
            }
            pbPosition += 1;
            break;
    }

#if defined(SCRIPT_DEBUG)
    if (iDebugConditionWalkTrace != 0 && iDebugConditionWalkLogCount < 120)
    {
        ++iDebugConditionWalkLogCount;
        Log("GENERAL.LOG", "CONDWALK operand kind=%d start=%p end=%p value=%d",
            iKind, (void *)pbDiagnosticOperandStart, (void *)pbPosition, (int)ptrValue);
    }
#endif

    *ppbScript = pbPosition;

    return ptrValue;
}

// Address: 0x00163E61
static unsigned char *IncrementFlagValueByScriptIndex(unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFlagIndex;

    iFlagIndex = *(uint16_t *)pbScript;
    ++recFlagSystemState1A38E4.rgpiNames[iFlagIndex];

    return &pbScript[2];
}

// Address: 0x00163E7B
static unsigned char *DecrementFlagValueByScriptIndex(unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFlagIndex;

    iFlagIndex = *(uint16_t *)pbScript;
    --recFlagSystemState1A38E4.rgpiNames[iFlagIndex];

    return &pbScript[2];
}

// Address: 0x00163E95
static unsigned char *IncrementScriptStackValue(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlotIndex;

    iSlotIndex = *pbScript;
    *(intptr_t *)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iSlotIndex + pvObject->iScriptStackOffset) += 1;

    return &pbScript[1];
}

// Address: 0x00163EB4
static unsigned char *DecrementScriptStackValue(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlotIndex;

    iSlotIndex = *pbScript;
    *(intptr_t *)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iSlotIndex + pvObject->iScriptStackOffset) -= 1;

    return &pbScript[1];
}

// Address: 0x00163ED3
static unsigned char *SetFlagValueFromScriptValue(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFlagIndex;
    intptr_t ptrValue;

    iFlagIndex = *(uint16_t *)pbScript;
    pbScript += 2;
    ptrValue = ReadScriptExpressionValue(pvObject, &pbScript);
    recFlagSystemState1A38E4.rgpiNames[iFlagIndex] = (int)ptrValue;

    return pbScript;
}

// Address: 0x00163EF6
static unsigned char *SetObjectVariableValueFromScriptValue(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvVariableObject;
    int iVariableIndex;
    intptr_t ptrValue;

    pvVariableObject = ResolveScriptObjectParameter(pvObject, &pbScript);
    iVariableIndex = *(uint16_t *)pbScript;
    pbScript += 2;
    ptrValue = ReadScriptExpressionValue(pvObject, &pbScript);
    WriteObjectVariableValue(pvVariableObject, iVariableIndex, ptrValue);

    return pbScript;
}

// Address: 0x00163F3F
static unsigned char *IncrementObjectVariableValueByScriptIndex(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvVariableObject;
    int iVariableIndex;
    intptr_t ptrVariableValue;

    pvVariableObject = ResolveScriptObjectParameter(pvObject, &pbScript);
    iVariableIndex = *(uint16_t *)pbScript;
    pbScript += 2;
    ptrVariableValue = ReadObjectVariableValue(pvVariableObject, iVariableIndex);
    WriteObjectVariableValue(pvVariableObject, iVariableIndex, ptrVariableValue + 1);

    return pbScript;
}

// Address: 0x00163F8E
static unsigned char *DecrementObjectVariableValueByScriptIndex(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvVariableObject;
    int iVariableIndex;
    intptr_t ptrVariableValue;

    pvVariableObject = ResolveScriptObjectParameter(pvObject, &pbScript);
    iVariableIndex = *(uint16_t *)pbScript;
    pbScript += 2;
    ptrVariableValue = ReadObjectVariableValue(pvVariableObject, iVariableIndex);
    WriteObjectVariableValue(pvVariableObject, iVariableIndex, ptrVariableValue - 1);

    return pbScript;
}

// Address: 0x00163FDD
static unsigned char *SetScriptStackValueFromScriptValue(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlotIndex;
    intptr_t ptrValue;

    iSlotIndex = *pbScript;
    pbScript += 1;
    ptrValue = ReadScriptExpressionValue(pvObject, &pbScript);
    *(intptr_t *)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iSlotIndex + pvObject->iScriptStackOffset) = ptrValue;

    return pbScript;
}

// Address: 0x00164003
static intptr_t ReadScriptExpressionValue(ObjectRecord *pvObject, unsigned char **ppbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iOperator;
    intptr_t ptrValue;
    SCRIPT_EXPRESSION_OPERATOR pfnOperator;
    unsigned char *pbPosition;

    pbPosition = *ppbScript;
    ptrValue = ReadScriptExpressionOperand(pvObject, &pbPosition);
    while (*pbPosition != 0)
    {
        iOperator = *pbPosition;
        if (iOperator < SCRIPT_EXPRESSION_OPERATOR_FIRST || iOperator > SCRIPT_EXPRESSION_OPERATOR_LAST)
        {
            pvScriptAddress = pvObject->pvScript;
            pbScriptPc = pbPosition;
            SysExit(9);
            *ppbScript = pbPosition;
            return ptrValue;
        }

        pfnOperator = rgpfnScriptExpressionOperators16409C[iOperator];
        pbPosition += 1;
        ptrValue = pfnOperator(ptrValue, ReadScriptExpressionOperand(pvObject, &pbPosition));
    }

    pbPosition += 1;
    *ppbScript = pbPosition;

    return ptrValue;
}

// Address: 0x0016404C
static intptr_t ScriptExpressionOperatorAdd(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft + ptrRight;
}

// Address: 0x0016404F
static intptr_t ScriptExpressionOperatorSubtract(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft - ptrRight;
}

// Address: 0x00164052
static intptr_t ScriptExpressionOperatorMultiply(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft * ptrRight;
}

// Address: 0x00164057
static intptr_t ScriptExpressionOperatorDivide(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return (intptr_t)((uintptr_t)ptrLeft / (uintptr_t)ptrRight);
}

// Address: 0x0016405E
static intptr_t ScriptExpressionOperatorShiftLeft(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft << (int)ptrRight;
}

// Address: 0x00164065
static intptr_t ScriptExpressionOperatorShiftRight(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft >> (int)ptrRight;
}

// Address: 0x0016406C
static intptr_t ScriptExpressionOperatorAnd(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft & ptrRight;
}

// Address: 0x0016406F
static intptr_t ScriptExpressionOperatorOr(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft | ptrRight;
}

// Address: 0x00164072
static intptr_t ScriptExpressionOperatorXor(intptr_t ptrLeft, intptr_t ptrRight)
{
    LOG_INCOMPLETE_FUNCTION()

    return ptrLeft ^ ptrRight;
}

// Address: 0x001640CC
#pragma warning(push)
#pragma warning(disable : 4715)
// Address: 0x001640CC
static intptr_t ReadScriptExpressionOperand(ObjectRecord *pvObject, unsigned char **ppbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition;
    intptr_t ptrValue;
    int iKind;
    int iIndex;
    ObjectRecord *pvVariableObject;
    ObjectRecord *pvRunObject;
    int *piFlagValue;
    intptr_t *piValue;

    pbPosition = *ppbScript;
    iKind = *pbPosition;
    pbPosition += 1;

    switch (iKind)
    {
        case SCRIPT_OPERAND_TYPE_VARIABLE:
            pvVariableObject = ResolveScriptObjectParameter(pvObject, &pbPosition);
            iIndex = *(uint16_t *)pbPosition;
            pbPosition += 2;
            ptrValue = ReadObjectVariableValue(pvVariableObject, iIndex);
            if (*pbPosition == SCRIPT_OPERAND_STEP_UP)
            {
                ptrValue += 1;
                pbPosition += 1;
            }
            else if (*pbPosition == SCRIPT_OPERAND_STEP_DOWN)
            {
                ptrValue -= 1;
                pbPosition += 1;
            }
            else
            {
                *ppbScript = pbPosition;
                return ptrValue;
            }

            WriteObjectVariableValue(pvVariableObject, iIndex, ptrValue);
            *ppbScript = pbPosition;
            return ptrValue;

        case SCRIPT_OPERAND_TYPE_FUNCTION:
            iScriptRunFramesElapsed = 0;
            ptrScriptRunHandle16000C = 0;
            iScriptRunState160010 = 0;
            iScriptRunState160014 = 0;
            wScriptRunState160018 = 0;
            bScriptRunState16001A = 0;
            bScriptRunState16001B = 0;

            ptrValue = RunScriptFunction(pvObject, pbPosition);
#if defined(_DEBUG)
            if (IsTracedScriptObject(pvObject) != FALSE)
            {
                Log("GENERAL.LOG",
                    "SCRIPTSTEP function=%d count=%d value=%lld from=%d to=%d",
                    *(uint16_t *)pbPosition, pbPosition[2], (long long)ptrValue,
                    (int)(pbPosition - (unsigned char *)pvObject->pvScript),
                    (int)(&pbPosition[rgbScriptArgumentSizes16002D[pbPosition[2]] + 3]
                         - (unsigned char *)pvObject->pvScript));
            }
#endif
#if defined(PORTED)
            pbPosition = &pbPosition[(pbPosition[2] >= 0 && pbPosition[2] < SCRIPT_ARGUMENT_SIZE_COUNT
                                      ? rgbScriptArgumentSizes16002D[pbPosition[2]] : 0) + 3];
#else
            pbPosition = &pbPosition[rgbScriptArgumentSizes16002D[pbPosition[2]] + 3];
#endif
            ApplyScriptOperandStep(&ptrValue, &pbPosition);
            *ppbScript = pbPosition;
            return ptrValue;

        case SCRIPT_OPERAND_TYPE_FUNCTION_ON_OBJECT:
            pvRunObject = ResolveScriptObjectParameter(pvObject, &pbPosition);
            iScriptRunFramesElapsed = 0;
            ptrScriptRunHandle16000C = 0;
            iScriptRunState160010 = 0;
            wScriptRunState160018 = 0;
            bScriptRunState16001A = 0;
            bScriptRunState16001B = 0;

            ptrValue = RunScriptFunction(pvRunObject, pbPosition);
#if defined(_DEBUG)
            if (IsTracedScriptObject(pvRunObject) != FALSE)
            {
                Log("GENERAL.LOG",
                    "SCRIPTSTEP function=%d count=%d value=%lld onobject=%p from=%d to=%d",
                    *(uint16_t *)pbPosition, pbPosition[2], (long long)ptrValue, pvRunObject,
                    (int)(pbPosition - (unsigned char *)pvRunObject->pvScript),
                    (int)(&pbPosition[rgbScriptArgumentSizes16002D[pbPosition[2]] + 3]
                         - (unsigned char *)pvRunObject->pvScript));
            }
#endif
#if defined(PORTED)
            pbPosition = &pbPosition[(pbPosition[2] >= 0 && pbPosition[2] < SCRIPT_ARGUMENT_SIZE_COUNT
                                      ? rgbScriptArgumentSizes16002D[pbPosition[2]] : 0) + 3];
#else
            pbPosition = &pbPosition[rgbScriptArgumentSizes16002D[pbPosition[2]] + 3];
#endif
            ApplyScriptOperandStep(&ptrValue, &pbPosition);
            *ppbScript = pbPosition;
            return ptrValue;

        case SCRIPT_OPERAND_TYPE_INT_LITERAL:
            ptrValue = *(int *)pbPosition;
            pbPosition += 4;
            ApplyScriptOperandStep(&ptrValue, &pbPosition);
            *ppbScript = pbPosition;
            return ptrValue;

        case SCRIPT_OPERAND_TYPE_FLAG_VALUE:
            iIndex = *(uint16_t *)pbPosition;
            pbPosition += 2;
            piFlagValue = &recFlagSystemState1A38E4.rgpiNames[iIndex];
            ptrValue = *piFlagValue;
            ApplyScriptOperandStep(&ptrValue, &pbPosition);
            *piFlagValue = (int)ptrValue;
            *ppbScript = pbPosition;
            return ptrValue;

        default:
            iIndex = *pbPosition;
            pbPosition += 1;
            piValue = (intptr_t *)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iIndex + pvObject->iScriptStackOffset);
            ptrValue = *piValue;
            ApplyScriptOperandStep(&ptrValue, &pbPosition);
            *piValue = ptrValue;
            *ppbScript = pbPosition;
            return ptrValue;
    }

    *ppbScript = pbPosition;

}
#pragma warning(pop)

// Address: 0x00164280
static void ApplyScriptOperandStep(intptr_t *pptrValue, unsigned char **ppbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition;

    pbPosition = *ppbScript;
    if (*pbPosition == SCRIPT_OPERAND_STEP_UP)
    {
        *pptrValue += 1;
        pbPosition += 1;
    }
    else if (*pbPosition == SCRIPT_OPERAND_STEP_DOWN)
    {
        *pptrValue -= 1;
        pbPosition += 1;
    }

    *ppbScript = pbPosition;
}

// Address: 0x00164385
static unsigned char *ResolveScriptJumpTarget(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    return (unsigned char *)((char *)pvObject->pvScript + *(int *)pbScript);
}

// Address: 0x00164392
static unsigned char *SkipScriptStatementByRunState(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char bGateState;
    unsigned char bStatement;

    bGateState = *pbScript;
    pbScript += 1;
    if (pvObject->bUnknown270 != bGateState)
    {
        pbScript += 5;
    }
    else
    {
        bStatement = *pbScript;
        if (bStatement == SCRIPT_STATEMENT_CALL_JUMP)
        {
            pbScript += 4;
        }
        else if (bStatement == SCRIPT_STATEMENT_RETURN_TO_SAVED_POSITION)
        {
            pvObject->bUnknown271 = pvObject->bUnknown270;
        }
    }

    return pbScript;
}

// Address: 0x001643C2
static unsigned char *SetScriptReturnPositionAndJumpTarget(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvScriptReturnPosition = &pbScript[4];

    return (unsigned char *)((char *)pvObject->pvScript + *(int *)pbScript);
}

#if defined(PORTED)
static unsigned char rgPortedNoStatementScriptBlock[SCRIPT_STATEMENT_END_OF_SCRIPT + 1] =
{
    0xFF, 0xFF, 0xFF, 0,
    SCRIPT_STATEMENT_END_OF_SCRIPT, SCRIPT_STATEMENT_END_OF_SCRIPT, SCRIPT_STATEMENT_END_OF_SCRIPT, SCRIPT_STATEMENT_END_OF_SCRIPT
};
#endif

// Address: 0x001643DA
static unsigned char *RunScriptFunctionAndStepOver(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    iScriptRunFramesElapsed = 0;
    ptrScriptRunHandle16000C = 0;
    iScriptRunState160010 = 0;
    iScriptRunState160014 = 0;
    wScriptRunState160018 = 0;
    bScriptRunState16001A = 0;
    bScriptRunState16001B = 0;

#if defined(PORTED)
    if (pvObject->pbScriptDataStart != NULL && pvObject->pbScriptDataEnd != NULL
        && (pbScript < pvObject->pbScriptDataStart || pbScript >= pvObject->pbScriptDataEnd)
        && (pvRaiChain1A6406 == NULL
            || pvRaiChain1A6406->pvScriptBlock == NULL
            || iPortedRaiScriptBlockSize <= 0
            || pbScript < (unsigned char *)pvRaiChain1A6406->pvScriptBlock
            || pbScript >= (unsigned char *)pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize))
    {
        pbScript = &rgPortedNoStatementScriptBlock[1];
    }
#endif

    RunScriptFunction(pvObject, pbScript);
#if defined(PORTED)
    return &pbScript[(pbScript[2] >= 0 && pbScript[2] < SCRIPT_ARGUMENT_SIZE_COUNT
                      ? rgbScriptArgumentSizes16002D[pbScript[2]] : 0) + 3];
#else
    return &pbScript[rgbScriptArgumentSizes16002D[pbScript[2]] + 3];
#endif
}

// Address: 0x001644F9
static ObjectRecord *pvCallStatementObject = NULL;

// Address: 0x001644FD
static ObjectRecord *pvResultListItem1644FD = NULL;

// Address: 0x00164505
static ObjectRecord **ppvResultListItem164505 = NULL;

// Address: 0x00164509
static unsigned char *pbScriptAfterCall164509 = NULL;

// Address: 0x00164431
static unsigned char *RunScriptCallStatement(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvListItem;
    ObjectRecord **ppvResultListItem;
    unsigned char *pbScriptAfter;
    unsigned char bType;

    pvCallStatementObject = pvObject;
    bType = *pbScript;
    pbScript += 1;
    if (bType == 7)
    {
        pvCallResultObject160025 = FindObjectById(*(int *)pbScript);
        pbScript += 4;
        ppvResultListItem = &pvCallResultObject160025;
    }
    else if (bType == 6)
    {
        pvCallResultObject160025 = FindObjectById(recFlagSystemState1A38E4.rgpiNames[*(uint16_t *)pbScript]);
        pbScript += 2;
        ppvResultListItem = &pvCallResultObject160025;
    }
    else
    {
        ppvResultListItem = (ObjectRecord **)RunScriptFunction(pvCallStatementObject, pbScript);
#if defined(PORTED)
        pbScript = &pbScript[(pbScript[2] >= 0 && pbScript[2] < SCRIPT_ARGUMENT_SIZE_COUNT
                              ? rgbScriptArgumentSizes16002D[pbScript[2]] : 0) + 3];
#else
        pbScript = &pbScript[rgbScriptArgumentSizes16002D[pbScript[2]] + 3];
#endif
    }

    ppvResultListItem164505 = ppvResultListItem;
    pbScriptAfterCall164509 = pbScript;
    pbScriptAfter = pbScript;
#if defined(PORTED)
    pvListItem = ppvResultListItem164505 == NULL ? NULL : *ppvResultListItem164505;
#else
    pvListItem = *ppvResultListItem164505;
#endif
    if (pvListItem != NULL)
    {
        while (TRUE)
        {
            pvResultListItem1644FD = pvListItem;
            while (*pbScriptAfter != 9)
            {
                StepOverScriptCall(pvListItem, &pbScriptAfter);
            }

            pvListItem = *ppvResultListItem164505;
            ppvResultListItem164505 += 1;
            if (pvListItem == NULL)
            {
                pbScriptAfter += 1;
                return pbScriptAfter;
            }

            pbScriptAfter = pbScriptAfterCall164509;
        }
    }

    while (TRUE)
    {
        if (*pbScriptAfter == 9)
        {
            pbScriptAfter += 1;
            return pbScriptAfter;
        }

#if defined(PORTED)
        pbScriptAfter = &pbScriptAfter[(pbScriptAfter[3] >= 0 && pbScriptAfter[3] < SCRIPT_ARGUMENT_SIZE_COUNT
                                        ? rgbScriptArgumentSizes16002D[pbScriptAfter[3]] : 0) + 4];
#else
        pbScriptAfter = &pbScriptAfter[rgbScriptArgumentSizes16002D[pbScriptAfter[3]] + 4];
#endif
    }
}

// Address: 0x00163106
void RunObjectScript(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvRunObject;

    iScriptRunShellOpen16006C = bShellOpen1A6448;
    pvScriptObject16001D = pvObject;
    pvRunObject = RunObjectTaskScript(pvObject);

    if (RunObjectScriptStringBlocks(pvRunObject) == 0)
    {
        if (pvRunObject->pbScriptDataEnd != NULL)
        {
            RunScriptProgram(pvRunObject, pvRunObject->pbScriptDataEnd);
        }
    }
}

// Address: 0x0016313D
void RunFlaggedObjectScript(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvRunObject;

    iScriptRunShellOpen16006C = bShellOpen1A6448;
    pvRunObject = RunObjectTaskScript(pvObject);

    if (pvRunObject->pbScriptDataEnd != NULL)
    {
        RunScriptProgram(pvRunObject, pvRunObject->pbScriptDataEnd);
    }
}

// Address: 0x00163162
static ObjectRecord *RunObjectTaskScript(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbSavedScriptDataEnd;

    if (pvObject->pbScriptDataStart == NULL)
    {
        return pvObject;
    }

    if (HasRunnableScriptStringBlock(pvObject) == 0)
    {
        pbSavedScriptDataEnd = pvObject->pbScriptDataEnd;
        pvObject->pbScriptDataEnd = pvObject->pbScriptDataStart;
        RunScriptProgram(pvObject, pvObject->pbScriptDataEnd);
        pvObject->pbScriptDataStart = pvObject->pbScriptDataEnd;
        pvObject->pbScriptDataEnd = pbSavedScriptDataEnd;
    }

    return pvObject;
}

// Address: 0x001631A5
static void RunScriptProgram(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(SCRIPT_DEBUG)
    #define LOG_OBJECT 278

    unsigned char* pbScriptStart = pbScript;
#endif

    signed char iStatement;
    ObjectRecord *pvStatementObject;
#if defined(SCRIPT_DEBUG)
    int iDiagnosticRoundCount = 0;

    unsigned char *pbDiagnosticStatementPosition = NULL;
    signed char iDiagnosticStatementByte = 0;
#endif

    while (TRUE)
    {
        bShellOpen1A6448 = iScriptRunShellOpen16006C;

#if defined(SCRIPT_DEBUG)
        ++iDiagnosticRoundCount;
        if (iDiagnosticRoundCount > 20000
            && (iDiagnosticRoundCount % 20000) == 0
            && iDiagnosticLongRunReportCount < 4)
        {
            ++iDiagnosticLongRunReportCount;

            const char *strProgramScriptName = GetScriptName(pvObject->pvScript);
            if (strProgramScriptName == NULL)
            {
                strProgramScriptName = "(none)";
            }

            Log("STARTUP.LOG", "DIAG program run round %d, object %p, script %p name %s, position %d, statement %d, data end %p, start %p",
                iDiagnosticRoundCount, pvObject, pvObject->pvScript, strProgramScriptName,
                (unsigned char *)pvObject->pvScript != NULL ? (int)(pbScript - (unsigned char *)pvObject->pvScript) : -1,
                iStatement, pvObject->pbScriptDataEnd, pvObject->pbScriptDataStart);
        }
#endif

#if defined(SCRIPT_DEBUG)
        if (pvObject->pbScriptDataStart != NULL
            && iDiagnosticHalfPointerReportCount < 8
            && (pbScript < pvObject->pbScriptDataStart || pbScript > pvObject->pbScriptDataEnd)
            && (pvRaiChain1A6406 == NULL
                || pvRaiChain1A6406->pvScriptBlock == NULL
                || iPortedRaiScriptBlockSize <= 0
                || pbScript < (unsigned char *)pvRaiChain1A6406->pvScriptBlock
                || pbScript >= (unsigned char *)pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize))
        {
#if defined(_DEBUG)
            char *pvHeapBase;
            char *pvHeapBlock;
            size_t uHeapBlockLength;
            int iHeapAllocated;
            int iHeapAnswer;
#endif
            int iPreviousBytes[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
            int iByte;

            ++iDiagnosticHalfPointerReportCount;

            if (pbDiagnosticStatementPosition != NULL
                && pvRaiChain1A6406 != NULL
                && pvRaiChain1A6406->pvScriptBlock != NULL
                && iPortedRaiScriptBlockSize > 8
                && pbDiagnosticStatementPosition >= (unsigned char *)pvRaiChain1A6406->pvScriptBlock
                && pbDiagnosticStatementPosition + 8 <= (unsigned char *)pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize)
            {
                for (iByte = 0; iByte < 8; iByte++)
                {
                    iPreviousBytes[iByte] = pbDiagnosticStatementPosition[iByte];
                }
            }

            iDebugConditionWalkTrace = 1;

            Log("GENERAL.LOG",
                "SCRPOS site=program obj=%p script=%s pos=%p round=%d start=%p end=%p span=%d",
                (void *)pvObject, GetScriptName(pvObject->pvScript), (void *)pbScript,
                iDiagnosticRoundCount, (void *)pvObject->pbScriptDataStart, (void *)pvObject->pbScriptDataEnd,
                pvObject->pbScriptDataEnd != NULL ? (int)(pvObject->pbScriptDataEnd - pvObject->pbScriptDataStart) : -1);
            Log("GENERAL.LOG",
                "SCRSTMT site=program round=%d prevpos=%p prevstmt=%d prevbytes=%d,%d,%d,%d,%d,%d,%d,%d script=%p returnpos=%p",
                iDiagnosticRoundCount, (void *)pbDiagnosticStatementPosition, (int)iDiagnosticStatementByte,
                iPreviousBytes[0], iPreviousBytes[1], iPreviousBytes[2], iPreviousBytes[3],
                iPreviousBytes[4], iPreviousBytes[5], iPreviousBytes[6], iPreviousBytes[7],
                (void *)pvObject->pvScript, (void *)pvObject->pvScriptReturnPosition);
#if defined(_DEBUG)
            iHeapAnswer = WatcomHeapDiagLocate(pbScript, &pvHeapBase, &pvHeapBlock, &uHeapBlockLength, &iHeapAllocated);
            Log("GENERAL.LOG", "SCRHEAP site=program pos=%p answer=%d miniheap=%p block=%p len=%d alloc=%d",
                (void *)pbScript, iHeapAnswer, (void *)pvHeapBase, (void *)pvHeapBlock,
                (int)uHeapBlockLength, iHeapAllocated);
#endif
        }
#endif

        iStatement = (signed char)*pbScript;

#if defined(SCRIPT_DEBUG)
        pbDiagnosticStatementPosition = pbScript;
        iDiagnosticStatementByte = iStatement;

        if (iDebugConditionWalkTrace != 0 && iDebugConditionWalkLogCount < 120)
        {
            ++iDebugConditionWalkLogCount;
            Log("GENERAL.LOG", "CONDWALK statement pos=%p statement=%d start=%p end=%p",
                (void *)pbScript, iStatement, (void *)pvObject->pbScriptDataStart,
                (void *)pvObject->pbScriptDataEnd);
        }
#endif

        if (iStatement < SCRIPT_STATEMENT_FIRST || iStatement > SCRIPT_STATEMENT_LAST)
        {
            goto EndScriptProgram;
        }

#if defined(SCRIPT_DEBUG)
        if (pvObject->iId == LOG_OBJECT)
        {
            Log("SCROBJ.LOG", "%i", pbScript - pbScriptStart);
        }
#endif

        switch (iStatement)
        {
            case SCRIPT_STATEMENT_STEP_OVER_CALL:
                if (StepOverScriptCall(pvObject, &pbScript) != FALSE)
                {
                    pvObject->pbScriptDataEnd = pbScript;
#if defined(SCRIPT_DEBUG)
                    if (pvObject->iId == LOG_OBJECT)
                    {
                        Log("SCROBJ.LOG", "  return");
                    }
#endif
                    return;
                }
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  STEP_OVER_CALL: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_STEP_OVER_CALL_REPEAT:
                StepOverScriptCall(pvObject, &pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  STEP_OVER_CALL_REPEAT: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_RUN_FUNCTION:
                pbScript += 1;
                pbScript = RunScriptFunctionAndStepOver(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  RUN_FUNCTION: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_CONDITION:
                pbScript += 1;
                pbScript = EvaluateScriptCondition(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  CONDITION: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_JUMP:
                pbScript += 1;
                pbScript = ResolveScriptJumpTarget(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  JUMP: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_JUMP_AND_RELEASE_SYNC:
                pbScript += 1;
                pbScript = ResolveScriptJumpTarget(pvObject, pbScript);
                pvObject->pbScriptDataEnd = pbScript;

                resetgroupsync(pvObject);
                resetusersync(pvObject);
                if (pvObject == pvPlayerStateObject1A3899)
                {
                    pvPlayerStateObject1A3899 = NULL;
                }
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  JUMP_AND_RELEASE_SYNC: %i", pbScript - pbScriptStart);
                }
#endif
                return;

            case SCRIPT_STATEMENT_SET_FLAG:
                pbScript += 1;
                pbScript = SetFlagValueFromScriptValue(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  SET_FLAG: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_END_OF_SCRIPT:
            case SCRIPT_STATEMENT_END_OF_SCRIPT_ALT:
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  END_OF_SCRIPT/END_OF_SCRIPT_ALT: %i", pbScript - pbScriptStart);
                }
#endif
                goto EndScriptProgram;

            case SCRIPT_STATEMENT_CALL_STATEMENT:
                pbScript += 1;
                pbScript = RunScriptCallStatement(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  CALL_STATEMENT: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_SET_SCRIPT_STACK:
                pbScript += 1;
                pbScript = SetScriptStackValueFromScriptValue(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  SET_SCRIPT_STACK: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_INCREMENT_FLAG:
                pbScript += 1;
                pbScript = IncrementFlagValueByScriptIndex(pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  INCREMENT_FLAG: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_DECREMENT_FLAG:
                pbScript += 1;
                pbScript = DecrementFlagValueByScriptIndex(pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  DECREMENT_FLAG: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_INCREMENT_SCRIPT_STACK:
                pbScript += 1;
                pbScript = IncrementScriptStackValue(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  INCREMENT_SCRIPT_STACK: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_DECREMENT_SCRIPT_STACK:
                pbScript += 1;
                pbScript = DecrementScriptStackValue(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  DECREMENT_SCRIPT_STACK: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_INCREMENT_OBJECT_VARIABLE:
                pbScript += 1;
                pbScript = IncrementObjectVariableValueByScriptIndex(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  INCREMENT_OBJECT_VARIABLE: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_DECREMENT_OBJECT_VARIABLE:
                pbScript += 1;
                pbScript = DecrementObjectVariableValueByScriptIndex(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  DECREMENT_OBJECT_VARIABLE: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_CALL_JUMP:
                pbScript += 1;
                pbScript = SetScriptReturnPositionAndJumpTarget(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  CALL_JUMP: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_RETURN_TO_SAVED_POSITION:
                pbScript = pvObject->pvScriptReturnPosition;
                pvObject->bUnknown270 = pvObject->bUnknown271;
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  RETURN_TO_SAVED_POSITION: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_RETURN_FROM_SCRIPT:
                pvObject->pbScriptDataEnd = (unsigned char *)pvObject->pvScript;
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  RETURN_FROM_SCRIPT: %i", pbScript - pbScriptStart);
                }
#endif
                return;

            case SCRIPT_STATEMENT_SET_OBJECT_VARIABLE:
                pbScript += 1;
                pbScript = SetObjectVariableValueFromScriptValue(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  SET_OBJECT_VARIABLE: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_NOP_21:
            case SCRIPT_STATEMENT_NOP_22:
                break;

            case SCRIPT_STATEMENT_SET_BYTE_25B:
                pbScript += 1;
                pvObject->bUnknown25B = *pbScript;
                pbScript += 1;
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  SET_BYTE_25B: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_SET_SCRIPT_DATA_END:
                pbScript += 1;
                pvObject->pbScriptDataEnd = pbScript;
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  SET_SCRIPT_DATA_END: %i", pbScript - pbScriptStart);
                }
#endif
                return;

            case SCRIPT_STATEMENT_STEP_OVER_CALL_ON_OBJECT:
                pbScript += 1;
                pvStatementObject = ResolveScriptObjectParameter(pvObject, &pbScript);
                StepOverScriptCall(pvStatementObject, &pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  STEP_OVER_CALL_ON_OBJECT: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_RUN_FUNCTION_ON_OBJECT:
                pbScript += 1;
                pvStatementObject = ResolveScriptObjectParameter(pvObject, &pbScript);
                pbScript += 1;
                pbScript = RunScriptFunctionAndStepOver(pvStatementObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  RUN_FUNCTION_ON_OBJECT: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_CLEAR_STRING_BLOCK_RUN:
                pbScript += 1;
                pbScript = ClearScriptStringBlockRunAtPosition(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  CLEAR_STRING_BLOCK_RUN: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_SET_STRING_BLOCK_BUSY:
                pbScript += 1;
                pbScript = SetScriptStringBlockBusyAtPosition(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  SET_STRING_BLOCK_BUSY: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_CLEAR_STRING_BLOCK_BUSY:
                pbScript += 1;
                pbScript = ClearScriptStringBlockBusyAtPosition(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  CLEAR_STRING_BLOCK_BUSY: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            case SCRIPT_STATEMENT_CONDITIONAL_SKIP:
                pbScript += 1;
                pbScript = SkipScriptStatementByRunState(pvObject, pbScript);
#if defined(SCRIPT_DEBUG)
                if (pvObject->iId == LOG_OBJECT)
                {
                    Log("SCROBJ.LOG", "  CONDITIONAL_SKIP: %i", pbScript - pbScriptStart);
                }
#endif
                break;

            default:
                break;
        }
    }

EndScriptProgram:
    if (iDebugTaskDebug != 0)
    {
        pvScriptAddress = pvObject->pvScript;
        pbScriptPc = pbScript;
        pvObjectAddress = pvObject;
        SysExit(7);
        return;
    }

    pvObject->pbScriptDataEnd = (unsigned char *)pvObject->pvScript;
}

// Address: 0x00163677
static intptr_t ReadScriptParameter(ObjectRecord *pvObject, unsigned char *pbParameter)
{
    LOG_INCOMPLETE_FUNCTION()

    signed char iType;
    int iIndex;

    iType = *pbParameter;
    pbParameter += 1;
    switch (iType)
    {
        case 10:
            iIndex = *pbParameter;
            return *(intptr_t *)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iIndex + pvObject->iScriptStackOffset);
        case 21:
            if (pvObject != pvScriptObject16001D)
            {
                pvObject = pvScriptObject16001D;
            }

            iIndex = *pbParameter;
            return *(intptr_t *)((char *)pvTaskRecordStack1A210F + sizeof(void *) * iIndex + pvObject->iRecordStackOffset);
        case 22:
            return (intptr_t)*(uint16_t *)pbParameter;
        case 7:
            return *(int *)pbParameter;
        default:
            if (iType < 7)
            {
                return (intptr_t)recFlagSystemState1A38E4.rgpiNames[*(uint16_t *)pbParameter];
            }

            return ReadScriptObjectVariableParameter(pvObject, pbParameter);
    }
}

#if defined(SCRIPT_DEBUG)
static int iDiagnosticCameraBlockReportCount = 0;
#endif

// Address: 0x00163761
static unsigned char RunObjectScriptStringBlocks(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char bTotalFrames;
    unsigned char *pbFrameCount;
    unsigned char *pbRunFlag;
    int16_t *pwRunCounter;
    unsigned char **ppbStringBlock;
    unsigned char *pbScript;
    intptr_t iRunResult;
    int iSlotCountdown;

    pvScriptStepObject = pvObject;
    ppbStringBlock = pvObject->pbStringBlock;
    pbFrameCount = pvObject->rgbScriptRunFrames2AF;
    pbRunFlag = pvObject->rgbScriptRunFlags2B5;
    pwRunCounter = pvObject->rgwScriptRunCounter2BB;
    bTotalFrames = 0;
    iSlotCountdown = SCRIPT_RUN_SLOT_COUNT;

    do
    {
        pbScript = *ppbStringBlock;
        if (pbScript == NULL || *pbRunFlag != 0)
        {
            SaveScriptRunState(pvScriptStepObject, iSlotCountdown);
        }
        else
        {
            bTotalFrames += *pbFrameCount;
            RestoreScriptRunState(pvScriptStepObject, iSlotCountdown);
            iScriptRunFramesElapsed = (recFrameTimingState1EEBF4.iFrameStepPublished * (unsigned short)*pwRunCounter) >> 8;
            iRunResult = RunScriptFunction(pvScriptStepObject, pbScript);
#if defined(SCRIPT_DEBUG)
            if (pvObject == pvCameraObject1A3839 && iDiagnosticCameraBlockReportCount < 300)
            {
                ++iDiagnosticCameraBlockReportCount;
                Log("GENERAL.LOG", "CAMERABLOCK slot=%d counter=%d limit=%d frames=%d flag=%d string=%p result=%d",
                    SCRIPT_RUN_SLOT_COUNT - iSlotCountdown, (int)*pwRunCounter, iScriptRunFramesElapsed,
                    (int)*pbFrameCount, (int)*pbRunFlag, (void *)pbScript, (int)iRunResult);
            }
#endif
            ++*pwRunCounter;
            if (iRunResult != 0)
            {
                SaveScriptRunState(pvScriptStepObject, iSlotCountdown);
            }
            else
            {
                *ppbStringBlock = NULL;
                bTotalFrames -= *pbFrameCount;
                *pbFrameCount = 0;
            }
        }

        ++ppbStringBlock;
        ++pbFrameCount;
        ++pbRunFlag;
        ++pwRunCounter;
        --iSlotCountdown;
    } while (iSlotCountdown != 0);

    return bTotalFrames;
}

#define SCRIPT_ARGUMENT_SLOT_COUNT 8

// Address: 0x0016360F
static intptr_t rgScriptArguments[SCRIPT_ARGUMENT_SLOT_COUNT];

#if defined(SCRIPT_DEBUG)
static unsigned char *pbDiagnosticRunStatement = NULL;
static int iDiagnosticRunFunctionNumber = 0;
static int iDiagnosticRunArgumentCount = 0;
#endif

#if defined(_DEBUG)
static int IsTracedScriptObject(ObjectRecord *pvObject)
{
    static const char *rgstrTracedScriptNames[] = { "SCENEST", "SPIRATE", "SVANDAR", "SBRENNAN" };
    const char *strScriptName;
    int iIndex;

    if (pvObject == NULL)
    {
        return FALSE;
    }

    strScriptName = GetScriptName(pvObject->pvScript);
    if (strScriptName == NULL)
    {
        return FALSE;
    }

    for (iIndex = 0;
         iIndex < (int)(sizeof(rgstrTracedScriptNames) / sizeof(rgstrTracedScriptNames[0])); ++iIndex)
    {
        if (strcmp(strScriptName, rgstrTracedScriptNames[iIndex]) == 0)
        {
            return TRUE;
        }
    }

    return FALSE;
}
#endif

// Address: 0x0016348A
intptr_t RunScriptFunction(ObjectRecord *pvObject, unsigned char *pbScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFunctionNumber;
    int iArgumentCount;

    pvScriptRunObject160000 = pvObject;
    iFunctionNumber = *(uint16_t *)pbScript;
#if defined(SCRIPT_DEBUG)
    pbDiagnosticRunStatement = pbScript;
    iDiagnosticRunFunctionNumber = iFunctionNumber;
#endif
    if (iFunctionNumber > iTaskFunctionCount1A20FF)
    {
#if defined(SCRIPT_DEBUG)
        const char *strRunScriptName = GetScriptName(pvScriptRunObject160000->pvScript);
        const char *strCalledName = "(none)";

        if (strRunScriptName == NULL)
        {
            strRunScriptName = "(none)";
        }

        if (iFunctionNumber < (int)(sizeof(rgTaskFunctionName1A211F) / sizeof(rgTaskFunctionName1A211F[0]))
            && rgTaskFunctionName1A211F[iFunctionNumber].strName != NULL)
        {
            strCalledName = rgTaskFunctionName1A211F[iFunctionNumber].strName;
        }

        Log("STARTUP.LOG", "DIAG function %d %s of %d, object %p, script %p, name %s, position %d, statement %p bytes %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X",
            iFunctionNumber, strCalledName, iTaskFunctionCount1A20FF, pvScriptRunObject160000, pvScriptRunObject160000->pvScript,
            strRunScriptName, (int)(pbScript - (unsigned char *)pvScriptRunObject160000->pvScript), pbScript,
            pbScript[0], pbScript[1], pbScript[2], pbScript[3], pbScript[4], pbScript[5], pbScript[6],
            pbScript[7], pbScript[8], pbScript[9]);
#endif
        if (iDebugTaskDebug != FALSE)
        {
            pvObjectAddress = pvScriptRunObject160000;
            pvScriptAddress = pvScriptRunObject160000->pvScript;
            pbScriptPc = pbScript;
            SysExit(8);
        }
        else
        {
            pvScriptRunObject160000->pbScriptDataEnd = (unsigned char *)pvScriptRunObject160000;
        }

        return FALSE;
    }

    pfScriptFunction160004 = (intptr_t (*)(ObjectRecord *pvObject, ...))piTaskFunctionTable1A20FB[iFunctionNumber];
    if (pfScriptFunction160004 == NULL)
    {
        return FALSE;
    }

    iArgumentCount = pbScript[2];
#if defined(SCRIPT_DEBUG)
    iDiagnosticRunArgumentCount = iArgumentCount;
#endif
    switch (iArgumentCount)
    {
        case 8:
            rgScriptArguments[7] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 7);
        case 7:
            rgScriptArguments[6] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 6);
        case 6:
            rgScriptArguments[5] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 5);
        case 5:
            rgScriptArguments[4] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 4);
        case 4:
            rgScriptArguments[3] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 3);
        case 3:
            rgScriptArguments[2] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 2);
        case 2:
            rgScriptArguments[1] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 1);
        case 1:
            rgScriptArguments[0] = ReadScriptParameter(pvScriptRunObject160000, pbScript + 3 + 5 * 0);
        default:
            break;
    }

#if defined(_DEBUG)
    {
        static const char *rgstrTracedScriptNames[] = { "SCENEST", "SPIRATE", "SVANDAR", "SBRENNAN" };
        const char *strTraceScriptName = GetScriptName(pvObject->pvScript);
        const char *strTraceFunctionName = "(none)";
        char strTraceArguments[512];
        int iTraceIndex;
        int iTraceMatch = FALSE;

        if (iFunctionNumber < (int)(sizeof(rgTaskFunctionName1A211F) / sizeof(rgTaskFunctionName1A211F[0]))
            && rgTaskFunctionName1A211F[iFunctionNumber].strName != NULL)
        {
            strTraceFunctionName = rgTaskFunctionName1A211F[iFunctionNumber].strName;
        }

        if (strTraceScriptName != NULL)
        {
            for (iTraceIndex = 0;
                 iTraceIndex < (int)(sizeof(rgstrTracedScriptNames) / sizeof(rgstrTracedScriptNames[0]));
                 ++iTraceIndex)
            {
                if (strcmp(strTraceScriptName, rgstrTracedScriptNames[iTraceIndex]) == 0)
                {
                    iTraceMatch = TRUE;
                    break;
                }
            }
        }

        if (iTraceMatch != FALSE)
        {
            strTraceArguments[0] = 0;
            for (iTraceIndex = 0; iTraceIndex < SCRIPT_ARGUMENT_SLOT_COUNT; ++iTraceIndex)
            {
                if (iTraceIndex < iArgumentCount)
                {
                    strcat(strTraceArguments, " ");
                    sprintf(strTraceArguments + strlen(strTraceArguments), "block%d=%02X %02X %02X %02X %02X value=%lld",
                            iTraceIndex,
                            pbScript[3 + 5 * iTraceIndex], pbScript[3 + 5 * iTraceIndex + 1],
                            pbScript[3 + 5 * iTraceIndex + 2], pbScript[3 + 5 * iTraceIndex + 3],
                            pbScript[3 + 5 * iTraceIndex + 4], (long long)rgScriptArguments[iTraceIndex]);
                }
            }

            Log("GENERAL.LOG",
                "SCRIPTFUNC script=%s number=%d name=%s count=%d object=%p script=%p position=%d statement=%p bytes=%02X %02X %02X %02X %02X %02X%s",
                strTraceScriptName, iFunctionNumber, strTraceFunctionName, iArgumentCount,
                pvObject, pvObject->pvScript, (int)(pbScript - (unsigned char *)pvObject->pvScript),
                pbScript, pbScript[0], pbScript[1], pbScript[2], pbScript[3], pbScript[4], pbScript[5],
                strTraceArguments);
        }
    }
#endif

#if defined(PORTED)
    int iArgumentIndex;

    for (iArgumentIndex = iArgumentCount; iArgumentIndex < SCRIPT_ARGUMENT_SLOT_COUNT; ++iArgumentIndex)
    {
        rgScriptArguments[iArgumentIndex] = (intptr_t)pvScriptRunObject160000;
    }

    return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
        rgScriptArguments[2], rgScriptArguments[3], rgScriptArguments[4], rgScriptArguments[5],
        rgScriptArguments[6], rgScriptArguments[7]);
#else
    switch (iArgumentCount)
    {
        case 8:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
                rgScriptArguments[2], rgScriptArguments[3], rgScriptArguments[4], rgScriptArguments[5],
                rgScriptArguments[6], rgScriptArguments[7]);
        case 7:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
                rgScriptArguments[2], rgScriptArguments[3], rgScriptArguments[4], rgScriptArguments[5],
                rgScriptArguments[6]);
        case 6:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
                rgScriptArguments[2], rgScriptArguments[3], rgScriptArguments[4], rgScriptArguments[5]);
        case 5:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
                rgScriptArguments[2], rgScriptArguments[3], rgScriptArguments[4]);
        case 4:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
                rgScriptArguments[2], rgScriptArguments[3]);
        case 3:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1],
                rgScriptArguments[2]);
        case 2:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0], rgScriptArguments[1]);
        case 1:
            return pfScriptFunction160004(pvScriptRunObject160000, rgScriptArguments[0]);
        default:
            return pfScriptFunction160004(pvScriptRunObject160000);
    }
#endif
}

// Address: 0x001642A4
static intptr_t ReadScriptObjectVariableParameter(ObjectRecord *pvObject, unsigned char *pbParameter)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvVariableObject;
    unsigned char *pbBlock;

    pbBlock = pbParameter;
    pvVariableObject = ResolveScriptObjectParameter(pvObject, &pbParameter);

#if defined(SCRIPT_DEBUG)
    int iVariableIndex = (int)*(uint16_t *)pbParameter;
    int iTableCount = 0;
    int iVariableOffset;
    int iArgumentIndex;
    const unsigned char *pbStatement;
    const unsigned char rgNoStatement[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    const char *strRunScriptName;
    const char *strObjectName;
    const char *strCalledName;

    while (rgObjectVariableTable1A5015[iTableCount].strName != NULL)
    {
        ++iTableCount;
    }

    if (iVariableIndex >= iTableCount)
    {
        strRunScriptName = GetScriptName(pvObject->pvScript);
        if (strRunScriptName == NULL)
        {
            strRunScriptName = "(none)";
        }

        strObjectName = pvObject->pvNameBlock;
        if (strObjectName == NULL)
        {
            strObjectName = "(none)";
        }

        iVariableOffset = (int)(pbBlock - (unsigned char *)pvObject->pvScript);

        if (iDiagnosticRunFunctionNumber >= 0
            && iDiagnosticRunFunctionNumber < (int)(sizeof(rgTaskFunctionName1A211F) / sizeof(rgTaskFunctionName1A211F[0]))
            && rgTaskFunctionName1A211F[iDiagnosticRunFunctionNumber].strName != NULL)
        {
            strCalledName = rgTaskFunctionName1A211F[iDiagnosticRunFunctionNumber].strName;
        }
        else
        {
            strCalledName = "(none)";
        }

        if (pbDiagnosticRunStatement != NULL)
        {
            pbStatement = pbDiagnosticRunStatement;
            iArgumentIndex = (int)(pbBlock - pbStatement - 4) / 5;
        }
        else
        {
            pbStatement = rgNoStatement;
            iArgumentIndex = -1;
        }

        Log("STARTUP.LOG", "DIAG variable %d of %d, block %p bytes %02X %02X %02X %02X %02X, arg %d of fn %d %s argc %d of %d, statement %p bytes %02X %02X %02X %02X %02X %02X %02X %02X, object %p name %s, script %p name %s, position %d",
            iVariableIndex, iTableCount, pbBlock - 1, pbBlock[-1], pbBlock[0], pbBlock[1],
            pbBlock[2], pbBlock[3], iArgumentIndex, iDiagnosticRunFunctionNumber, strCalledName,
            iDiagnosticRunArgumentCount, iTaskFunctionCount1A20FF, pbDiagnosticRunStatement,
            pbStatement[0], pbStatement[1], pbStatement[2], pbStatement[3], pbStatement[4], pbStatement[5],
            pbStatement[6], pbStatement[7], pvObject, strObjectName, pvObject->pvScript, strRunScriptName,
            iVariableOffset);
    }
#endif

    return ReadObjectVariableValue(pvVariableObject, *(uint16_t *)pbParameter);
}

// Address: 0x001642C4
static ObjectRecord *ResolveScriptObjectParameter(ObjectRecord *pvObject, unsigned char **ppbParameter)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvResolvedObject;
    unsigned char *pbParameter;
    signed char iType;
    int iIndex;

    pbParameter = *ppbParameter;
    bShellOpen1A6448 = FALSE;
    iType = *pbParameter;
    pbParameter += 1;
    switch (iType)
    {
        case 0:
            pvResolvedObject = pvObject;
            pbParameter += 1;
            break;
        case 1:
            pvResolvedObject = pvPlayerObject;
            pbParameter += 1;
            break;
        case 2:
            pvResolvedObject = pvCameraObject1A3839;
            pbParameter += 1;
            break;
        case 4:
            iIndex = *pbParameter;
            pbParameter += 1;
            pvResolvedObject = FindObjectByName(*(char **)((char *)pvTaskRecordStack1A210F + sizeof(void *) * iIndex + pvObject->iRecordStackOffset));
            if (pvResolvedObject == NULL)
            {
                if (iDebugTaskDebug != FALSE)
                {
                    pvScriptAddress = pvObject->pvScript;
                    pbScriptPc = pbParameter;
                    pvObjectAddress = pvObject;
                    SysExit(10);
                }

                pvResolvedObject = pvObject;
            }
            break;
        default:
            iIndex = *pbParameter;
            pbParameter += 1;
            pvResolvedObject = *(ObjectRecord **)((char *)pvTaskScriptStack1A2107 + sizeof(void *) * iIndex + pvObject->iScriptStackOffset);
            break;
    }

    *ppbParameter = pbParameter;

    return pvResolvedObject;
}

// Address: 0x0016450D
static void RestoreScriptRunState(ObjectRecord *pvObject, int iSlotCountdown)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRunState;
    int iSlotIndex;

    iSlotIndex = SCRIPT_RUN_SLOT_COUNT - iSlotCountdown;
    ptrScriptRunHandle16000C = pvObject->rgiScriptRunHandle297[iSlotIndex];
    iScriptRunState160010 = pvObject->rgiScriptRunState2C7[iSlotIndex];
    iScriptRunState160014 = pvObject->rgiScriptRunState2DF[iSlotIndex];

    iRunState = pvObject->rgiScriptRunState2F7[iSlotIndex];
    wScriptRunState160018 = (int16_t)iRunState;
    iRunState >>= 16;
    bScriptRunState16001A = (unsigned char)iRunState;
    bScriptRunState16001B = (unsigned char)(iRunState >> 8);

    pvObject->bUnknown270 = 0;
    bScriptRunState16001C = 0;
}

// Address: 0x00164570
static void SaveScriptRunState(ObjectRecord *pvObject, int iSlotCountdown)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRunState;
    int iSlotIndex;

    iSlotIndex = SCRIPT_RUN_SLOT_COUNT - iSlotCountdown;
    pvObject->rgiScriptRunHandle297[iSlotIndex] = ptrScriptRunHandle16000C;
    pvObject->rgiScriptRunState2C7[iSlotIndex] = iScriptRunState160010;
    pvObject->rgiScriptRunState2DF[iSlotIndex] = iScriptRunState160014;

    iRunState = (int)(unsigned char)bScriptRunState16001A;
    iRunState |= (int)(unsigned char)bScriptRunState16001B << 8;
    iRunState <<= 16;
    iRunState |= (unsigned short)wScriptRunState160018;
    pvObject->rgiScriptRunState2F7[iSlotIndex] = iRunState;
    pvObject->bUnknown270 = bScriptRunState16001C;
}


// Address: 0x00064362
void MeasureObjectLanding(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsStepAtHeightClear(pvObject, 0, 1) != 0)
    {
        pvObject->bMoveFlag1CE |= 8;
        if (iCyrusAutoGrab == 1 && GrabStandingItem(pvObject) != 0)
        {
            return;
        }
        LandObject(pvObject);
    }

    if ((pvObject->bJumpState != 0 || pvObject->bFallFlag != 0)
        && IsStepAtHeightClear(pvObject, pvObject->recSize.recMax.iY - (recSystemPostCollideHeights1A36F2.iPostCollideHeight >> 2), 0) != 0)
    {
        LandObject(pvObject);
    }

    if (IsStepAtHeightClear(pvObject, pvObject->recSize.recMax.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight, 1) != 0)
    {
        pvObject->bMoveFlag1CE |= 8;
        if (iCyrusAutoGrab == 1 && GrabStandingItem(pvObject) != 0)
        {
            return;
        }
        LandObject(pvObject);
    }
}

// Address: 0x00064456
int IsStepAtHeightClear(ObjectRecord *pvObject, int iHeight, int iFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPositionBlock;
    int *piMapTargetPositionBlock;
    CollisionList *pvList;
    SphereRecord *pvSphereRecord;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    IntPoint recNearestPosition;
    IntPoint recNormal;
    IntPoint recOffset;
    int iNearestDistance = 999999;
    int iAngle;
    int iDistance;
    int iListIndex;
    int iEntryIndex;
    int iSize;

    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        PushCharacterOffWalkableSlopes(pvObject);
        return 0;
    }

    piMapPositionBlock = GetMapPositionBlock(pvObject);
    recPositionEnd.iX = piMapPositionBlock[0];
    recPositionEnd.iY = piMapPositionBlock[1];
    recPositionEnd.iZ = piMapPositionBlock[2];
    piMapTargetPositionBlock = GetMapTargetPositionBlock(pvObject);
    recPositionStart.iX = piMapTargetPositionBlock[0];
    recPositionStart.iY = piMapTargetPositionBlock[1];
    recPositionStart.iZ = piMapTargetPositionBlock[2];

    iAngle = -AngleFromPositionDelta(recPositionEnd.iX - recPositionStart.iX,
        recPositionEnd.iZ - recPositionStart.iZ) & 0x7FF;

    recPositionEnd.iX >>= 8;
    recPositionEnd.iY = (recPositionEnd.iY >> 8) + iHeight;
    recPositionEnd.iZ >>= 8;
    recPositionStart.iX >>= 8;
    recPositionStart.iY = (recPositionStart.iY >> 8) + iHeight;
    recPositionStart.iZ >>= 8;

    memset(&recNormal, 0, sizeof(recNormal));

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recPositionStart.iX, &recPositionEnd.iX, 0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
        {
            if (IsVectorAngleWithinRightAngle(&pvList->rgEntry[iEntryIndex].recNormal, iAngle) == 1)
            {
                iDistance = pvList->rgEntry[iEntryIndex].dwDistance & 0x7FFF;
                if (iDistance < iNearestDistance)
                {
                    recNearestPosition = pvList->rgEntry[iEntryIndex].recPosition;
                    iNearestDistance = iDistance;
                }
                MergeNormalizedVector(&recNormal, &pvList->rgEntry[iEntryIndex].recNormal);
            }
        }
    }

    if (iNearestDistance == 999999)
    {
        return 0;
    }

    if (iFlag == 0)
    {
        return 1;
    }

    pvSphereRecord = GetCollideSphereOfObject(pvObject);
    iSize = (int)pvSphereRecord->rgSphere[0].fSize;

    recOffset.iX = iSize * recNormal.iX;
    recOffset.iY = iSize * recNormal.iY;
    recOffset.iZ = iSize * recNormal.iZ;

    pvObject->recPosition.iX = (recNearestPosition.iX << 8) + recOffset.iX;
    pvObject->recPosition.iZ = (recNearestPosition.iZ << 8) + recOffset.iZ;

    return 1;
}

// Address: 0x0006488C
int PushCharacterOffWalkableSlopes(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CollisionList *pvList;
    IntPoint recCornerMaxTop;
    IntPoint recCornerMinTop;
    IntPoint recCornerMinBottom;
    IntPoint recCornerMaxBottom;
    int iImageStartAddress;
    int iFirstNegativeDistance;
    int iSecondNegativeDistance;
    int iFirstPositiveDistance;
    int iSecondPositiveDistance;
    IntPoint recPush;
    int iHitDistance;
    int iSlopeClass;
    int iListIndex;
    int iEntryIndex;

    iImageStartAddress = 0x10000;
    iFirstNegativeDistance = -999999;
    iSecondNegativeDistance = -999999;
    iFirstPositiveDistance = 999999;
    iSecondPositiveDistance = 999999;
    iCollisionTransformSwitch1A7CC8 = 0;
    recPush.iZ = 0;
#if defined(PORTED)
    recPush.iY = 0;
#endif
    recPush.iX = recPush.iY;

    StoreMapPositionOfObject(pvObject);

    recCornerMaxTop.iX = pvObject->recSize.recMax.iX;
    recCornerMaxTop.iY = pvObject->recSize.recMax.iY + 2;
    recCornerMaxTop.iZ = pvObject->recSize.recMax.iZ;
    recCornerMinTop.iX = pvObject->recSize.recMin.iX;
    recCornerMinTop.iY = recCornerMaxTop.iY;
    recCornerMinTop.iZ = recCornerMaxTop.iZ;
    recCornerMinBottom.iX = pvObject->recSize.recMin.iX;
    recCornerMinBottom.iY = pvObject->recSize.recMax.iY - 2;
    recCornerMinBottom.iZ = pvObject->recSize.recMin.iZ;
    recCornerMaxBottom.iX = recCornerMaxTop.iX;
    recCornerMaxBottom.iY = recCornerMinBottom.iY;
    recCornerMaxBottom.iZ = recCornerMinBottom.iZ;

    RotateVectorByMatrix(&recCornerMaxTop.iX, &recCornerMaxTop.iY, &recCornerMaxTop.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recCornerMinTop.iX, &recCornerMinTop.iY, &recCornerMinTop.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recCornerMinBottom.iX, &recCornerMinBottom.iY, &recCornerMinBottom.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recCornerMaxBottom.iX, &recCornerMaxBottom.iY, &recCornerMaxBottom.iZ,
        pvObject->recAnimation.rgfltMatrix2C);

    recCornerMaxTop.iX += recMapPosition1BB28C.iX;
    recCornerMinTop.iX += recMapPosition1BB28C.iX;
    recCornerMinBottom.iX += recMapPosition1BB28C.iX;
    recCornerMaxBottom.iX += recMapPosition1BB28C.iX;
    recCornerMaxTop.iY += recMapPosition1BB28C.iY;
    recCornerMinTop.iY += recMapPosition1BB28C.iY;
    recCornerMinBottom.iY += recMapPosition1BB28C.iY;
    recCornerMaxBottom.iY += recMapPosition1BB28C.iY;
    recCornerMaxTop.iZ += recMapPosition1BB28C.iZ;
    recCornerMinTop.iZ += recMapPosition1BB28C.iZ;
    recCornerMinBottom.iZ += recMapPosition1BB28C.iZ;
    recCornerMaxBottom.iZ += recMapPosition1BB28C.iZ;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if (pvObject->bJumpState == JUMP_STATE_JUMP_OFF_ROPE && rgbPreCollideType1DD8D8[iListIndex] == 0x80)
        {
            continue;
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recCornerMaxTop.iX, &recCornerMinBottom.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                if (iSlopeClass == 1)
                {
                    iHitDistance = (int)pvList->rgEntry[iEntryIndex].dwDistance;
                    if (iHitDistance < 0 && iHitDistance > iFirstNegativeDistance)
                    {
                        iFirstNegativeDistance = iHitDistance;
                        recPush.iX += pvList->rgEntry[iEntryIndex].recNormal.iX;
                        recPush.iY += pvList->rgEntry[iEntryIndex].recNormal.iY;
                        recPush.iZ += pvList->rgEntry[iEntryIndex].recNormal.iZ;
                    }
                    else if (iHitDistance > 0 && iHitDistance < iFirstPositiveDistance)
                    {
                        iFirstPositiveDistance = iHitDistance;
                        recPush.iX += pvList->rgEntry[iEntryIndex].recNormal.iX;
                        recPush.iY += pvList->rgEntry[iEntryIndex].recNormal.iY;
                        recPush.iZ += pvList->rgEntry[iEntryIndex].recNormal.iZ;
                    }
                }
            }
        }

        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recCornerMinTop.iX, &recCornerMaxBottom.iX, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                if (iSlopeClass == 1)
                {
                    iHitDistance = (int)pvList->rgEntry[iEntryIndex].dwDistance;
                    if (iHitDistance < 0 && iHitDistance > iSecondNegativeDistance)
                    {
                        iSecondNegativeDistance = iHitDistance;
                        recPush.iX += pvList->rgEntry[iEntryIndex].recNormal.iX;
                        recPush.iY += pvList->rgEntry[iEntryIndex].recNormal.iY;
                        recPush.iZ += pvList->rgEntry[iEntryIndex].recNormal.iZ;
                    }
                    else if (iHitDistance > 0 && iHitDistance < iSecondPositiveDistance)
                    {
                        iSecondPositiveDistance = iHitDistance;
                        recPush.iX += pvList->rgEntry[iEntryIndex].recNormal.iX;
                        recPush.iY += pvList->rgEntry[iEntryIndex].recNormal.iY;
                        recPush.iZ += pvList->rgEntry[iEntryIndex].recNormal.iZ;
                    }
                }
            }
        }
    }

    if (recPush.iX != 0 || recPush.iY != 0 || recPush.iZ != 0)
    {
        pvObject->bMoveFlag1CE |= 0x40;
        pvObject->recPosition.iX += recPush.iX;
        pvObject->recPosition.iY += recPush.iY;
        pvObject->recPosition.iZ += recPush.iZ;
    }

    iCollisionTransformSwitch1A7CC8 = 1;
    return TRUE;
}

// Address: 0x00065BF7
int StepForwardOntoWorld(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPositionBlock;
    CollisionList *pvList;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    int iDistance;
    int iListIndex;
    int iEntryIndex;
    int iScapeHeight;

    piMapPositionBlock = GetMapPositionBlock(pvObject);
#if defined(PORTED)
    iDistance = (int)(PortedArtFrameRadius(pvObject) * 2.0f);
    BuildPreCollide((IntPoint *)piMapPositionBlock, iDistance, pvObject->pvAnimationBlock);
#else
    if (pvObject->pv3DArtFrame != NULL)
    {
        iDistance = (int)(pvObject->pv3DArtFrame->fRadius * 2.0f);
        BuildPreCollide((IntPoint *)piMapPositionBlock, iDistance, pvObject->pvAnimationBlock);
    }
    else
    {
        BuildPreCollide(&pvObject->recPosition, 200, pvObject->pvAnimationBlock);
    }
#endif

    if (pvObject->pvAiAnimation == NULL)
    {
        return 1;
    }

    recPositionStart.iX = piMapPositionBlock[0];
    recPositionStart.iY = piMapPositionBlock[1];
    recPositionStart.iZ = piMapPositionBlock[2];
    OffsetPositionByAngle(&recPositionStart.iX, &recPositionStart.iZ, pvObject->recAngle.iY, 6144);
    recPositionStart.iX >>= 8;
    recPositionStart.iY >>= 8;
    recPositionStart.iZ >>= 8;
    recPositionEnd = recPositionStart;
    recPositionStart.iY += pvObject->recSize.recMax.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    recPositionEnd.iY += recSystemPostCollideHeights1A36F2.iPostCollideHeight + pvObject->recSize.recMax.iY;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recPositionStart.iX, &recPositionEnd.iX, 0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
        {
            if (ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal) == 4)
            {
                pvObject->recPosition.iX = recPositionStart.iX << 8;
                pvObject->recPosition.iY = (pvList->rgEntry[iEntryIndex].recPosition.iY - pvObject->recSize.recMax.iY) << 8;
                pvObject->recPosition.iZ = recPositionStart.iZ << 8;
                return 1;
            }
        }
    }

    if (bWorldSystemOpen1A3671 == FALSE)
    {
        return FALSE;
    }

    iScapeHeight = (int)ScapeHeightAtPoint((float)recPositionStart.iX, (float)recPositionStart.iZ);

    return iScapeHeight >= recPositionStart.iY && iScapeHeight <= recPositionEnd.iY;
}

#pragma pack(push, 1)
typedef struct ProbeSphereRecord
{
    IntPoint recPosition;  // 0x00
    IntPoint recAngle;  // 0x0C
    int16_t wNumberOfSpheres;  // 0x18
    SphereEntry rgSphere[4];  // 0x1A
} ProbeSphereRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(ProbeSphereRecordSizeCheck, ProbeSphereRecord, 90, 90);

// Address: 0x000381A0
int AnswerObjectMoveDirectionFlags(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ProbeSphereRecord recProbe;
    IntPoint recProbeForward;
    IntPoint recProbeBack;
    IntPoint recProbeRight;
    IntPoint recProbeLeft;
    CollisionList *pvList;
    int iHeight;
    int iProbeY;
    int iMoveFlags;
    int iListIndex;
    int iForwardFlag = 0;
    int iBackFlag = 0;
    int iRightFlag = 0;
    int iLeftFlag = 0;

    memset(&recProbe, 0, sizeof(recProbe));
    recProbe.wNumberOfSpheres = 4;
    iHeight = (pvObject->recSize.recRadius.iY - recSystemPostCollideHeights1A36F2.iPostCollideHeight) / 4;
    iProbeY = -(pvObject->recSize.recMin.iY - iHeight / 3);
    recProbe.rgSphere[0].recCentre.fltY = (float)iProbeY;
    recProbe.rgSphere[0].fSize = (float)iHeight;
    iProbeY += iHeight;
    recProbe.rgSphere[1].recCentre.fltY = (float)iProbeY;
    recProbe.rgSphere[1].fSize = (float)iHeight;
    iProbeY += iHeight;
    recProbe.rgSphere[2].recCentre.fltY = (float)iProbeY;
    recProbe.rgSphere[2].fSize = (float)iHeight;
    iProbeY += iHeight;
    recProbe.rgSphere[3].recCentre.fltY = (float)iProbeY;
    recProbe.rgSphere[3].fSize = (float)iHeight;
    recProbe.recPosition.iY = (int)pvObject->recAnimation.recPosition.fltY;

    rgfltCollisionMatrix2BF95C[0] = 1.0f;
    rgfltCollisionMatrix2BF95C[1] = 0.0f;
    rgfltCollisionMatrix2BF95C[2] = 0.0f;
    rgfltCollisionMatrix2BF95C[3] = 0.0f;
    rgfltCollisionMatrix2BF95C[4] = 1.0f;
    rgfltCollisionMatrix2BF95C[5] = 0.0f;
    rgfltCollisionMatrix2BF95C[6] = 0.0f;
    rgfltCollisionMatrix2BF95C[7] = 0.0f;
    rgfltCollisionMatrix2BF95C[8] = 1.0f;
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

    memset(&recProbeBack, 0, sizeof(recProbeBack));
    memset(&recProbeForward, 0, sizeof(recProbeForward));
    memset(&recProbeRight, 0, sizeof(recProbeRight));
    memset(&recProbeLeft, 0, sizeof(recProbeLeft));
    recProbeForward.iZ = -(pvObject->recSize.recMin.iZ - iHeight / 2);
    recProbeBack.iZ = pvObject->recSize.recMax.iZ - iHeight / 2;
    recProbeRight.iX = pvObject->recSize.recMax.iX - iHeight / 2;
    recProbeLeft.iX = -(pvObject->recSize.recMin.iX - iHeight / 2);
    RotateVectorByMatrix(&recProbeBack.iX, &recProbeBack.iY, &recProbeBack.iZ, pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recProbeForward.iX, &recProbeForward.iY, &recProbeForward.iZ, pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recProbeRight.iX, &recProbeRight.iY, &recProbeRight.iZ, pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recProbeLeft.iX, &recProbeLeft.iY, &recProbeLeft.iZ, pvObject->recAnimation.rgfltMatrix2C);
    recProbeBack.iX = (int)((float)recProbeBack.iX + pvObject->recAnimation.recPosition.fltX);
    recProbeBack.iZ = (int)((float)recProbeBack.iZ + pvObject->recAnimation.recPosition.fltZ);
    recProbeForward.iX = (int)((float)recProbeForward.iX + pvObject->recAnimation.recPosition.fltX);
    recProbeForward.iZ = (int)((float)recProbeForward.iZ + pvObject->recAnimation.recPosition.fltZ);
    recProbeRight.iX = (int)((float)recProbeRight.iX + pvObject->recAnimation.recPosition.fltX);
    recProbeRight.iZ = (int)((float)recProbeRight.iZ + pvObject->recAnimation.recPosition.fltZ);
    recProbeLeft.iX = (int)((float)recProbeLeft.iX + pvObject->recAnimation.recPosition.fltX);
    recProbeLeft.iZ = (int)((float)recProbeLeft.iZ + pvObject->recAnimation.recPosition.fltZ);

    iMoveFlags = 0;
    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        if ((iMoveFlags & 1) == 0)
        {
            recProbe.recPosition.iX = recProbeBack.iX;
            recProbe.recPosition.iZ = recProbeBack.iZ;
            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                (SphereRecord *)&recProbe, 0);
            if (pvList != NULL && pvList != (CollisionList *)-1)
            {
                iMoveFlags |= 1;
            }
        }

        if ((iMoveFlags & 4) == 0)
        {
            recProbe.recPosition.iX = recProbeForward.iX;
            recProbe.recPosition.iZ = recProbeForward.iZ;
            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                (SphereRecord *)&recProbe, 0);
            if (pvList != NULL && pvList != (CollisionList *)-1)
            {
                iMoveFlags |= 4;
            }
        }

        if ((iMoveFlags & 2) == 0)
        {
            recProbe.recPosition.iX = recProbeRight.iX;
            recProbe.recPosition.iZ = recProbeRight.iZ;
            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                (SphereRecord *)&recProbe, 0);
            if (pvList != NULL && pvList != (CollisionList *)-1)
            {
                iMoveFlags |= 2;
            }
        }

        if ((iMoveFlags & 8) == 0)
        {
            recProbe.recPosition.iX = recProbeLeft.iX;
            recProbe.recPosition.iZ = recProbeLeft.iZ;
            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                (SphereRecord *)&recProbe, 0);
            if (pvList != NULL && pvList != (CollisionList *)-1)
            {
                iMoveFlags |= 8;
            }
        }
    }

    return iMoveFlags;
}

// Address: 0x000814B7
void RunObjectMoveMeasure(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;
    int iMoveFlags;

    if (pvObject == NULL)
    {
        return;
    }

    pvCombat = pvObject->pvCombat;
    if (pvCombat == NULL)
    {
        return;
    }

    if (pvCombat->iCompassCount196 == 0 && (pvObject->iMoveFlags1CD & 0x10BEF) == 0)
    {
        return;
    }

    iMoveFlags = AnswerObjectMoveDirectionFlags(pvObject);
    if (iMoveFlags != 0)
    {
        pvCombat->iCompassMove192 = iMoveFlags;
        pvCombat->iCompassCount196 = 16;
    }
    else
    {
        if (pvCombat->iCompassCount196 == 0)
        {
            return;
        }

        if (pvCombat->iCompassCount196 <= recFrameRateState1A461C.iFrameStep)
        {
            pvCombat->iCompassCount196 = 0;
            pvCombat->iCompassMove192 = 0;
            return;
        }

        pvCombat->iCompassCount196 -= recFrameRateState1A461C.iFrameStep;
        iMoveFlags = pvCombat->iCompassMove192;
    }

    if (pvCombat->iCompassLast18E == 0)
    {
        pvCombat->iCompassLast18E = 2;
    }

    if ((iMoveFlags & 2) != 0)
    {
        OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                              (pvObject->recAngle.iY + 512) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
        pvCombat->iCompassLast18E = 8;
    }

    if ((iMoveFlags & 8) != 0)
    {
        OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                              (pvObject->recAngle.iY - 512) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
        pvCombat->iCompassLast18E = 2;
    }

    if ((iMoveFlags & 1) != 0)
    {
        if ((iMoveFlags & 0xA) == 0)
        {
            if (pvCombat->iCompassLast18E == 8)
            {
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                                      (pvObject->recAngle.iY + 512) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
            }
            else
            {
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                                      (pvObject->recAngle.iY - 512) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
            }
        }

        OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                              (pvObject->recAngle.iY + 1024) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
    }

    if ((iMoveFlags & 4) != 0)
    {
        if ((iMoveFlags & 0xA) == 0)
        {
            if (pvCombat->iCompassLast18E == 8)
            {
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                                      (pvObject->recAngle.iY + 512) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
            }
            else
            {
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                                      (pvObject->recAngle.iY - 512) & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
            }
        }

        OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ,
                              pvObject->recAngle.iY & 0x7FF, (2560 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8);
    }
}

// Address: 0x000B4C4D
void RemapPositionBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapObject;
    int *piMapPosition;
    IntPoint recOffset;
    IntPoint recMap;

    if (HasPositionBlock(pvObject) == 0)
    {
        return;
    }

    pvMapObject = pvObject->pvPositionBlock->pvOwner;

    recOffset.iX = pvObject->pvPositionBlock->recOffset.iX;
    recOffset.iY = pvObject->pvPositionBlock->recOffset.iY;
    recOffset.iZ = pvObject->pvPositionBlock->recOffset.iZ;

    piMapPosition = GetMapPositionBlock(pvMapObject);
    recMap.iX = piMapPosition[0];
    recMap.iY = piMapPosition[1];
    recMap.iZ = piMapPosition[2];

    RotateVectorByMatrix(&recOffset.iX, &recOffset.iY, &recOffset.iZ, pvMapObject->recAnimation.rgfltMatrix2C);

    recOffset.iX += pvObject->recPosition.iX + recMap.iX;
    recOffset.iY += pvObject->recPosition.iY + recMap.iY;
    recOffset.iZ += pvObject->recPosition.iZ + recMap.iZ;

    pvObject->pvPositionBlock->recTargetPosition = pvObject->pvPositionBlock->recPosition;
    pvObject->pvPositionBlock->recPosition.iX = recOffset.iX;
    pvObject->pvPositionBlock->recPosition.iY = recOffset.iY;
    pvObject->pvPositionBlock->recPosition.iZ = recOffset.iZ;
}
