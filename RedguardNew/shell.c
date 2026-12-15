
#include "redguard.h"
#include "shell.h"

#include "task.h"

#include "memory.h"

#include "WatcomEmulation.h"

#include "rai.h"

#include "mnumain.h"

#include "log.h"

#include "system.h"

#include <direct.h>

#include <string.h>

#include "camera.h"

// Address: 0x001A6448
int bShellOpen1A6448;

// Address: 0x001A6440
intptr_t ptrShellSoundOwner1A6440;

// Address: 0x001A643C
ShellRecord *pvShellChain1A643C;

// Address: 0x001A6444
int bShellSystemEnabled1A6444;

// Address: 0x001A6464
void *pvShellSavedScriptStack1A6464;

// Address: 0x001A6468
int iShellSavedScriptStackCount1A6468;

// Address: 0x001A6478
int iShellSavedScriptStackOffset1A6478;

// Address: 0x000A9880
int CloseShellSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord;
    ShellRecord *pvNext;

    pvRecord = pvShellChain1A643C;
    while (pvRecord != NULL)
    {
        pvNext = pvRecord->pNext;
        FreeShellRecord(pvRecord);
        pvRecord = pvNext;
    }
    bShellSystemEnabled1A6444 = FALSE;
    pvShellChain1A643C = NULL;
    ptrShellSoundOwner1A6440 = 0;
    return CloseShell();
}

// Address: 0x000A9F8F
int CloseShell()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (bShellSystemEnabled1A6444 != FALSE)
    {
        if (bShellOpen1A6448 != FALSE)
        {
            bShellOpen1A6448 = FALSE;
            ptrShellSoundOwner1A6440 = 0;
            pvTaskScriptStack1A2107 = pvShellSavedScriptStack1A6464;
            iTaskScriptStackCount1A210B = iShellSavedScriptStackCount1A6468;
            iResult = iShellSavedScriptStackOffset1A6478;
            iTaskScriptStackOffset1A211B = iShellSavedScriptStackOffset1A6478;
        }
    }

    return iResult;
}

// Address: 0x000A9FE8
void FreeShellRecord(ShellRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvRecord != NULL)
    {
        if (pvRecord->pvScript != NULL)
        {
            FreeMemory(pvRecord->pvScript);
        }
        FreeMemory(pvRecord);
    }
}

// Address: 0x000A985C
int OpenShellSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

    iResult = CloseShellSystem();
    bShellSystemEnabled1A6444 = TRUE;
    return iResult;
}

// Address: 0x000A9E38
// Address: 0x000A9E38
ShellRecord *OpenShell(void *pvObject, char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord;

    Log("GENERAL.LOG", "OpenShell( 0x%p, %s ) Entry", pvObject, strName);

    if (bRaiSystemOpen1A640A != FALSE)
    {
        pvRecord = OpenShellRecord(strName);
        Log("GENERAL.LOG", "OpenShell( 0x%p, %s ) Exit", pvObject, strName);
        return pvRecord;
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "shell.c");
    SysExit(192);

    return NULL;
}

// Address: 0x000A7405
// Address: 0x000A7405
ShellRecord *OpenShellRecord(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    RaiScriptRecord *pvScriptRecord = FindRAI(strName);
    ShellRecord *pvRecord;
    int iScriptBytes;
#if defined(PORTED)
    int iLocalWord;
#endif

    if (bShellSystemEnabled1A6444 == FALSE)
    {
        return NULL;
    }

    pvRecord = BuildShellRecord(strName);

    pvRecord->pvScriptHookBlock = pvScriptRecord->pvHooks;
    pvRecord->pvScriptStart = pvScriptRecord->pvScriptStart;
    pvRecord->pvScriptExit = pvScriptRecord->pvScriptExit;

    if (pvRecord->pvScriptExit != NULL && pvScriptRecord->pvScriptExit != pvScriptRecord->pvScriptStart)
    {
        pvRecord->pvScriptPosition = pvRecord->pvScriptStart;
    }
    else
    {
        pvRecord->pvScriptPosition = NULL;
    }

#if defined(SCRIPT_DEBUG)
    if (pvRaiChain1A6406 != NULL
        && pvRaiChain1A6406->pvScriptBlock != NULL
        && iPortedRaiScriptBlockSize > 0
        && iDebugScriptPositionReportCount < 8
        && pvRecord->pvScriptStart != NULL
        && (pvRecord->pvScriptStart < pvRaiChain1A6406->pvScriptBlock
            || pvRecord->pvScriptStart > pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize
            || (pvRecord->pvScriptExit != NULL
                && (pvRecord->pvScriptExit < pvRaiChain1A6406->pvScriptBlock
                    || pvRecord->pvScriptExit > pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize))))
    {
        ++iDebugScriptPositionReportCount;
        Log("GENERAL.LOG",
            "SCRPOS site=shell_open rec=%p recstart=%p recexit=%p block=%p size=%d name=%s",
            (void *)pvScriptRecord, (void *)pvScriptRecord->pvScriptStart, (void *)pvScriptRecord->pvScriptExit,
            (void *)pvRaiChain1A6406->pvScriptBlock, iPortedRaiScriptBlockSize, strName);
    }
#endif

    if (pvScriptRecord->iScriptWordCount != 0)
    {
#if defined(PORTED)
        iScriptBytes = (int)(sizeof(void *) * pvScriptRecord->iScriptWordCount);
#else
        iScriptBytes = 4 * pvScriptRecord->iScriptWordCount;
#endif
        pvRecord->pvScript = (char *)AllocateMemory(iScriptBytes);
#if defined(PORTED)
        for (iLocalWord = 0; iLocalWord < pvScriptRecord->iScriptWordCount; iLocalWord++)
        {
            ((intptr_t *)pvRecord->pvScript)[iLocalWord] =
                pvRaiChain1A6406->piLocalVariableBlock[pvScriptRecord->dwLocalVariableOffset / (int)sizeof(void *) + iLocalWord];
        }
#else
        memcpy(pvRecord->pvScript,
               (int *)pvRaiChain1A6406->piLocalVariableBlock + (pvScriptRecord->dwLocalVariableOffset / 4) * 4,
               iScriptBytes);
#endif
        pvRecord->iScriptWordCount = pvScriptRecord->iScriptWordCount;
    }
    else
    {
        pvRecord->pvScript = NULL;
        pvRecord->iScriptWordCount = 0;
    }

    if (pvScriptRecord->iUnknown41 != 0)
    {
        pvRecord->iRecordStackOffset = pvScriptRecord->iUnknown49;
    }
    else
    {
        pvRecord->iRecordStackOffset = -1;
    }

    return pvRecord;
}

// Address: 0x000A9ED4
// Address: 0x000A9ED4
ShellRecord *BuildShellRecord(const char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord = (ShellRecord *)AllocateMemory(sizeof(ShellRecord));

    memset(pvRecord, 0, sizeof(ShellRecord));
    _splitpath(strPath, NULL, NULL, pvRecord->strName, NULL);
    strupr(pvRecord->strName);
    pvRecord->pNext = pvShellChain1A643C;
    pvShellChain1A643C = pvRecord;

    return pvRecord;
}

// Address: 0x000A9F40
// Address: 0x000A9F40
void OpenShellSession()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bShellSystemEnabled1A6444 != FALSE)
    {
        if (bShellOpen1A6448 != TRUE)
        {
            bShellOpen1A6448 = TRUE;
            pvShellSavedScriptStack1A6464 = pvTaskScriptStack1A2107;
            iShellSavedScriptStackCount1A6468 = iTaskScriptStackCount1A210B;
            iShellSavedScriptStackOffset1A6478 = iTaskScriptStackOffset1A211B;
        }
    }
}

// Address: 0x00193324
static char strShellRecordName193324[66];

// Address: 0x000A98E1
// Address: 0x000A98E1
void ShellSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord = pvShellChain1A643C;
    ShellRecord *pvPreviousRecord;
    ShellRecord *pvNextRecord;

    if (bShellSystemEnabled1A6444 != FALSE)
    {
        if (pvRecord != NULL)
        {
            pvPreviousRecord = NULL;
            Log("GENERAL.LOG", "ShellSystem() Opening shell session");
            OpenShellSession();

            while (pvRecord != NULL)
            {
                memcpy(strShellRecordName193324, pvRecord->strName, 8);
                strShellRecordName193324[8] = '\0';
                Log("GENERAL.LOG", "ShellSystem() Running Shell 0x%p, name %s", pvRecord, strShellRecordName193324);
                pvNextRecord = pvRecord->pNext;
                RunShell(pvRecord);

                if (pvRecord->bFinished != 0)
                {
                    FreeShellRecord(pvRecord);

                    if (CheckMenuSystem() == FALSE)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "shell.c");
                        SysExit(115);
                    }

                    if (pvPreviousRecord != NULL)
                    {
                        pvPreviousRecord->pNext = pvNextRecord;
                    }
                    else
                    {
                        pvShellChain1A643C = pvNextRecord;
                    }
                }
                else
                {
                    pvPreviousRecord = pvRecord;
                }

                if (CheckMenuSystem() == FALSE)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "shell.c");
                    SysExit(115);
                }

                pvRecord = pvNextRecord;
            }

            Log("GENERAL.LOG", "ShellSystem() Closing shell session");
            CloseShell();

            if (CheckMenuSystem() == FALSE)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "shell.c");
                SysExit(115);
            }

            Log("GENERAL.LOG", "ShellSystem() Finished");
        }
    }
}


// Address: 0x001F82E0
static FamilyRecord recShellScratchFamily1F82E0;

// Address: 0x001F83E0
static ObjectRecord recShellScratchObject1F83E0;

// Address: 0x000A9A7A
// Address: 0x000A9A7A
void RunShell(ShellRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvScratchObject = &recShellScratchObject1F83E0;

    Log("GENERAL.LOG", "RunShell( 0x%p ) Entry", pvRecord);
    ptrShellSoundOwner1A6440 = (intptr_t)pvRecord;

    memset(pvScratchObject, 0, sizeof(ObjectRecord));
    memset(&recShellScratchFamily1F82E0, 0, sizeof(FamilyRecord));

    pvScratchObject->pvRuntimeLocalList = NULL;
    pvScratchObject->pvAiHookBlock = pvRecord->pvScriptHookBlock;
    pvScratchObject->pvScript = pvRecord->pvScriptStart;
    pvScratchObject->pbScriptDataStart = (unsigned char *)pvRecord->pvScriptPosition;
    pvScratchObject->pbScriptDataEnd = (unsigned char *)pvRecord->pvScriptExit;
    pvScratchObject->pvScriptReturnPosition = (unsigned char *)pvRecord->pvScriptReturnPosition;

#if defined(SCRIPT_DEBUG)
    if (pvRaiChain1A6406 != NULL
        && pvRaiChain1A6406->pvScriptBlock != NULL
        && iPortedRaiScriptBlockSize > 0
        && iDebugScriptPositionReportCount < 8
        && (pvRecord->pvScriptPosition != NULL
            && (pvRecord->pvScriptPosition < pvRaiChain1A6406->pvScriptBlock
                || pvRecord->pvScriptPosition > pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize
                || (pvRecord->pvScriptExit != NULL
                    && (pvRecord->pvScriptExit < pvRaiChain1A6406->pvScriptBlock
                        || pvRecord->pvScriptExit > pvRaiChain1A6406->pvScriptBlock + iPortedRaiScriptBlockSize)))))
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
            "SCRPOS site=shell_run rec=%p start=%p position=%p exit=%p return=%p block=%p size=%d obj=%p",
            (void *)pvRecord, (void *)pvRecord->pvScriptStart, (void *)pvRecord->pvScriptPosition,
            (void *)pvRecord->pvScriptExit, (void *)pvRecord->pvScriptReturnPosition,
            (void *)pvRaiChain1A6406->pvScriptBlock, iPortedRaiScriptBlockSize, (void *)pvScratchObject);
#if defined(_DEBUG)
        iHeapAnswer = WatcomHeapDiagLocate(pvRecord->pvScriptPosition, &pvHeapBase, &pvHeapBlock,
            &uHeapBlockLength, &iHeapAllocated);
        Log("GENERAL.LOG", "SCRHEAP site=shell_run position=%p answer=%d miniheap=%p block=%p len=%d alloc=%d",
            (void *)pvRecord->pvScriptPosition, iHeapAnswer, (void *)pvHeapBase, (void *)pvHeapBlock,
            (int)uHeapBlockLength, iHeapAllocated);
#endif
    }
#endif
    pvScratchObject->bUnknown270 = pvRecord->bScriptRunState;
    pvScratchObject->bUnknown271 = pvRecord->bScriptRunStateSaved;
    pvScratchObject->iScriptStackOffset = 0;
    pvScratchObject->iRecordStackOffset = pvRecord->iRecordStackOffset;
    pvScratchObject->pvFamily = &recShellScratchFamily1F82E0;
    pvScratchObject->bObjectFlags = pvRecord->bObjectFlags;

    memcpy(pvScratchObject->pbStringBlock, pvRecord->pvScriptStringBlock, sizeof(pvScratchObject->pbStringBlock));
    memcpy(pvScratchObject->rgiScriptRunHandle297, pvRecord->rgiScriptRunHandle, sizeof(pvScratchObject->rgiScriptRunHandle297));
    memcpy(pvScratchObject->rgbScriptRunFrames2AF, pvRecord->rgbScriptRunFrames, sizeof(pvScratchObject->rgbScriptRunFrames2AF));
    memcpy(pvScratchObject->rgwScriptRunCounter2BB, pvRecord->rgwScriptRunCounter, sizeof(pvScratchObject->rgwScriptRunCounter2BB));
    memcpy(pvScratchObject->rgiScriptRunState2C7, pvRecord->rgiScriptRunState72, sizeof(pvScratchObject->rgiScriptRunState2C7));
    memcpy(pvScratchObject->rgiScriptRunState2DF, pvRecord->rgiScriptRunState8A, sizeof(pvScratchObject->rgiScriptRunState2DF));
    memcpy(pvScratchObject->rgiScriptRunState2F7, pvRecord->rgiScriptRunStateA2, sizeof(pvScratchObject->rgiScriptRunState2F7));

    pvScratchObject->recPosition = recCameraState1DE95C.recSceneState.recPosition;

    pvTaskScriptStack1A2107 = pvRecord->pvScript;
    if (pvTaskScriptStack1A2107 != NULL)
    {
        pvScratchObject->iScriptStackOffset = 0;
    }
    else
    {
        pvScratchObject->iScriptStackOffset = -1;
    }

    Log("GENERAL.LOG", "RunShell( 0x%p ) Running script", pvRecord);
    RunObjectScriptPass(pvScratchObject);

    if (pvScratchObject->pvLight != NULL)
    {
        FreeMemory(pvScratchObject->pvLight);
    }
    if (pvScratchObject->pvFlat != NULL)
    {
        FreeMemory(pvScratchObject->pvFlat);
    }
    if (pvScratchObject->pvCombat != NULL)
    {
        FreeMemory(pvScratchObject->pvCombat);
    }

    pvRecord->bFinished = pvScratchObject->bDead;

    if (pvRecord->bFinished == 0)
    {
        Log("GENERAL.LOG", "RunShell( 0x%p ) Killing script", pvRecord);
        pvRecord->bObjectFlags = pvScratchObject->bObjectFlags;
        pvRecord->pvScriptExit = (char *)pvScratchObject->pbScriptDataEnd;
        pvRecord->pvScriptReturnPosition = (char *)pvScratchObject->pvScriptReturnPosition;
        pvRecord->bScriptRunState = pvScratchObject->bUnknown270;
        pvRecord->bScriptRunStateSaved = pvScratchObject->bUnknown271;
        memcpy(pvRecord->pvScriptStringBlock, pvScratchObject->pbStringBlock, sizeof(pvRecord->pvScriptStringBlock));
        memcpy(pvRecord->rgiScriptRunHandle, pvScratchObject->rgiScriptRunHandle297, sizeof(pvRecord->rgiScriptRunHandle));
        memcpy(pvRecord->rgiScriptRunState72, pvScratchObject->rgiScriptRunState2C7, sizeof(pvRecord->rgiScriptRunState72));
        memcpy(pvRecord->rgiScriptRunState8A, pvScratchObject->rgiScriptRunState2DF, sizeof(pvRecord->rgiScriptRunState8A));
        memcpy(pvRecord->rgiScriptRunStateA2, pvScratchObject->rgiScriptRunState2F7, sizeof(pvRecord->rgiScriptRunStateA2));
        memcpy(pvRecord->rgbScriptRunFrames, pvScratchObject->rgbScriptRunFrames2AF, sizeof(pvRecord->rgbScriptRunFrames));
        memcpy(pvRecord->rgwScriptRunCounter, pvScratchObject->rgwScriptRunCounter2BB, sizeof(pvRecord->rgwScriptRunCounter));
    }

    Log("GENERAL.LOG", "RunShell( 0x%p ) Exit", pvRecord);
    ptrShellSoundOwner1A6440 = 0;
}

// Address: 0x0019353D
static char strShellBaseName19353D[9] = "00000000";

// Address: 0x00193546
static char strShellChainName193546[9] = "00000000";

// Address: 0x000AA0F4
int CountShellsMatchingPath(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord;
    int iCount = 0;

    if (bShellSystemEnabled1A6444 == FALSE)
    {
        return 0;
    }

    pvRecord = pvShellChain1A643C;
    if (pvRecord == NULL)
    {
        return 0;
    }

    memset(strShellBaseName19353D, 0, 9);
    _splitpath(strPath, NULL, NULL, strShellBaseName19353D, NULL);
    strupr(strShellBaseName19353D);

    while (pvRecord != NULL)
    {
        memset(strShellChainName193546, 0, 9);
        memcpy(strShellChainName193546, pvRecord, 9);

        if (stricmp(strShellBaseName19353D, strShellChainName193546) == 0)
        {
            iCount++;
        }

        pvRecord = pvRecord->pNext;
    }

    return iCount;
}

// Address: 0x0019354F
static char strAiShellBaseName19354F[9] = "00000000";

// Address: 0x00193558
static char strAiShellChainName193558[9] = "00000000";

// Address: 0x000AA1C8
// Address: 0x000AA1C8
intptr_t findaishell(ObjectRecord *pvObject, char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord;

    (void)pvObject;

    if (bShellSystemEnabled1A6444 == FALSE)
    {
        return FALSE;
    }

    pvRecord = pvShellChain1A643C;
    if (pvRecord == NULL)
    {
        return FALSE;
    }

    memset(strAiShellBaseName19354F, 0, 9);
    _splitpath(strPath, NULL, NULL, strAiShellBaseName19354F, NULL);
    strupr(strAiShellBaseName19354F);

    while (pvRecord != NULL)
    {
        memset(strAiShellChainName193558, 0, 9);
        memcpy(strAiShellChainName193558, pvRecord, 9);

        if (stricmp(strAiShellBaseName19354F, strAiShellChainName193558) == 0)
        {
            return TRUE;
        }

        pvRecord = pvRecord->pNext;
    }

    return FALSE;
}

// Address: 0x00193561
static char strAiShellBaseName193561[9] = "00000000";

// Address: 0x0019356A
static char strAiShellChainName19356A[9] = "00000000";

// Address: 0x000AA29A
// Address: 0x000AA29A
intptr_t countaishells(ObjectRecord *pvObject, char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    ShellRecord *pvRecord;
    int iCount = 0;

    (void)pvObject;

    if (bShellSystemEnabled1A6444 == FALSE)
    {
        return 0;
    }

    pvRecord = pvShellChain1A643C;
    if (pvRecord == NULL)
    {
        return 0;
    }

    memset(strAiShellBaseName193561, 0, 9);
    _splitpath(strPath, NULL, NULL, strAiShellBaseName193561, NULL);
    strupr(strAiShellBaseName193561);

    while (pvRecord != NULL)
    {
        memset(strAiShellChainName19356A, 0, 9);
        memcpy(strAiShellChainName19356A, pvRecord, 9);

        if (stricmp(strAiShellBaseName193561, strAiShellChainName19356A) == 0)
        {
            iCount++;
        }

        pvRecord = pvRecord->pNext;
    }

    return iCount;
}
