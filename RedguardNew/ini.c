
#include "redguard.h"
#include "ini.h"
#include "parse.h"
#include "mprintf.h"
#include "memory.h"

#include <fcntl.h>

#include <io.h>

#include <sys/stat.h>

// Address: 0x00179D0E
#define INI_KEY_LENGTH 259

// Address: 0x001B9798
#define INI_VALUE_LENGTH 1024

// Address: 0x00179D0E
static char strIniFileKey[INI_KEY_LENGTH];

// Address: 0x00179E18
static char strIniFileKey2[INI_KEY_LENGTH];

// Address: 0x001B9798
static char strIniValue[INI_VALUE_LENGTH];

// Address: 0x001A32AA
int iniReadCount;

// Address: 0x001A329E
char *strs_OneZeroEmpty[3] = { "1", "0", "" };

// Address: 0x001A329E
char **strs_TrueYesOn = strs_OneZeroEmpty;

// Address: 0x001A32A2
char **strs_FalseNoOff = strs_OneZeroEmpty + 1;


// Address: 0x001B9C18
static char *pFileData;

// Address: 0x001B9C1C
static int iFileLength;

// Address: 0x001B9C20
static int idxFileData;

// Address: 0x0002C041
char *CanonicalizeTrueFalseString(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    if (stricmp(strValue, "true") == 0)
    {
        return *strs_TrueYesOn;
    }

    if (stricmp(strValue, "yes") == 0)
    {
        return *strs_TrueYesOn;
    }

    if (stricmp(strValue, "on") == 0)
    {
        return *strs_TrueYesOn;
    }

    if (stricmp(strValue, "false") == 0)
    {
        return *strs_FalseNoOff;
    }

    if (stricmp(strValue, "no") == 0)
    {
        return *strs_FalseNoOff;
    }

    if (stricmp(strValue, "off") == 0)
    {
        return *strs_FalseNoOff;
    }

    return strValue;
}

// Address: 0x0002C10C
int ParseTrueFalseValue(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    if (strValue == NULL || *strValue == 0)
    {
        return 0;
    }

    if (stricmp(strValue, "true") == 0)
    {
        return 1;
    }

    if (stricmp(strValue, "yes") == 0)
    {
        return 1;
    }

    if (stricmp(strValue, "on") == 0)
    {
        return 1;
    }

    if (stricmp(strValue, "false") == 0)
    {
        return 0;
    }

    if (stricmp(strValue, "no") == 0)
    {
        return 0;
    }

    if (stricmp(strValue, "off") == 0)
    {
        return 0;
    }

    return atoi(strValue);
}

// Address: 0x0002C1F0
int GuardAndParseTrueFalseValue(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    while ((unsigned char)*strValue < 33)
    {
        strValue++;

        if (*strValue == 0)
        {
            return 0;
        }
    }

    return ParseTrueFalseValue(strValue);
}

// Address: 0x0002BD78
char *ReadIniFileString(char *strIniFile, char *strSection, char *strKey)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition;
    char *strFoundKey;

    ParseOpenFile(strIniFile);
    iniReadCount++;

    pbPosition = ParseFindSection(strSection);
    if (pbPosition == NULL)
    {
        return NULL;
    }

    for (;;)
    {
        while (!ParseIsSectionHeader(pbPosition))
        {
            strFoundKey = ParseReadKey(pbPosition);

            if (stricmp(strKey, strFoundKey) == 0)
            {
                pbPosition = ParseReadValue(pbPosition);
                strFoundKey = ParseReadKey(pbPosition);

                if (*strFoundKey == '=')
                {
                    pbPosition = ParseReadValue(pbPosition);
                    bParseInValue = TRUE;
                    strFoundKey = ParseReadKey(pbPosition);
                    bParseInValue = FALSE;
                }

                if (*strFoundKey == 0)
                {
                    return NULL;
                }

                strcpy(strIniValue, strFoundKey);

                return CanonicalizeTrueFalseString(strIniValue);
            }

            pbPosition = ParseNextLine(pbPosition);
        }

        pbPosition = ParseFindNextSection(pbPosition, strSection);
        if (pbPosition == NULL)
        {
            break;
        }
    }

    return NULL;
}

// Address: 0x0002BE97
int ReadIniFileInt(char *strIniFile, char *strSection, char *strKey)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition;
    char *strFoundKey;

    ParseOpenFile(strIniFile);
    iniReadCount++;

    pbPosition = ParseFindSection(strSection);
    if (pbPosition == NULL)
    {
        return 0;
    }

    for (;;)
    {
        while (!ParseIsSectionHeader(pbPosition))
        {
            strFoundKey = ParseReadKey(pbPosition);

            if (stricmp(strKey, strFoundKey) == 0)
            {
                pbPosition = ParseReadValue(pbPosition);
                strFoundKey = ParseReadKey(pbPosition);

                if (*strFoundKey == '=')
                {
                    pbPosition = ParseReadValue(pbPosition);
                    strFoundKey = ParseReadKey(pbPosition);
                }

                if (*strFoundKey == 0)
                {
                    return 0;
                }

                strcpy(strIniValue, strFoundKey);

                return ParseTrueFalseValue(strIniValue);
            }

            pbPosition = ParseNextLine(pbPosition);
        }

        pbPosition = ParseFindNextSection(pbPosition, strSection);
        if (pbPosition == NULL)
        {
            break;
        }
    }

    return 0;
}

// Address: 0x0002BCC8
char *ReadIniFileIndexedString(char *strIniFile, char *strSection, char *strKey, int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strIndexedKey;

    strIndexedKey = FormattedString("%s[%d]", strKey, iIndex);
    strcpy(strIniFileKey, strIndexedKey);

    return ReadIniFileString(strIniFile, strSection, strIniFileKey);
}

// Address: 0x0002BD20
int ReadIniFileIndexedInt(char *strIniFile, char *strSection, char *strKey, int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strIndexedKey;

    strIndexedKey = FormattedString("%s[%d]", strKey, iIndex);
    strcpy(strIniFileKey2, strIndexedKey);

    return ReadIniFileInt(strIniFile, strSection, strIniFileKey2);
}

// Address: 0x0002C236
int CountIniFileIndexedKeys(char *strIniFile, char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition;
    char *strKey;
    int iKeyCount = 0;
    int iKeyIndex = 0;

    ParseOpenFile(strIniFile);
    iniReadCount++;

    pbPosition = ParseFindSection(strSection);
    if (pbPosition == NULL)
    {
        return 0;
    }

    while (!ParseIsSectionHeader(pbPosition) && *pbPosition != 0)
    {
        strKey = ParseReadKey(pbPosition);
        iKeyIndex = -1;
        while (*strKey != 0 && *strKey != '\n')
        {
            if (*strKey++ == '[')
            {
                iKeyIndex = atoi(strKey);
                break;
            }
        }

        if (iKeyIndex > iKeyCount)
        {
            iKeyCount = iKeyIndex;
        }

        pbPosition = ParseNextLine(pbPosition);
    }

    return iKeyIndex;
}


// Address: 0x0002C300
int ReadIniFileIndexedValueList(char *strIniFile, char *strSection, char *strKey, int iIndex, int *piValues)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strValue;
    int iCount = 0;

    strValue = ReadIniFileIndexedString(strIniFile, strSection, strKey, iIndex);
    iniReadCount++;

    if (strValue == NULL)
    {
        return 0;
    }

    while (*strValue != 0 && *strValue != '\n')
    {
        *piValues++ = GuardAndParseTrueFalseValue(strValue);
        iCount++;
        strValue = ParseNextListItem(strValue);
    }

    return iCount;
}

// Address: 0x0002C38E
int ReadIniFileValueList(char *strIniFile, char *strSection, char *strKey, int *piValues)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strValue;
    int iCount = 0;

    strValue = ReadIniFileString(strIniFile, strSection, strKey);
    iniReadCount++;

    if (strValue == NULL)
    {
        return 0;
    }

    while (*strValue != 0 && *strValue != '\n')
    {
        *piValues++ = GuardAndParseTrueFalseValue(strValue);
        iCount++;
        strValue = ParseNextListItem(strValue);
    }

    return iCount;
}

// Address: 0x0002C417
int WriteIniFileValue(char *strIniFile, char *strSection, char *strKey, char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSectionName;
    char *pvNewFile;
    int iNewFileLength;
    int iHandle;

    iNewFileLength = 0;
    iniReadCount++;
    iFileLength = 0;
    idxFileData = 0;

    iHandle = _open(strIniFile, O_RDWR | O_BINARY, _S_IREAD | _S_IWRITE);

    if (iHandle == -1)
    {
        return 0;
    }

    iFileLength = _filelength(iHandle);
    pFileData = AllocateMemory(iFileLength);

    if (_read(iHandle, pFileData, iFileLength) != iFileLength)
    {
        _close(iHandle);
        FreeMemory(pFileData);
        return 0;
    }

    _close(iHandle);

    pvNewFile = AllocateMemory(strlen(strKey) + strlen(strValue) + iFileLength + 20);
    strSectionName = AllocateMemory(strlen(strSection) + 3);
    sprintf(strSectionName, "[%s]", strSection);

    while (idxFileData < iFileLength)
    {
        if (strnicmp(&pFileData[idxFileData], strSectionName, strlen(strSectionName)) == 0)
        {
            break;
        }

        SkipToLineBreak();
    }

    while (idxFileData < iFileLength)
    {
        if (strnicmp(&pFileData[idxFileData], strKey, strlen(strKey)) == 0)
        {
            idxFileData += (int)strlen(strKey);
            SkipToEqualSign();
            memcpy(pvNewFile, pFileData, idxFileData);
            iNewFileLength = idxFileData;
            memcpy(&pvNewFile[iNewFileLength], strValue, strlen(strValue));
            iNewFileLength += (int)strlen(strValue);
            pvNewFile[iNewFileLength++] = '\r';
            pvNewFile[iNewFileLength++] = '\n';
            SkipToLineBreak();

            if (idxFileData < iFileLength)
            {
                memcpy(&pvNewFile[iNewFileLength], &pFileData[idxFileData], iFileLength - idxFileData);
                iNewFileLength += iFileLength - idxFileData;
            }

            break;
        }

        SkipToLineBreak();
    }

    if (iNewFileLength == 0)
    {
        if (iFileLength != 0)
        {
            memcpy(pvNewFile, pFileData, iFileLength);
            iNewFileLength = idxFileData;
        }

        memcpy(&pvNewFile[iNewFileLength], strKey, strlen(strKey));
        iNewFileLength += (int)strlen(strKey);
        pvNewFile[iNewFileLength++] = ' ';
        pvNewFile[iNewFileLength++] = '=';
        pvNewFile[iNewFileLength++] = ' ';
        memcpy(&pvNewFile[iNewFileLength], strValue, strlen(strValue));
        iNewFileLength += (int)strlen(strValue);
        pvNewFile[iNewFileLength++] = '\r';
        pvNewFile[iNewFileLength++] = '\n';
    }

    if (iFileLength != 0)
    {
        unlink(strIniFile);
    }

    iHandle = _open(strIniFile, O_RDWR | O_CREAT | O_BINARY, _S_IREAD | _S_IWRITE);

    if (iHandle != -1)
    {
        _write(iHandle, pvNewFile, iNewFileLength);
        _close(iHandle);
    }

    FreeMemory(pFileData);
    FreeMemory(pvNewFile);
    FreeMemory(strSectionName);

    return 1;
}

// Address: 0x0002C776
void SkipToLineBreak()
{
    LOG_INCOMPLETE_FUNCTION()

    while (idxFileData < iFileLength && pFileData[idxFileData] != '\r' && pFileData[idxFileData] != '\n')
    {
        idxFileData++;
    }

    do
    {
        if (pFileData[idxFileData] != '\r' && pFileData[idxFileData] != '\n')
        {
            return;
        }

        idxFileData++;
    }
    while (idxFileData <= iFileLength);
}

// Address: 0x0002C7F5
void SkipToEqualSign()
{
    LOG_INCOMPLETE_FUNCTION()

    do
    {
        if (pFileData[idxFileData] != ' ' && pFileData[idxFileData] != '\t')
        {
            if (pFileData[idxFileData] != '=')
            {
                return;
            }
        }

        idxFileData++;
    }
    while (idxFileData <= iFileLength);
}
