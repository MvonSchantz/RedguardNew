
#include "redguard.h"
#include "idebug.h"

#include "3dobjman.h"
#include "andyvid.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "disk.h"
#include "fileio.h"
#include "flags.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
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

// Address: 0x00200A5C
#define IDEBUG_LINE_LENGTH 0x1F5

// Address: 0x001A6F81
DebugConsoleState1A6F81 perhaps_recDebugConsoleState1A6F81;

// Address: 0x00200A5C
static char strConsoleLine[IDEBUG_LINE_LENGTH];

// Address: 0x000BE8F6
int DebugConsolePrint(const char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    int iResult = 0;

    if (perhaps_recDebugConsoleState1A6F81.bOutput == 0)
    {
        return 0;
    }

    va_start(arguments, strFormat);
    memset(strConsoleLine, 0, IDEBUG_LINE_LENGTH);
    vsprintf(strConsoleLine, strFormat, arguments);
    va_end(arguments);

    iResult = incomplete_WriteConsoleLine(200, strConsoleLine, -1, IDEBUG_LINE_LENGTH - 1);

    if (perhaps_recDebugConsoleState1A6F81.iWaiting != 0)
    {
        for (;;)
        {
            iResult = incomplete_PollConsole(1);

            if (perhaps_recDebugConsoleState1A6F81.iBusy == 0)
            {
                break;
            }

            if (perhaps_recDebugConsoleState1A6F81.iBreak != 0)
            {
                perhaps_recDebugConsoleState1A6F81.iBreak = 0;

                break;
            }
        }
    }

    return iResult;
}

// Address: 0x000F7AF8
// Address: 0x001A88F8
int incomplete_WriteConsoleLine(int iCommand, char *strLine, int iClient, int iWidth)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iCommand;
    (void)strLine;
    (void)iClient;
    (void)iWidth;

    return 0;
}

// Address: 0x000F7E14
// Address: 0x000F8F5C
int incomplete_PollConsole(int iSendPending)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iSendPending;

    return 0;
}

// Address: 0x000BE79C
int incomplete_OpenIpxGateway(int iFlags, int iRefresh)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iFlags;
    (void)iRefresh;
    return 0;
}

// Address: 0x000BE847
void CloseIpxGateway(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (perhaps_recDebugConsoleState1A6F81.bOutput != 0)
    {
        incomplete_IPXCloseGateway();
        perhaps_recDebugConsoleState1A6F81.bOutput = 0;
    }
}

// Address: 0x000F7600
void incomplete_IPXCloseGateway(void)
{
    LOG_INCOMPLETE_FUNCTION()

}

