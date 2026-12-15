
#include "redguard.h"
#include "andyvid.h"
#include "fileio.h"
#include "idebug.h"
#include "log.h"
#include "main.h"
#include "rtx.h"

#include "3dobjman.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "disk.h"
#include "flags.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "logbook.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "object.h"
#include "parse.h"
#include "physics.h"
#include "quote.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "savegame.h"
#include "session.h"
#include "smacker.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

// Address: 0x001A48BA
int iDebugEnableLogs;

// Address: 0x001A48BE
int iLogModeStackCount;

// Address: 0x001EF86C
static int strsLogModeStack[LOG_MODE_STACK_SIZE];

// Address: 0x000604C5
int IsWordCharacter(unsigned char ch)
{
    LOG_INCOMPLETE_FUNCTION()

    return ch != '}' && ch != '{' && ch >= 0x20 && ch != '!' && ch != '?' && ch != '.' && ch != ':' && ch != ',' && ch != ';';
}

// Address: 0x0006021C
int WriteLogHeader(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    if (iDebugEnableLogs == 0)
    {
        return 0;
    }

    file = watcom_fopen(strFileName, "wb");
    if (file == 0)
    {
        return 0;
    }

    WriteBlock("Log opened.\n", strlen("Log opened.\n"), file);

    return fclose(file);
}

// Address: 0x0006027B
int Log(char *strFileName, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strMessage = strFormattedBuffer[0];

    int iResult = HandleDebugSoftwareInterrupt();
    size_t length;
    FILE *file;

    if (perhaps_recDebugConsoleState1A6F81.bOutput == 0 && iDebugEnableLogs == 0)
    {
        return iResult;
    }

    va_start(arguments, strFormat);
    vsprintf(strMessage, strFormat, arguments);
    va_end(arguments);

    if (perhaps_recDebugConsoleState1A6F81.bOutput != 0)
    {
        if (*strMessage == 0 || strcmp(strMessage, " ") == 0 || strcmp(strMessage, "\n") == 0)
        {
            strcpy(strMessage, "\n");
        }
        else if (strlen(strMessage) >= 3)
        {
            length = strlen(strMessage);

            if (IsWordCharacter((unsigned char)strMessage[length - 1]) != 0)
            {
                strcat(strMessage, ".");
            }
        }

        length = strlen(strMessage);

        if (strMessage[length - 1] != '\n')
        {
            strcat(strMessage, "\n");
        }

        return DebugConsolePrint("%s", strMessage);
    }

    if (iDebugEnableLogs >= 2 && (bRtxTextMode1A5B44 == TRUE || bRtxTextScreenShown1A5B48 == TRUE))
    {
        RtxPrintMessage(strMessage);
    }

    if (iDebugEnableLogs > 1 && iDebugEnableLogs < 4)
    {
        return iResult;
    }

    if (*strMessage == 0 || strcmp(strMessage, " ") == 0 || strcmp(strMessage, "\n") == 0)
    {
        strcpy(strMessage, "\n");
    }
    else if (strlen(strMessage) >= 3)
    {
        length = strlen(strMessage);

        if (IsWordCharacter((unsigned char)strMessage[length - 1]) != 0)
        {
            strcat(strMessage, ".");
        }
    }

    length = strlen(strMessage);

    if (strMessage[length - 1] != '\n')
    {
        strcat(strMessage, "\n");
    }

    if (FileExists(strFileName) == 0)
    {
        WriteLogHeader(strFileName);
    }

    file = watcom_fopen(strFileName, "rb+");
    if (file == 0)
    {
        return printf("%s", strMessage);
    }

    fseek(file, 0, SEEK_END);
    WriteBlock(strMessage, strlen(strMessage), file);

    return fclose(file);
}

// Address: 0x000605AD
int PushLogMode(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iLogModeStackCount < LOG_MODE_STACK_SIZE - 1)
    {
        iLogModeStackCount++;
        strsLogModeStack[iLogModeStackCount] = iDebugEnableLogs;
        iDebugEnableLogs = iMode;
    }

    return iMode;
}

// Address: 0x000605F2
int PopLogMode(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMode = 0;

    if (iLogModeStackCount != -1)
    {
        iMode = strsLogModeStack[iLogModeStackCount];
        iDebugEnableLogs = iMode;
        iLogModeStackCount--;
    }

    return iMode;
}

// Address: 0x00060B85
int ErrorLog(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strMessage = strFormattedBuffer[0];
    size_t length;
    int iResult;

    va_start(arguments, strFormat);
    vsprintf(strMessage, strFormat, arguments);
    va_end(arguments);

    if (*strMessage == 0 || strcmp(strMessage, " ") == 0 || strcmp(strMessage, "\n") == 0)
    {
        strcpy(strMessage, "\n");
    }
    else if (strlen(strMessage) >= 3)
    {
        length = strlen(strMessage);

        if (IsWordCharacter((unsigned char)strMessage[length - 1]) != 0)
        {
            strcat(strMessage, ".");
        }
    }

    length = strlen(strMessage);

    if (strMessage[length - 1] != '\n')
    {
        strcat(strMessage, "\n");
    }

    PushLogMode(1);
    iResult = Log("ERROR.LOG", "%s", strMessage);

    return PopLogMode();
}

// Address: 0x00060C77
int LogTestMapMessage(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strMessage = strFormattedBuffer[0];
    size_t length;
    int iResult;

    if (bDebugTestMaps == FALSE)
    {
        return 0;
    }

    va_start(arguments, strFormat);
    vsprintf(strMessage, strFormat, arguments);
    va_end(arguments);

    if (*strMessage == 0 || strcmp(strMessage, " ") == 0 || strcmp(strMessage, "\n") == 0)
    {
        strcpy(strMessage, "\n");
    }
    else if (strlen(strMessage) >= 3)
    {
        length = strlen(strMessage);

        if (IsWordCharacter((unsigned char)strMessage[length - 1]) != 0)
        {
            strcat(strMessage, ".");
        }
    }

    length = strlen(strMessage);

    if (strMessage[length - 1] != '\n')
    {
        strcat(strMessage, "\n");
    }

    PushLogMode(1);
    iResult = Log("TESTMAPS.LOG", "%s", strMessage);

    return PopLogMode();
}

// Address: 0x000601D2
int ExitTextWidth(char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWidth = 0;

    while (*strText != 0 && *strText != ' ')
    {
        iWidth++;
        strText++;
    }

    return iWidth;
}

// Address: 0x000600DF
char *PrintExitText(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strText = strFormattedBuffer[0];
    int iColumn;

    memset(strText, 0, FORMATTED_BUFFER_COUNT * FORMATTED_BUFFER_LENGTH);

    *strText = '"';
    strcpy(strText + 1, GetRandomQuote());
    strcat(strText, "\"");

    iColumn = 0;

    while (*strText != 0)
    {
        if (*strText == ' ')
        {
            printf("%s", " ");
            strText++;
            iColumn++;

            if (iColumn >= EXIT_TEXT_WIDTH)
            {
                iColumn = 0;
            }

            if (iColumn + ExitTextWidth(strText) >= EXIT_TEXT_WIDTH)
            {
                printf("%s", "\n");
                iColumn = 0;
            }
        }

        printf("%c", *strText);
        strText++;
        iColumn++;

        if (iColumn >= EXIT_TEXT_WIDTH)
        {
            iColumn = 0;
        }
    }

    return strText;
}


// Address: 0x000608E8
int LogObject(struct ObjectRecord *pvObject, char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName = NULL;

    PushLogMode(TRUE);
    if (pvObject->pvScript != NULL)
    {
        strScriptName = GetScriptName(pvObject->pvScript);
    }

    if (pvObject->pvNameBlock != NULL)
    {
        if (strScriptName != NULL)
        {
            Log(strFileName, "Object \"%s\"(id %d) at %p using \"%s\"", pvObject->pvNameBlock, pvObject->iId,
                pvObject, strScriptName);
        }
        else
        {
            Log(strFileName, "Object \"%s\"(id %d) at %p no script attached", pvObject->pvNameBlock, pvObject->iId,
                pvObject);
        }
    }
    else if (strScriptName != NULL)
    {
        Log(strFileName, "Unnamed object (id %d) at %p using \"%s\"", pvObject->iId, pvObject, strScriptName);
    }
    else
    {
        Log(strFileName, "Unnamed object (id %d) at %p no script attached", pvObject->iId, pvObject);
    }

    Log(strFileName, "Node %d, dnode %d, ai_type %d, ai_mode %d, ai_delay %d, ai_length %d, ai_var1 %d, ai_var2 %d",
        pvObject->iNodeIndex, pvObject->iDestinationNodeIndex, pvObject->bAiType, pvObject->bAiMode,
        pvObject->bAiDelay, pvObject->iAiLength, pvObject->iAiVariable1, pvObject->iAiVariable2);
    Log(strFileName, "Handle %d, frame %d, static %d", pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->b3DArtObject);
    PopLogMode();

    return TRUE;
}
