
#include "redguard.h"
#include "cheats.h"
#include "fileio.h"
#include "keyboard.h"
#include "memory.h"
#include "parse.h"
#include "rtx.h"

#include "bsfile5.h"
#include "video.h"

#define CHEAT_COUNT 64

#define CHEAT_WORD_LENGTH 0x80

#define CHEAT_FILE_LENGTH 0x100

#define CHEAT_OBFUSCATION 0xAA

// Address: 0x001A4F8D
static const unsigned char strsCheatWords[] =
    {
        197, 216, 203, 201, 198, 207, 0, 196, 197, 206,
        207, 199, 203, 216, 193, 207, 216, 0, 199, 197,
        197, 196, 216, 203, 193, 207, 216, 0, 222, 203,
        217, 193, 0, 203, 196, 195, 199, 203, 222, 195,
        197, 196, 0, 199, 203, 205, 195, 201, 201, 203,
        216, 218, 207, 222, 0, 217, 203, 220, 207, 201,
        194, 207, 203, 222, 217, 0, 206, 216, 207, 220,
        195, 198, 0, 206, 216, 196, 197, 0, 205, 197,
        198, 206, 204, 195, 196, 205, 207, 216, 0, 196,
        207, 220, 207, 216, 217, 203, 211, 206, 195, 207,
        0, 197, 206, 206, 192, 197, 200, 0, 211, 207,
        203, 194, 200, 203, 200, 211, 0, 0
    };

// Address: 0x00187308
static char strCheatWordBuffer[CHEAT_WORD_LENGTH];

// Address: 0x001F28B0
static char *strsCheatWordsDecoded[CHEAT_COUNT];

// Address: 0x001F29B0
static int strsCheatFileData[CHEAT_FILE_LENGTH / sizeof(int)];

// Address: 0x001F29C8
static int bCheatFileLoaded;

// Address: 0x001A4F85
char *strCheatWordBufferPointer = strCheatWordBuffer;

// Address: 0x001A4F89
int perhaps_iCheatState1A4F89;

// Address: 0x001A5004
int bCheatsLoaded;

// Address: 0x001A5003
static int bCheatKeyProcessed;

// Address: 0x00081D56
int CloseCheats(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;
    int i;

    if (bCheatsLoaded != FALSE)
    {
        for (i = 0; i < CHEAT_COUNT; i++)
        {
            if (strsCheatWordsDecoded[i] != NULL)
            {
                FreeMemory(strsCheatWordsDecoded[i]);
            }

            iResult = i;
        }
    }

    for (i = 0; i < CHEAT_COUNT; i++)
    {
        strsCheatWordsDecoded[i] = NULL;
        strsCheatFileData[i] = 0;
        iResult = i;
    }

    bCheatFileLoaded = 0;
    bCheatsLoaded = FALSE;

    return iResult;
}

// Address: 0x00081C37
char *LoadCheats(void)
{
    LOG_INCOMPLETE_FUNCTION()

    const unsigned char *pbSource = strsCheatWords;
    char *strCheatWord;
    FILE *file;
    char *strResult;
    int i = 0;

    CloseCheats();

    if (FileExists("REDGUARD.CHT") == 1)
    {
        file = fopenRedguard("REDGUARD.CHT", "rb");

        if (file != 0)
        {
            ReadBlock((char *)strsCheatFileData, (size_t)FileSize(file), file);
            CloseFile(file);
            bCheatFileLoaded = 1;
        }
    }

    while (i < CHEAT_COUNT && *pbSource != 0)
    {
        strsCheatWordsDecoded[i] = (char *)AllocateMemory(strlen((const char *)pbSource) + 1);
        strCheatWord = strsCheatWordsDecoded[i];
        memset(strCheatWord, 0, strlen((const char *)pbSource) + 1);

        while (*pbSource != 0)
        {
            *strCheatWord++ = (char)(*pbSource++ ^ CHEAT_OBFUSCATION);
        }

        *strCheatWord = 0;
        pbSource++;
        i++;
    }

    strResult = memset(strCheatWordBufferPointer, 0, CHEAT_WORD_LENGTH);
    perhaps_iCheatState1A4F89 = 0;
    bCheatsLoaded = TRUE;

    return strResult;
}

// Address: 0x00081DF2
void SaveCheats(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    bCheatFileLoaded = 0;
    file = fopenRedguard("REDGUARD.CHT", "wb");

    if (file != NULL)
    {
        WriteBlock((char *)strsCheatFileData, CHEAT_FILE_LENGTH, file);
        CloseFile(file);
        bCheatFileLoaded = 1;

        if (bRtxTextMode1A5B44 == TRUE)
        {
            RtxPrintMessage("Cheats saved");
        }
    }
    else if (bRtxTextMode1A5B44 == TRUE)
    {
        RtxPrintMessage("Error writing file REDGUARD.CHT");
    }
}

// Address: 0x00081FBB
void ShowCheats(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;
    int bTextScreenWasOn;

    if (iVideoMode1A3300 == -1)
    {
        return;
    }

    bTextScreenWasOn = FALSE;

    if (bRtxTextMode1A5B44 != FALSE)
    {
        bTextScreenWasOn = TRUE;
    }
    else
    {
        RtxSetLogging(1);
    }

    RtxPrintMessage("RedGuard Cheats:");

    for (i = 0; i < CHEAT_COUNT && strsCheatWordsDecoded[i] != NULL; i++)
    {
        RtxPrintMessage("%s|3%d", strsCheatWordsDecoded[i], strsCheatFileData[i]);
    }

    if (bTextScreenWasOn == FALSE)
    {
        RtxAdvanceMessageRing();
        RtxSetPendingMode();
    }
}

// Address: 0x0008AFB3
int RunCheatCommand(char *strCommand)
{
    LOG_INCOMPLETE_FUNCTION()

    const RtxCommand *pCommand = incomplete_rgRtxCommand1A5B92;
    char *strNormalized = ParseNormalizeString(strCommand);
    char *strKey;
    char *strValue;
    int i;

    RtxAdvanceMessageRing();
    strcpy((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow], strCommand);

    if (*strNormalized == 0)
    {
        return 0;
    }

    strKey = ParseReadKey(strNormalized);

    if (*strKey == 0)
    {
        return 0;
    }

    strValue = ParseReadValue(strNormalized);

    while (pCommand->strFullName != 0)
    {
        if (stricmp(pCommand->strFullName, strKey) == 0)
        {
            pCommand->pvHandler(strValue);

            return 1;
        }

        pCommand++;
    }

    for (i = 0; i < CHEAT_COUNT && strsCheatWordsDecoded[i] != 0; i++)
    {
        if (stricmp(strKey, strsCheatWordsDecoded[i]) == 0)
        {
            break;
        }
    }

    if (i >= CHEAT_COUNT || strsCheatWordsDecoded[i] == 0)
    {
        return 0;
    }

    if (i == 0)
    {
        ShowCheats();

        return 1;
    }

    if (i == 6)
    {
        SaveCheats();

        return 1;
    }

    strKey = ParseReadKey(strValue);

    if (*strKey == '=')
    {
        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);
        strsCheatFileData[i] = (int)EvaluateValue(strKey);

        return 1;
    }

    if (*strKey != 0)
    {
        return 0;
    }

    strsCheatFileData[i] = ((unsigned char)strsCheatFileData[i] + 1) & 1;

    if (strsCheatFileData[i] != 0)
    {
        RtxPrintMessage("Cheat %s turned on", strsCheatWordsDecoded[i]);
    }
    else
    {
        RtxPrintMessage("Cheat %s turned off", strsCheatWordsDecoded[i]);
    }

    return 1;
}

// Address: 0x00081F1D
void MatchCheatWord(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < CHEAT_COUNT; i++)
    {
        if (strsCheatWordsDecoded[i] == 0)
        {
            return;
        }

        if (strcmp(strCheatWordBufferPointer, strsCheatWordsDecoded[i]) == 0)
        {
            break;
        }
    }

    if (strsCheatFileData[i] != 0)
    {
        strsCheatFileData[i] = 0;
    }
    else
    {
        strsCheatFileData[i] = 1;
    }

    if (i == 0)
    {
        ShowCheats();
    }

    if (i == 6)
    {
        SaveCheats();
    }
}

// Address: 0x00081E7F
int ReadCheatCharacter(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iKey = byte_2057D0;
    int iChar;

    if (iKey == 0)
    {
        bCheatKeyProcessed = FALSE;

        return 0;
    }

    if (bCheatKeyProcessed != TRUE)
    {
        return iKey;
    }

    iChar = tolower(TranslateScanCode(iKey) & 0xFF);
    bCheatKeyProcessed = TRUE;

    if (iChar == '\n')
    {
        MatchCheatWord();

        iChar = (int)(unsigned char)(uintptr_t)memset(strCheatWordBufferPointer, 0, CHEAT_WORD_LENGTH);
        perhaps_iCheatState1A4F89 = 0;

        return iChar;
    }

    if (perhaps_iCheatState1A4F89 < 127)
    {
        strCheatWordBufferPointer[perhaps_iCheatState1A4F89++] = (char)iChar;
    }

    return iChar;
}

// Address: 0x0008ADCA
void RunRtxCheatCommand(void)
{
    LOG_INCOMPLETE_FUNCTION()

    const RtxCommand *pCommand = incomplete_rgRtxCommand1A5B92;
    char *strNormalized = ParseNormalizeString(strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);
    char *strKey;
    char *strValue;
    int i;

    if (*strNormalized == 0)
    {
        return;
    }

    strKey = ParseReadKey(strNormalized);

    if (*strKey == 0)
    {
        return;
    }

    strValue = ParseReadValue(strNormalized);

    while (pCommand->strShortName != 0)
    {
        if (stricmp(pCommand->strShortName, strKey) == 0 || stricmp(pCommand->strFullName, strKey) == 0)
        {
            pCommand->pvHandler(strValue);

            return;
        }

        pCommand++;
    }

    for (i = 0; i < CHEAT_COUNT && strsCheatWordsDecoded[i] != 0; i++)
    {
        if (stricmp(strKey, strsCheatWordsDecoded[i]) == 0)
        {
            break;
        }
    }

    if (i >= CHEAT_COUNT || strsCheatWordsDecoded[i] == 0)
    {
        RtxPrintMessage("Unknown command, type \"commands\" or \"?\" for a list");

        return;
    }

    if (i == 0)
    {
        ShowCheats();

        return;
    }

    if (i == 6)
    {
        SaveCheats();
        bCheatFileLoaded = 1;

        return;
    }

    strKey = ParseReadKey(strValue);

    if (*strKey == '=')
    {
        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);
        strsCheatFileData[i] = (int)EvaluateValue(strKey);

        return;
    }

    if (*strKey != 0)
    {
        RtxPrintMessage("Bad syntax in cheat command, try \"cheat = ??\"");

        return;
    }

    strsCheatFileData[i] = ((unsigned char)strsCheatFileData[i] + 1) & 1;

    if (strsCheatFileData[i] != 0)
    {
        RtxPrintMessage("Cheat %s turned on", strsCheatWordsDecoded[i]);
    }
    else
    {
        RtxPrintMessage("Cheat %s turned off", strsCheatWordsDecoded[i]);
    }
}

// Address: 0x001F29B8
int dwCheatMoonraker1F29B8;

// Address: 0x001F29C4
int dwCheatMagiccarpet1F29C4;

// Address: 0x001F29CC
int dwCheatDrevil1F29CC;

// Address: 0x001F29D0
int dwCheatDrno1F29D0;

// Address: 0x001F29D4
int dwCheatGoldfinger1F29D4;

// Address: 0x001F29E0
int dwCheatYeahbaby1F29E0;

