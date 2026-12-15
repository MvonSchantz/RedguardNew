#ifndef KEYBOARD_H
#define KEYBOARD_H

#ifdef __cplusplus
extern "C" {
#endif


#pragma pack(push, 1)
typedef struct KeyboardTableEntry
{
    unsigned char bScanCode;  // 0x00
    unsigned char bCharacter;  // 0x01
    unsigned char bShiftedCharacter;  // 0x02
} KeyboardTableEntry;
#pragma pack(pop)

RECORD_SIZE_CHECK(KeyboardTableEntrySize, KeyboardTableEntry, 3, 3);

#define KEYBOARD_TABLE_ENTRY_COUNT 256

// Address: 0x002052C0
extern KeyboardTableEntry rgKeyboardTable[KEYBOARD_TABLE_ENTRY_COUNT];

// Address: 0x000D7688
int ReadKeyboardState(void);

// Address: 0x000D7820
int ReadScanCode(int iKeyState);

// Address: 0x000D77C4
int PeekScanCode(void);

// Address: 0x003F058F
void FlushKeyboardControllerBuffer(void);

#define KEY_SCAN_CONTROL_LEFT 29
#define KEY_SCAN_SHIFT_LEFT 42
#define KEY_SCAN_SHIFT_RIGHT 54
#define KEY_SCAN_ALT_LEFT 56

// Address: 0x000D7780
int GetScanCodeForCharacter(char chCharacter);

// Address: 0x000D76E8
char TranslateScanCode(int iScanCode);

// Address: 0x000D764C
void ClearKeyState(void);

// Address: 0x00028E0B
int WaitForKeyOrButton(void);

// Address: 0x002057D0
extern unsigned char byte_2057D0;

// Address: 0x002057D2
extern unsigned char byte_2057D2;

// Address: 0x001A79A0
extern int16_t wKeyArrayMode1A79A0;

// Address: 0x001A79A2
extern unsigned char byte_1A79A2;

// Address: 0x001A79AE
extern unsigned char bCapsLockState1A79AE;

// Address: 0x001A79AF
extern unsigned char bScrollLockState1A79AF;

// Address: 0x001A79B0
extern unsigned char bNumLockState1A79B0;

#define KEY_STATE_COUNT 127



// Address: 0x001A79A8
extern unsigned char bAltKeyState1A79A8;

// Address: 0x001A79A9
extern unsigned char bShiftKeyState1A79A9;

// Address: 0x001A79AA
extern unsigned char bControlKeyState1A79AA;

#define KEY_ARRAY_MODE_KEY_ARRAY 2

#define KEY_STATE_WINDOW_SIZE 0x100

#define KEYBOARD_LAYOUT_MASK           0x0000000F
#define KEYBOARD_FLAG_TIMER_HANDLER    0x10000000
#define KEYBOARD_FLAG_NUM_LOCK_STATE   0x20000000
#define KEYBOARD_FLAG_SCROLL_LOCK_STATE 0x40000000
#define KEYBOARD_FLAG_CAPS_LOCK_STATE  0x80000000

// Address: 0x000D7230
int TakeOverKeyboardInterrupt(int iFlags);

#define KEYBOARD_INTERRUPT_NUMBER 9

// Address: 0x002057CA
typedef struct KeyboardInterruptVector2057CA
{
    uintptr_t ptrOffset;  // 0x00
    unsigned short wSegment;  // 0x04
} KeyboardInterruptVector2057CA;

// Address: 0x002057CA
extern KeyboardInterruptVector2057CA recKeyboardInterruptVector2057CA;

// Address: 0x000D7434
void incomplete_KeyboardInterruptHandler(void);

// Address: 0x000D74A8
void incomplete_KeyboardInterruptTimerHandler(void);

// Address: 0x000D73EC
int RestoreKeyboardInterrupt(void);

// Address: 0x001A79AB
extern unsigned char bKeyboardDataFlag1A79AB;



#ifdef __cplusplus
}
#endif

#endif
