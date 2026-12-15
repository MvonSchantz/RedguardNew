
#include "redguard.h"
#include "fileio.h"
#include "disk.h"
#include "heapman.h"
#include "memory.h"

#include "WatcomEmulation.h"

#include "log.h"

#include <fcntl.h>

#include <io.h>

#include <direct.h>

#include <sys/stat.h>

#include <sys/utime.h>

#include <time.h>

#include <stdlib.h>

// Address: 0x001A79D8
static int openFileCount;

int GetOpenFileCount(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return openFileCount;
}

// Address: 0x000D7CB4
FILE *fopenRedguard(char *strFileName, char *strMode)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    openFileCount++;

    if (strFileName[0] != '~')
    {
        if (strMode[0] == 'r' && iDiskSystemFlags == 1 && pvRegistryChain != 0)
        {
            file = OpenArchiveFile(strFileName);

            if (file != NULL)
            {
                return file;
            }
        }

        if (pvFileChain == NULL)
        {
            return watcom_fopen(strFileName, strMode);
        }
    }

    return OpenDiskFile(strFileName, strMode);
}

// Address: 0x000D7E08
// Address: 0x000D7E08
void CloseFile(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    tFileBlock *pFileBlock = pvFileChain;

    openFileCount--;

    if (file != 0)
    {
        while (pFileBlock != 0)
        {
            if (file == pFileBlock->file)
            {
                pFileBlock->file = 0;
                fclose(file);
                return;
            }

            pFileBlock = pFileBlock->pNext;
        }

        fclose(file);
    }
}

// Address: 0x000D6468
int FileSize(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    long lPosition;
    int iSize;

    lPosition = ftell(file);
    fseek(file, 0, SEEK_END);
    iSize = (int)ftell(file);
    fseek(file, lPosition, SEEK_SET);

    return iSize;
}

// Address: 0x000D6234
int ReadFileInt(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int iValue;

#if defined(PORTED)
    if (fread(&iValue, sizeof(int), 1, file) != 1)
    {
        return 0;
    }
#else
    fread(&iValue, sizeof(int), 1, file);
#endif

    return iValue;
}

// Address: 0x000D620C
int16_t ReadFileShort(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int16_t iValue;

    *(int8_t *)&iValue = (int8_t)fgetc(file);
    *((int8_t *)&iValue + 1) = (int8_t)fgetc(file);

    return iValue;
}

// Address: 0x000D62A4
int WriteFileInt(int iValue, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    return (int)fwrite(&iValue, sizeof(int), 1, file);
}

// Address: 0x000D5F2C
unsigned int ReadBigEndianInt(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    uint32_t dwValue;

    fread(&dwValue, sizeof(uint32_t), 1, file);

    return _byteswap_ulong(dwValue);
}

// Address: 0x000D5F54
int WriteChunkSize(int iSize, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    uint32_t dwSize = _byteswap_ulong((uint32_t)iSize);

    return (int)fwrite(&dwSize, sizeof(uint32_t), 1, file);
}

// Address: 0x000D62EC
char *ReadBlock(char *buffer, size_t size, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char *destination = buffer;
    size_t remaining = size;

    if (remaining >= 0xFFFF)
    {
        for (;;)
        {
            if (fread(destination, 0xFFFF, 1, file) != 1)
            {
                return 0;
            }

            remaining -= 0xFFFF;
            destination += 0xFFFF;

            if (remaining < 0xFFFF)
            {
                break;
            }
        }
    }

    if (remaining == 0 || fread(destination, remaining, 1, file) == 1)
    {
        return buffer;
    }

    return 0;
}

// Address: 0x000D63B0
char *WriteBlock(char *buffer, size_t size, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char *source = buffer;
    size_t remaining = size;

    while (remaining >= 0xFFFF)
    {
        if (fwrite(source, 0xFFFF, 1, file) != 1)
        {
            return 0;
        }

        remaining -= 0xFFFF;
        source += 0xFFFF;
    }

    if (remaining == 0 || fwrite(source, remaining, 1, file) == 1)
    {
        return buffer;
    }

    return 0;
}

// Address: 0x000D6BF4
int FileExists(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    return watcom_access(strFileName, 0) == 0;
}

// Address: 0x001980A8
static char pbFileSearchBuffer[FILE_SEARCH_BUFFER_SIZE];

// Address: 0x000D670C
int FindStringInFile(char *strFileName, char *strText, size_t iLength)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file = fopenRedguard(strFileName, "rb");
    int iFileSize;
    int iPosition;

    if (file == 0)
    {
        CloseFile(file);

        return -1;
    }

    iFileSize = FileSize(file);

    while (!feof(file))
    {
        iPosition = (int)ftell(file);

        if (iLength + iPosition > (size_t)iFileSize)
        {
            break;
        }

        ReadBlock(pbFileSearchBuffer, iLength, file);

        if (memcmp(pbFileSearchBuffer, strText, iLength) == 0)
        {
            CloseFile(file);

            return iPosition;
        }

        fseek(file, iPosition + 1, SEEK_SET);
    }

    CloseFile(file);

    return -1;
}

// Address: 0x000D70E8
int FindStringInFileBlocks(char *strFileName, char *strName, int iLength)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    char *pbBlock;
    int iRemainingSize;
    int iPosition;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return 0;
    }

    pbBlock = (char *)AllocateMemoryChecked(FILE_BLOCK_SEARCH_SIZE, 0);
    iRemainingSize = FileSize(file);
    while (iRemainingSize >= FILE_BLOCK_SEARCH_SIZE)
    {
        if (fread(pbBlock, FILE_BLOCK_SEARCH_SIZE, 1, file) != 1)
        {
            CloseFile(file);
            FreeMemoryChecked(pbBlock);
            return 0;
        }

        iRemainingSize -= FILE_BLOCK_SEARCH_SIZE;
        if (MatchByteSequenceInBuffer(pbBlock, FILE_BLOCK_SEARCH_SIZE, strName, iLength) != FALSE)
        {
            iPosition = ftell(file);
            CloseFile(file);
            FreeMemoryChecked(pbBlock);
            return iPosition;
        }
    }

    if (iRemainingSize != 0 && fread(pbBlock, iRemainingSize, 1, file) == 1
        && MatchByteSequenceInBuffer(pbBlock, iRemainingSize, strName, iLength) != FALSE)
    {
        iPosition = ftell(file);
        CloseFile(file);
        FreeMemoryChecked(pbBlock);
        return iPosition;
    }

    CloseFile(file);
    FreeMemoryChecked(pbBlock);

    return 0;
}

// Address: 0x000D71CC
// Address: 0x000D71CC
int MatchByteSequenceInBuffer(char *pvBuffer, int iBufferCount, char *pvSequence, int iSequenceCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPosition;

    for (iPosition = 0; iPosition < iBufferCount - iSequenceCount; ++iPosition)
    {
        char *pvBufferScan = pvBuffer + iPosition;
        char *pvSequenceScan = pvSequence;
        int iSequenceIndex = iSequenceCount;

        while (1)
        {
            if (*pvSequenceScan++ != *pvBufferScan++)
            {
                break;
            }

            if (--iSequenceIndex <= 0)
            {
                return 1;
            }
        }
    }

    return 0;
}

// Address: 0x00198090
static char strChunkId[8] = "0000";

// Address: 0x000D5FC8
void ReadChunkName(char *strName, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char rgstrName[4];

    fread(rgstrName, 4, 1, file);
    strName[0] = toupper(rgstrName[0]);
    strName[1] = toupper(rgstrName[1]);
    strName[2] = toupper(rgstrName[2]);
    strName[3] = toupper(rgstrName[3]);
}

// Address: 0x000D6024
int FindChunkSize(char *strChunkName, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTag[4];
    uint32_t dwSize;

    strTag[0] = toupper(strChunkName[0]);
    strTag[1] = toupper(strChunkName[1]);
    strTag[2] = toupper(strChunkName[2]);
    strTag[3] = toupper(strChunkName[3]);
    rewind(file);

    if (feof(file))
    {
        return 0;
    }

    for (;;)
    {
        ReadChunkName(strChunkId, file);

        if (strnicmp(strChunkId, "END ", 4) == 0)
        {
            return 0;
        }

        dwSize = ReadBigEndianInt(file);

        if (strnicmp(strChunkId, strTag, 4) == 0)
        {
            return (int)dwSize;
        }

        if (strnicmp(strChunkId, "FORM", 4) != 0)
        {
            if (fseek(file, (long)dwSize, SEEK_CUR) != 0)
            {
                return 0;
            }
        }

        if (feof(file))
        {
            return 0;
        }
    }
}

// Address: 0x000D6120
size_t ReadChunk(char *strChunkName, char *buffer, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    size_t size = FindChunkSize(strChunkName, file);

    if (size != 0)
    {
        ReadBlock(buffer, size, file);
    }

    return size;
}

static char strPathDrive[4];  // Address: 0x00197C98
static char strPathWildExtension[5] = ".???";  // Address: 0x00197E54
static char strPathExtension[8] = ".";  // Address: 0x00197E5C
static char strPathWildName[9] = "????????";  // Address: 0x00197E64
static char strPathName[12];  // Address: 0x00197E70
static char strPathWildDirectory[132];  // Address: 0x00197E7C
static char strSpecDirectory[132];  // Address: 0x00197F00
static char strPathDirectory[132];  // Address: 0x00197F84

// Address: 0x000D5B34
char *ChangeFileExtension(char *strPath, char *strExtension)
{
    LOG_INCOMPLETE_FUNCTION()

    if (strPath != 0 && *strPath != 0)
    {
        _splitpath(strPath, strPathDrive, strPathDirectory, strPathName, 0);
        strPathExtension[0] = '.';
        strcpy(strPathExtension + 1, strExtension);
        _makepath(strPath, strPathDrive, strPathDirectory, strPathName, strPathExtension);
        strupr(strPath);
    }

    return strPath;
}

// Address: 0x0020523D
static char strSomeFilePath[130];

// Address: 0x000D5CC8
char *GetUppercaseFileName(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(strSomeFilePath, 0, 0x81);
    _splitpath(strPath, NULL, NULL, strSomeFilePath, NULL);
    strupr(strSomeFilePath);

    return strSomeFilePath;
}

// Address: 0x000D5C54
// Address: 0x000D5C54
char *GetUppercaseFileNameAndExtension(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(strSomeFilePath, 0, 0x81);
    _splitpath(strPath, NULL, NULL, strSomeFilePath, NULL);
    if (strlen(strPath) > strlen(strSomeFilePath))
    {
        _splitpath(strPath, NULL, NULL, NULL, strSomeFilePath + strlen(strSomeFilePath));
    }
    strupr(strSomeFilePath);

    return strSomeFilePath;
}

// Address: 0x000D5D6C
// Address: 0x000D5D6C
char *GetUppercaseFileExtension(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScan;
    char *strSource;
    char *strDestination;
    char chFirst;
    char chSecond;
    int16_t wCount = 0;

    memset(strSomeFilePath, 0, 4);

    if (strFileName == NULL || *strFileName == '\0')
    {
        return strSomeFilePath;
    }

    strScan = strFileName + strlen(strFileName) - 1;
    do
    {
        if (*strScan == '.')
        {
            break;
        }

        wCount++;
        strScan--;
    } while (wCount < 4);

    if (*strScan == '.')
    {
        strSource = strScan + 1;
        strDestination = strSomeFilePath;

        do
        {
            chFirst = *strSource;
            *strDestination = chFirst;
            if (chFirst == '\0')
            {
                break;
            }

            chSecond = strSource[1];
            strSource += 2;
            strDestination[1] = chSecond;
            strDestination += 2;
        } while (chSecond != '\0');

        strupr(strSomeFilePath);
    }

    return strSomeFilePath;
}

void SetOpenFileCount(int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    openFileCount = iCount;
}

// Address: 0x000D5AB0
// Address: 0x000D5AB0
int MatchWildcardString(char *strName, char *strPattern)
{
    LOG_INCOMPLETE_FUNCTION()

    if (strPattern[0] == '*')
    {
        return TRUE;
    }

    if (strPattern[0] == 0)
    {
        return TRUE;
    }

    if (strName == NULL || strName[0] == 0)
    {
        return FALSE;
    }

    while (strName[0] != 0)
    {
        if (strPattern[0] == '*')
        {
            return TRUE;
        }

        if (strPattern[0] != '?')
        {
            if (tolower((unsigned char)strPattern[0]) != tolower((unsigned char)strName[0]))
            {
                return FALSE;
            }
        }

        if (strPattern[0] == 0)
        {
            return FALSE;
        }

        strName++;
        strPattern++;
    }

    while (strPattern[0] == '?')
    {
        strPattern++;
    }

    return strPattern[0] == '*' || strPattern[0] == 0;
}

// Address: 0x000D59F8
// Address: 0x000D59F8
int MatchFileSpec(char *strFileSpec, char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    _splitpath(strFileSpec, strPathDrive, strSpecDirectory, strPathName, strPathExtension);
    _splitpath(strPath, strPathDrive, strPathWildDirectory, strPathWildName, strPathWildExtension);

    if (strPathDrive[0] != 0 && MatchWildcardString(strPathDrive, strPathDrive) == FALSE)
    {
        return FALSE;
    }

    if (strSpecDirectory[0] != 0 && MatchWildcardString(strSpecDirectory, strPathWildDirectory) == FALSE)
    {
        return FALSE;
    }

    if (MatchWildcardString(strPathName, strPathWildName) == FALSE)
    {
        return FALSE;
    }

    if (MatchWildcardString(strPathExtension, strPathWildExtension) == FALSE)
    {
        return FALSE;
    }

    return TRUE;
}

// Address: 0x000D5D08
// Address: 0x000D5D08
char *GetPathDirectory(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(strSomeFilePath, 0, 0x81);
    _splitpath(strPath, strSomeFilePath, NULL, NULL, NULL);
    _splitpath(strPath, NULL, strSomeFilePath + strlen(strSomeFilePath), NULL, NULL);
    strupr(strSomeFilePath);

    return strSomeFilePath;
}

// Address: 0x0019808C
static char strNumberText[4] = "000";

// Address: 0x000D5DE4
// Address: 0x000D5DE4
char *MakeNumberedFileName(char *strPath, int16_t iNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strName;
    char *strTarget;
    char *strDigits;
    char cCharacter;
    int iCount;
    int bSeparatorFound;
    int bExtensionFound;

    memset(strSomeFilePath, 0, 0x81);

    while (iNumber > 999)
    {
        iNumber -= 999;
    }
    while (iNumber < 0)
    {
        iNumber += 999;
    }

    strDigits = strNumberText;
    if (iNumber < 10)
    {
        strDigits = &strNumberText[2];
    }
    else if (iNumber < 100)
    {
        strDigits = &strNumberText[1];
    }

    _itoa(iNumber, strDigits, 10);

    strName = strPath + strlen(strPath) - 1;
    bSeparatorFound = FALSE;
    if (strName > strPath)
    {
        for (;;)
        {
            if (*strName == '\\' || *strName == ':')
            {
                bSeparatorFound = TRUE;
                break;
            }

            strName--;
            if (strName <= strPath)
            {
                break;
            }
        }

        if (bSeparatorFound)
        {
            strName++;
        }
    }

    strTarget = strSomeFilePath;
    if (strName > strPath)
    {
        strncpy(strSomeFilePath, strPath, strName - strPath);
        strTarget = &strSomeFilePath[strName - strPath];
    }

    for (iCount = 0; iCount < 5; iCount++)
    {
        cCharacter = *strName;
        if (cCharacter != '.' && cCharacter != '\0')
        {
            *strTarget = cCharacter;
            strTarget++;
            strName++;
        }
        else
        {
            *strTarget = '_';
            strTarget++;
        }
    }

    *strTarget = strNumberText[0];
    strTarget++;
    *strTarget = strNumberText[1];
    strTarget++;
    *strTarget = strNumberText[2];
    strTarget++;

    bExtensionFound = FALSE;
    if (*strName == '.')
    {
        bExtensionFound = TRUE;
    }
    else
    {
        while (*strName != '\0')
        {
            strName++;
            if (*strName == '.')
            {
                bExtensionFound = TRUE;
                break;
            }
        }
    }

    if (bExtensionFound)
    {
        strName++;
        *strTarget = '.';
        strTarget++;
        while (*strName != '\0')
        {
            *strTarget = *strName;
            strTarget++;
            strName++;
        }
    }

    return strSomeFilePath;
}

static char rgstrMakePath[132];  // Address: 0x00197B0C
static char rgstrMakePathSource[132];  // Address: 0x00197B90

// Address: 0x001A77B4
char *pvMakePathBuffer = rgstrMakePath;

// Address: 0x001A77B8
char *pvMakePathSource = rgstrMakePathSource;

// Address: 0x000D6A8C
// Address: 0x000D6A8C
int MakePathDirectories(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pSource = strPath;
    char *pTarget = pvMakePathBuffer;

    if (strPath == NULL || strPath[0] == 0)
    {
        return TRUE;
    }

    memset(pvMakePathSource, 0, 0x81);
    memset(pvMakePathBuffer, 0, 0x81);
    strcpy(pvMakePathSource, strPath);

    if (pvMakePathSource[1] != ':' && pvMakePathSource[strlen(pvMakePathSource) - 1] == '\\')
    {
        pvMakePathSource[strlen(pvMakePathSource) - 1] = 0;
    }

    if (pvMakePathSource[1] == ':')
    {
        *pTarget++ = *pSource++;
        *pTarget++ = *pSource++;
    }

    if (*pSource == '\\')
    {
        *pTarget++ = *pSource++;
    }

    while (*pSource != 0)
    {
        if (*pSource == '\\')
        {
            *pTarget = 0;
            watcom_mkdir(pvMakePathBuffer);
        }

        *pTarget++ = *pSource++;
    }

    return watcom_mkdir(pvMakePathBuffer) == 0;
}

// Address: 0x000D6B84
// Address: 0x000D6B84
void CopyStreamBytes(FILE *fileSource, int iSize, FILE *fileTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    char *buffer = (char *)AllocateMemoryChecked(COPY_STREAM_BUFFER_SIZE, 0);
    int iRemaining = iSize;
    size_t size;

    if (iRemaining <= 0)
    {
        FreeMemoryChecked(buffer);

        return;
    }

    for (;;)
    {
        size = (size_t)((iRemaining >= COPY_STREAM_BUFFER_SIZE) ? COPY_STREAM_BUFFER_SIZE : iRemaining);

        if (fread(buffer, size, 1, fileSource) != 1 || fwrite(buffer, size, 1, fileTarget) != 1)
        {
            break;
        }

        iRemaining -= (int)size;

        if (iRemaining <= 0)
        {
            break;
        }
    }

    FreeMemoryChecked(buffer);
}

// Address: 0x000D6E50
// Address: 0x000D6E50
int SetFileTimeAndAttributes(tArchiveEntryData *pEntryData)
{
    LOG_INCOMPLETE_FUNCTION()

    struct tm time;
    struct _utimbuf times;
    time_t tTime;
    int iResult;
    char strEntryPath[WATCOMDOS_PATH_SIZE];
    const char *strEntryName = pEntryData->strName;

    if (WatcomDosShortPath(pEntryData->strName, strEntryPath, sizeof(strEntryPath)) != NULL)
    {
        strEntryName = strEntryPath;
    }

    iResult = _access(strEntryName, _S_IREAD | _S_IWRITE);

    if (iResult != 0)
    {
        return iResult;
    }

    memset(&time, 0, sizeof(time));
    time.tm_year = pEntryData->iYear - 1900;
    time.tm_mon = pEntryData->iMonth - 1;
    time.tm_mday = pEntryData->iDay;
    time.tm_hour = pEntryData->iHours;
    time.tm_min = pEntryData->iMinutes;
    tTime = mktime(&time);
    times.actime = tTime;
    times.modtime = tTime;
    _utime(strEntryName, &times);

    if ((pEntryData->iAttributes & 1) != 0)
    {
        _chmod(strEntryName, _S_IREAD);
    }
    else
    {
        _chmod(strEntryName, _S_IREAD | _S_IWRITE);
    }

    return 0;
}

// Address: 0x000D6EC0
// Address: 0x000D6EC0
void FreeArchiveEntryData(tArchiveEntryData *pEntryData)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pEntryData != NULL)
    {
        if (pEntryData->strName != NULL)
        {
            FreeMemoryChecked(pEntryData->strName);
        }

        FreeMemoryChecked((char *)pEntryData);
    }
}


typedef struct tSearchEntry
{
    struct tSearchEntry *pNext;  // 0x00
    struct dirent *pvDirEntry;  // 0x04
    struct dirent *pvDirRecord;  // 0x08
    char strDirectory[128];  // 0x0C
} tSearchEntry;

RECORD_SIZE_CHECK(SearchEntrySizeCheck, tSearchEntry, 0x8C, 152);

static char rgstrSearchNamePattern[132];  // Address: 0x001978FC
static char rgstrSearchDirectoryPattern[132];  // Address: 0x00197980
static char rgstrSearchDirectory[132];  // Address: 0x00197A04
static char rgstrSearchScratch[132];  // Address: 0x00197A88
static char rgstrFileSpecDirectory[132];  // Address: 0x00197C14
static char strSearchWildName[9] = "........";  // Address: 0x00197C9C
static char strSearchWildExtension[5] = "....";  // Address: 0x00197CA8
static char rgstrSearchDriveDirectory[132];  // Address: 0x00197CB0
static char rgstrCurrentDirectory[132];  // Address: 0x00197D34
static char rgstrRestartSearchSpec[132];  // Address: 0x00197DC0

// Address: 0x001A7780
char *pvSearchNamePattern = rgstrSearchNamePattern;

// Address: 0x001A7784
char *pvSearchDirectoryPattern = rgstrSearchDirectoryPattern;

// Address: 0x001A7788
char *pvSearchDirectory = rgstrSearchDirectory;

// Address: 0x001A77B0
char *pvSearchScratch = rgstrSearchScratch;

char bSearchSubdirectories;  // Address: 0x001A7778
char bSearchDirectories;  // Address: 0x001A7779
char bSearchFullPath;  // Address: 0x001A777A
int bLastMatchIsDirectory;  // Address: 0x001A779C

static char bSearchActive;  // Address: 0x001A778C
static tSearchEntry *pvSearchChain;  // Address: 0x001A7790
static int bArchiveSearchActive;  // Address: 0x001A7794
static FILE *pvArchiveFile;  // Address: 0x001A7798
static int iFoundFileTime;  // Address: 0x001A77A0
static int iFoundFileDate;  // Address: 0x001A77A4
static int iFoundFileAttributes;  // Address: 0x001A77A8
static int iFoundFileSize;  // Address: 0x001A77AC
static int iSearchDirectoryCount;  // Address: 0x002051B0
static int iSearchFileCount;  // Address: 0x002051B4
static int bSearchParentFlag;  // Address: 0x002051B8
static char strSearchName[129];  // Address: 0x002051BC


// Address: 0x000D5108
// Address: 0x000D5108
FILE *StartFileSearch(char *strSearchSpec)
{
    LOG_INCOMPLETE_FUNCTION()

    int bArchiveSearchRequested = FALSE;
    tSearchEntry *pNextEntry;

    if (strSearchSpec[0] == '@')
    {
        bArchiveSearchRequested = TRUE;
        strSearchSpec++;
    }

    getcwd(rgstrCurrentDirectory, 128);
    strcat(rgstrCurrentDirectory, "\\!");

    _splitpath(strSearchSpec, strPathDrive, rgstrFileSpecDirectory, strSearchWildName, strSearchWildExtension);

    memset(pvSearchNamePattern, 0, 0x80);
    strcpy(pvSearchNamePattern, strSearchWildName);
    strcat(pvSearchNamePattern, strSearchWildExtension);
    strupr(pvSearchNamePattern);

    memset(pvSearchDirectoryPattern, 0, 0x80);
    strcpy(pvSearchDirectoryPattern, strPathDrive);
    strcat(pvSearchDirectoryPattern, rgstrFileSpecDirectory);
    strupr(pvSearchDirectoryPattern);

    if (strPathDrive[0] == 0)
    {
        _splitpath(rgstrCurrentDirectory, strPathDrive, NULL, NULL, NULL);
    }

    if (rgstrFileSpecDirectory[0] == 0)
    {
        _splitpath(rgstrCurrentDirectory, NULL, rgstrFileSpecDirectory, NULL, NULL);
    }

    memset(rgstrSearchDriveDirectory, 0, 0x80);
    strcpy(rgstrSearchDriveDirectory, strPathDrive);
    strcat(rgstrSearchDriveDirectory, rgstrFileSpecDirectory);
    strupr(rgstrSearchDriveDirectory);
    strcpy(pvSearchDirectory, rgstrSearchDriveDirectory);

    while (pvSearchChain != NULL)
    {
        do
        {
            if (pvSearchChain == NULL)
            {
                break;
            }

            pNextEntry = pvSearchChain->pNext;

            if (pvSearchChain->pvDirEntry != NULL)
            {
                closedir(pvSearchChain->pvDirEntry);
            }

            FreeMemory(pvSearchChain);
            pvSearchChain = pNextEntry;
        }
        while (pvSearchChain != NULL && pvSearchChain->pvDirEntry == NULL);
    }

    pvSearchChain = NULL;

    if (pvArchiveFile != NULL)
    {
        CloseFile(pvArchiveFile);
    }

    bSearchParentFlag = TRUE;
    bSearchActive = FALSE;
    bArchiveSearchActive = FALSE;
    pvArchiveFile = NULL;
    iSearchFileCount = 0;
    iSearchDirectoryCount = 0;

    if (bArchiveSearchRequested != FALSE)
    {
        pvArchiveFile = OpenDiskFile(strSearchSpec, "rb");

        if (pvArchiveFile != NULL)
        {
            bArchiveSearchActive = TRUE;
            bSearchActive = TRUE;
        }
    }
    else
    {
        bSearchActive = TRUE;

        return (FILE *)(intptr_t)PushSearchDirectory(pvSearchDirectory);
    }

    return pvArchiveFile;
}

// Address: 0x000D54D8
// Address: 0x000D54D8
int ReadArchiveName(char *strName, int iMaxCount, FILE *pFile)
{
    LOG_INCOMPLETE_FUNCTION()

    int iCount = 0;

    while (feof(pFile) == FALSE)
    {
        if ((int16_t)--iMaxCount == -1)
        {
            break;
        }

        unsigned char chChar = (unsigned char)fgetc(pFile);

        if (chChar >= ' ')
        {
            if (isspace(chChar) == FALSE && isprint(chChar) != FALSE)
            {
                strName[iCount] = (char)chChar;
                iCount++;
            }
        }
        else if ((int16_t)iCount > 0)
        {
            break;
        }
    }

    strName[iCount] = 0;

    return iCount;
}

// Address: 0x000D540C
// Address: 0x000D540C
char *NextArchiveName(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *pFile = pvArchiveFile;
    unsigned int iAttributes;

    if (pFile == NULL)
    {
        return NULL;
    }

    while (TRUE)
    {
        if (ReadArchiveName(strSearchName, 255, pFile) == 0)
        {
            CloseFile(pFile);
            pvArchiveFile = NULL;

            return NULL;
        }

        if (strSearchName[0] != 0)
        {
            for (char *strScan = strSearchName; *strScan != 0; strScan++)
            {
                *strScan = (char)toupper((unsigned char)*strScan);
            }
        }

        _dos_getfileattr(strSearchName, &iAttributes);

        if ((iAttributes & _A_SUBDIR) == 0)
        {
            break;
        }

        if (bSearchDirectories != FALSE)
        {
            bLastMatchIsDirectory = TRUE;
            iSearchDirectoryCount++;

            return strSearchName;
        }
    }

    bLastMatchIsDirectory = FALSE;
    iSearchFileCount++;

    return strSearchName;
}

// Address: 0x000D5530
// Address: 0x000D5530
FILE *RestartFileSearch(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *pSearch = NULL;

    if (bSearchActive != FALSE)
    {
        if (bArchiveSearchActive != FALSE)
        {
            strcpy(rgstrRestartSearchSpec, "@");
        }

        strcpy(rgstrRestartSearchSpec, pvSearchDirectory);
        strcat(rgstrRestartSearchSpec, pvSearchNamePattern);
        pSearch = StartFileSearch(rgstrRestartSearchSpec);
    }

    return pSearch;
}

// Address: 0x000D55BC
// Address: 0x000D55BC
int PushSearchDirectory(char *strDirectory)
{
    LOG_INCOMPLETE_FUNCTION()

    tSearchEntry *pEntry = (tSearchEntry *)AllocateMemory(sizeof(tSearchEntry));

    strcpy(pvSearchScratch, strDirectory);

    if (pvSearchScratch[strlen(pvSearchScratch) - 1] != '\\')
    {
        strcat(pvSearchScratch, "\\");
    }

    strcpy(pEntry->strDirectory, pvSearchScratch);
    strcat(pvSearchScratch, "*.*");

    pEntry->pNext = pvSearchChain;
    pvSearchChain = pEntry;
    pEntry->pvDirEntry = opendir(pvSearchScratch);
    pEntry->pvDirRecord = NULL;

    return pEntry->pvDirEntry != NULL;
}

// Address: 0x000D56B8
// Address: 0x000D56B8
void ClearSearchChain(void)
{
    LOG_INCOMPLETE_FUNCTION()

    tSearchEntry *pNextEntry;

    if (pvSearchChain != NULL)
    {
        do
        {
            pNextEntry = pvSearchChain->pNext;

            if (pvSearchChain->pvDirEntry != NULL)
            {
                closedir(pvSearchChain->pvDirEntry);
            }

            FreeMemory(pvSearchChain);
            pvSearchChain = pNextEntry;
        }
        while (pvSearchChain != NULL && pvSearchChain->pvDirEntry == NULL);
    }
}

// Address: 0x000D56F8
// Address: 0x000D56F8
char *NextFileName(void)
{
    LOG_INCOMPLETE_FUNCTION()

    struct dirent *pDirRecord;
    tSearchEntry *pNextEntry;

    if (bArchiveSearchActive != FALSE)
    {
        return NextArchiveName();
    }

    while (pvSearchChain != NULL)
    {
        strcpy(strSearchName, pvSearchChain->strDirectory);

        for (;;)
        {
            pDirRecord = readdir(pvSearchChain->pvDirEntry);
            pvSearchChain->pvDirRecord = pDirRecord;

            if (pDirRecord == NULL)
            {
                break;
            }

            iFoundFileTime = pDirRecord->d_time;
            iFoundFileDate = pDirRecord->d_date;
            iFoundFileAttributes = pDirRecord->d_attr;
            iFoundFileSize = pDirRecord->d_size;

            strcpy(strSearchName, pvSearchChain->strDirectory);
            strcat(strSearchName, pDirRecord->d_name);

            if ((pDirRecord->d_attr & _A_SUBDIR) != 0)
            {
                if (pDirRecord->d_name[0] == '.')
                {
                    if (strcmp(pDirRecord->d_name, "..") == 0)
                    {
                        bSearchParentFlag = FALSE;
                    }
                }
                else
                {
                    if (bSearchSubdirectories != FALSE && PushSearchDirectory(strSearchName) == FALSE)
                    {
                        goto PopSearchEntry;
                    }

                    if (bSearchDirectories != FALSE)
                    {
                        bLastMatchIsDirectory = TRUE;
                        iSearchDirectoryCount++;

                        if (bSearchFullPath != FALSE)
                        {
                            return strSearchName + strlen(pvSearchDirectory);
                        }

                        return strSearchName;
                    }
                }
            }
            else if (MatchNameAndExtension(pDirRecord->d_name, pvSearchNamePattern) != FALSE)
            {
                bLastMatchIsDirectory = FALSE;
                iSearchFileCount++;

                if (bSearchFullPath != FALSE)
                {
                    strcpy(strSearchName, pvSearchDirectoryPattern);
                    strcat(strSearchName, pDirRecord->d_name);
                }

                return strSearchName;
            }

        }

PopSearchEntry:
        do
        {
            if (pvSearchChain == NULL)
            {
                break;
            }

            pNextEntry = pvSearchChain->pNext;

            if (pvSearchChain->pvDirEntry != NULL)
            {
                closedir(pvSearchChain->pvDirEntry);
            }

            FreeMemory(pvSearchChain);
            pvSearchChain = pNextEntry;
        }
        while (pvSearchChain != NULL && pvSearchChain->pvDirEntry == NULL);
    }

    return NULL;
}

// Address: 0x000D599C
// Address: 0x000D599C
int MatchNameAndExtension(char *strName, char *strPattern)
{
    LOG_INCOMPLETE_FUNCTION()

    _splitpath(strName, NULL, NULL, strPathName, strPathExtension);
    _splitpath(strPattern, NULL, NULL, strPathWildName, strPathWildExtension);

    if (MatchWildcardString(strPathName, strPathWildName) == FALSE)
    {
        return FALSE;
    }

    return MatchWildcardString(strPathExtension, strPathWildExtension) != FALSE;
}


// Address: 0x0004F92F
int FileCopy(const char *strSource, const char *strTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    char strShortPath[WATCOMDOS_PATH_SIZE];
    int iSourceHandle;
    int iTargetHandle;
    int iSourceSize = 0;
    int iReadSize;
    char *pvBuffer;

    iSourceHandle = watcom_open(strSource, O_BINARY);
    if (iSourceHandle != -1)
    {
        iSourceSize = (int)_filelength(iSourceHandle);
        pvBuffer = AllocateMemory(iSourceSize);

        watcom_unlink(strTarget);
        WatcomDosShortPath(strTarget, strShortPath, WATCOMDOS_PATH_SIZE);
        iTargetHandle = _open(strShortPath, O_RDWR | O_TRUNC | O_BINARY, _S_IREAD | _S_IWRITE);
        if (iTargetHandle != -1)
        {
            if (pvBuffer != NULL)
            {
                iReadSize = (int)_read(iSourceHandle, pvBuffer, iSourceSize);
                if (iSourceSize != iReadSize)
                {
                    Log("SAVEFILE.LOG", "Error reading in FileCopy from %s to %s.", strSource, strTarget);
                }
                if ((int)_write(iTargetHandle, pvBuffer, iReadSize) != iReadSize)
                {
                    Log("SAVEFILE.LOG", "Error writing in FileCopy from %s to %s.", strSource, strTarget);
                }
                FreeMemory(pvBuffer);
            }
            else
            {
                Log("SAVEFILE.LOG", "Error allocating in FileCopy from %s to %s.", strSource, strTarget);
            }
            _close(iTargetHandle);
        }
        _close(iSourceHandle);
    }

    return iSourceSize;
}

// Address: 0x000D7078
// Address: 0x000D7078
int ComputeFileChecksum(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file = fopenRedguard(strFileName, "rb");
    int iPosition;
    int iSize;
    int iCount;
    int iChecksum = 0;

    if (file == NULL)
    {
        return -1;
    }

    iPosition = (int)ftell(file);
    fseek(file, 0, SEEK_END);
    iSize = (int)ftell(file);
    fseek(file, iPosition, SEEK_SET);

    for (iCount = iSize; --iCount != -1; )
    {
        iChecksum += fgetc(file);
    }

    CloseFile(file);

    return iChecksum;
}
