
#include "redguard.h"
#include "parse.h"
#include "system.h"
#include "fileio.h"
#include "memory.h"

// Address: 0x0017C6C8
#define PARSE_NAME_LENGTH 128

// Address: 0x0017C74D
#define PARSE_SECTION_LENGTH 128

// Address: 0x0017C7D7
#define PARSE_NEXT_SECTION_LENGTH 128

// Address: 0x001DFD10
#define PARSE_KEY_LENGTH 257

#define PARSE_TOKEN_CLEAR_LENGTH 0x100

// Address: 0x001A3910
#define PARSE_NORMALIZED_LENGTH 1024

// Address: 0x0017C6C8
static char strParsedFileNameBuffer[PARSE_NAME_LENGTH];

// Address: 0x0017C74D
static char strSectionName[PARSE_SECTION_LENGTH];

// Address: 0x0017C7D7
static char strNextSectionName[PARSE_NEXT_SECTION_LENGTH];

// Address: 0x001DFD10
static char strParsedKey[PARSE_KEY_LENGTH];

// Address: 0x001A3908
char *strParsedFileName = strParsedFileNameBuffer;

// Address: 0x001A390C
char *pbParsedData;

// Address: 0x001A3910
char *pbNormalizedString;

// Address: 0x001A3904
int iParseLineNumber;

// Address: 0x001A3900
int bParseInValue;

// Address: 0x001A38FC
int perhaps_ParseStrictMode;

// Address: 0x000442E6
void ParseCloseFile(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pbParsedData != 0)
    {
        FreeMemory(pbParsedData);
    }

    pbParsedData = 0;
    memset(strParsedFileName, 0, PARSE_NAME_LENGTH);
    iParseLineNumber = -1;
}

// Address: 0x00043FFC
char *ParseOpenFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iFileSize;
    char *pbCanonical;
    char *pbCanonicalStart;
    char *pbRaw;
    char *pbRawRead;
    char *pbEnd;
    int bSeparatorSeen;
    int iCharacter;

    if (stricmp(strFileName, strParsedFileName) == 0)
    {
        iParseLineNumber = 0;
        return pbParsedData;
    }

    ParseCloseFile();

    file = fopenRedguard(strFileName, "rb");
    if (file == 0)
    {
        return 0;
    }

    strcpy(strParsedFileName, strFileName);

    iFileSize = FileSize(file);

    pbCanonical = (char *)AllocateMemory(2 * (size_t)iFileSize + 1);
    pbCanonicalStart = pbCanonical;
    pbRaw = (char *)AllocateMemory(2 * (size_t)iFileSize + 1);
    pbRawRead = pbRaw;

    memset(pbCanonical, 0, 2 * (size_t)iFileSize + 1);
    memset(pbRaw, 0, 2 * (size_t)iFileSize + 1);

    ReadBlock(pbRaw, (size_t)iFileSize, file);
    CloseFile(file);

    while (*pbRawRead != 0)
    {
        while (*pbRawRead != 0 && (unsigned char)*pbRawRead < 0x21)
        {
            pbRawRead++;
        }

        if (*pbRawRead == ';')
        {
            while (*pbRawRead != 0)
            {
                if (*pbRawRead == '\n')
                {
                    pbRawRead++;
                    break;
                }

                pbRawRead++;
            }

            continue;
        }

        bSeparatorSeen = FALSE;

        while (*pbRawRead != 0 && *pbRawRead != '\n' && *pbRawRead != ';')
        {
            iCharacter = tolower((unsigned char)*pbRawRead);
            pbRawRead++;

            if (iCharacter == '\t')
            {
                iCharacter = ' ';
            }

            if (iCharacter == ' ' && !bSeparatorSeen)
            {
                bSeparatorSeen = TRUE;
                *pbCanonical++ = ' ';
            }
            else if (iCharacter == '=' && !bSeparatorSeen)
            {
                *pbCanonical++ = ' ';
                *pbCanonical++ = '=';
            }
            else if (iCharacter > '!')
            {
                if (pbCanonical > pbCanonicalStart && *(pbCanonical - 1) == '=' && !bSeparatorSeen)
                {
                    *pbCanonical++ = ' ';
                }

                if (iCharacter == ')' && *(pbCanonical - 1) == ' ')
                {
                    pbCanonical--;
                }
                else if (iCharacter == '(' && *(pbCanonical - 1) == ' ')
                {
                    pbCanonical--;
                }
                else if (iCharacter == ',' && *(pbCanonical - 1) == ' ')
                {
                    pbCanonical--;
                }

                *pbCanonical++ = (char)iCharacter;

                bSeparatorSeen = (iCharacter == ',' || iCharacter == '(') && !perhaps_ParseStrictMode;
            }
        }

        if (*(pbCanonical - 1) == ' ')
        {
            pbCanonical--;
        }

        *pbCanonical++ = '\n';
    }

    for (pbEnd = pbCanonical - 1; pbEnd >= pbCanonicalStart && *pbEnd == '\n'; pbEnd--)
    {
    }

    pbEnd++;
    *pbEnd = '\n';
    *(pbEnd + 1) = 0;

    FreeMemory(pbRaw);

    pbParsedData = pbCanonicalStart;
    iParseLineNumber = 0;

    return pbCanonicalStart;
}

// Address: 0x00044333
char *ParseFindSection(char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition = pbParsedData;
    char *pbName;

    if (pbPosition == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "parse.c");
        SysExit(128);
        return 0;
    }

    iParseLineNumber = 1;

    for (;;)
    {
        if (*pbPosition == 0)
        {
            return 0;
        }

        if (*pbPosition == '\n')
        {
            iParseLineNumber++;
        }

        if (*pbPosition == '[')
        {
            pbPosition++;
            pbName = strSectionName;

            while (*pbPosition != ']' && (unsigned char)*pbPosition > 0x20)
            {
                *pbName++ = *pbPosition++;
            }

            *pbName = 0;

            if (stricmp(strSection, strSectionName) == 0)
            {
                break;
            }
        }

        pbPosition++;
    }

    while (*pbPosition != 0 && *pbPosition++ != '\n')
    {
    }

    iParseLineNumber++;

    return pbPosition;
}

// Address: 0x0004444D
char *ParseFindNextSection(char *strPosition, char *strSection)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition = strPosition;
    char *pbName;

    if (pbPosition == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "parse.c");
        SysExit(128);
        return 0;
    }

    for (;;)
    {
        if (*pbPosition == 0)
        {
            return 0;
        }

        if (*pbPosition == '\n')
        {
            iParseLineNumber++;
        }

        if (*pbPosition == '[')
        {
            pbPosition++;
            pbName = strNextSectionName;

            while (*pbPosition != ']' && (unsigned char)*pbPosition > 0x20)
            {
                *pbName++ = *pbPosition++;
            }

            *pbName = 0;

            if (stricmp(strSection, strNextSectionName) == 0)
            {
                break;
            }
        }

        pbPosition++;
    }

    while (*pbPosition != 0 && *pbPosition++ != '\n')
    {
    }

    iParseLineNumber++;

    return pbPosition;
}

// Address: 0x00044556
char *ParseReadKey(char *strPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition = (unsigned char *)strPosition;
    char *pbKey;

    if (pbPosition == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "parse.c");
        SysExit(128);
        return 0;
    }

    memset(strParsedKey, 0, PARSE_KEY_LENGTH);
    pbKey = strParsedKey;

    if ((*pbPosition == '+' && pbPosition[1] == '+') || (*pbPosition == '-' && pbPosition[1] == '-'))
    {
        strParsedKey[0] = (char)tolower(*pbPosition);
        strParsedKey[1] = (char)tolower(pbPosition[1]);
        return strParsedKey;
    }

    while (*pbPosition != 0)
    {
        if (perhaps_ParseStrictMode != FALSE && bParseInValue != FALSE)
        {
            if (*pbPosition < 0x20 || (*pbPosition == '+' && pbPosition[1] == '+') || (*pbPosition == '-' && pbPosition[1] == '-'))
            {
                return strParsedKey;
            }
        }
        else if (*pbPosition < 0x21 || (*pbPosition == '+' && pbPosition[1] == '+') || (*pbPosition == '-' && pbPosition[1] == '-'))
        {
            return strParsedKey;
        }

        *pbKey++ = (char)tolower(*pbPosition);
        pbPosition++;
    }

    return strParsedKey;
}

// Address: 0x000446CE
char *ParseReadValue(char *strPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition = strPosition;

    if (pbPosition == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "parse.c");
        SysExit(128);
        return 0;
    }

    if ((*pbPosition == '+' && pbPosition[1] == '+') || (*pbPosition == '-' && pbPosition[1] == '-'))
    {
        pbPosition += 2;
    }

    while (*pbPosition != 0 && *pbPosition != '\n' && (*pbPosition != '+' || pbPosition[1] != '+') && (*pbPosition != '-' || pbPosition[1] != '-'))
    {
        if (*pbPosition == ' ')
        {
            return pbPosition + 1;
        }

        pbPosition++;
    }

    return pbPosition;
}

// Address: 0x00044930
char *ParseNextLine(char *strPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition = strPosition;

    if (pbPosition == 0)
    {
        return 0;
    }

    while (*pbPosition != 0)
    {
        if (*pbPosition++ == '\n')
        {
            iParseLineNumber++;
            return pbPosition;
        }
    }

    return pbPosition;
}

// Address: 0x00044A0F
char *ParseReadToken(char *strSource)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbToken = strParsedKey;
    char *pbHead = strParsedKey;

    if (strSource == NULL)
    {
        return NULL;
    }

    memset(strParsedKey, 0, PARSE_TOKEN_CLEAR_LENGTH);

    while (*strSource != 0 && (unsigned char)*strSource > ' ' && *strSource != ',' && *strSource != ')')
    {
        *pbToken++ = *strSource++;
    }

    return pbHead;
}

// Address: 0x00044D5C
int ParseIsSectionHeader(char *strPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition = strPosition;

    if (*pbPosition == 0)
    {
        return 1;
    }

    while (*pbPosition == '\n' || *pbPosition == ' ')
    {
        pbPosition++;
    }

    return *pbPosition == '[' && !isdigit((unsigned char)pbPosition[1]);
}

// Address: 0x00044A93
char *ParseNextListItem(char *strPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pbPosition = strPosition;

    if (pbPosition == 0)
    {
        return 0;
    }

    while (*pbPosition != 0)
    {
        if (*pbPosition++ == ',')
        {
            break;
        }

        if ((unsigned char)*pbPosition < 0x20)
        {
            break;
        }
    }

    if (*pbPosition == ' ')
    {
        pbPosition++;
    }

    return pbPosition;
}

// Address: 0x00044BA6
char *ParseNormalizeString(char *strSource)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbPosition = (unsigned char *)strSource;
    char *pbCanonical;
    char bSeparatorSeen = FALSE;
    int iCharacter;

    if (pbNormalizedString == 0)
    {
        pbNormalizedString = (char *)AllocateMemory(PARSE_NORMALIZED_LENGTH);
    }

    memset(pbNormalizedString, 0, PARSE_NORMALIZED_LENGTH);
    pbCanonical = pbNormalizedString;

    while (*pbPosition >= 0x20 && (*pbPosition == '\t' || *pbPosition == ' '))
    {
        pbPosition++;
    }

    while (*pbPosition != 0 && *pbPosition != '\n' && *pbPosition != ';')
    {
        iCharacter = tolower(*pbPosition);
        pbPosition++;

        if (iCharacter == '\t')
        {
            iCharacter = ' ';
        }

        if (iCharacter == ' ' && !bSeparatorSeen)
        {
            bSeparatorSeen = TRUE;
            *pbCanonical++ = ' ';
        }
        else if (iCharacter > '!')
        {
            if (iCharacter == ')' && *(pbCanonical - 1) == ' ')
            {
                pbCanonical--;
            }
            else if (iCharacter == '(' && *(pbCanonical - 1) == ' ')
            {
                pbCanonical--;
            }
            else if (iCharacter == ',' && *(pbCanonical - 1) == ' ')
            {
                pbCanonical--;
            }

            if (iCharacter == '=')
            {
                if (*(pbCanonical - 1) != ' ')
                {
                    *pbCanonical++ = ' ';
                }

                *pbCanonical++ = '=';
                *pbCanonical++ = ' ';
                bSeparatorSeen = TRUE;
            }
            else
            {
                *pbCanonical++ = (char)iCharacter;
                bSeparatorSeen = iCharacter == ',' || iCharacter == '(';
            }
        }
    }

    if (*(pbCanonical - 1) == ' ')
    {
        pbCanonical--;
    }

    *pbCanonical = 0;

    return pbNormalizedString;
}

// Address: 0x002015B8
static char pbWrapBuffer[PARSE_WRAP_BUFFER_SIZE];

// Address: 0x00044FC3
int ParseWordLength(char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLength = 0;

    while (*strText != 0 && *strText != ' ')
    {
        iLength++;
        strText++;
    }

    return iLength;
}

// Address: 0x001A6FDE
char *pbWrappedText = pbWrapBuffer;

// Address: 0x00044DDB
char *ParseWrapText(char *strText, int iWidth, int iIndent, int iRightIndent)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strTarget = pbWrapBuffer;
    int iWrapWidth = abs(iWidth);
    int iRight = abs(iRightIndent);
    int iLeft = abs(iIndent);
    int iColumn;

    memset(pbWrapBuffer, 0, PARSE_WRAP_BUFFER_SIZE);

    if (iWrapWidth != 0 && iRight < iWrapWidth && iLeft < iWrapWidth && iRight + iLeft < iWrapWidth)
    {
        if (iLeft != 0)
        {
            memset(pbWrapBuffer, ' ', iLeft);
            strTarget = &pbWrapBuffer[iLeft];
        }

        iColumn = iLeft;

        while (*strText != 0)
        {
            if (*strText == '\n')
            {
                *strTarget++ = *strText++;

                if (iLeft != 0)
                {
                    memset(strTarget, ' ', iLeft);
                    strTarget += iLeft;
                }

                iColumn = iLeft;
            }
            else if (*strText == ' ')
            {
                *strTarget++ = *strText++;

                if (++iColumn >= iWrapWidth - iRight)
                {
                    if (iRight != 0)
                    {
                        *strTarget++ = '\n';
                    }

                    if (iLeft != 0)
                    {
                        memset(strTarget, ' ', iLeft);
                        strTarget += iLeft;
                    }

                    iColumn = iLeft;
                }

                if (ParseWordLength(strText) + iColumn >= iWrapWidth - iRight)
                {
                    *strTarget++ = '\n';

                    if (iLeft != 0)
                    {
                        memset(strTarget, ' ', iLeft);
                        strTarget += iLeft;
                    }

                    iColumn = iLeft;
                }
            }
            else
            {
                *strTarget++ = *strText++;

                if (++iColumn >= iWrapWidth - iRight)
                {
                    *strTarget++ = '\n';

                    if (iLeft != 0)
                    {
                        memset(strTarget, ' ', iLeft);
                        strTarget += iLeft;
                    }

                    iColumn = iLeft;
                }
            }
        }
    }

    return pbWrapBuffer;
}

