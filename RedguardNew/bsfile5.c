
#include "redguard.h"
#include "bsfile5.h"
#include "fileio.h"
#include "memory.h"

#include "WatcomEmulation.h"

#include <windows.h>
#include <direct.h>

// Address: 0x001A768C
int bCommandLineParsed;

// Address: 0x001A7690
static char strProgramNameBuffer[COMMAND_LINE_NAME_SIZE];
char *strProgramName = strProgramNameBuffer;

// Address: 0x001A76A0
static char strProgramPathBuffer[COMMAND_LINE_NAME_SIZE];
char *strProgramPath = strProgramPathBuffer;

// Address: 0x001A76A4
static char strProgramWorkingDirectoryBuffer[COMMAND_LINE_NAME_SIZE];
char *strProgramWorkingDirectory = strProgramWorkingDirectoryBuffer;

// Address: 0x001A7694
static char strCommandLineScratch1Buffer[COMMAND_LINE_NAME_SIZE];
char *strCommandLineScratch1 = strCommandLineScratch1Buffer;

// Address: 0x001A7698
static char strCommandLineScratch2Buffer[COMMAND_LINE_NAME_SIZE];
char *strCommandLineScratch2 = strCommandLineScratch2Buffer;

// Address: 0x001A769C
char *pbCanonicalizedString;

// Address: 0x00204FF8
char *strsCommandLineSwitches[COMMAND_LINE_MAX_PARAMETERS + 1];

// Address: 0x00205078
char *strsCommandLineArguments[COMMAND_LINE_MAX_PARAMETERS + 1];

// Address: 0x002050FC
CommandLineCounts2050FC recCommandLineCounts2050FC;

// Address: 0x001A76D8
int iVersionMajor = 1;

// Address: 0x001A76DC
int iVersionMinor;

// Address: 0x001A76E0
int iBuildMajor = 1;

// Address: 0x001A76E4
int iBuildMinor;

// Address: 0x001A76E8
int perhaps_iStampValue1A76E8;

// Address: 0x001A76EC
int perhaps_iStampValue1A76EC;

// Address: 0x001A76D0
static char strVersionBuffer[COMMAND_LINE_VERSION_SIZE] = "0000.00";
char *strVersion = strVersionBuffer;

// Address: 0x001A76D4
static char strBuildNumberBuffer[COMMAND_LINE_BUILD_SIZE] = "0000.000";
char *strBuildNumber = strBuildNumberBuffer;

static char strVersionStampBuffer[COMMAND_LINE_VERSION_SIZE];
static char strBuildStampBuffer[COMMAND_LINE_BUILD_SIZE];

// Address: 0x001951AC
static char strStampTag[8];

// Address: 0x001A2CFF
int dwUnknown1A2CFF;

// Address: 0x000CA0E4
static void ClampVersionNumber(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iVersionMajor = abs(iVersionMajor);
    iVersionMinor = abs(iVersionMinor);

    if (iVersionMajor < 1)
    {
        iVersionMajor = 1;
    }

    if (iVersionMinor < 0)
    {
        iVersionMinor = 0;
    }

    if (iVersionMinor > 99)
    {
        iVersionMajor += iVersionMinor / 100;
        iVersionMinor %= 100;
    }

    while (iVersionMajor > 999)
    {
        iVersionMajor -= 1000;
    }
}

// Address: 0x000CA184
static void ClampBuildNumber(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iBuildMajor = abs(iBuildMajor);
    iBuildMinor = abs(iBuildMinor);

    if (iBuildMajor < 1)
    {
        iBuildMajor = 1;
    }

    if (iBuildMinor < 0)
    {
        iBuildMinor = 0;
    }

    if (iBuildMinor > 999)
    {
        iBuildMajor += iBuildMinor / 1000;
        iBuildMinor %= 1000;
    }

    while (iBuildMajor > 9999)
    {
        iBuildMajor -= 10000;
    }
}

// Address: 0x000C9F94
char *SetVersionNumber(int iMajor, int iMinor)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScan;

    iVersionMajor = iMajor;
    iVersionMinor = iMinor;
    ClampVersionNumber();
    memset(strVersion, 0, COMMAND_LINE_VERSION_SIZE);
    sprintf(strVersionStampBuffer, "%d", iVersionMajor);
    strScan = strVersionStampBuffer;

    if (*strScan == ' ')
    {
        do
        {
            strScan++;
        }
        while (*strScan == ' ');
    }

    strcpy(strVersion, strScan);
    strcat(strVersion, ".");
    sprintf(strVersionStampBuffer, "%d", iVersionMinor);
    strScan = strVersionStampBuffer;

    if (*strScan == ' ')
    {
        do
        {
            strScan++;
        }
        while (*strScan == ' ');
    }

    strcat(strVersion, strScan);

    return strVersion;
}

// Address: 0x000CA03C
char *SetBuildNumber(int iMajor, int iMinor)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScan;

    iBuildMajor = iMajor;
    iBuildMinor = iMinor;
    ClampBuildNumber();
    memset(strBuildNumber, 0, COMMAND_LINE_BUILD_SIZE);
    sprintf(strBuildStampBuffer, "%d", iBuildMajor);
    strScan = strBuildStampBuffer;

    if (*strScan == ' ')
    {
        do
        {
            strScan++;
        }
        while (*strScan == ' ');
    }

    strcpy(strBuildNumber, strScan);
    strcat(strBuildNumber, ".");
    sprintf(strBuildStampBuffer, "%d", iBuildMinor);
    strScan = strBuildStampBuffer;

    if (*strScan == ' ')
    {
        do
        {
            strScan++;
        }
        while (*strScan == ' ');
    }

    strcat(strBuildNumber, strScan);

    return strBuildNumber;
}

static void ReadVersionParts(char *strVersion, int *piMajor, int *piMinor)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScan;
    char cCharacter;

    if (strVersion == NULL || *strVersion == 0)
    {
        return;
    }

    *piMajor = atoi(strVersion);
    strScan = strVersion;

    while (1)
    {
        cCharacter = *strScan++;

        if (cCharacter == '.')
        {
            break;
        }

        if (*strScan == 0)
        {
            return;
        }
    }

    *piMinor = atoi(strScan);
}

// Address: 0x000CA224
int CompareVersionNumbers(char *strVersionA, char *strVersionB)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMajorA = 1;
    int iMinorA = 0;
    int iMajorB = 1;
    int iMinorB = 0;

    ReadVersionParts(strVersionA, &iMajorA, &iMinorA);
    ReadVersionParts(strVersionB, &iMajorB, &iMinorB);

    if (iMajorA == iMajorB)
    {
        if (iMinorA >= iMinorB)
        {
            return iMinorA > iMinorB;
        }
    }
    else if (iMajorA > iMajorB)
    {
        return 1;
    }

    return -1;
}

// Address: 0x000C83A0
char *CanonicalizeCommandLineString(char *strSource)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strTarget;
    int bInValue = FALSE;
    unsigned char chSource;
    int chFolded;

    if (pbCanonicalizedString == NULL)
    {
        pbCanonicalizedString = (char *)AllocateMemory(COMMAND_LINE_CANONICAL_SIZE);
    }

    memset(pbCanonicalizedString, 0, COMMAND_LINE_CANONICAL_SIZE);
    strTarget = pbCanonicalizedString;

    while (*strSource != 0)
    {
        chSource = (unsigned char)*strSource;

        if (chSource < ' ' || (chSource != '\t' && chSource != ' '))
        {
            break;
        }

        strSource++;
    }

    while (*strSource != 0)
    {
        chSource = (unsigned char)*strSource;

        if (chSource == '\n' || chSource == ';')
        {
            break;
        }

        strSource++;
        chFolded = tolower(chSource);

        if (chFolded == '\t')
        {
            chFolded = ' ';
        }

        if (chFolded != ' ' || bInValue != FALSE)
        {
            if (chFolded > '!')
            {
                if ((chFolded == '(' && strTarget[-1] == ' ') || (chFolded == ')' && strTarget[-1] == ' ') || (chFolded == ',' && strTarget[-1] == ' '))
                {
                    strTarget--;
                }

                if (chFolded == '=')
                {
                    if (strTarget[-1] != ' ')
                    {
                        *strTarget++ = ' ';
                    }

                    *strTarget = '=';
                    strTarget[1] = ' ';
                    strTarget += 2;
                    bInValue = TRUE;
                }
                else
                {
                    *strTarget++ = (char)chFolded;
                    bInValue = (chFolded == ',' || chFolded == '(') ? TRUE : FALSE;
                }
            }
        }
        else
        {
            bInValue = TRUE;
            *strTarget++ = ' ';
        }
    }

    if (strTarget[-1] == ' ')
    {
        strTarget--;
    }

    *strTarget = '\0';

    return pbCanonicalizedString;
}

// Address: 0x000C82B4
char *MatchCommandLineParameter(char *strSwitch, char *strTableEntry)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strLeft = strCommandLineScratch1;
    char *strRight = strCommandLineScratch2;
    char *strMatch;

    if (*strSwitch == 0 || *strTableEntry == 0)
    {
        return NULL;
    }

    if (*strSwitch == '/' || *strSwitch == '-')
    {
        strSwitch++;
    }

    if (*strTableEntry == '/' || *strTableEntry == '-')
    {
        strTableEntry++;
    }

    strcpy(strLeft, CanonicalizeCommandLineString(strSwitch));
    strcpy(strRight, CanonicalizeCommandLineString(strTableEntry));
    strMatch = strLeft;

    while (1)
    {
        if (*strLeft == 0 && *strRight == 0)
        {
            return strMatch;
        }

        if (*strLeft == 0 || *strRight == 0)
        {
            return NULL;
        }

        if (*strLeft == '=' && *strRight == '=')
        {
            break;
        }

        if (*strLeft++ != *strRight++)
        {
            return NULL;
        }
    }

    while (*strLeft != 0 && ((unsigned char)*strLeft < '!' || *strLeft == '='))
    {
        strLeft++;
    }

    return strLeft;
}

// Address: 0x000C8264
char *CheckForCommandLineParameter(char *strSwitch)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (bCommandLineParsed == FALSE)
    {
        return NULL;
    }

    if (recCommandLineCounts2050FC.iSwitchCount == 0)
    {
        return NULL;
    }

    for (i = 1; i <= recCommandLineCounts2050FC.iSwitchCount; i++)
    {
        char *strMatch = MatchCommandLineParameter(strsCommandLineSwitches[i], strSwitch);

        if (strMatch != NULL)
        {
            return strMatch;
        }
    }

    return NULL;
}

// Address: 0x000C81F4
void ResetCommandLineParameters(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (bCommandLineParsed != FALSE)
    {
        for (i = 1; i <= COMMAND_LINE_MAX_PARAMETERS; i++)
        {
            if (strsCommandLineSwitches[i] != NULL)
            {
                FreeMemory(strsCommandLineSwitches[i]);
            }

            if (strsCommandLineArguments[i] != NULL)
            {
                FreeMemory(strsCommandLineArguments[i]);
            }
        }
    }

    for (i = 1; i <= COMMAND_LINE_MAX_PARAMETERS; i++)
    {
        strsCommandLineSwitches[i] = NULL;
        strsCommandLineArguments[i] = NULL;
    }

    recCommandLineCounts2050FC.iSwitchCount = 0;
    recCommandLineCounts2050FC.iArgumentCount = 0;
    bCommandLineParsed = FALSE;
}

// Address: 0x000C8178
char *GetProgramPath(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strEnd;

    if (bCommandLineParsed != TRUE)
    {
        return NULL;
    }

    strcpy(strProgramPath, strProgramName);
    strEnd = strProgramPath + strlen(strProgramPath) - 1;

    if (strEnd > strProgramPath)
    {
        while (*strEnd != '\\')
        {
            strEnd--;

            if (strEnd <= strProgramPath)
            {
                return strProgramPath;
            }
        }

        strEnd[1] = '\0';
    }

    return strProgramPath;
}

// Address: 0x000D6CA0
int SetWorkingDirectory(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    char strDirectory[256];
    int iSize;
    int iDrive;

    strcpy(strDirectory, strPath);
    iSize = (int)strlen(strDirectory);

    if (strDirectory[iSize - 1] == '\\' && (iSize > 3 || strDirectory[1] != ':'))
    {
        strDirectory[iSize - 1] = '\0';
    }

    if (strDirectory[1] != ':')
    {
        return watcom_chdir(strDirectory) == 0;
    }

    iDrive = toupper((unsigned char)strDirectory[0]) - 'A' + 1;

    _chdrive(iDrive);

    if (_getdrive() != iDrive)
    {
        return FALSE;
    }

    return watcom_chdir(strDirectory) == 0;
}

// Address: 0x000C80F8
int SetProgramDirectory(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strDirectory = strCommandLineScratch1;
    char *strEnd;

    if (bCommandLineParsed != TRUE)
    {
        return FALSE;
    }

    strcpy(strDirectory, strProgramName);
    strEnd = strDirectory + strlen(strDirectory) - 1;

    if (strEnd > strDirectory)
    {
        while (*strEnd != '\\')
        {
            strEnd--;

            if (strEnd <= strDirectory)
            {
                return SetWorkingDirectory(strDirectory);
            }
        }

        *strEnd = '\0';
    }

    return SetWorkingDirectory(strDirectory);
}

// Address: 0x000C7F20
int ParseCommandLine(int argc, char *argv[], char *strsSwitchTable[])
{
    LOG_INCOMPLETE_FUNCTION()

    char *strParameter;
    char **pstrTable;
    int iArgument;
    int bFound;

    ResetCommandLineParameters();
    strcpy(strProgramName, argv[0]);
    strlwr(strProgramName);

    getcwd(strProgramWorkingDirectory, 128);

    for (iArgument = 1; iArgument < argc; iArgument++)
    {
        char *strCanonical = CanonicalizeCommandLineString(argv[iArgument]);

        if (*strCanonical == '/' || *strCanonical == '-')
        {
            strParameter = (char *)AllocateMemory(strlen(strCanonical + 1) + 1);
            recCommandLineCounts2050FC.iSwitchCount++;
            strsCommandLineSwitches[recCommandLineCounts2050FC.iSwitchCount] = strParameter;
            strcpy(strParameter, strCanonical + 1);

            if (strsSwitchTable != NULL)
            {
                bFound = FALSE;
                pstrTable = strsSwitchTable;

                while (*pstrTable != NULL)
                {
                    if (MatchCommandLineParameter(strParameter, *pstrTable) != NULL)
                    {
                        bFound = TRUE;
                        break;
                    }

                    pstrTable++;
                }

                if (bFound == FALSE)
                {
                    return 0;
                }
            }
        }
        else
        {
            strParameter = (char *)AllocateMemory(strlen(strCanonical) + 1);
            recCommandLineCounts2050FC.iArgumentCount++;
            strsCommandLineArguments[recCommandLineCounts2050FC.iArgumentCount] = strParameter;
            strcpy(strParameter, strCanonical);
        }
    }

    bCommandLineParsed = TRUE;
    GetProgramPath();
    ReadVersionStamp(strProgramName);

    if (strsSwitchTable != NULL)
    {
        pstrTable = strsSwitchTable;

        while (*pstrTable != NULL && stricmp(*pstrTable, "mxa") != 0)
        {
            pstrTable++;
        }

        if (*pstrTable != NULL && iVersionMajor > 99)
        {
            printf("Incorrect version stamp !\n");
            exit(1);
        }
    }

    return 1;
}

// Address: 0x000C9E38
int ReadVersionStamp(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iStampVersionMajor;
    int iStampVersionMinor;
    int iStampBuildMajor;
    int iStampBuildMinor;

    SetVersionNumber(1, 0);
    SetBuildNumber(1, 0);
    file = watcom_fopen(strFileName, "rb");

    if (file == NULL)
    {
        return FALSE;
    }

    fseek(file, -VERSION_STAMP_SIZE, SEEK_END);
    ReadBlock(strStampTag, 4, file);

    if (stricmp("XVER", strStampTag) != 0)
    {
        fclose(file);
        return FALSE;
    }

    iStampVersionMajor = ReadFileInt(file);
    iStampVersionMinor = ReadFileInt(file);
    SetVersionNumber(iStampVersionMajor, iStampVersionMinor);
    iStampBuildMajor = ReadFileInt(file);
    iStampBuildMinor = ReadFileInt(file);
    SetBuildNumber(iStampBuildMajor, iStampBuildMinor);
    perhaps_iStampValue1A76E8 = ReadFileInt(file);
    perhaps_iStampValue1A76EC = ReadFileInt(file);
    fclose(file);

    return TRUE;
}

// Address: 0x000C9B98
int WriteVersionStamp(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    char *pstrVersion;
    char *pstrBuildNumber;
    int iVersionMajorValue;
    int iVersionMinorValue;
    int iBuildMajorValue;
    int iBuildMinorValue;
    int iStampValue1;
    int iStampValue2;
    char chSeparator;

    iVersionMinorValue = 0;
    iVersionMajorValue = 1;
    iBuildMinorValue = 0;
    iBuildMajorValue = 1;

    file = watcom_fopen(strFileName, "rb+");

    if (file == NULL)
    {
        return FALSE;
    }

    pstrVersion = strVersion;
    pstrBuildNumber = strBuildNumber;

    fseek(file, -VERSION_STAMP_SIZE, SEEK_END);
    ReadBlock(strStampTag, 4, file);

    if (stricmp("XVER", strStampTag) == 0)
    {
        fseek(file, -8, SEEK_END);
        iStampValue1 = ReadFileInt(file);
        iStampValue2 = ReadFileInt(file);
        fseek(file, -(VERSION_STAMP_SIZE - 4), SEEK_END);
    }
    else
    {
        fseek(file, 0, SEEK_END);
        WriteBlock("XVER", 4, file);
        iStampValue1 = perhaps_iStampValue1A76E8;
        iStampValue2 = perhaps_iStampValue1A76EC;
    }

    if (pstrVersion != NULL)
    {
        if (*pstrVersion != 0)
        {
            iVersionMajorValue = atoi(pstrVersion);

            if (*pstrVersion != 0)
            {
                while (1)
                {
                    chSeparator = *pstrVersion;
                    pstrVersion++;

                    if (chSeparator == '.')
                    {
                        iVersionMinorValue = atoi(pstrVersion);
                        break;
                    }

                    if (*pstrVersion == 0)
                    {
                        break;
                    }
                }
            }
        }
    }

    if (pstrBuildNumber != NULL)
    {
        if (*pstrBuildNumber != 0)
        {
            iBuildMajorValue = atoi(pstrBuildNumber);

            if (*pstrBuildNumber != 0)
            {
                while (1)
                {
                    chSeparator = *pstrBuildNumber;
                    pstrBuildNumber++;

                    if (chSeparator == '.')
                    {
                        iBuildMinorValue = atoi(pstrBuildNumber);
                        break;
                    }

                    if (*pstrBuildNumber == 0)
                    {
                        break;
                    }
                }
            }
        }
    }

    WriteFileInt(iVersionMajorValue, file);
    WriteFileInt(iVersionMinorValue, file);
    WriteFileInt(iBuildMajorValue, file);
    WriteFileInt(iBuildMinorValue, file);
    WriteFileInt(iStampValue1, file);
    WriteFileInt(iStampValue2, file);
    fclose(file);

    return TRUE;
}

// Address: 0x000C9D3C
int SetVersionStampValues(char *strFileName, int iStampValue1, int iStampValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    perhaps_iStampValue1A76E8 = iStampValue1;
    perhaps_iStampValue1A76EC = iStampValue2;

    file = watcom_fopen(strFileName, "rb+");

    if (file == NULL)
    {
        return FALSE;
    }

    fseek(file, -VERSION_STAMP_SIZE, SEEK_END);
    ReadBlock(strStampTag, 4, file);

    if (stricmp("XVER", strStampTag) == 0)
    {
        fseek(file, -8, SEEK_END);
    }
    else
    {
        fseek(file, 0, SEEK_END);
        WriteBlock("XVER", 4, file);
        SetVersionNumber(1, 0);
        SetBuildNumber(1, 0);
        WriteFileInt(iVersionMajor, file);
        WriteFileInt(iVersionMinor, file);
        WriteFileInt(iBuildMajor, file);
        WriteFileInt(iBuildMinor, file);
    }

    WriteFileInt(iStampValue1, file);
    WriteFileInt(iStampValue2, file);
    fclose(file);

    return TRUE;
}

// Address: 0x000C9F08
int ReadVersionStampValues(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    file = watcom_fopen(strFileName, "rb");

    if (file == NULL)
    {
        return FALSE;
    }

    fseek(file, -VERSION_STAMP_SIZE, SEEK_END);
    ReadBlock(strStampTag, 4, file);

    if (stricmp("XVER", strStampTag) != 0)
    {
        fclose(file);
        return FALSE;
    }

    fseek(file, -8, SEEK_END);
    perhaps_iStampValue1A76E8 = ReadFileInt(file);
    perhaps_iStampValue1A76EC = ReadFileInt(file);
    fclose(file);

    return TRUE;
}
