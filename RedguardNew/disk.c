
#include "redguard.h"
#include "disk.h"
#include "fileio.h"
#include "main.h"
#include "memory.h"
#include "heapman.h"
#include "WatcomEmulation.h"

#include <direct.h>
#include <io.h>


// Address: 0x001A79B8
tFileBlock *pvFileChain;

// Address: 0x001A79BC
int i32BitBufferCount;

// Address: 0x001A79C0
int i32BitBufferHits;

// Address: 0x001A79C8
int iDiskSystemFlags;

// Address: 0x001A79CC
tRegistryBlock *pvRegistryChain;

// Address: 0x001A79D0
int iRegistryHits;

// Address: 0x001A79D4
int bDiskSystemActive;

// Address: 0x001A79C4
// Address: 0x0019855C
static char rgDiskPath[128];

// Address: 0x001A79C4
char *pvDiskPath = rgDiskPath;

// Address: 0x001985E0
static const uint16_t rgwDiskPathSuffix[2] = { '\\', 0 };

// Address: 0x001985E4
static char strArchiveTempFile[12] = "~ZAPR?~.TMP";

static char rgstrArchivePath[132];  // Address: 0x001985F4
static char rgstrTargetPath[132];  // Address: 0x00198678

static LinearLockRecord162A00 rgLinearLockTable[LINEAR_LOCK_COUNT];

static void *rgDiskWindow[16];

// Address: 0x00164B6F
static void *AddLinearLock(void *pvLinear, int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < LINEAR_LOCK_COUNT; i++)
    {
        if (rgLinearLockTable[i].pvLinear == NULL)
        {
            rgLinearLockTable[i].pvLinear = pvLinear;
            rgLinearLockTable[i].iSize = iSize;
            return pvLinear;
        }
    }

    return NULL;
}

// Address: 0x00164B93
static void *RemoveLinearLock(void *pvLinear)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < LINEAR_LOCK_COUNT; i++)
    {
        if (rgLinearLockTable[i].pvLinear == pvLinear)
        {
            rgLinearLockTable[i].pvLinear = NULL;
            rgLinearLockTable[i].iSize = 0;
            return pvLinear;
        }
    }

    return NULL;
}

// Address: 0x00164C5F
static void *AllocateDiskWindow(int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < 16; i++)
    {
        if (rgDiskWindow[i] == 0)
        {
            rgDiskWindow[i] = malloc((size_t)((iSize + 15) >> 4) * 16);
            return rgDiskWindow[i];
        }
    }

    return 0;
}

// Address: 0x00164B00
int LockDiskWindow(void *pvWindow, int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    if (AddLinearLock(pvWindow, iSize) == NULL)
    {
        return 0;
    }

    return 1;
}

// Address: 0x00164B3D
int UnlockDiskWindow(void *pvWindow)
{
    LOG_INCOMPLETE_FUNCTION()

    if (RemoveLinearLock(pvWindow) == NULL)
    {
        return 0;
    }

    return 1;
}

// Address: 0x00164CBE
static int FreeDiskWindow(void *pvWindow)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < 16; i++)
    {
        if (rgDiskWindow[i] == pvWindow)
        {
            rgDiskWindow[i] = 0;
            free(pvWindow);
            return 1;
        }
    }

    return 0;
}

// Address: 0x000D7AE0
int OpenDiskSystem(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    tFileBlock *pBlock;
    tFileBlock *pNewBlock;
    const char *pSuffix;
    char *pEnd;
    char ch;
    char chResult;
    void *pvWindow;
    int i;

    CloseDiskSystem();

    iDiskSystemFlags = iFlags;

    pBlock = 0;
    if (pvDiskPath[0] != 0)
    {
        getcwd(pvDiskPath, 128);
        if (pvDiskPath[strlen(pvDiskPath) - 1] != '\\')
        {
            pSuffix = (const char *)rgwDiskPathSuffix;
            pEnd = pvDiskPath + strlen(pvDiskPath);
            do
            {
                ch = *pSuffix;
                *pEnd = *pSuffix;
                if (ch == 0)
                {
                    break;
                }
                ch = pSuffix[1];
                pSuffix += 2;
                pEnd[1] = ch;
                pEnd += 2;
            } while (ch != 0);
        }
    }

    for (i = 0; i < 24; i++)
    {
        if (pBlock != 0)
        {
            pNewBlock = (tFileBlock *)AllocateMemory(sizeof(tFileBlock));
            pBlock->pNext = pNewBlock;
            pBlock = pNewBlock;
        }
        else
        {
            pBlock = (tFileBlock *)AllocateMemory(sizeof(tFileBlock));
            pvFileChain = pBlock;
        }

        if (i32BitBufferCount < 4 && (pvWindow = AllocateDiskWindow(DISK_WINDOW_SIZE)) != 0)
        {
            LockDiskWindow(pvWindow, DISK_WINDOW_SIZE);
            pBlock->pvBuffer = pvWindow;
            i32BitBufferCount++;
        }
        else
        {
            pBlock->pvBuffer = 0;
        }

        chResult = (char)i;
        pBlock->file = 0;
        pBlock->pNext = 0;
        pBlock->chIndex = (char)i;
    }

    bDiskSystemActive = TRUE;
    SetOpenFileCount(0);

    return chResult;
}

// Address: 0x000D7BE0
void CloseDiskSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    tFileBlock *pFile = pvFileChain;
    tRegistryBlock *pRegistry = pvRegistryChain;
    void *pvNext;
    int i;

    if (bDiskSystemActive == FALSE)
    {
        return;
    }

    for (i = 0; i < 24; i++)
    {
        strArchiveTempFile[5] = (char)(i + 'A');
        watcom_unlink(strArchiveTempFile);
    }

    while (pRegistry != 0)
    {
        pvNext = pRegistry->pNext;

        if (pRegistry->strFileSpec != 0)
        {
            FreeMemory(pRegistry->strFileSpec);
        }

        if (pRegistry->strArchivePath != 0)
        {
            FreeMemory(pRegistry->strArchivePath);
        }

        FreeMemory(pRegistry);
        pRegistry = (tRegistryBlock *)pvNext;
    }

    while (pFile != 0)
    {
        pvNext = pFile->pNext;

        if (pFile->file != 0)
        {
            fclose(pFile->file);
        }

        if (pFile->pvBuffer != 0)
        {
            UnlockDiskWindow(pFile->pvBuffer);
            FreeDiskWindow(pFile->pvBuffer);
        }

        FreeMemory(pFile);
        pFile = (tFileBlock *)pvNext;
    }

    i32BitBufferCount = 0;
    pvFileChain = 0;
    pvRegistryChain = 0;
    iDiskSystemFlags = 0;
    iRegistryHits = 0;
    i32BitBufferHits = 0;
    SetOpenFileCount(0);
}

// Address: 0x000D7D88
FILE *OpenDiskFile(char *strFileName, char *strMode)
{
    LOG_INCOMPLETE_FUNCTION()

    tFileBlock *pFileBlock = pvFileChain;

    if (pFileBlock == NULL)
    {
        return watcom_fopen(strFileName, strMode);
    }

    while (pFileBlock != NULL)
    {
        if (pFileBlock->file == NULL)
        {
            FILE *file = watcom_fopen(strFileName, strMode);

            if (file != NULL)
            {
                if (pFileBlock->pvBuffer != NULL)
                {
                    setvbuf(file, (char *)pFileBlock->pvBuffer, _IOFBF, DISK_WINDOW_SIZE);
                    i32BitBufferHits++;
                }

                pFileBlock->file = file;
            }

            return file;
        }

        pFileBlock = pFileBlock->pNext;
    }

    return NULL;
}

// Address: 0x000D7E70
tRegistryBlock *FindRegistryRecord(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    tRegistryBlock *pRegistryBlock = pvRegistryChain;

    if (iDiskSystemFlags != 0 && pvRegistryChain != NULL)
    {
        while (pRegistryBlock != NULL)
        {
            if (MatchFileSpec(strFileName, pRegistryBlock->strFileSpec) == TRUE)
            {
                return pRegistryBlock;
            }

            pRegistryBlock = pRegistryBlock->pNext;
        }
    }

    return NULL;
}

// Address: 0x000D7F7C
FILE *OpenArchiveFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    tRegistryBlock *pRegistryBlock;
    tArchiveEntry *pEntry;
    tFileBlock *pFileBlock;
    char *strName = strFileName;
    FILE *file;
    int iEntryCount;

    if (iDiskSystemFlags == 0)
    {
        return NULL;
    }

    if (pvRegistryChain == NULL)
    {
        return NULL;
    }

    pRegistryBlock = FindRegistryRecord(strFileName);

    if (pRegistryBlock == NULL)
    {
        return NULL;
    }

    if (iSystemArchiveFileFirst == 1 && FileExists(strFileName) == TRUE)
    {
        return NULL;
    }

    memset(rgstrArchivePath, 0, 0x81);
    strcpy(rgstrArchivePath, GetPathDirectory(pRegistryBlock->strArchivePath));

    memset(rgstrTargetPath, 0, 0x81);
    strcpy(rgstrTargetPath, GetPathDirectory(strFileName));

    if (strlen(rgstrTargetPath) == strlen(rgstrArchivePath) && stricmp(rgstrTargetPath, rgstrArchivePath) == 0)
    {
        strName += strlen(rgstrTargetPath);
    }

    file = OpenDiskFile(pRegistryBlock->strArchivePath, "rb");

    if (file == NULL)
    {
        return NULL;
    }

    if (FindChunkSize("ZAPR", file) == 0)
    {
        CloseFile(file);

        return NULL;
    }

    iEntryCount = ReadFileInt(file);

    for (;;)
    {
        if (--iEntryCount == -1)
        {
            CloseFile(file);

            return NULL;
        }

        pEntry = ReadArchiveEntry(file, 0);

        if (pEntry == NULL)
        {
            CloseFile(file);

            return NULL;
        }

        if (stricmp(strName, pEntry->pEntryData->strName) == 0)
        {
            break;
        }

        FreeArchiveEntryData(pEntry->pEntryData);
        FreeMemoryChecked((char *)pEntry);
    }

    pFileBlock = pvFileChain;

    while (pFileBlock != NULL && pFileBlock->file != NULL)
    {
        pFileBlock = pFileBlock->pNext;
    }

    strcpy(strArchiveTempFile, "~ZAPR?~.TMP");
    strArchiveTempFile[5] = (char)(pFileBlock->chIndex + 'A');

    ExtractArchiveEntry(pEntry, strArchiveTempFile, file);
    CloseFile(file);
    FreeArchiveEntryData(pEntry->pEntryData);
    FreeMemoryChecked((char *)pEntry);
    iRegistryHits++;

    return OpenDiskFile(strArchiveTempFile, "rb");
}

