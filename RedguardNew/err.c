
#include "redguard.h"
#include "err.h"
#include "log.h"
#include "main.h"
#include "rtx.h"

#include "ConsoleEmulation.h"

#include <signal.h>

// Address: 0x001A61B2
TextCursor1A61B2 recTextCursor1A61B2;

// Address: 0x001A61C2
int iErrorSystemFlags;

// Address: 0x001A61C6
int bErrorSystemActive;

// Address: 0x001A61CA
FILE *errorOutputFile;

// Address: 0x001F4780
static char strExitText[256];

static const int strsSignalNumbers[] = { SIGABRT, SIGFPE, SIGILL, SIGINT, SIGSEGV, SIGTERM };
static const int strsSignalGameNumbers[] = { 1, 2, 3, 4, 5, 6 };

static int GameSignalNumber(int iSignal)
{
    LOG_INCOMPLETE_FUNCTION()

    size_t i;

    for (i = 0; i < sizeof(strsSignalNumbers) / sizeof(strsSignalNumbers[0]); i++)
    {
        if (strsSignalNumbers[i] == iSignal)
        {
            return strsSignalGameNumbers[i];
        }
    }

    return iSignal;
}

// Address: 0x000984AD
void ClearTextScreen(void)
{
    LOG_INCOMPLETE_FUNCTION()

    Console_Fill('\0', 0, TEXT_SCREEN_WIDTH * TEXT_SCREEN_HEIGHT, 0, 0);
}

// Address: 0x0009876F
int IsErrorSystemActive(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return bErrorSystemActive;
}

// Address: 0x00098791
void ReportAssertionError(char *strMessage)
{
    LOG_INCOMPLETE_FUNCTION()

    char strReport[128];

    if (strMessage == 0)
    {
        return;
    }

    sprintf(strReport, "ASSERTION ERROR: %s\n", strMessage);
    ErrorLog("ASSERTION ERROR: (%s).", strReport);
    RtxPrintMessage("%s", strReport);
    RtxAdvanceMessageRing();
    RtxApplyMode();

    SysExit(165);
}

// Address: 0x0009889A
void ReportSignalMessage(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;

    va_start(arguments, strFormat);
    vsprintf(strExitText, strFormat, arguments);
    va_end(arguments);

    ReportAssertionError(strExitText);
}

// Address: 0x000988D8
void HandleSignal(int iSignal)
{
    LOG_INCOMPLETE_FUNCTION()

    switch (GameSignalNumber(iSignal))
    {
    case 1:
        ReportSignalMessage("used by abort, replace SIGIOT in the future ");
        break;
    case 2:
        ReportSignalMessage("floating point exception");
        break;
    case 3:
        ReportSignalMessage("illegal instruction (not reset when caught");
        break;
    case 4:
        ReportSignalMessage("interrupt");
        break;
    case 5:
        ReportSignalMessage("segmentation violation");
        SysExit(116);
        break;
    case 6:
        ReportSignalMessage("software termination signal from kill");
        break;
    case 7:
        ReportSignalMessage("trap");
        break;
    case 8:
        ReportSignalMessage("user 1");
        break;
    case 9:
        ReportSignalMessage("user 2");
        break;
    case 10:
        ReportSignalMessage("user 3");
        break;
    case 11:
        ReportSignalMessage("divide by zero");
        break;
    case 12:
        ReportSignalMessage("overflow");
        break;
    default:
        ReportSignalMessage("trapped an undefined  signal error");
        break;
    }

    SysExit(165);
}

// Address: 0x00098A36
char *GetExitText(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return strExitText;
}

// Address: 0x00098673
void InitializeErrorSystem(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    size_t i;

    iErrorSystemFlags = iFlags;

    if ((iFlags & 4) != 0)
    {
        ClearTextScreen();
    }

    if ((iFlags & 2) != 0)
    {
        errorOutputFile = fopen("ERROR.OUT", "w");

        if (errorOutputFile == 0)
        {
            bErrorSystemActive = 0;
            return;
        }

        fseek(errorOutputFile, 0, SEEK_SET);
    }

    for (i = 0; i < sizeof(strsSignalNumbers) / sizeof(strsSignalNumbers[0]); i++)
    {
        if (signal(strsSignalNumbers[i], HandleSignal) == SIG_ERR)
        {
            ErrorLog("failed to register signal handler");
        }
    }

    bErrorSystemActive = 1;
}

// Address: 0x0009872A
int CloseErrorSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (IsErrorSystemActive() == 1 && (iErrorSystemFlags & 2) != 0 && errorOutputFile != 0)
    {
        iResult = fclose(errorOutputFile);
    }

    bErrorSystemActive = 0;

    return iResult;
}

// Address: 0x000984FA
int PrintTextAtPosition(int iColumn, int iRow, char *pszFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    char pvDest[256];
    TextCursor1A61B2 recSavedCursor;
    va_list arguments;
    char *pstrCharacter;

    recSavedCursor = recTextCursor1A61B2;
    recTextCursor1A61B2.iColumn = iColumn;
    recTextCursor1A61B2.iRow = iRow;

    va_start(arguments, pszFormat);
    vsprintf(pvDest, pszFormat, arguments);
    va_end(arguments);

    pstrCharacter = pvDest;

    while (*pstrCharacter != 0)
    {
        WriteTextCharacter((unsigned char)*pstrCharacter);
        pstrCharacter++;
    }

    recTextCursor1A61B2 = recSavedCursor;

    return recSavedCursor.iColumn;
}

// Address: 0x00098331
void WriteTextCharacter(unsigned char bCharacter)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSourceRow;
    int iCellColumn;
    char chCell;
    unsigned char bCellAttribute;

    if (bCharacter == 10)
    {
        recTextCursor1A61B2.iColumn = 0;
        recTextCursor1A61B2.iRow++;
    }
    else if (bCharacter == 13)
    {
        recTextCursor1A61B2.iColumn = 0;
    }
    else if (bCharacter == 8)
    {
        if (recTextCursor1A61B2.iColumn > 0)
        {
            recTextCursor1A61B2.iColumn--;
        }
    }
    else
    {
        Console_SetCell(recTextCursor1A61B2.iColumn, recTextCursor1A61B2.iRow,
                        (char)bCharacter, 7);
        recTextCursor1A61B2.iColumn++;
    }

    if (recTextCursor1A61B2.iColumn >= TEXT_SCREEN_WIDTH)
    {
        recTextCursor1A61B2.iColumn = 0;
        recTextCursor1A61B2.iRow++;
    }

    if (recTextCursor1A61B2.iRow >= TEXT_SCREEN_HEIGHT)
    {
        for (iSourceRow = 1; iSourceRow < TEXT_SCREEN_HEIGHT; iSourceRow++)
        {
            for (iCellColumn = 0; iCellColumn < TEXT_SCREEN_WIDTH; iCellColumn++)
            {
                Console_GetCell(iCellColumn, iSourceRow, &chCell, &bCellAttribute);
                Console_SetCell(iCellColumn, iSourceRow - 1, chCell, bCellAttribute);
            }
        }

        recTextCursor1A61B2.iRow--;
        Console_Fill('\0', 0, TEXT_SCREEN_WIDTH, 0, recTextCursor1A61B2.iRow);
    }
}
