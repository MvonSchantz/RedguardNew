#ifndef CONTROL_H
#define CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif


#define CONTROL_COMMAND_UP 0
#define CONTROL_COMMAND_DOWN 1
#define CONTROL_COMMAND_LEFT 2
#define CONTROL_COMMAND_RIGHT 3
#define CONTROL_COMMAND_KEY_A 4
#define CONTROL_COMMAND_KEY_B 5
#define CONTROL_COMMAND_KEY_C 6
#define CONTROL_COMMAND_KEY_D 7
#define CONTROL_COMMAND_COUNT 8

#define KEY_CODE_3 4
#define KEY_CODE_4 5
#define KEY_CODE_F6 0x40
#define KEY_CODE_F7 0x41
#define KEY_CODE_F8 0x42
#define KEY_CODE_F9 0x43
#define KEY_CODE_F10 0x44
#define KEY_CODE_NUMLOCK 0x45

extern int iCyrusTapTime;  // Address: 0x001A20CE
extern int cCyrusMouseTurn;  // Address: 0x001A20E2
extern int iCyrusJoyTolerance;  // Address: 0x001A20E7
extern int iCyrusTurnSpeed;  // Address: 0x001A20EB
extern int iCyrusTurnMaxSpeed;  // Address: 0x001A20EF
extern int bJoystickFlag1A20E3;  // Address: 0x001A20E3

// Address: 0x002056C0
#pragma pack(push, 1)
typedef struct InputState2056C0
{
    int16_t wMouseRelease1;  // 0x00
    int16_t wMouseRelease2;  // 0x02
    ShortPointXY recMouse;  // 0x04
    int16_t wButton1;  // 0x08
    int16_t wButton2;  // 0x0A
    int16_t wButton3;  // 0x0C
    int16_t wButton4;  // 0x0E
    int16_t wJoyLeft;  // 0x10
    int16_t wJoyRight;  // 0x12
    int16_t wJoyUp;  // 0x14
    int16_t wJoyDown;  // 0x16
    ShortPointXY recJoy;  // 0x18
    int16_t rgButtonEdge[10];  // 0x1C
} InputState2056C0;
#pragma pack(pop)

RECORD_SIZE_CHECK(InputState2056C0Size, InputState2056C0, 0x30, 0x30);


// Address: 0x001AF230
#pragma pack(push, 1)
typedef struct JoystickState1AF230
{
    IntPointYX recLast;  // 0x00
    IntPointYX recDelta;  // 0x08
    IntPointYX recPosition;  // 0x10
    int iButton4;  // 0x18
    int iButton2;  // 0x1C
    int iButton3;  // 0x20
    int iButton1;  // 0x24
    IntPointYX recCenter;  // 0x28
} JoystickState1AF230;
#pragma pack(pop)

RECORD_SIZE_CHECK(JoystickState1AF230Size, JoystickState1AF230, 0x30, 0x30);

extern JoystickState1AF230 recJoystickState1AF230;

#define JOYSTICK_AXIS_LOOP_SEED 6144

// Address: 0x00170020
#pragma pack(push, 1)
typedef struct JoystickAxisReadout
{
    int iAxisLoopSeed;  // 0x00
    int iUnknown170024;  // 0x04
    short wAxisXCount;  // 0x08
    short iUnknown17002A;  // 0x0A
    short wAxisYCount;  // 0x0C
    short iUnknown17002E;  // 0x0E
} JoystickAxisReadout;
#pragma pack(pop)

RECORD_SIZE_CHECK(JoystickAxisReadoutSize, JoystickAxisReadout, 0x10, 0x10);

extern JoystickAxisReadout recJoystickAxisReadout170020;

// Address: 0x001A59DF
extern int bInputDeviceDriverOpen1A59DF;

// Address: 0x00024C10
void PollInputDevice(void);

// Address: 0x0002B421
void ReadMousePosition();

// Address: 0x003F0013
unsigned int ReadJoystickAxes(void);

// Address: 0x003F009A
int ReadJoystickButtons(void);

// Address: 0x00082C98
void incomplete_ReadJoystickAxesFromDriver(void);

// Address: 0x00082B05
void incomplete_PollInputDeviceDriver(void);

// Address: 0x003F0000
void SetJoystickAxisLoopSeed(void);

// Address: 0x00024BD4
void ResetJoystickCenter();

// Address: 0x001AF260
typedef struct ControlKeys1AF260
{
    int iLeft;  // 0x00
    int iForward;  // 0x04
    int iRight;  // 0x08
    int iBackward;  // 0x0C
    int iCommandKeyDState;  // 0x10
    int iCommandKeyAState;  // 0x14
    int iCommandKeyBState;  // 0x18
    int iCommandKeyCState;  // 0x1C
} ControlKeys1AF260;

extern ControlKeys1AF260 recControlKeys1AF260;

// Address: 0x001A206A
typedef struct ModifierKeyState1A206A
{
    int rgReleaseFrames[CONTROL_COMMAND_COUNT];  // 0x00
    int rgTapCount[CONTROL_COMMAND_COUNT];  // 0x20
    int rgPressFlag[CONTROL_COMMAND_COUNT];  // 0x40
    int iTapCommandMask;  // 0x60, 0x40
} ModifierKeyState1A206A;

RECORD_SIZE_CHECK(ModifierKeyState1A206ASize, ModifierKeyState1A206A, 0x64, 0x64);

extern ModifierKeyState1A206A recModifierKeyState1A206A;

// Address: 0x001A20D2
typedef struct ControlKeyPair
{
    unsigned char bPrimaryKey;  // 0x00
    unsigned char bSecondaryKey;  // 0x01
} ControlKeyPair;

// Address: 0x001A20D2
extern ControlKeyPair rgControlKeys1A20D2[CONTROL_COMMAND_COUNT];

// Address: 0x00024ECE
void PollJoystickButtons(void);

// Address: 0x00024AFA
int IsHoldingSameModifierKey(int iCommandKeyAState, int iCommandKeyBState, int iCommandKeyCState, int iCommandKeyDState);

// Address: 0x00024FE2
int IsCommandKeyTapCount(unsigned int iKeyCode, int iTapCount, int bClearTap, int iCombatDebugValue2);

// Address: 0x000243A5
int ReadMovementKeys(void);

// Address: 0x0002464C
int ReadModifierKeys(void);



#ifdef __cplusplus
}
#endif

#endif
