
#include "redguard.h"
#include "mouse.h"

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

// Address: 0x001B978E
short iMouseX;

// Address: 0x001B9788
short iMouseY;

// Address: 0x001B9792
short wMouseMoveX;

// Address: 0x001B9790
short wMouseMoveY;

// Address: 0x001B9782
short wMouseMoveXLast;

// Address: 0x001B9780
short wMouseMoveYLast;

// Address: 0x001B978A
short iMouseXLast;

// Address: 0x001B9784
short iMouseYLast;

// Address: 0x001B9786
short wMouseCursorX1B9786;

// Address: 0x001B978C
short wMouseCursorY1B978C;

// Address: 0x001B9794
char bMousePointerRestoreRequest1B9794;

// Address: 0x001A3264
int bMouseDetectedAndSetup;

// Address: 0x001A3260
int bMousePositionChanged1A3260;

// Address: 0x001A326C
int iMousePointerShape1A326C;

// Address: 0x001A3270
int iMouseLeftButtonPressed1A3270;

// Address: 0x001A3274
int iMouseRightButtonPressed1A3274;

// Address: 0x001A3278
int bMouseLeftPressEdge1A3278;

// Address: 0x001A327C
int bMouseRightPressEdge1A327C;

// Address: 0x001A3280
int iMouseLeftButtonPressedLast1A3280;

// Address: 0x001A3284
int iMouseRightButtonPressedLast1A3284;

// Address: 0x001A3288
int bMouseLeftReleaseEdge1A3288;

// Address: 0x001A328C
int bMouseRightReleaseEdge1A328C;

// Address: 0x001A3290
int iMouseTurnScale1A3290 = 2;

// Address: 0x001A3294
int bMousePointerBitmapsBuilt1A3294;

// Address: 0x001A3268
static int iMousePointerShown1A3268;

// Address: 0x001B9750
// Address: 0x001B9650
MousePointerRecord *rgpMousePointerBitmaps1B9650[64];

// Address: 0x002023B8
unsigned char rgbPointerPalette2023B8[768];

union REGS regs;

// Address: 0x001B976C
struct SREGS segregs;

// Address: 0x0002B245
void ShowMousePointer(int iShape)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bMouseDetectedAndSetup != FALSE)
    {
        iMousePointerShape1A326C = iShape;
        iMousePointerShown1A3268 = TRUE;
    }
}

// Address: 0x0002B2D9
int DetectMouse(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

    Log("STARTUP.LOG", "DetectMouse() Entry");
    if (bMouseDetectedAndSetup == TRUE)
    {
        Log("STARTUP.LOG", "DetectMouse() Mouse already detected and set up, finished");
        iResult = 1;
    }
    else
    {
        if (gsPcCapsStructure.bMouseDriverPresent != 0)
        {
            Log("STARTUP.LOG", "DetectMouse() PcCaps has already detected the mouse");
            bMouseDetectedAndSetup = TRUE;
        }
        else
        {
            Log("STARTUP.LOG", "DetectMouse() Using int 0x33 to detect a driver");
            segread(&segregs);
            regs.w.ax = 0;
            int386x(0x33, &regs, &regs, &segregs);
            bMouseDetectedAndSetup = TRUE;
        }
        if (bMouseDetectedAndSetup == TRUE)
        {
            Log("STARTUP.LOG", "DetectMouse() Using int 0x33 to hide the mouse pointer");
            segread(&segregs);
            regs.w.ax = 2;
            int386x(0x33, &regs, &regs, &segregs);
            iMousePointerShown1A3268 = 0;
            SetMouse(0, 0);
        }
        Log("STARTUP.LOG", "DetectMouse() Finished, returning %d", bMouseDetectedAndSetup);
        iResult = bMouseDetectedAndSetup;
    }
    return iResult;
}

// Address: 0x0002B796
void SetMouse(short iX, short iY)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("STARTUP.LOG", "SetMouse( %d, %d ) Entry", (int)iX, (int)iY);
    if (bMouseDetectedAndSetup == FALSE)
    {
        Log("STARTUP.LOG", "SetMouse( %d, %d ) Finished, mouse is not active", (int)iX, (int)iY);
    }
    else
    {
        Log("STARTUP.LOG", "SetMouse( %d, %d ) Using int 0x33 to set the mouse's xco and yco", (int)iX, (int)iY);
        segread(&segregs);
        regs.w.ax = 4;
        regs.w.cx = iX + iX;
        regs.w.dx = iY;
        int386x(0x33, &regs, &regs, &segregs);
        iMouseX = iX;
        iMouseY = iY;
        Log("STARTUP.LOG", "SetMouse( %d, %d ) Finished", (int)iX, (int)iY);
    }
}

// Address: 0x0002B8FA
int BuildMousePointerBitmapTable(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    MousePointerRecord *pvPointer;
    BitmapEntry *pvEntry;
    char *rgbScanData;
    int iEntryIndex;
    int iClearIndex;
    int iRowCount;
    int iColumnIndex;

    ReleaseMousePointerBitmapTable();

    for (iClearIndex = 0; iClearIndex < 64; ++iClearIndex)
    {
        rgpMousePointerBitmaps1B9650[iClearIndex] = NULL;
    }

    pvEntry = OpenBitmap(strFileName, rgbPointerPalette2023B8);

    for (iEntryIndex = 0; (pvEntry->iTotalBitmaps - 1) / 2 > iEntryIndex; ++iEntryIndex)
    {
        pvPointer = (MousePointerRecord *)AllocateMemoryChecked(sizeof(MousePointerRecord), 0);
        rgpMousePointerBitmaps1B9650[iEntryIndex] = pvPointer;
        pvPointer->pvDataEntry = NULL;
        pvPointer->dwOffset0D = 0;
        pvPointer->bBuilt = TRUE;
        pvPointer->pvBlitEntry = pvEntry;
        pvEntry = pvEntry->pNext;
        pvPointer->pvDataEntry = pvEntry;

        rgbScanData = (char *)pvEntry->rgpiBitmapData;
        for (iRowCount = 0; pvEntry->wHeight > iRowCount; ++iRowCount)
        {
            for (iColumnIndex = 0; pvEntry->wWidth > iColumnIndex; ++iColumnIndex)
            {
                if (*rgbScanData++ == 16)
                {
                    pvPointer->recHotspot.wX = (short)iColumnIndex;
                    pvPointer->recHotspot.wY = (short)iRowCount;
                }
            }
        }

        pvEntry = pvEntry->pNext;
    }

    bMousePointerBitmapsBuilt1A3294 = TRUE;

    return (pvEntry->iTotalBitmaps - 1) / 2;
}

// Address: 0x0002BA88
void ReleaseMousePointerBitmapTable()
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    if (bMousePointerBitmapsBuilt1A3294 != FALSE)
    {
        if (rgpMousePointerBitmaps1B9650[0] != NULL)
        {
            FreeLinkedChain(rgpMousePointerBitmaps1B9650[0]->pvBlitEntry);
        }

        for (i = 0; i < 64; i++)
        {
            if (rgpMousePointerBitmaps1B9650[i] != NULL)
            {
                FreeMemory((char *)rgpMousePointerBitmaps1B9650[i]);
                rgpMousePointerBitmaps1B9650[i] = NULL;
            }
        }

        bMousePointerBitmapsBuilt1A3294 = FALSE;
    }
}

// Address: 0x0002BB15
void DrawMouseCursor()
{
    LOG_INCOMPLETE_FUNCTION()

    MousePointerRecord *pvPointer;

    if (bMousePointerBitmapsBuilt1A3294 != FALSE)
    {
        if (bMousePointerRestoreRequest1B9794 != FALSE)
        {
            ShowMousePointer(2);
        }
        if (bMouseDetectedAndSetup != FALSE && iMousePointerShown1A3268 != FALSE)
        {
            if (iMousePointerShape1A326C <= 64)
            {
                pvPointer = rgpMousePointerBitmaps1B9650[iMousePointerShape1A326C];
                if (pvPointer != NULL)
                {
                    wMouseCursorX1B9786 = iMouseX;
                    wMouseCursorY1B978C = iMouseY;
                    BlitBitmap((int16_t)(wMouseCursorX1B9786 - pvPointer->recHotspot.wX),
                               (int16_t)(wMouseCursorY1B978C - pvPointer->recHotspot.wY),
                               pvPointer->pvBlitEntry);
                }
            }
        }
    }
}

// Address: 0x0002D2BD
int OpenMousePointerBitmaps()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPointerFile;

    strPointerFile = ReadIniFileString("system.ini", "system", "pointers");
    BuildMousePointerBitmapTable(strPointerFile);
    ShowMousePointer(0);
    BuildTextColorIndex();
    return 1;
}
