
#include "redguard.h"
#include "keyboard.h"
#include "control.h"
#include "main.h"

#include <conio.h>
#include <ctype.h>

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
#include "DosEmulation.h"
#include "KeyboardEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

// Address: 0x002057D0
unsigned char byte_2057D0;

// Address: 0x002057D2
unsigned char byte_2057D2;

// Address: 0x001A79A0
int16_t wKeyArrayMode1A79A0;

// Address: 0x001A79A2
unsigned char byte_1A79A2;

// Address: 0x001A79AE
unsigned char bCapsLockState1A79AE;

// Address: 0x001A79AF
unsigned char bScrollLockState1A79AF;

// Address: 0x001A79B0
unsigned char bNumLockState1A79B0;


// Address: 0x001A79A8
unsigned char bAltKeyState1A79A8;

// Address: 0x001A79A9
unsigned char bShiftKeyState1A79A9;

// Address: 0x001A79AA
unsigned char bControlKeyState1A79AA;

// Address: 0x002052C0
KeyboardTableEntry rgKeyboardTable[KEYBOARD_TABLE_ENTRY_COUNT];

// Address: 0x001A77BC
static const KeyboardTableEntry rgKeyboardTable1A77BC[81] =
{
    {  30,  97,  65 },
    {  48,  98,  66 },
    {  46,  99,  67 },
    {  32, 100,  68 },
    {  18, 101,  69 },
    {  33, 102,  70 },
    {  34, 103,  71 },
    {  35, 104,  72 },
    {  23, 105,  73 },
    {  36, 106,  74 },
    {  37, 107,  75 },
    {  38, 108,  76 },
    {  50, 109,  77 },
    {  49, 110,  78 },
    {  24, 111,  79 },
    {  25, 112,  80 },
    {  16, 113,  81 },
    {  19, 114,  82 },
    {  31, 115,  83 },
    {  20, 116,  84 },
    {  22, 117,  85 },
    {  47, 118,  86 },
    {  17, 119,  87 },
    {  45, 120,  88 },
    {  21, 121,  89 },
    {  44, 122,  90 },
    {   2,  49,  33 },
    {   3,  50,  34 },
    {   4,  51, 156 },
    {   5,  52,  36 },
    {   6,  53,  37 },
    {   7,  54,  94 },
    {   8,  55,  38 },
    {   9,  56,  42 },
    {  10,  57,  40 },
    {  11,  48,  41 },
    {   3,  50,  34 },
    {  26,  91, 123 },
    {  27,  93, 125 },
    {  39,  59,  58 },
    {  53,  47,  63 },
    {  86,  92, 124 },
    {  41,  96, 170 },
    {  43,  35, 126 },
    {   1,   1,   1 },
    {  13,  61,  43 },
    {  13,  61,  43 },
    {  12,  45,  95 },
    {  12,  45,  95 },
    {  57,  32,  32 },
    {  51,  44,  60 },
    {  52,  46,  62 },
    {  43,  35, 126 },
    {  43,  35, 126 },
    {  40,  39,  64 },
    {  28,  10,  11 },
    {  15,   9,  13 },
    {  14,   8,   8 },
    {  82, 176, 176 },
    {  83, 177, 177 },
    {  71, 178, 178 },
    {  79, 179, 179 },
    {  73, 180, 180 },
    {  81, 181, 181 },
    {  72, 182, 182 },
    {  80, 183, 183 },
    {  75, 184, 184 },
    {  77, 185, 185 },
    {  59, 186, 186 },
    {  60, 187, 187 },
    {  61, 188, 188 },
    {  62, 189, 189 },
    {  63, 190, 190 },
    {  64, 191, 191 },
    {  65, 192, 192 },
    {  66, 193, 193 },
    {  67, 194, 194 },
    {  68, 195, 195 },
    {  87, 196, 196 },
    {  88, 197, 197 },
    {   0,   0,   0 }
};

// Address: 0x001A78AF
static const KeyboardTableEntry rgKeyboardTable1A78AF[80] =
{
    {  30,  97,  65 },
    {  48,  98,  66 },
    {  46,  99,  67 },
    {  32, 100,  68 },
    {  18, 101,  69 },
    {  33, 102,  70 },
    {  34, 103,  71 },
    {  35, 104,  72 },
    {  23, 105,  73 },
    {  36, 106,  74 },
    {  37, 107,  75 },
    {  38, 108,  76 },
    {  50, 109,  77 },
    {  49, 110,  78 },
    {  24, 111,  79 },
    {  25, 112,  80 },
    {  16, 113,  81 },
    {  19, 114,  82 },
    {  31, 115,  83 },
    {  20, 116,  84 },
    {  22, 117,  85 },
    {  47, 118,  86 },
    {  17, 119,  87 },
    {  45, 120,  88 },
    {  21, 121,  89 },
    {  44, 122,  90 },
    {   2,  49,  33 },
    {   3,  50,  64 },
    {   4,  51,  35 },
    {   5,  52,  36 },
    {   6,  53,  37 },
    {   7,  54,  94 },
    {   8,  55,  38 },
    {   9,  56,  42 },
    {  10,  57,  40 },
    {  11,  48,  41 },
    {  40,  39,  34 },
    {  26,  91, 123 },
    {  27,  93, 125 },
    {  39,  59,  58 },
    {  53,  47,  63 },
    {  43,  92, 124 },
    {  41,  96, 126 },
    {  41,  96, 126 },
    {   1,   1,   1 },
    {  13,  61,  43 },
    {  13,  61,  43 },
    {  12,  45,  95 },
    {  12,  45,  95 },
    {  57,  32,  32 },
    {  51,  44,  60 },
    {  52,  46,  62 },
    {   4,  51,  35 },
    {   3,  50,  64 },
    {  28,  10,  11 },
    {  14,   9,  13 },
    {  14,   8,   8 },
    {  82, 176, 176 },
    {  83, 177, 177 },
    {  71, 178, 178 },
    {  79, 179, 179 },
    {  73, 180, 180 },
    {  81, 181, 181 },
    {  72, 182, 182 },
    {  80, 183, 183 },
    {  75, 184, 184 },
    {  77, 185, 185 },
    {  59, 186, 186 },
    {  60, 187, 187 },
    {  61, 188, 188 },
    {  62, 189, 189 },
    {  63, 190, 190 },
    {  64, 191, 191 },
    {  65, 192, 192 },
    {  66, 193, 193 },
    {  67, 194, 194 },
    {  68, 195, 195 },
    {  87, 196, 196 },
    {  88, 197, 197 },
    {   0,   0,   0 }
};

// Address: 0x000D764C
void ClearKeyState(void)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iKey = 0; iKey < KEY_STATE_COUNT; iKey++)
    {
        recKeyboardData2055C0.rgKeyState[iKey] = 0;
    }

    byte_2057D0 = 0;
    byte_2057D2 = 0;
    byte_1A79A2 = 0;
    bKeyboardDataFlag1A79AB = FALSE;
}

// Address: 0x003F058F
void FlushKeyboardControllerBuffer(void)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    Keyboard_DrainReadings();
#endif
}

// Address: 0x000D7688
int ReadKeyboardState(void)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    Keyboard_Pump();
#endif

    bAltKeyState1A79A8 = 0;
    bControlKeyState1A79AA = 0;
    bShiftKeyState1A79A9 = FALSE;

    if (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0)
    {
        bShiftKeyState1A79A9 = TRUE;

        return 0;
    }

    if (recKeyboardData2055C0.rgKeyState[29] != 0)
    {
        bControlKeyState1A79AA = 1;

        return 0;
    }

    bAltKeyState1A79A8 = recKeyboardData2055C0.rgKeyState[56] != 0;

    return 0;
}

// Address: 0x000D76E8
char TranslateScanCode(int iScanCode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iEntry = 0;

    while (rgKeyboardTable[iEntry].bScanCode != 0)
    {
        if (iScanCode == rgKeyboardTable[iEntry].bScanCode)
        {
            unsigned char bCharacter = (bShiftKeyState1A79A9 != FALSE) ? rgKeyboardTable[iEntry].bShiftedCharacter : rgKeyboardTable[iEntry].bCharacter;

            if (bCapsLockState1A79AE == 0)
            {
                return (char)bCharacter;
            }

            if (bShiftKeyState1A79A9 != FALSE)
            {
                return (char)tolower(bCharacter);
            }

            return (char)toupper(bCharacter);
        }

        iEntry++;
    }

    return 0;
}

// Address: 0x000D7780
int GetScanCodeForCharacter(char chCharacter)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iEntry = 0; rgKeyboardTable[iEntry].bScanCode != 0; iEntry++)
    {
        if ((unsigned char)chCharacter == rgKeyboardTable[iEntry].bCharacter
            || (unsigned char)chCharacter == rgKeyboardTable[iEntry].bShiftedCharacter)
        {
            return rgKeyboardTable[iEntry].bScanCode;
        }
    }

    return 0;
}

// Address: 0x000D77C4
int PeekScanCode(void)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    Keyboard_Pump();
#endif

    if (wKeyArrayMode1A79A0 != 0)
    {
        for (int iKey = 0; iKey < KEY_STATE_COUNT; iKey++)
        {
            if (iKey != 42 && iKey != 54 && iKey != 56 && iKey != 29 && recKeyboardData2055C0.rgKeyState[iKey] != 0)
            {
                return iKey;
            }
        }

        return bKeyboardDataFlag1A79AB != FALSE;
    }

    return GetScanCodeForCharacter((char)getch());
}

// Address: 0x000D7820
int ReadScanCode(int iKeyState)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    Keyboard_Pump();
#endif

    if (wKeyArrayMode1A79A0 != 0)
    {
        for (int iKey = 0; iKey < KEY_STATE_COUNT; iKey++)
        {
            if (iKey != 42 && iKey != 54 && iKey != 56 && iKey != 29 && recKeyboardData2055C0.rgKeyState[iKey] != 0)
            {
                recKeyboardData2055C0.rgKeyState[iKey] = 0;
                return iKey;
            }
        }

        return bKeyboardDataFlag1A79AB != FALSE;
    }

    return GetScanCodeForCharacter((char)getch());
}

// Address: 0x00028E0B
int WaitForKeyOrButton(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iKey;

    ClearKeyState();

    do
    {
        delay(50);
        iKey = PeekScanCode();

        if (iKey != 0)
        {
            break;
        }

        ReadMousePosition();
        PollInputDevice();

        if (recKeyboardData2055C0.recInputState.wMouseRelease1 != 0)
        {
            iKey = 128;
        }
        else if (recKeyboardData2055C0.recInputState.wMouseRelease2 != 0)
        {
            iKey = 129;
        }
        else if (recKeyboardData2055C0.recInputState.wButton1 != 0)
        {
            iKey = 132;
        }
        else if (recKeyboardData2055C0.recInputState.wButton2 != 0)
        {
            iKey = 133;
        }
        else if (recKeyboardData2055C0.recInputState.wButton3 != 0)
        {
            iKey = 134;
        }
        else if (recKeyboardData2055C0.recInputState.wButton4 != 0)
        {
            iKey = 135;
        }
    }
    while (iKey == 0);

    return iKey;
}

// Address: 0x001A79B1
static unsigned char bKeyboardInterruptTimerHandler1A79B1;

// Address: 0x001A79A4
static unsigned int dwKeyboardFlags1A79A4;

// Address: 0x000D7230
int TakeOverKeyboardInterrupt(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    const KeyboardTableEntry *ptSource;
    void *pvVector;
    KeyboardStateBlock recKeyStateBlock;
    int iEntry;
    int iKeyState;

    if (wKeyArrayMode1A79A0 != 0)
    {
        return iFlags;
    }

    wKeyArrayMode1A79A0 = KEY_ARRAY_MODE_KEY_ARRAY;
    LockDiskWindow(recKeyboardData2055C0.rgKeyState, KEY_STATE_WINDOW_SIZE);
    LockDiskWindow((void *)(uintptr_t)&incomplete_KeyboardInterruptHandler,
                   (int)((uintptr_t)&ClearKeyState - (uintptr_t)&incomplete_KeyboardInterruptHandler));

    switch (iFlags & KEYBOARD_LAYOUT_MASK)
    {
    case 1:
    case 3:
        ptSource = rgKeyboardTable1A78AF;
        break;
    case 0:
    case 2:
    default:
        ptSource = rgKeyboardTable1A77BC;
        break;
    }

    memset(rgKeyboardTable, 0, sizeof(rgKeyboardTable));
    for (iEntry = 0; ptSource->bScanCode != 0 && iEntry < KEYBOARD_TABLE_ENTRY_COUNT; iEntry++)
    {
        rgKeyboardTable[iEntry].bScanCode = ptSource->bScanCode;
        rgKeyboardTable[iEntry].bCharacter = ptSource->bCharacter;
        rgKeyboardTable[iEntry].bShiftedCharacter = ptSource->bShiftedCharacter;
        ptSource++;
    }

    pvVector = _dos_getvect(KEYBOARD_INTERRUPT_NUMBER);
    recKeyboardInterruptVector2057CA.ptrOffset = (uintptr_t)pvVector;
    recKeyboardInterruptVector2057CA.wSegment = 0;

#if defined(PORTED)
    Keyboard_Initialize();
    recKeyStateBlock.pKeyState = recKeyboardData2055C0.rgKeyState;
    recKeyStateBlock.iKeyStateCount = KEY_STATE_COUNT;
    recKeyStateBlock.iKeyStateBaseIndex = 0;
    recKeyStateBlock.pbCapsLockState = &bCapsLockState1A79AE;
    recKeyStateBlock.pbScrollLockState = &bScrollLockState1A79AF;
    recKeyStateBlock.pbNumLockState = &bNumLockState1A79B0;
    recKeyStateBlock.pbLastScanCode = &byte_2057D0;
    Keyboard_Attach(&recKeyStateBlock);
#endif

    if ((iFlags & KEYBOARD_FLAG_TIMER_HANDLER) != 0)
    {
        bKeyboardInterruptTimerHandler1A79B1 = TRUE;
    }
    else
    {
        bKeyboardInterruptTimerHandler1A79B1 = FALSE;
    }

    dwKeyboardFlags1A79A4 = (unsigned int)iFlags;
    bAltKeyState1A79A8 = 0;
    bShiftKeyState1A79A9 = FALSE;
    bControlKeyState1A79AA = 0;
    if ((iFlags & KEYBOARD_FLAG_CAPS_LOCK_STATE) != 0)
    {
        bCapsLockState1A79AE = Dos_GetBiosShiftFlags() & DOS_SHIFT_FLAG_NUM_LOCK;
    }
    else
    {
        bCapsLockState1A79AE = 0;
    }
    if ((iFlags & KEYBOARD_FLAG_SCROLL_LOCK_STATE) != 0)
    {
        bScrollLockState1A79AF = Dos_GetBiosShiftFlags() & DOS_SHIFT_FLAG_INSERT;
    }
    else
    {
        bScrollLockState1A79AF = 0;
    }
    if ((iFlags & KEYBOARD_FLAG_NUM_LOCK_STATE) != 0)
    {
        bNumLockState1A79B0 = Dos_GetBiosShiftFlags() & DOS_SHIFT_FLAG_CAPS_LOCK;
    }
    else
    {
        bNumLockState1A79B0 = 0;
    }

    for (iKeyState = 0; iKeyState < KEY_STATE_COUNT; iKeyState++)
    {
        recKeyboardData2055C0.rgKeyState[iKeyState] = 0;
    }
    byte_2057D0 = 0;
    byte_2057D2 = 0;
    byte_1A79A2 = 0;
    bKeyboardDataFlag1A79AB = FALSE;

    return iKeyState;
}

// Address: 0x001A79AB
unsigned char bKeyboardDataFlag1A79AB;

// Address: 0x002057CA
KeyboardInterruptVector2057CA recKeyboardInterruptVector2057CA;

// Address: 0x000D7434
void incomplete_KeyboardInterruptHandler(void)
{
    LOG_INCOMPLETE_FUNCTION()

}

// Address: 0x000D74A8
void incomplete_KeyboardInterruptTimerHandler(void)
{
    LOG_INCOMPLETE_FUNCTION()

}

// Address: 0x000D73EC
// Address: 0x000D73EC
int RestoreKeyboardInterrupt(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (wKeyArrayMode1A79A0 != 0)
    {
        wKeyArrayMode1A79A0 = 0;

        _dos_setvect(KEYBOARD_INTERRUPT_NUMBER, (void *)(uintptr_t)recKeyboardInterruptVector2057CA.ptrOffset);

#if defined(PORTED)
        Keyboard_Detach();
        Keyboard_Shutdown();
#endif

        iResult = UnlockDiskWindow(recKeyboardData2055C0.rgKeyState);
        iResult = UnlockDiskWindow((void *)(uintptr_t)&incomplete_KeyboardInterruptHandler);
    }

    return iResult;
}

