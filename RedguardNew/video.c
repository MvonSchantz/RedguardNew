
#include "redguard.h"
#include "video.h"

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

// Address: 0x0002EC4C
char *OpenVideoSubsystem(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvResult;

    if (bVideoSubsystemOpened1A32F4 != FALSE)
    {
        return (char *)(uintptr_t)iMode;
    }

    CloseVideoSystem();
    nop_B8FCB(atoi_(ReadIniFileString("system.ini", "xngine", "gfx_kbytes")) << 10);
    pvResult = Init3dfxSurface(iMode, 0);
    if (pvSaveGameText1A6DBF == NULL)
    {
        pvResult = (char *)AllocateMemory(307200);
        pvSaveGameText1A6DBF = pvResult;
    }
    bVideoSubsystemOpened1A32F4 = TRUE;

    return pvResult;
}

// Address: 0x001A32F4
int bVideoSubsystemOpened1A32F4;

// Address: 0x001A3300
int iVideoMode1A3300;

// Address: 0x001A331C
char *pv3dfxSurfaceBuffer1A331C;

// Address: 0x001A3318
char *pv3dfxScreenBuffer1A3318;

// Address: 0x001A3314
char *pv3dfxDrawBuffer1A3314;

