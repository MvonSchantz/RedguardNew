
#include "redguard.h"
#include "control.h"

#include "3dobjman.h"
#include "andyvid.h"
#include "animate.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "combat.h"
#include "compass.h"
#include "console.h"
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
#include "mouse.h"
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
#include "KeyboardEmulation.h"
#include "GamePortEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

extern union REGS regs;
extern struct SREGS segregs;

#if defined(_DEBUG)
#include <stdio.h>

static void WriteControlDiagnostic(const char* pstrLine)
{
    FILE* pFile = NULL;

    if (fopen_s(&pFile, "control_diagnostics.log", "a") != 0 || pFile == NULL)
    {
        return;
    }

    fputs(pstrLine, pFile);
    fclose(pFile);
}
#endif

// Address: 0x001A20CE
int iCyrusTapTime;

// Address: 0x001A20E2
int cCyrusMouseTurn;

// Address: 0x001A20E7
int iCyrusJoyTolerance = 32;

// Address: 0x001A20EB
int iCyrusTurnSpeed = 2;

// Address: 0x001A20EF
int iCyrusTurnMaxSpeed = 32;

// Address: 0x001A20E3
int bJoystickFlag1A20E3;

// Address: 0x001A59DF
int bInputDeviceDriverOpen1A59DF;

// Address: 0x001AF230
JoystickState1AF230 recJoystickState1AF230;

// Address: 0x00170020
JoystickAxisReadout recJoystickAxisReadout170020;

// Address: 0x00024C10
void PollInputDevice(void)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwAxes;
    int iButtons;

#if defined(_DEBUG)
    static int iDiagnosticLineCount = 0;
    char rgstrDiagnostic[160];

    if (iDiagnosticLineCount < 40)
    {
        iDiagnosticLineCount++;

        sprintf_s(rgstrDiagnostic, sizeof(rgstrDiagnostic),
                  "poll: joystick flag %d, center %d %d, position %d %d, delta %d %d\n",
                  bJoystickFlag1A20E3, recJoystickState1AF230.recCenter.iX, recJoystickState1AF230.recCenter.iY,
                  recJoystickState1AF230.recPosition.iX, recJoystickState1AF230.recPosition.iY,
                  recJoystickState1AF230.recDelta.iX, recJoystickState1AF230.recDelta.iY);
        WriteControlDiagnostic(rgstrDiagnostic);
    }
#endif

#if defined(PORTED)
    Keyboard_Pump();
#endif

    if (bJoystickFlag1A20E3 != FALSE)
    {
        recJoystickState1AF230.recLast.iX = recJoystickState1AF230.recPosition.iX;
        recJoystickState1AF230.recLast.iY = recJoystickState1AF230.recPosition.iY;

        dwAxes = ReadJoystickAxes();
        recJoystickState1AF230.recPosition.iX = (int)(dwAxes & 0xFFFF);
        recJoystickState1AF230.recPosition.iY = (int)(dwAxes >> 16);
        recJoystickState1AF230.recDelta.iX = recJoystickState1AF230.recLast.iX - recJoystickState1AF230.recPosition.iX;
        recJoystickState1AF230.recDelta.iY = recJoystickState1AF230.recLast.iY - recJoystickState1AF230.recPosition.iY;

        recKeyboardData2055C0.recInputState.recJoy.wX = (int16_t)recJoystickState1AF230.recDelta.iX;
        recKeyboardData2055C0.recInputState.recJoy.wY = (int16_t)recJoystickState1AF230.recDelta.iY;
        recKeyboardData2055C0.recInputState.wJoyLeft = recJoystickState1AF230.recCenter.iX - iCyrusJoyTolerance > recJoystickState1AF230.recPosition.iX;
        recKeyboardData2055C0.recInputState.wJoyRight = recJoystickState1AF230.recCenter.iX + iCyrusJoyTolerance < recJoystickState1AF230.recPosition.iX;
        recKeyboardData2055C0.recInputState.wJoyUp = recJoystickState1AF230.recCenter.iY - iCyrusJoyTolerance > recJoystickState1AF230.recPosition.iY;
        recKeyboardData2055C0.recInputState.wJoyDown = recJoystickState1AF230.recCenter.iY + iCyrusJoyTolerance < recJoystickState1AF230.recPosition.iY;

        iButtons = ReadJoystickButtons();
        recJoystickState1AF230.iButton1 = (iButtons & 1) != 0;
        recKeyboardData2055C0.recInputState.wButton1 = (int16_t)recJoystickState1AF230.iButton1;
        recJoystickState1AF230.iButton2 = (iButtons & 2) != 0;
        recKeyboardData2055C0.recInputState.wButton2 = (int16_t)recJoystickState1AF230.iButton2;
        recJoystickState1AF230.iButton3 = (iButtons & 4) != 0;
        recKeyboardData2055C0.recInputState.wButton3 = (int16_t)recJoystickState1AF230.iButton3;
        recJoystickState1AF230.iButton4 = (iButtons & 8) != 0;
        recKeyboardData2055C0.recInputState.wButton4 = (int16_t)recJoystickState1AF230.iButton4;
    }
    else
    {
        recJoystickState1AF230.iButton4 = 0;
        recJoystickState1AF230.iButton3 = 0;
        recJoystickState1AF230.iButton2 = 0;
        recJoystickState1AF230.iButton1 = 0;
        recJoystickState1AF230.recDelta.iY = 0;
        recJoystickState1AF230.recDelta.iX = 0;
        recKeyboardData2055C0.recInputState.wButton4 = 0;
        recKeyboardData2055C0.recInputState.wButton3 = 0;
        recKeyboardData2055C0.recInputState.wButton2 = 0;
        recKeyboardData2055C0.recInputState.wButton1 = 0;
        recKeyboardData2055C0.recInputState.wJoyDown = 0;
        recKeyboardData2055C0.recInputState.wJoyUp = 0;
        recKeyboardData2055C0.recInputState.wJoyRight = 0;
        recKeyboardData2055C0.recInputState.wJoyLeft = 0;
        recKeyboardData2055C0.recInputState.recJoy.wY = 0;
        recKeyboardData2055C0.recInputState.recJoy.wX = 0;

        if (bInputDeviceDriverOpen1A59DF == 1)
        {
            incomplete_ReadJoystickAxesFromDriver();
            incomplete_PollInputDeviceDriver();
        }
    }

}

// Address: 0x0002B421
void ReadMousePosition()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bMouseDetectedAndSetup != FALSE)
    {
        iMouseXLast = iMouseX;
        iMouseYLast = iMouseY;

        segread(&segregs);
        regs.w.ax = 0x0B;
        int386x(0x33, &regs, &regs, &segregs);
        wMouseMoveXLast = wMouseMoveX;
        wMouseMoveYLast = wMouseMoveY;
        wMouseMoveX = (short)regs.w.cx;
        wMouseMoveY = (short)regs.w.dx;

        switch (iMouseTurnScale1A3290)
        {
            case 0:
                wMouseMoveX = (short)(wMouseMoveX / 4);
                wMouseMoveY = (short)(wMouseMoveY / 4);
                break;
            case 1:
                wMouseMoveX = (short)(wMouseMoveX / 3);
                wMouseMoveY = (short)(wMouseMoveY / 3);
                break;
            case 2:
                wMouseMoveX = (short)(wMouseMoveX / 2);
                wMouseMoveY = (short)(wMouseMoveY / 2);
                break;
            case 4:
                wMouseMoveX = (short)(wMouseMoveX * 2);
                wMouseMoveY = (short)(wMouseMoveY * 2);
                break;
            default:
                break;
        }

        recKeyboardData2055C0.recInputState.recMouse.wX = wMouseMoveX;
        recKeyboardData2055C0.recInputState.recMouse.wY = wMouseMoveY;

        iMouseX += wMouseMoveX;
        if (iMouseX < recScreenGeometry2006DC.iHeight)
        {
            if (iMouseX < 0)
            {
                iMouseX = 0;
            }
        }
        else
        {
            iMouseX = (short)(recScreenGeometry2006DC.iHeight - 1);
        }

        iMouseY += wMouseMoveY;
        if (iMouseY < recScreenGeometry2006DC.iWidth)
        {
            if (iMouseY < 0)
            {
                iMouseY = 0;
            }
        }
        else
        {
            iMouseY = (short)(recScreenGeometry2006DC.iWidth - 1);
        }

        bMousePositionChanged1A3260 = iMouseXLast != iMouseX || iMouseYLast != iMouseY;

        iMouseLeftButtonPressedLast1A3280 = iMouseLeftButtonPressed1A3270;
        iMouseRightButtonPressedLast1A3284 = iMouseRightButtonPressed1A3274;
        bMouseLeftReleaseEdge1A3288 = FALSE;
        bMouseRightReleaseEdge1A328C = FALSE;
        bMouseLeftPressEdge1A3278 = FALSE;
        bMouseRightPressEdge1A327C = FALSE;
        if (iMousePointerShape1A326C == 1)
        {
            iMouseLeftButtonPressed1A3270 = FALSE;
            iMouseRightButtonPressed1A3274 = FALSE;
        }
        else
        {
            segread(&segregs);
            regs.x.eax = 3;
            int386x(0x33, &regs, &regs, &segregs);
            iMouseLeftButtonPressed1A3270 = regs.w.bx & 1;
            if ((iMouseLeftButtonPressed1A3270 != FALSE) && (iMouseLeftButtonPressedLast1A3280 == FALSE))
            {
                bMouseLeftPressEdge1A3278 = TRUE;
            }
            iMouseRightButtonPressed1A3274 = regs.w.bx & 2;
            if ((iMouseRightButtonPressed1A3274 != FALSE) && (iMouseRightButtonPressedLast1A3284 == FALSE))
            {
                bMouseRightPressEdge1A327C = TRUE;
            }
            if ((iMouseLeftButtonPressedLast1A3280 != FALSE) && (iMouseLeftButtonPressed1A3270 == FALSE))
            {
                bMouseLeftReleaseEdge1A3288 = TRUE;
            }
            if ((iMouseRightButtonPressedLast1A3284 != FALSE) && (iMouseRightButtonPressed1A3274 == FALSE))
            {
                bMouseRightReleaseEdge1A328C = TRUE;
            }
            recKeyboardData2055C0.recInputState.wMouseRelease1 = (int16_t)bMouseLeftReleaseEdge1A3288;
            recKeyboardData2055C0.recInputState.wMouseRelease2 = (int16_t)bMouseRightReleaseEdge1A328C;
        }
    }

}

// Address: 0x003F0013
unsigned int ReadJoystickAxes()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSeed = recJoystickAxisReadout170020.iAxisLoopSeed;
    int iAxisTimerMask = 3;
    int iPollCountdown;
    int iStatus;
    unsigned int dwPackedCounts;

#if defined(PORTED)
    GamePort_Pump();
    GamePort_TriggerAxisTimers();
    GamePort_ReadStatusPort();
#else
    _disable();
    outp(GAMEPORT_STATUS_PORT_ADDRESS, 0);
    inp(GAMEPORT_STATUS_PORT_ADDRESS);
#endif

    for (iPollCountdown = iSeed; iPollCountdown != 0; iPollCountdown--)
    {
#if defined(PORTED)
        iStatus = (int)GamePort_ReadStatusPort();
#else
        iStatus = (int)inp(GAMEPORT_STATUS_PORT_ADDRESS);
#endif

        if ((iAxisTimerMask & 1) != 0 && (iStatus & 1) == 0)
        {
            recJoystickAxisReadout170020.wAxisXCount = (short)(iSeed - iPollCountdown);

            if ((iAxisTimerMask & 2) == 0)
            {
                break;
            }

            iAxisTimerMask = 2;
            continue;
        }

        if ((iAxisTimerMask & 2) != 0 && (iStatus & 2) == 0)
        {
            recJoystickAxisReadout170020.wAxisYCount = (short)(iSeed - iPollCountdown);

            if ((iAxisTimerMask & 1) == 0)
            {
                break;
            }

            iAxisTimerMask = 1;
            continue;
        }
    }

    if (iPollCountdown == 0)
    {
        recJoystickAxisReadout170020.wAxisXCount = 0;
        recJoystickAxisReadout170020.wAxisYCount = 0;
    }

#if defined(PORTED)
#else
    _enable();
#endif

    dwPackedCounts = ((unsigned int)(unsigned short)recJoystickAxisReadout170020.wAxisYCount << 16)
                   | (unsigned int)(unsigned short)recJoystickAxisReadout170020.wAxisXCount;

    return dwPackedCounts;
}

// Address: 0x003F009A
int ReadJoystickButtons()
{
    LOG_INCOMPLETE_FUNCTION()

    int iStatus;
    int iButtonBits;

#if defined(PORTED)
    GamePort_Pump();
    iStatus = (int)GamePort_ReadStatusPort();
#else
    iStatus = (int)inp(GAMEPORT_STATUS_PORT_ADDRESS);
#endif

    iButtonBits = ((iStatus ^ 0xFF) >> 4) & 0x0F;

    return iButtonBits;
}

// Address: 0x00082C98
void incomplete_ReadJoystickAxesFromDriver(void)
{
    LOG_INCOMPLETE_FUNCTION()

}

// Address: 0x00082B05
void incomplete_PollInputDeviceDriver(void)
{
    LOG_INCOMPLETE_FUNCTION()

}

// Address: 0x003F0000
void SetJoystickAxisLoopSeed()
{
    LOG_INCOMPLETE_FUNCTION()

    recJoystickAxisReadout170020.iAxisLoopSeed = JOYSTICK_AXIS_LOOP_SEED;
}

// Address: 0x00024BD4
// Address: 0x00024BD4
void ResetJoystickCenter()
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwAxes;
    GamePortStateBlock recGamePortStateBlock;

    GamePort_Initialize();
    recGamePortStateBlock.pAxisLoopSeed = &recJoystickAxisReadout170020.iAxisLoopSeed;
    GamePort_Attach(&recGamePortStateBlock);

    SetJoystickAxisLoopSeed();
    dwAxes = ReadJoystickAxes();
    recJoystickState1AF230.recCenter.iX = (int)(dwAxes & 0xFFFF);
    recJoystickState1AF230.recCenter.iY = (int)(dwAxes >> 16);

#if defined(_DEBUG)
    char rgstrCenterDiagnostic[96];

    sprintf_s(rgstrCenterDiagnostic, sizeof(rgstrCenterDiagnostic),
              "center reset: center %d %d, loop seed %d\n",
              recJoystickState1AF230.recCenter.iX, recJoystickState1AF230.recCenter.iY,
              recJoystickAxisReadout170020.iAxisLoopSeed);
    WriteControlDiagnostic(rgstrCenterDiagnostic);
#endif

}

// Address: 0x001AF260
ControlKeys1AF260 recControlKeys1AF260;

// Address: 0x001A206A
ModifierKeyState1A206A recModifierKeyState1A206A;

// Address: 0x001A20D2
ControlKeyPair rgControlKeys1A20D2[CONTROL_COMMAND_COUNT] =
{
    { 0x48, 0x8A },
    { 0x50, 0x8B },
    { 0x4B, 0x88 },
    { 0x4D, 0x89 },
    { 0x2A, 0x87 },
    { 0x39, 0x85 },
    { 0x38, 0x86 },
    { 0x1D, 0x84 },
};

// Address: 0x000243A5
int ReadMovementKeys(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iForwardKey;
    int iTurnFamilyFlagLimit;
    int iTurnFamilyFlagStep;

    ReadMousePosition();
    PollInputDevice();

    short *pwKeyStateWord = (short *)&recKeyboardData2055C0;

    if (recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_LEFT].bPrimaryKey] != 0
        || pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_LEFT].bSecondaryKey] != 0)
    {
        if (pvPlayerObject != NULL)
        {
            iTurnFamilyFlagLimit = pvPlayerObject->pvFamily->Flags.bDrawnTurnSpeed;
            iTurnFamilyFlagStep = pvPlayerObject->pvFamily->Flags.bFlag16;

            if ((IsHoldingWeapon(pvPlayerObject) != 0
                 && GetAiAnimationGroup(pvPlayerObject) != ANIM_RUN
                 && GetAiAnimationGroup(pvPlayerObject) != ANIM_FIGHT_RUN)
                || pvPlayerObject->bTorchItemKey == 0x33)
            {
                if (iTurnFamilyFlagLimit > recControlKeys1AF260.iLeft)
                {
                    recControlKeys1AF260.iLeft += iTurnFamilyFlagStep;
                }
            }
            else if (recControlKeys1AF260.iLeft < iCyrusTurnMaxSpeed)
            {
                recControlKeys1AF260.iLeft += iCyrusTurnSpeed;
            }
        }
        else
        {
            recControlKeys1AF260.iLeft = 1;
        }
    }
    else
    {
        recControlKeys1AF260.iLeft = 0;
    }

    if (recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_RIGHT].bPrimaryKey] != 0
        || pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_RIGHT].bSecondaryKey] != 0)
    {
        if (pvPlayerObject != NULL)
        {
            iTurnFamilyFlagLimit = pvPlayerObject->pvFamily->Flags.bDrawnTurnSpeed;
            iTurnFamilyFlagStep = pvPlayerObject->pvFamily->Flags.bFlag16;

            if ((IsHoldingWeapon(pvPlayerObject) != 0
                 && GetAiAnimationGroup(pvPlayerObject) != ANIM_RUN
                 && GetAiAnimationGroup(pvPlayerObject) != ANIM_FIGHT_RUN)
                || pvPlayerObject->bTorchItemKey == 0x33)
            {
                if (iTurnFamilyFlagLimit > recControlKeys1AF260.iRight)
                {
                    recControlKeys1AF260.iRight += iTurnFamilyFlagStep;
                }
            }
            else if (recControlKeys1AF260.iRight < iCyrusTurnMaxSpeed)
            {
                recControlKeys1AF260.iRight += iCyrusTurnSpeed;
            }
        }
        else
        {
            recControlKeys1AF260.iRight = 1;
        }
    }
    else
    {
        recControlKeys1AF260.iRight = 0;
    }

    recControlKeys1AF260.iBackward = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_UP].bSecondaryKey]
                                   | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_UP].bPrimaryKey];

    iForwardKey = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_DOWN].bSecondaryKey]
                | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_DOWN].bPrimaryKey];
    recControlKeys1AF260.iForward = iForwardKey;

    return iForwardKey;
}

// Address: 0x0002464C
int ReadModifierKeys(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTapWindowFrames;
    int iUpKeyState;
    int iReleaseFrames;

    ReadMousePosition();
    PollJoystickButtons();

    short *pwKeyStateWord = (short *)&recKeyboardData2055C0;

    iTapWindowFrames = (iCyrusTapTime << 8) / recFrameTimingState1EEBF4.iFrameStepPublished;
    if (iTapWindowFrames < 6)
    {
        iTapWindowFrames = 6;
    }

    recControlKeys1AF260.iCommandKeyAState = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_A].bSecondaryKey]
                                           | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_A].bPrimaryKey];
    recControlKeys1AF260.iCommandKeyBState = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_B].bSecondaryKey]
                                           | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_B].bPrimaryKey];
    recControlKeys1AF260.iCommandKeyCState = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_C].bSecondaryKey]
                                           | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_C].bPrimaryKey];
    recControlKeys1AF260.iCommandKeyDState = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_D].bSecondaryKey]
                                           | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_D].bPrimaryKey];

    iUpKeyState = pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_UP].bSecondaryKey]
                | recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_UP].bPrimaryKey];

    if (IsHoldingSameModifierKey(recControlKeys1AF260.iCommandKeyAState, recControlKeys1AF260.iCommandKeyBState,
                                 recControlKeys1AF260.iCommandKeyCState, recControlKeys1AF260.iCommandKeyDState) == 0)
    {
        recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_A] = 0;
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] = 0;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_A] = 0;
        recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_B] = 0;
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] = 0;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_B] = 0;
        recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_C] = 0;
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] = 0;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_C] = 0;
        recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D] = 0;
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_D] = 0;
        recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_UP] = 0;
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP] = 0;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_UP] = 0;
    }

    if (recControlKeys1AF260.iCommandKeyAState != 0)
    {
        if (recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_A] == 0)
        {
            recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_A] = 1;
            if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] > 0
                && recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] < iTapWindowFrames)
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_A]++;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] = 0;
            }
            else
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_A] = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] = 0;
            }
        }
    }
    else
    {
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A]++;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_A] = 0;
        if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] > iTapWindowFrames)
        {
            recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_A] = 0;
            if (recModifierKeyState1A206A.iTapCommandMask == 1)
            {
                recModifierKeyState1A206A.iTapCommandMask = 0;
            }
        }
    }

    if (recControlKeys1AF260.iCommandKeyBState != 0)
    {
        if (recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_B] == 0)
        {
            recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_B] = 1;
            if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] > 0
                && recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] < iTapWindowFrames)
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_B]++;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] = 0;
            }
            else
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_B] = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] = 0;
            }
        }
    }
    else
    {
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B]++;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_B] = 0;
        if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] > iTapWindowFrames)
        {
            recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_B] = 0;
            if (recModifierKeyState1A206A.iTapCommandMask == 2)
            {
                recModifierKeyState1A206A.iTapCommandMask = 0;
            }
        }
    }

    if (recControlKeys1AF260.iCommandKeyCState != 0)
    {
        if (recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_C] == 0)
        {
            recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_C] = 1;
            if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] > 0
                && recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] < iTapWindowFrames)
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_C]++;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] = 0;
            }
            else
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_C] = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] = 0;
            }
        }
    }
    else
    {
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C]++;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_C] = 0;
        if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] > iTapWindowFrames)
        {
            recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_C] = 0;
            if (recModifierKeyState1A206A.iTapCommandMask == 4)
            {
                recModifierKeyState1A206A.iTapCommandMask = 0;
            }
        }
    }

    if (recControlKeys1AF260.iCommandKeyDState != 0)
    {
        if (recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_D] == 0)
        {
            recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_D] = 1;
            if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] > 0
                && recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] < iTapWindowFrames)
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D]++;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
            }
            else
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D] = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
            }
        }
    }
    else
    {
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D]++;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_D] = 0;
        if (recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] > iTapWindowFrames)
        {
            recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D] = 0;
            if (recModifierKeyState1A206A.iTapCommandMask == 8)
            {
                recModifierKeyState1A206A.iTapCommandMask = 0;
            }
        }
    }

    iReleaseFrames = 0;
    if (iUpKeyState != 0)
    {
        if (recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_UP] == 0)
        {
            recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_UP] = 1;
            iReleaseFrames = recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP];
            if (iReleaseFrames > 0 && iReleaseFrames < iTapWindowFrames)
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_UP]++;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP] = 0;
            }
            else
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_UP] = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP] = 0;
            }
        }
    }
    else
    {
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP]++;
        recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_UP] = 0;
        iReleaseFrames = recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP];
        if (iReleaseFrames > iTapWindowFrames)
        {
            recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_UP] = 0;
            if (recModifierKeyState1A206A.iTapCommandMask == 0x40)
            {
                recModifierKeyState1A206A.iTapCommandMask = 0;
            }
        }
    }

    return iReleaseFrames;
}

// Address: 0x00024AFA
int IsHoldingSameModifierKey(int iCommandKeyAState, int iCommandKeyBState, int iCommandKeyCState, int iCommandKeyDState)
{
    LOG_INCOMPLETE_FUNCTION()

    int iKeyMask;
    int iHeldKeyCount;
    int iKeyBit;

    iKeyMask = 0;
    if (iCommandKeyAState != 0)
    {
        iKeyMask |= 1;
    }
    if (iCommandKeyBState != 0)
    {
        iKeyMask |= 2;
    }
    if (iCommandKeyCState != 0)
    {
        iKeyMask |= 4;
    }
    if (iCommandKeyDState != 0)
    {
        iKeyMask |= 8;
    }

    iHeldKeyCount = 0;
    for (iKeyBit = iKeyMask; iKeyBit != 0; iKeyBit >>= 1)
    {
        if ((iKeyBit & 1) == 1)
        {
            iHeldKeyCount++;
        }
    }

    if (iHeldKeyCount == 0)
    {
        return TRUE;
    }
    if (iHeldKeyCount != 1)
    {
        return FALSE;
    }

    if (recModifierKeyState1A206A.iTapCommandMask == 0)
    {
        recModifierKeyState1A206A.iTapCommandMask = iKeyMask;
        return TRUE;
    }

    if (recModifierKeyState1A206A.iTapCommandMask == iKeyMask)
    {
        recModifierKeyState1A206A.iTapCommandMask = iKeyMask;
        return TRUE;
    }

    recModifierKeyState1A206A.iTapCommandMask = iKeyMask;
    return FALSE;
}

// Address: 0x00024ECE
void PollJoystickButtons(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iJoystickButtons;

#if defined(PORTED)
    Keyboard_Pump();
#endif

    if (bJoystickFlag1A20E3 != 0)
    {
        iJoystickButtons = ReadJoystickButtons();

        if ((iJoystickButtons & 1) != 0)
        {
            recJoystickState1AF230.iButton1 = 1;
            recKeyboardData2055C0.recInputState.wButton1 = 1;
        }
        else
        {
            recJoystickState1AF230.iButton1 = 0;
            recKeyboardData2055C0.recInputState.wButton1 = 0;
        }

        if ((iJoystickButtons & 2) != 0)
        {
            recJoystickState1AF230.iButton2 = 1;
            recKeyboardData2055C0.recInputState.wButton2 = 1;
        }
        else
        {
            recJoystickState1AF230.iButton2 = 0;
            recKeyboardData2055C0.recInputState.wButton2 = 0;
        }

        if ((iJoystickButtons & 4) != 0)
        {
            recJoystickState1AF230.iButton3 = 1;
            recKeyboardData2055C0.recInputState.wButton3 = 1;
        }
        else
        {
            recJoystickState1AF230.iButton3 = 0;
            recKeyboardData2055C0.recInputState.wButton3 = 0;
        }

        if ((iJoystickButtons & 8) != 0)
        {
            recJoystickState1AF230.iButton4 = 1;
            recKeyboardData2055C0.recInputState.wButton4 = 1;
        }
        else
        {
            recJoystickState1AF230.iButton4 = 0;
            recKeyboardData2055C0.recInputState.wButton4 = 0;
        }

    }
    else
    {
        recKeyboardData2055C0.recInputState.recJoy.wY = 0;
        recKeyboardData2055C0.recInputState.recJoy.wX = recKeyboardData2055C0.recInputState.recJoy.wY;

        if (bInputDeviceDriverOpen1A59DF == 1)
        {
            incomplete_PollInputDeviceDriver();
        }
    }
}

// Address: 0x00024FE2
int IsCommandKeyTapCount(unsigned int iKeyCode, int iTapCount, int bClearTap, int iCombatDebugValue2)
{
    LOG_INCOMPLETE_FUNCTION()

    switch (iKeyCode)
    {
        case KEY_CODE_3:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_DOWN] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_DOWN] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_DOWN] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_DOWN] = 0;
                }
                return TRUE;
            }
            break;

        case KEY_CODE_4:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_RIGHT] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_RIGHT] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_RIGHT] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_RIGHT] = 0;
                }
                return TRUE;
            }
            break;

        case KEY_CODE_F6:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_A] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_A] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_A] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_A] = 0;
                }
                return TRUE;
            }
            break;

        case KEY_CODE_F7:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_B] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_B] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_B] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_B] = 0;
                }
                return TRUE;
            }
            break;

        case KEY_CODE_F8:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_C] == iTapCount)
            {
                recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_C] = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_C] = 0;
                recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_C] = 0;
                return TRUE;
            }
            break;

        case KEY_CODE_F9:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_KEY_D] = 0;
                }
                return TRUE;
            }
            break;

        case KEY_CODE_F10:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_UP] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_UP] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_UP] = 0;
                }
                return TRUE;
            }
            break;

        case KEY_CODE_NUMLOCK:
            if (recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_LEFT] == iTapCount)
            {
                if (bClearTap != 0)
                {
                    recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_LEFT] = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_LEFT] = 0;
                    recModifierKeyState1A206A.rgPressFlag[CONTROL_COMMAND_LEFT] = 0;
                }
                return TRUE;
            }
            break;

        default:
            break;
    }

    return FALSE;
}

