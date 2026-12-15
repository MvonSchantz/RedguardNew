
#include "redguard.h"
#include "flags.h"
#include "memory.h"
#include "parse.h"
#include "rtx.h"
#include "system.h"

// Address: 0x001DED70
FlagEquate rgFlagEquate1DED70[FLAG_EQUATE_COUNT];

// Address: 0x001A38E4
FlagSystemState1A38E4 recFlagSystemState1A38E4;

// Address: 0x001A38E0
int bFlagEquateTableOpen1A38E0;

// Address: 0x001A38F0
int dwFlagEquateCount1A38F0;

// Address: 0x0017C59E
static char strEquateScratchName17C59E[259];

// Address: 0x000439A9
int CloseFlagEquateTable(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;
    int i;

    if (bFlagEquateTableOpen1A38E0 == TRUE)
    {
        for (i = 0; i < FLAG_EQUATE_COUNT; i++)
        {
            if (rgFlagEquate1DED70[i].strName != NULL)
            {
                FreeMemory(rgFlagEquate1DED70[i].strName);
            }

            iResult = i;
        }
    }

    for (i = 0; i < FLAG_EQUATE_COUNT; i++)
    {
        rgFlagEquate1DED70[i].strName = NULL;
        iResult = i;
    }

    bFlagEquateTableOpen1A38E0 = FALSE;

    return iResult;
}

// Address: 0x000437AF
void ReadFlagEquates(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strLine;
    char *strKey;
    int i;

    CloseFlagEquateTable();

    if (ParseOpenFile(strFileName) == NULL)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "flags.c");
        SysExit(69);
    }

    strLine = ParseFindSection("equates");
    if (strLine != NULL)
    {
        dwFlagEquateCount1A38F0 = 0;

        while (strLine[0] != 0 && (strLine[0] != '[' || isdigit((unsigned char)strLine[1]) != 0))
        {
            strKey = ParseReadKey(strLine);
            if (strKey == NULL || strKey[0] == 0)
            {
                break;
            }

            if (strcmp(strKey, "auto") == 0)
            {
                strLine = ReadAutoFlagEquates(ParseNextLine(strLine));
            }
            else
            {
                rgFlagEquate1DED70[dwFlagEquateCount1A38F0].strName = (char *)AllocateMemory(strlen(strKey) + 1);
                strcpy(rgFlagEquate1DED70[dwFlagEquateCount1A38F0].strName, strKey);

                for (i = 0; i < dwFlagEquateCount1A38F0; i++)
                {
                    if (strcmp(rgFlagEquate1DED70[i].strName, strKey) == 0)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "flags.c");
                        SysExit(75);
                    }
                }

                strLine = ParseReadValue(strLine);
                strKey = ParseReadKey(strLine);
                if (strKey != NULL && (unsigned char)strKey[0] >= '!')
                {
                    rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue = EvaluateEquateValue(strLine);
                }
                else
                {
                    rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue = 0;
                }

                strLine = ParseNextLine(strLine);
                dwFlagEquateCount1A38F0++;
            }
        }
    }

    ParseCloseFile();
    bFlagEquateTableOpen1A38E0 = TRUE;
}

// Address: 0x00043A3B
char *ReadAutoFlagEquates(char *strLine)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strKey;
    char *strValue;
    int iValue = 0;
    int i;

    for (;;)
    {
        strKey = ParseReadKey(strLine);
        if (strcmp(strKey, "endauto") == 0)
        {
            break;
        }

        if (strKey == NULL || strKey[0] == 0
            || (strKey[0] == '[' && isdigit((unsigned char)strKey[1]) == 0))
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "flags.c");
            SysExit(74);

            return strLine;
        }

        rgFlagEquate1DED70[dwFlagEquateCount1A38F0].strName = (char *)AllocateMemory(strlen(strKey) + 1);
        strcpy(rgFlagEquate1DED70[dwFlagEquateCount1A38F0].strName, strKey);

        for (i = 0; i < dwFlagEquateCount1A38F0; i++)
        {
            if (strcmp(rgFlagEquate1DED70[i].strName, strKey) == 0)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "flags.c");
                SysExit(75);
            }
        }

        strValue = ParseReadValue(strLine);
        strKey = ParseReadKey(strValue);
        if (strKey != NULL && strKey[0] == '=')
        {
            strValue = ParseReadValue(strValue);
            strKey = ParseReadKey(strValue);
            rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue = EvaluateEquateValue(strKey);
            iValue = rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue;
        }
        else if (strKey != NULL && (unsigned char)strKey[0] >= '!')
        {
            rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue = EvaluateEquateValue(strKey);
            iValue = rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue;
        }
        else
        {
            rgFlagEquate1DED70[dwFlagEquateCount1A38F0].iValue = iValue;
        }

        strLine = ParseNextLine(strValue);
        iValue++;
        dwFlagEquateCount1A38F0++;
    }

    return ParseNextLine(strLine);
}

// Address: 0x00043C46
int EvaluateEquateValue(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strName = strEquateScratchName17C59E;
    char *strScratch = strEquateScratchName17C59E;
    int i;

    if (strValue[0] == '0' && tolower((unsigned char)strValue[1]) == 'x')
    {
        return EvaluateHexValue(strValue);
    }

    if (strValue[0] == '-' || (strValue[0] >= '0' && strValue[0] <= '9'))
    {
        return atoi(strValue);
    }

    if (strValue[0] == '%')
    {
        return EvaluateBinaryValue(strValue);
    }

    if (strValue[0] == '"')
    {
        return EvaluateQuotedString(strValue);
    }

    while (strValue[0] > ' '
        && strValue[0] != ','
        && strValue[0] != ')'
        && strValue[0] != '*'
        && strValue[0] != '/'
        && strValue[0] != '+'
        && strValue[0] != '-'
        && strValue[0] != '&'
        && strValue[0] != '|'
        && strValue[0] != '^'
        && strValue[0] != '>'
        && strValue[0] != '<'
        && strValue[0] != '=')
    {
        *strScratch++ = (char)tolower((unsigned char)*strValue++);
    }

    *strScratch = 0;

    for (i = 0; i < FLAG_EQUATE_COUNT && rgFlagEquate1DED70[i].strName != NULL; i++)
    {
        if (strlen(strName) == strlen(rgFlagEquate1DED70[i].strName)
            && strcmp(strName, rgFlagEquate1DED70[i].strName) == 0)
        {
            return rgFlagEquate1DED70[i].iValue;
        }
    }

    if (bRtxTextMode1A5B44 == TRUE)
    {
        RtxPrintMessage("Unknown equate, substituting 1");

        return 1;
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "flags.c");
    SysExit(73);

    return 0;
}

// Address: 0x00043230
int OpenFlagSystem(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strValue;
    char *strKey;
    int iFlagCount;
    int iType;
    int iValue;
    int i;

    iFlagCount = 0;
    CloseFlagSystem();
    ReadFlagEquates(strFileName);
    if (ParseOpenFile(strFileName) == NULL)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "flags.c");
        SysExit(69);
    }

    strValue = ParseFindSection("flags");
    if (strValue == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "flags.c");
        SysExit(70);
    }

    while (*strValue != '[' && *strValue != 0)
    {
        strValue = ParseNextLine(strValue);
        ++iFlagCount;
    }

    recFlagSystemState1A38E4.rgpiNames = (int *)AllocateMemory(sizeof(int) * iFlagCount);
    memset(recFlagSystemState1A38E4.rgpiNames, 0, sizeof(int) * iFlagCount);
    recFlagSystemState1A38E4.rgbTypes = (unsigned char *)AllocateMemory(iFlagCount);
    memset(recFlagSystemState1A38E4.rgbTypes, 0, iFlagCount);
    recFlagSystemState1A38E4.iCount = iFlagCount;

    strValue = ParseFindSection("flags");
    for (i = 0; i < iFlagCount; ++i)
    {
        strKey = ParseReadKey(strValue);
        if (strcmp(strKey, "flipflop") == 0)
        {
            iType = FLAG_TYPE_FLIPFLOP;
        }
        else if (strcmp(strKey, "bool") == 0)
        {
            iType = FLAG_TYPE_BOOL;
        }
        else if (strcmp(strKey, "counter") == 0)
        {
            iType = FLAG_TYPE_COUNTER;
        }
        else if (strcmp(strKey, "number") == 0)
        {
            iType = FLAG_TYPE_NUMBER;
        }
        else
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "flags.c");
            SysExit(72);
        }

        strValue = ParseReadValue(strValue);
        strValue = ParseReadValue(strValue);
        iValue = EvaluateEquateValue(strValue);
        SetFlagEntry(i, iType, iValue);
        strValue = ParseNextLine(strValue);
    }

    ParseCloseFile();
    return CloseFlagEquateTable();
}

// Address: 0x00043441
void CloseFlagSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recFlagSystemState1A38E4.rgpiNames != 0)
    {
        FreeMemory(recFlagSystemState1A38E4.rgpiNames);
    }

    recFlagSystemState1A38E4.rgpiNames = 0;

    if (recFlagSystemState1A38E4.rgbTypes != 0)
    {
        FreeMemory(recFlagSystemState1A38E4.rgbTypes);
    }

    recFlagSystemState1A38E4.rgbTypes = 0;
    recFlagSystemState1A38E4.iCount = 0;
}

// Address: 0x0004349C
void SetFlagEntry(int iIndex, int iType, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iIndex <= recFlagSystemState1A38E4.iCount)
    {
        recFlagSystemState1A38E4.rgpiNames[iIndex] = iValue;
        recFlagSystemState1A38E4.rgbTypes[iIndex] = (unsigned char)(iType & 7);
    }
}

// Address: 0x000434E5
int SetFlag(int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int bResult;

    if (iIndex > recFlagSystemState1A38E4.iCount)
    {
        return FALSE;
    }

    switch (recFlagSystemState1A38E4.rgbTypes[iIndex] & FLAG_TYPE_MASK)
    {
    case FLAG_TYPE_BOOL:
        if ((recFlagSystemState1A38E4.rgbTypes[iIndex] & FLAG_SET_MARKER) != 0)
        {
            bResult = FALSE;
        }
        else
        {
            if (recFlagSystemState1A38E4.rgpiNames[iIndex] != FALSE)
            {
                recFlagSystemState1A38E4.rgpiNames[iIndex] = FALSE;
            }
            else
            {
                recFlagSystemState1A38E4.rgpiNames[iIndex] = TRUE;
            }

            recFlagSystemState1A38E4.rgbTypes[iIndex] |= FLAG_SET_MARKER;
            bResult = TRUE;
        }
        break;

    case FLAG_TYPE_FLIPFLOP:
        if (recFlagSystemState1A38E4.rgpiNames[iIndex] != FALSE)
        {
            recFlagSystemState1A38E4.rgpiNames[iIndex] = FALSE;
        }
        else
        {
            recFlagSystemState1A38E4.rgpiNames[iIndex] = TRUE;
        }

        recFlagSystemState1A38E4.rgbTypes[iIndex] |= FLAG_SET_MARKER;
        bResult = TRUE;
        break;

    case FLAG_TYPE_COUNTER:
        if (recFlagSystemState1A38E4.rgpiNames[iIndex] == 0)
        {
            bResult = FALSE;
        }
        else
        {
            --recFlagSystemState1A38E4.rgpiNames[iIndex];
            recFlagSystemState1A38E4.rgbTypes[iIndex] |= FLAG_SET_MARKER;
            bResult = recFlagSystemState1A38E4.rgpiNames[iIndex] == 0;
        }
        break;

    case FLAG_TYPE_NUMBER:
        if ((recFlagSystemState1A38E4.rgbTypes[iIndex] & FLAG_SET_MARKER) != 0)
        {
            bResult = FALSE;
        }
        else
        {
            recFlagSystemState1A38E4.rgbTypes[iIndex] |= FLAG_SET_MARKER;
            bResult = TRUE;
        }
        break;

    default:
        bResult = FALSE;
        break;
    }

    return bResult;
}

// Address: 0x000436B5
int TestFlag(int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    return iIndex <= recFlagSystemState1A38E4.iCount &&
           (recFlagSystemState1A38E4.rgbTypes[iIndex] & FLAG_SET_MARKER) != 0;
}

// Address: 0x0004377F
void ResetFlag(int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iIndex <= recFlagSystemState1A38E4.iCount)
    {
        recFlagSystemState1A38E4.rgbTypes[iIndex] &= (unsigned char)~FLAG_SET_MARKER;
    }
}
