
#include "redguard.h"
#include "player.h"

#include "animate.h"

#include "memory.h"

#include "log.h"
#include "rai.h"
#include "node.h"

#include "main.h"
#include "speed.h"
#include "andyvid.h"
#include "system.h"
#include "rtx.h"
#include "savegame.h"
#include "ini.h"

#include "debug.h"

#include "map.h"
#include "camera.h"
#include "combat.h"
#include "item.h"

#include "dialog.h"
#include "mnumain.h"
#include "cheats.h"
#include "WatcomEmulation.h"
#include <string.h>

#include "control.h"
#include "mouse.h"
#include "rope.h"
#include "nodeput.h"
#include "vector.h"
#include "task.h"

#include "fx.h"

#include "effects.h"

// Address: 0x001A3865
ObjectRecord *pvPlayerObject;

// Address: 0x001A385D
ObjectRecord *pvPlayerObjectA;
ObjectRecord *pvPlayerObjectB;

// Address: 0x001A38B1
int iPlayerFlag1A38B1;

// Address: 0x001DEA0C
int iCyrusWalkMode;

// Address: 0x001DEA28
int iCyrusSheathSwordDelay;

// Address: 0x001DEA40
int16_t iCyrusAutoDefend;

// Address: 0x001DE9DC
CyrusMessageFrames1DE9DC recCyrusMessageFrames1DE9DC;

// Address: 0x001DE9E4
int iMiscCyrusDefendInterval;

// Address: 0x001EFC00
int iSystemSlideRange;

// Address: 0x001EFC10
int iSystemStandingHeight;

// Address: 0x001A3869
int bPlayerBActive1A3869;

// Address: 0x001DEA2C
PlayerHealth1DEA2C recPlayerHealth1DEA2C;

int iPlayerState1A3871;
int iPlayerState1A3875;
int iPlayerState1A3879;
int iPlayerState1A387D;
int iPlayerState1A3881;
int iPlayerState1A3885;
int iPlayerState1A3889;
int iPlayerState1A388D;
int iPlayerState1A3891;
int iPlayerState1A38A1;

ObjectRecord *pvPlayerStateObject1A3899;
int iPlayerState1A38AD;
int iPlayerState1A38C1;
int iPlayerState1DE9C8;
int iPlayerState1DE9CC;
int iPlayerState1DE9D4;
int iPlayerState1DE9E8;
int iPlayerState1DE9EC;
int iPlayerState1DE9FC;
int iPlayerState1DEA10;

// Address: 0x000403F6
void OpenPlayers(int iPositionX, int iPositionY, int iPositionZ, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    pvPlayerObjectA = OpenActiveObject();
    pvPlayerObject = pvPlayerObjectA;
    OpenPlayer(pvPlayerObjectA, "CYRUS", iPositionX, iPositionY, iPositionZ, iFlags);
    pvPlayerObjectB = OpenActiveObject();
    pvPlayerObject = pvPlayerObjectB;
    OpenPlayer(pvPlayerObjectB, "GREMLIN", iPositionX, iPositionY, iPositionZ, iFlags);
    pvPlayerObject->bHidden = 1;
    pvPlayerObject = pvPlayerObjectA;
}

// Address: 0x0004048B
void OpenPlayer(ObjectRecord *pvObject, char *strName, int iPositionX, int iPositionY, int iPositionZ, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recStartAngles;

    Log("GENERAL.LOG", "OpenPlayer( %d, %d, %d, %d ) Entry", iPositionX, iPositionY, iPositionZ, iFlags);
    dwRaiCounter1F8294 = 1;

    iPlayerState1A3885 = 0;
    iPlayerState1A3871 = 0;
    iPlayerState1A3875 = 0;
    iPlayerState1A3879 = 0;
    iPlayerState1A387D = 0;
    iPlayerState1A3881 = 0;
    pvPlayerStateObject1A3899 = NULL;
    iPlayerFlag1A38B1 = 0;
    perhaps_iPlayerDeathFrameCount1A38B9 = 0;
    perhaps_iPlayerDeathAnimationGroup1A38B5 = 0;
    iGameWon1A38BD = 0;
    iUnknown1DEA24 = 0;
    iHandle1A38A5 = -1;
    perhaps_iPlayerDeathMode1DEA14 = 0;
    iUnknown1A38A9 = 0;
    iUnknown1DEA04 = 0;
    iPlayerFlag1A38B1 = 0;
    perhaps_iPlayerDeathFrameCount1A38B9 = 0;
    iGameWon1A38BD = 0;
    iUnknown1A38A9 = 0;
    iUnknown1A389D = 0;
    iPlayerState1A3889 = 0;
    iPlayerState1A388D = 0;
    iPlayerState1A3891 = 0;
    iUnknown1A3895 = 0;
    iUnknown1A389D = 0;
    iPlayerState1A38A1 = 0;
    iPerhapsPlayerLineupResult1A38C5 = 0;
    iPlayerState1A38C1 = 0;
    iPlayerState1DE9EC = 0;
    iPlayerState1DE9FC = 0;
    iPlayerState1DE9D4 = 0;
    iPlayerState1DEA10 = 0;
    iPlayerState1DE9C8 = 0;
    iPlayerState1DE9E8 = 0;
    iUnknown1DEA00 = 0;
    iPlayerState1A38AD = 0;

    Log("GENERAL.LOG", "OpenPlayer( %d, %d, %d, %d ) Setting up start position", iPositionX, iPositionY, iPositionZ, iFlags);
    pvObject->recPosition.iX = iPositionX << 8;
    pvObject->recPosition.iZ = iPositionZ << 8;
    pvObject->recPosition.iY = iPositionY << 8;
    memcpy(&pvObject->recLocation.iX, &pvObject->recPosition.iX, 3 * sizeof(int));

    recStartAngles.iX = 0;
    recStartAngles.iY = iFlags & 0x7FF;
    recStartAngles.iZ = 0;
    Log("GENERAL.LOG", "OpenPlayer( %d, %d, %d, %d ) Presetting object angles", iPositionX, iPositionY, iPositionZ, iFlags);
    SetObjectStartAngles(pvObject, &recStartAngles.iX);

    pvObject->iId = 1;
    OpenRAIObject(strName, pvObject, -1, FALSE);
    OpenRaiAnimation(strName, pvObject);

    recPlayerHealth1DEA2C.iHealthMax = 100;
    recPlayerHealth1DEA2C.iHealth = pvPlayerObject->pvFamily->Flags.bHealth;

    SetAiAnimation(pvObject, pvObject->iAnimationGroup, FALSE);

    iPlayerNodeIndex1F28A0 = FindNodeForPosition(pvPlayerObject->recPosition.iX >> 8, pvPlayerObject->recPosition.iY >> 8,
                                                 pvPlayerObject->recPosition.iZ >> 8);
    pvPlayerNodeMap1A4F4F = pvCurrentNodeMap1A4F43;

    Log("GENERAL.LOG", "OpenPlayer( %d, %d, %d, %d ) Exit", iPositionX, iPositionY, iPositionZ, iFlags);
    dwRaiCounter1F8294 = 0;
}

// Address: 0x000407C2
void playermain(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRopePassAnswer;
    int iTurnAmount;
    int iGateTurnAmount;
    int iIdleAnimationGroup;
    struct RopeRecord *pvRopeRecord;

    if (pvObject->pvFamily->Flags.bPlayerSheathed == 1 && (pvObject->bWeaponState == 21 || pvObject->bWeaponState == 20))
    {
        pvObject->bWeaponState = 0;
    }
    if (recControlKeys1AF260.iCommandKeyBState == 0)
    {
        iPlayerState1A38AD = 0;
    }
    if (pvObject->bWeaponState == 33 && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_LIGHT_TORCH
        && pvObject->pvAiAnimation->iNextAnimation != ANIM_LIGHT_TORCH)
    {
        pvObject->bWeaponState = 0;
    }
    if (pvObject->bTorchBurn == 0 && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_LIGHT_TORCH
        && pvObject->pvAiAnimation->iNextAnimation != ANIM_LIGHT_TORCH && pvObject->bTorchItemKey == 45)
    {
        UnlightTorch(pvObject);
    }
    if (iPlayerState1DE9E8 != 0 && pvObject->bJumpState == 0 && pvObject->bFallFlag == 0)
    {
        if ((unsigned int)iPlayerState1DE9E8 >= (unsigned int)recFrameRateState1A461C.iFrameStep)
        {
            iPlayerState1DE9E8 -= recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            iPlayerState1DE9E8 = 0;
        }
    }
    if (pvPlayerObject->bJumpState == 3 && pvPlayerObject->pvAiAnimation->iCurrentAnimation == pvPlayerObject->iAnimationGroup)
    {
        pvPlayerObject->bJumpState = 0;
    }
    if (IsOnEdge(pvPlayerObject) != 0 && pvPlayerObject->bUnknown1B0 != 0)
    {
        pvPlayerObject->bUnknown1B0 = 0;
    }
    if (dwCheatDrevil1F29CC != 0)
    {
        iPlayerState1DE9FC = 0;
        iPlayerFlag1A38B1 = 0;
    }
    if (IsMenuOpen9AF2D() != 0 || waitondialog() != 0)
    {
        iPlayerState1DEA10 = 1;
    }
    else if (GetPlayerLockoutFlag() == 0)
    {
        iPlayerState1DEA10 = 0;
    }
    if (iPlayerState1DE9FC != 0 && pvObject->bSlideFlag == 0)
    {
        perhaps_iPlayerDeathAnimationGroup1A38B5 = ANIM_LAND_DEATH;
        zapplayer(pvPlayerObject, -255);
    }
    if (pvObject->bTorchBurn == 0 && iHandle1A38A5 != -1)
    {
        StopSoundHandle(iHandle1A38A5);
        iHandle1A38A5 = -1;
    }
    if (iDebugDisplayPlayerNode1A1E37 != 0)
    {
        iPlayerNodeIndex1F28A0 = FindFreeNodeNearObject(pvObject);
        pvPlayerNodeMap1A4F4F = pvCurrentNodeMap1A4F43;
        ShowNodeAndNeighbourMarkers80072(pvPlayerNodeMap1A4F4F, iPlayerNodeIndex1F28A0);
    }
    if (iUnknown1DEA04 != 0)
    {
        if ((unsigned int)iUnknown1DEA04 <= (unsigned int)recFrameRateState1A461C.iFrameStep)
        {
            iUnknown1DEA04 = 0;
        }
        else
        {
            iUnknown1DEA04 -= recFrameRateState1A461C.iFrameStep;
        }
    }
    if (iPlayerState1A38C1 != 0)
    {
        if ((unsigned int)iPlayerState1A38C1 <= (unsigned int)recFrameRateState1A461C.iFrameStep)
        {
            iPlayerState1A38C1 = 0;
        }
        else
        {
            iPlayerState1A38C1 -= recFrameRateState1A461C.iFrameStep;
        }
    }
    if (iPlayerFlag1A38B1 != 0)
    {
        perhaps_RunPlayerDeadAnimation42761();
        return;
    }
    if (pvObject->pvGateRecord != NULL || GetAiAnimationGroup(pvObject) != 0)
    {
        iFrameCount1A4664 = 0;
    }
    if (GetPlayerLockoutFlag() == 0)
    {
        if (IsHoldingWeapon(pvObject) != 0)
        {
            perhaps_iPlayerFrameTimer1A4DBD = 50;
        }
        UpdatePlayerNode7D8FF();
        if (pvObject->pvGateRecord == NULL)
        {
            if (pvObject->pvFamily->Flags.bHealth >= 0x28)
            {
                if (iFrameCount1A4664 > 12)
                {
                    iFrameCount1A4664 = -1;
                    do
                    {
                        iIdleAnimationGroup = rand_() & 3;
                    } while (iIdleAnimationGroup > 2);
                    PlayAnimation(pvObject, iIdleAnimationGroup + 1, 0);
                }
            }
            else if (iFrameCount1A4664 > 4)
            {
                iFrameCount1A4664 = -1;
                PlayAnimation(pvObject, 4, 0);
            }
        }
        if (IsDialogOpen9AEA4() != 1 && IsMenuOpen9AF2D() != 1)
        {
            if (pvObject->bFallFlag != 0 && iPlayerState1A38A1 == 0 && recControlKeys1AF260.iCommandKeyBState != 0
                && iPlayerState1A38AD == 0)
            {
                pvObject->bUnknown1B0 = 0;
            }
            if (pvObject->pvGateRecord != NULL)
            {
                if (IsHoldingWeapon(pvObject) == 1 || (recControlKeys1AF260.iForward == 0 && recControlKeys1AF260.iBackward == 0))
                {
                    PlayAnimation(pvObject, 6, 0);
                }
                if (recControlKeys1AF260.iCommandKeyBState != 0)
                {
                    if (iPlayerState1A38A1 == 0)
                    {
                        ReleaseGateRecord(pvObject);
                        jump(pvObject);
                        iPlayerState1DE9CC = 0;
                        iPlayerState1A38AD = 1;
                    }
                }
                else
                {
                    iPlayerState1A38A1 = 0;
                }
                iRopePassAnswer = (int)IsHoldingWeapon(pvObject);
                if (iRopePassAnswer == 0 && recControlKeys1AF260.iCommandKeyCState == 0)
                {
                    if (recControlKeys1AF260.iBackward != 0)
                    {
                        iRopePassAnswer = RunRopePassBackward58299(pvObject);
                    }
                    else if (recControlKeys1AF260.iForward != 0)
                    {
                        iRopePassAnswer = RunRopePassForward58363(pvObject);
                    }
                }
                if (iPlayerState1DE9CC != 0)
                {
                    iGateTurnAmount = (recFrameTimingState1EEBF4.iFrameStepPublished * (iPlayerState1DE9CC >> 4)) >> 8;
                    pvObject->recAngle.iY = (pvObject->recAngle.iY + iGateTurnAmount) & 0x7FF;
                    iPerhapsRopeTurnAmount1DE9D0 += iGateTurnAmount;
                    if (abs(iPerhapsRopeTurnAmount1DE9D0) > abs(iPlayerState1DE9CC))
                    {
                        iPlayerState1DE9CC = 0;
                    }
                }
                else if (recControlKeys1AF260.iCommandKeyAState != 0)
                {
                    pvRopeRecord = FindRopeForGate(pvObject->pvGateRecord);
                    if (pvRopeRecord != NULL && pvRopeRecord->iRopeGateSpeed < 5)
                    {
                        if ((pvRopeRecord->bRopeFlag & 1) != 0)
                        {
                            if (recControlKeys1AF260.iLeft != 0)
                            {
                                iPlayerState1DE9CC = 1024;
                            }
                            else if (recControlKeys1AF260.iRight != 0)
                            {
                                iPlayerState1DE9CC = -1024;
                            }
                            iPerhapsRopeTurnAmount1DE9D0 = 0;
                        }
                        else
                        {
                            pvObject->recAngle.iY = (((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iRight) >> 8)
                                                     - ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iLeft) >> 8)
                                                     + pvObject->recAngle.iY)
                                                    & 0x7FF;
                        }
                    }
                }
                else if (recControlKeys1AF260.iCommandKeyCState == 0)
                {
                    MeasureRopeSwingSpeed5699A();
                }
                return;
            }
            if ((recControlKeys1AF260.iCommandKeyCState != 0 && !IsHoldingWeapon(pvObject)) || IsDrawingOrSheathing(pvObject) != 0)
            {
                return;
            }
            if (cCyrusMouseTurn != 0 && (pvObject->bWeaponState == 27 || pvObject->bWeaponState == 0)
                && pvObject->bJumpState == 0 && pvObject->bFallFlag == 0
                && !IsHoldingWeapon(pvObject) && !IsInDeepWater(pvObject))
            {
                if (wMouseMoveX > 0)
                {
                    if (pvObject->bTorchBurn != 0)
                    {
                        PlayAnimation(pvObject, ANIM_TURN_LEFT_TORCH, 0);
                    }
                    else
                    {
                        PlayAnimation(pvObject, ANIM_TURN_LEFT, 0);
                    }
                }
                else if (wMouseMoveX < 0)
                {
                    if (pvObject->bTorchBurn != 0)
                    {
                        PlayAnimation(pvObject, ANIM_TURN_RIGHT_TORCH, 0);
                    }
                    else
                    {
                        PlayAnimation(pvObject, ANIM_TURN_RIGHT, 0);
                    }
                }
            }
            if (recControlKeys1AF260.iCommandKeyAState != 0)
            {
                if ((recControlKeys1AF260.iBackward != 0 || recControlKeys1AF260.iForward != 0) && !IsOnEdge(pvObject)
                    && pvObject->bJumpState == 0 && pvObject->bFallFlag == 0)
                {
                    iTurnAmount = ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iRight) >> 8)
                                - ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iLeft) >> 8);
                    pvObject->recAngle.iY = (pvObject->recAngle.iY - iTurnAmount) & 0x7FF;
                }
            }
            else if ((pvObject->bWeaponState == 27 || pvObject->bWeaponState == 0) && pvObject->bJumpState == 0 && pvObject->bFallFlag == 0)
            {
                iTurnAmount = ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iRight) >> 8)
                            - ((recFrameTimingState1EEBF4.iFrameStepPublished * recControlKeys1AF260.iLeft) >> 8);
                if (iTurnAmount > 0)
                {
                    if (!IsHoldingWeapon(pvObject) && !IsInDeepWater(pvObject) && pvPlayerObject->bTorchItemKey != 51)
                    {
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_TURN_RIGHT_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_TURN_RIGHT, 0);
                        }
                    }
                    if ((pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN
                         || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_TORCH)
                        && (pvObject->recAngle.iZ > 2016 || pvObject->recAngle.iZ < 1024))
                    {
                        if (pvObject->recAngle.iZ >= 1024)
                        {
                            pvObject->recAngle.iZ = (pvObject->recAngle.iZ - 4) & 0x7FF;
                        }
                        else
                        {
                            pvObject->recAngle.iZ = (pvObject->recAngle.iZ - 8) & 0x7FF;
                        }
                    }
                }
                else if (iTurnAmount < 0)
                {
                    if (!IsHoldingWeapon(pvObject) && !IsInDeepWater(pvObject) && pvPlayerObject->bTorchItemKey != 51)
                    {
                        if (pvObject->bTorchBurn != 0)
                        {
                            PlayAnimation(pvObject, ANIM_TURN_LEFT_TORCH, 0);
                        }
                        else
                        {
                            PlayAnimation(pvObject, ANIM_TURN_LEFT, 0);
                        }
                    }
                    if ((pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN
                         || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_TORCH)
                        && (pvObject->recAngle.iZ < 32 || pvObject->recAngle.iZ > 1024))
                    {
                        if (pvObject->recAngle.iZ <= 1024)
                        {
                            pvObject->recAngle.iZ = (pvObject->recAngle.iZ + 4) & 0x7FF;
                        }
                        else
                        {
                            pvObject->recAngle.iZ = (pvObject->recAngle.iZ + 8) & 0x7FF;
                        }
                    }
                }
                else
                {
                    if (pvObject->recAngle.iZ <= 1024)
                    {
                        if (pvObject->recAngle.iZ > 0)
                        {
                            if (pvObject->recAngle.iZ >= 8)
                            {
                                pvObject->recAngle.iZ = (pvObject->recAngle.iZ - 8) & 0x7FF;
                            }
                            else
                            {
                                pvObject->recAngle.iZ = 0;
                            }
                        }
                    }
                    else if (pvObject->recAngle.iZ <= 2040)
                    {
                        pvObject->recAngle.iZ = (pvObject->recAngle.iZ + 8) & 0x7FF;
                    }
                    else
                    {
                        pvObject->recAngle.iZ = 0;
                    }
                }
                pvObject->recAngle.iY = (pvObject->recAngle.iY - iTurnAmount) & 0x7FF;
            }
            if (GetAiAnimationGroup(pvObject) != ANIM_RUN && GetAiAnimationGroup(pvObject) != ANIM_RUN_TORCH)
            {
                if (pvObject->recAngle.iZ <= 1024)
                {
                    if (pvObject->recAngle.iZ > 0)
                    {
                        if (pvObject->recAngle.iZ >= 8)
                        {
                            pvObject->recAngle.iZ = (pvObject->recAngle.iZ - 8) & 0x7FF;
                        }
                        else
                        {
                            pvObject->recAngle.iZ = 0;
                        }
                    }
                }
                else if (pvObject->recAngle.iZ <= 2040)
                {
                    pvObject->recAngle.iZ = (pvObject->recAngle.iZ + 8) & 0x7FF;
                }
                else
                {
                    pvObject->recAngle.iZ = 0;
                }
            }
            if (dwCheatYeahbaby1F29E0 != 0 || iDebugFinalVersion == 0)
            {
                if (recKeyboardData2055C0.rgKeyState[73] != 0)
                {
                    pvObject->recPosition.iY -= 4096;
                }
                if (recKeyboardData2055C0.rgKeyState[81] != 0)
                {
                    pvObject->recPosition.iY += 4096;
                }
                if (recKeyboardData2055C0.rgKeyState[71] != 0)
                {
                    recKeyboardData2055C0.rgKeyState[71] = 0;
                    iPlayerState1A388D = (iPlayerState1A388D + 1) & 1;
                }
            }
            if (pvObject->bTorchItemKey != 51)
            {
                if (recControlKeys1AF260.iCommandKeyAState != 0 || pvObject->bWeaponState == 15
                    || (recControlKeys1AF260.iCommandKeyAState != 0 && recControlKeys1AF260.iCommandKeyDState == 0 && IsHoldingWeapon(pvObject) != 0))
                {
                    if (recControlKeys1AF260.iLeft != 0 && recControlKeys1AF260.iBackward == 0 && recControlKeys1AF260.iForward == 0)
                    {
                        MoveLeft(pvObject, 1);
                    }
                    else if (recControlKeys1AF260.iRight != 0 && recControlKeys1AF260.iBackward == 0 && recControlKeys1AF260.iForward == 0)
                    {
                        MoveRight(pvObject, 1);
                    }
                    if (recControlKeys1AF260.iBackward != 0 && pvObject->bWeaponState != 15)
                    {
                        if (iCyrusWalkMode == 0 || IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0)
                        {
                            WalkForward(pvObject, 1);
                        }
                        else
                        {
                            MoveForward(pvObject, 1);
                        }
                    }
                    else if (recControlKeys1AF260.iForward != 0)
                    {
                        WalkBackward(pvObject, 1);
                    }
                }
                else if (recControlKeys1AF260.iCommandKeyDState == 0 && IsHoldingWeapon(pvObject) != 0)
                {
                    if (recControlKeys1AF260.iBackward != 0)
                    {
                        if (recControlKeys1AF260.iCommandKeyBState != 0)
                        {
                            StartDirectionJump699C0(pvObject, 6);
                        }
                        else
                        {
                            MoveForward(pvObject, 1);
                        }
                    }
                    else if (recControlKeys1AF260.iForward != 0)
                    {
                        if (recControlKeys1AF260.iCommandKeyBState != 0)
                        {
                            StartDirectionJump699C0(pvObject, 3);
                        }
                        else
                        {
                            MoveBackward(pvObject, 1);
                        }
                    }
                }
                else if (recControlKeys1AF260.iBackward != 0)
                {
                    if (IsHoldingWeapon(pvObject) != 0 || recControlKeys1AF260.iCommandKeyBState == 0
                        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN
                        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_TORCH)
                    {
                        if (pvObject->bWeaponState != 15)
                        {
                            if (iCyrusWalkMode != 0 && !IsHoldingWeapon(pvObject) && !GetDialogWeaponDrawnFlag(pvObject))
                            {
                                WalkForward(pvObject, 1);
                            }
                            else
                            {
                                MoveForward(pvObject, 1);
                            }
                        }
                    }
                    else
                    {
                        StartDirectionJump699C0(pvObject, 6);
                    }
                }
                else if (recControlKeys1AF260.iForward != 0)
                {
                    if (IsHoldingWeapon(pvObject) != 0 || recControlKeys1AF260.iCommandKeyBState == 0
                        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_RUN_BACKWARD
                        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_WALK_BACKWARD_TORCH)
                    {
                        MoveBackward(pvObject, 1);
                    }
                    else
                    {
                        StartDirectionJump699C0(pvObject, 3);
                    }
                }
                if (recControlKeys1AF260.iCommandKeyBState != 0)
                {
                    setaction(pvObject, 1);
                }
            }
            if (iNodePutMode1A5A46 != 0)
            {
                if (recKeyboardData2055C0.rgKeyState[28] != 0 && pvObject->bJumpState == 0 && pvObject->bFallFlag == 0 && pvObject->bWeaponState == 0)
                {
                    AddDebugNodeMarker84C84(pvObject);
                }
                if (recKeyboardData2055C0.rgKeyState[83] != 0)
                {
                    RemoveDebugNodeMarker84D4F(pvObject);
                }
            }
            if (recControlKeys1AF260.iBackward != 0 && pvObject->bWeaponState == 15)
            {
                WeaponState15EdgePass9D6D6(pvObject);
            }
            if (recControlKeys1AF260.iForward != 0 && pvObject->bWeaponState == 15)
            {
                WeaponState15Handler9D7C9(pvObject);
            }
            if (recControlKeys1AF260.iBackward != 0 && (pvObject->bJumpState & 0x7F) == 1
                && (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_JUMP_START
                    || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_JUMP_START_TORCH))
            {
                pvObject->bJumpState = 2;
            }
            if ((dwCheatYeahbaby1F29E0 != 0 || iDebugFinalVersion == 0) && recKeyboardData2055C0.rgKeyState[82] != 0)
            {
                if (wPlayerFreeCameraActive1A38D5 == 0)
                {
                    wPlayerFreeCameraActive1A38D5 = 1;
                    CameraModeMarkLockout(0);
                }
                OffsetPositionByAngle(&pvObject->recPosition.iX, &pvObject->recPosition.iZ, pvObject->recAngle.iY,
                                      (recFrameTimingState1EEBF4.iFrameStepPublished << 15) >> 8);
            }
            else if (wPlayerFreeCameraActive1A38D5 == 1)
            {
                wPlayerFreeCameraActive1A38D5 = 0;
                CameraModeMarkLockout(1);
            }
            if (iPlayerState1A3881 == 0 || recControlKeys1AF260.iCommandKeyDState == 0)
            {
                iPlayerState1A3881 = 0;
                if (IsHoldingWeapon(pvObject) != 0 || iPlayerState1A387D != 1)
                {
                    PickPlayerCombatTarget41827();
                    if (recControlKeys1AF260.iCommandKeyBState == 0)
                    {
                        RunPlayerCombat(pvObject);
                    }
                    if (iDebugFinalVersion == 0 && (recKeyboardData2055C0.rgKeyState[42] != 0 || recKeyboardData2055C0.rgKeyState[54] != 0) && recKeyboardData2055C0.rgKeyState[35] != 0)
                    {
                        if (pvPlayerObject->bHidden == 1)
                        {
                            pvPlayerObject->bHidden = 0;
                            pvPlayerObject->bUnknown23A = 0;
                        }
                        else
                        {
                            pvPlayerObject->bHidden = 1;
                            pvPlayerObject->bUnknown23A = 1;
                        }
                    }
                }
            }
        }
    }
}

// Address: 0x00041827
void PickPlayerCombatTarget41827()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvAttacker;

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
        if (100 * rand_() / 0x7FFF < 2)
        {
            pvPlayerObject->pvCombat->pvTargetObject = pvPlayerObject;

            if (FindNearestEngagedAttackerOfObject(pvPlayerObject, &pvAttacker) == 1)
            {
                GetMapPlanDistanceBetweenObjects(pvPlayerObject, pvAttacker);
            }

            pvPlayerObject->pvCombat->pvTargetObject = NULL;
        }
    }
}

// Address: 0x000418C3
void RunPlayerCombat(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    intptr_t ptrCombatDebugValue1 = FALSE;
    int iCombatDebugValue2 = 0;
#else
    intptr_t ptrCombatDebugValue1;
    int iCombatDebugValue2;
#endif

    if (IsCombatCapable(pvObject) == 0)
    {
        return;
    }

    if (IsHoldingWeapon(pvObject) == 0)
    {
        if (recControlKeys1AF260.iCommandKeyDState != 0 && bItemSystemOpen1A420D != 0 && GetPlayerItemChain() != NULL)
        {
            if (pvActiveItem1A4211 != NULL)
            {
                UseItem(pvPlayerObject, pvActiveItem1A4211->iItemNumber);
            }
        }
        return;
    }

    if (IsOnEdge(pvObject) != 0)
    {
        SheathSword(pvObject);
        return;
    }

    if (recControlKeys1AF260.iCommandKeyDState != 0 && recControlKeys1AF260.iCommandKeyCState != 0)
    {
        iPlayerState1A3871 += recFrameRateState1A461C.iFrameStep;
        if (iPlayerState1A3871 > iCyrusSheathSwordDelay)
        {
            SheathSword(pvObject);
        }
        return;
    }

    iPlayerState1A3871 = 0;
    if (IsDrawingOrSheathing(pvObject) != 0)
    {
        return;
    }

    if (recControlKeys1AF260.iCommandKeyDState == 0)
    {
        if (recControlKeys1AF260.iCommandKeyCState != 0 && iPlayerDefendInterval1DE9D8 > iMiscCyrusDefendInterval)
        {
            if (iCyrusAutoDefend != 0)
            {
                if (perhaps_RunPlayerAutoDefend() != 0)
                {
                    pvObject->pvCombat->bDialogFlags
                        &= ~(DIALOG_STATE_FLAG_ATTACK_ANIMATION | DIALOG_STATE_FLAG_DEFEND_ANIMATION);
                    pvObject->pvCombat->bDialogFlags |= DIALOG_STATE_FLAG_DEFEND_ANIMATION;
                    iPlayerDefendInterval1DE9D8 = 0;
                }
            }
            else
            {
                StartCombatMode9(pvObject);
                pvObject->pvCombat->bDialogFlags
                    &= ~(DIALOG_STATE_FLAG_ATTACK_ANIMATION | DIALOG_STATE_FLAG_DEFEND_ANIMATION);
                pvObject->pvCombat->bDialogFlags |= DIALOG_STATE_FLAG_DEFEND_ANIMATION;
                iPlayerDefendInterval1DE9D8 = 0;
            }
        }
    }
    else if (GetCombatField048(pvObject) == 0 || GetCombatField048(pvObject) == 1 || GetCombatField048(pvObject) == -1)
    {
        if (pvPlayerObject->bJumpState != 0 || pvPlayerObject->bFallFlag == 1 || iPlayerState1DE9D4 != 0)
        {
            iPlayerState1DE9D4 = 1;
            if (pvPlayerObject->bFallFlag == 1 && iPlayerState1DE9D4 != 0)
            {
                if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 6) == 0
                    || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 6) == 1)
                {
                    StartObjectCombatMode(pvObject, 6, ptrCombatDebugValue1, iCombatDebugValue2);
                    iPlayerState1DE9D4 = 0;
                }
                ptrCombatDebugValue1 = TRUE;
                IsCommandKeyTapCount(KEY_CODE_F9, recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D],
                                     TRUE, iCombatDebugValue2);
                recModifierKeyState1A206A.iTapCommandMask = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
            }
            else
            {
                if (pvPlayerObject->bJumpState == 0 && pvPlayerObject->bFallFlag != 1)
                {
                    iPlayerState1DE9D4 = 0;
                }
            }
        }
        else
        {
            iPlayerState1DE9D4 = 0;
            if ((pvObject->iActionFlag & 1) != 0 || (pvObject->iActionFlag & 2) != 0)
            {
                ptrCombatDebugValue1 = TRUE;
                IsCommandKeyTapCount(KEY_CODE_F9, recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D],
                                     TRUE, iCombatDebugValue2);
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
                recModifierKeyState1A206A.iTapCommandMask = 0;
            }
            else if (IsCommandKeyTapCount(KEY_CODE_F10, 1, TRUE, iCombatDebugValue2) != 0)
            {
                if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 4) == 0
                    || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 4) == 1)
                {
                    StartObjectCombatMode(pvObject, 4, ptrCombatDebugValue1, iCombatDebugValue2);
                }
                ptrCombatDebugValue1 = TRUE;
                IsCommandKeyTapCount(KEY_CODE_F9, recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D],
                                     TRUE, iCombatDebugValue2);
                recModifierKeyState1A206A.iTapCommandMask = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_UP] = -1;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = -1;
            }
            else if (recControlKeys1AF260.iBackward != 0)
            {
                if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 3) == 0
                    || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 3) == 1)
                {
                    StartObjectCombatMode(pvObject, 3, ptrCombatDebugValue1, iCombatDebugValue2);
                }
                ptrCombatDebugValue1 = TRUE;
                IsCommandKeyTapCount(KEY_CODE_F9, recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D],
                                     TRUE, iCombatDebugValue2);
                recModifierKeyState1A206A.iTapCommandMask = 0;
                recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = -1;
            }
            else
            {
                ptrCombatDebugValue1 = TRUE;
                if (IsCommandKeyTapCount(KEY_CODE_F9, 2, TRUE, iCombatDebugValue2) != 0)
                {
                    if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 2) == 0
                        || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 2) == 1)
                    {
                        StartObjectCombatMode(pvObject, 2, ptrCombatDebugValue1, iCombatDebugValue2);
                    }
                    recModifierKeyState1A206A.iTapCommandMask = 0;
                    recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = -1;
                }
                else
                {
                    ptrCombatDebugValue1 = FALSE;
                    if (IsCommandKeyTapCount(KEY_CODE_F9, 1, FALSE, iCombatDebugValue2) != 0)
                    {
                        if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 1) == 0
                            || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 1) == 1)
                        {
                            StartObjectCombatMode(pvObject, 1, ptrCombatDebugValue1, iCombatDebugValue2);
                        }
                    }
                    else
                    {
                        ptrCombatDebugValue1 = FALSE;
                        if (IsCommandKeyTapCount(KEY_CODE_F9, 0, FALSE, iCombatDebugValue2) != 0)
                        {
                            if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 0) == 0
                                || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 0) == 1)
                            {
                                StartObjectCombatMode(pvObject, 0, ptrCombatDebugValue1, iCombatDebugValue2);
                            }
                        }
                        else
                        {
                            ptrCombatDebugValue1 = TRUE;
                            IsCommandKeyTapCount(KEY_CODE_F9, recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D],
                                                 TRUE, iCombatDebugValue2);
                            recModifierKeyState1A206A.iTapCommandMask = 0;
                            recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
                        }
                    }
                }
            }
        }
    }

    if (pvPlayerObject->bFallFlag == 1 && iPlayerState1DE9D4 != 0)
    {
        if (perhaps_RunAttackSlotArcTargetTaunt(pvObject, 6) == 0
            || perhaps_IsAnyAttackSlotArcTargetUnengaged(pvObject, 6) == 1)
        {
            StartObjectCombatMode(pvObject, 6, ptrCombatDebugValue1, iCombatDebugValue2);
            iPlayerState1DE9D4 = 0;
        }
        ptrCombatDebugValue1 = TRUE;
        IsCommandKeyTapCount(KEY_CODE_F9, recModifierKeyState1A206A.rgTapCount[CONTROL_COMMAND_KEY_D],
                             TRUE, iCombatDebugValue2);
        recModifierKeyState1A206A.iTapCommandMask = 0;
        recModifierKeyState1A206A.rgReleaseFrames[CONTROL_COMMAND_KEY_D] = 0;
    }
}

// Address: 0x00042733
// Address: 0x00042733
intptr_t wongame(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    iGameWon1A38BD = TRUE;

    return 0;
}

// Address: 0x00042761
void perhaps_RunPlayerDeadAnimation42761()
{
    LOG_INCOMPLETE_FUNCTION()
    IntPoint *precEffectPosition;
    int iRandomLimit;

    if (perhaps_iPlayerDeathAnimationGroup1A38B5 == 0)
    {
        if (IsHoldingWeapon(pvPlayerObject) != 0)
        {
            perhaps_iPlayerDeathAnimationGroup1A38B5 = ANIM_DEATH_FIGHT_HARD;
        }
        else
        {
            perhaps_iPlayerDeathAnimationGroup1A38B5 = ANIM_DEATH_EXPLORE;
        }
    }
    SetAiAnimation(pvPlayerObject, perhaps_iPlayerDeathAnimationGroup1A38B5, 0);
    perhaps_iPlayerDeathFrameCount1A38B9 += recFrameRateState1A461C.iFrameStep;
    switch (perhaps_iPlayerDeathMode1DEA14)
    {
        case 0:
            break;

        case 1:
            precEffectPosition = OffsetPositionTowardCamera(&recPlayerDeathPosition1DEA18, 2048);
            AddFlatEffect(pvPlayerObject,
                          precEffectPosition->iX + ((GetLimitedRandomNumber(32) << 8) - 4096),
                          ((pvPlayerObject->recSize.recMax.iY << 8) + recPlayerDeathPosition1DEA18.iY) + 1536,
                          precEffectPosition->iZ + ((GetLimitedRandomNumber(32) << 8) - 4096),
                          0, 45185, 1);
            iRandomLimit = perhaps_iPlayerDeathFrameCount1A38B9 / 6 + 1;
            if (GetLimitedRandomNumber(iRandomLimit) == 0)
            {
                precEffectPosition = OffsetPositionTowardCamera(&recPlayerDeathPosition1DEA18, 2048);
                AddFlatEffect(pvPlayerObject,
                              precEffectPosition->iX + ((GetLimitedRandomNumber(8) << 8) - 1024),
                              ((pvPlayerObject->recSize.recMax.iY << 8) + recPlayerDeathPosition1DEA18.iY) + 1536,
                              precEffectPosition->iZ + ((GetLimitedRandomNumber(8) << 8) - 1024),
                              0, 140416, 1);
            }
            if (GetLimitedRandomNumber(iRandomLimit) == 0)
            {
                precEffectPosition = OffsetPositionTowardCamera(&recPlayerDeathPosition1DEA18, 2048);
                AddFlatEffect(pvPlayerObject,
                              precEffectPosition->iX + ((GetLimitedRandomNumber(8) << 8) - 1024),
                              ((pvPlayerObject->recSize.recMax.iY << 8) + recPlayerDeathPosition1DEA18.iY) + 1536,
                              precEffectPosition->iZ + ((GetLimitedRandomNumber(8) << 8) - 1024),
                              0, 9600, 1);
            }
            if (perhaps_iPlayerDeathFrameCount1A38B9 > 12)
            {
                precEffectPosition = OffsetPositionTowardCamera(&recPlayerDeathPosition1DEA18, 2048);
                AddFlatEffect(pvPlayerObject,
                              precEffectPosition->iX + ((GetLimitedRandomNumber(8) << 8) - 1024),
                              ((pvPlayerObject->recSize.recMax.iY << 8) + recPlayerDeathPosition1DEA18.iY) + 1536,
                              precEffectPosition->iZ + ((GetLimitedRandomNumber(8) << 8) - 1024),
                              0, 205952, 1);
            }
            break;

        case 2:
            iRandomLimit = perhaps_iPlayerDeathFrameCount1A38B9 + 1;
            if ((rand_() & iRandomLimit) == 0)
            {
                precEffectPosition = OffsetPositionTowardCamera(&recPlayerDeathPosition1DEA18, 2048);
                if (perhaps_iPlayerDeathFrameCount1A38B9 < 12)
                {
                    AddFlatEffect(pvPlayerObject,
                                  precEffectPosition->iX + ((GetLimitedRandomNumber(8) << 8) - 1024),
                                  ((pvPlayerObject->recSize.recMax.iY << 8) + recPlayerDeathPosition1DEA18.iY) + 1536,
                                  precEffectPosition->iZ + ((GetLimitedRandomNumber(8) << 8) - 1024),
                                  0, 9472, 1);
                    sound(pvPlayerObject, 71, 0, GetLimitedRandomNumber(64) - 32);
                }
                else
                {
                    AddFlatEffect(pvPlayerObject,
                                  precEffectPosition->iX + ((GetLimitedRandomNumber(8) << 8) - 1024),
                                  ((pvPlayerObject->recSize.recMax.iY << 8) + recPlayerDeathPosition1DEA18.iY) + 1536,
                                  precEffectPosition->iZ + ((GetLimitedRandomNumber(8) << 8) - 1024),
                                  0, 75008, 1);
                    sound(pvPlayerObject, 70, 0, GetLimitedRandomNumber(64) - 32);
                }
            }
            break;

        default:
            break;
    }
}

// Address: 0x00052127
void ResetPlayerObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    SetAiAnimation(pvObject, 0, 0);
    pvObject->pvFamily->Flags.bFlag01 = 15;
    pvObject->pvFamily->Flags.bFlag1Mirror = 15;
    pvObject->pvFamily->Flags.bFlag2C = 0;
    if (pvObject->pvFlat != NULL)
    {
        FreeMemory(pvObject->pvFlat);
    }
    pvObject->pvFlat = NULL;
    if (pvObject->pvLight != NULL)
    {
        FreeMemory(pvObject->pvLight);
    }
    pvObject->pvLight = NULL;
}

// Address: 0x001A3895
int iUnknown1A3895;

// Address: 0x001A389D
int iUnknown1A389D;

// Address: 0x001A38A5
int iHandle1A38A5;

// Address: 0x001A38A9
int iUnknown1A38A9;

// Address: 0x001A38B5
int perhaps_iPlayerDeathAnimationGroup1A38B5;

// Address: 0x001A38B9
int perhaps_iPlayerDeathFrameCount1A38B9;

// Address: 0x001A38BD
int iGameWon1A38BD;

// Address: 0x001A38C5
int iPerhapsPlayerLineupResult1A38C5;

// Address: 0x001DEA00
int iUnknown1DEA00;

// Address: 0x001DEA04
int iUnknown1DEA04;

// Address: 0x001DEA14
int perhaps_iPlayerDeathMode1DEA14;

// Address: 0x001DEA18
IntPoint recPlayerDeathPosition1DEA18;

// Address: 0x001DEA24
int iUnknown1DEA24;

// Address: 0x001DEA34
UnknownTriple1DEA34 recUnknownTriple1DEA34;

// Address: 0x001EFBEC
UnknownTriple1EFBEC recUnknownTriple1EFBEC;

// Address: 0x001EFBF8
int iUnknown1EFBF8;

// Address: 0x001EFC04
int iUnknown1EFC04;


// Address: 0x00042EBD
int IsPlayerObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject == pvPlayerObjectA || pvObject == pvPlayerObjectB;
}

// Address: 0x00042F00
int IsInactivePlayerObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsPlayerObject(pvObject) == 0)
    {
        return FALSE;
    }

    if (pvObject == pvPlayerObjectA && bPlayerBActive1A3869 == 0)
    {
        return FALSE;
    }

    return pvObject != pvPlayerObjectB || bPlayerBActive1A3869 == 0;
}
// Address: 0x00042C33
void CyrusWalkModeFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvRtxEntry;
    int iLabel;

#if defined(_DEBUG)
    PushTextState(pvRedSelFont, TRUE, FALSE, strTextBuffer200CB8);
    iSystemDisableText = 0;
    ComposeDebugString();
    PrintCenteredText(320, 50, 0, "%.*s", DEBUG_STRING_PRINT_LENGTH, strDebugString);
    PopTextState();
#endif
    if (recCyrusMessageFrames1DE9DC.iWalkModeFrames != 0)
    {
        recCyrusMessageFrames1DE9DC.iWalkModeFrames -= recFrameRateState1A461C.iFrameStep;
        if (recCyrusMessageFrames1DE9DC.iWalkModeFrames < 0)
        {
            recCyrusMessageFrames1DE9DC.iWalkModeFrames = 0;
        }
        PushTextState(pvRedSelFont, TRUE, FALSE, strTextBuffer200CB8);
        iSystemDisableText = 0;
        if (iCyrusWalkMode != 0)
        {
            sprintf(strLoadGamePrompt, "#WON");
        }
        else
        {
            sprintf(strLoadGamePrompt, "#WOF");
        }
        iLabel = (int)((unsigned char)strLoadGamePrompt[0])
            | ((int)((unsigned char)strLoadGamePrompt[1]) << 8)
            | ((int)((unsigned char)strLoadGamePrompt[2]) << 16)
            | ((int)((unsigned char)strLoadGamePrompt[3]) << 24);
        pvRtxEntry = GetRtx(iLabel);
        PrintCenteredText(320, 10, 0, "%s", pvRtxEntry->strText);
        PopTextState();
    }
    if (recKeyboardData2055C0.rgKeyState[15] != 0)
    {
        unsigned char *pbWalkModeLowByte;

        recKeyboardData2055C0.rgKeyState[15] = 0;

        pbWalkModeLowByte = (unsigned char *)&iCyrusWalkMode;
        *pbWalkModeLowByte ^= 1;
        recCyrusMessageFrames1DE9DC.iWalkModeFrames = CYRUS_MESSAGE_FRAMES;
        sprintf(strLoadGamePrompt, "%d", iCyrusWalkMode);
        WriteIniFileValue("SYSTEM.INI", "CYRUS", "WALK_MODE", strLoadGamePrompt);
    }
}

// Address: 0x00042D76
void CyrusAutoDefendFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvRtxEntry;
    int iLabel;

    if (recCyrusMessageFrames1DE9DC.iAutoDefendFrames != 0)
    {
        recCyrusMessageFrames1DE9DC.iAutoDefendFrames -= recFrameRateState1A461C.iFrameStep;
        if (recCyrusMessageFrames1DE9DC.iAutoDefendFrames < 0)
        {
            recCyrusMessageFrames1DE9DC.iAutoDefendFrames = 0;
        }
        PushTextState(pvRedSelFont, TRUE, FALSE, strTextBuffer200CB8);
        iSystemDisableText = 0;
        if (iCyrusAutoDefend != 0)
        {
            sprintf(strLoadGamePrompt, "#DON");
        }
        else
        {
            sprintf(strLoadGamePrompt, "#DOF");
        }
        iLabel = (int)((unsigned char)strLoadGamePrompt[0])
            | ((int)((unsigned char)strLoadGamePrompt[1]) << 8)
            | ((int)((unsigned char)strLoadGamePrompt[2]) << 16)
            | ((int)((unsigned char)strLoadGamePrompt[3]) << 24);
        pvRtxEntry = GetRtx(iLabel);
        PrintCenteredText(320, 30, 0, "%s", pvRtxEntry->strText);
        PopTextState();
    }
    if (recKeyboardData2055C0.rgKeyState[65] != 0)
    {
        unsigned char *pbAutoDefendLowByte;

        recKeyboardData2055C0.rgKeyState[65] = 0;

        pbAutoDefendLowByte = (unsigned char *)&iCyrusAutoDefend;
        *pbAutoDefendLowByte ^= 1;
        recCyrusMessageFrames1DE9DC.iAutoDefendFrames = CYRUS_MESSAGE_FRAMES;
        sprintf(strLoadGamePrompt, "%d", iCyrusAutoDefend);
        WriteIniFileValue("SYSTEM.INI", "CYRUS", "AUTO_DEFEND", strLoadGamePrompt);
    }
}

// Address: 0x00041F5F
void PlayHurtAnimation(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnimationGroup;

    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_FIGHT_HURT_1
        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_FIGHT_HURT_2
        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_EXPLORE_HURT_1
        || pvObject->pvAiAnimation->iCurrentAnimation == ANIM_EXPLORE_HURT_2)
    {
        return;
    }
    if (pvObject->pvAiAnimation->iNextAnimation == ANIM_FIGHT_HURT_1
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_FIGHT_HURT_2
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_EXPLORE_HURT_1
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_EXPLORE_HURT_2)
    {
        return;
    }
    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_LAND_HURT
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_LAND_HURT)
    {
        return;
    }
    if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_LAND_DEATH
        || pvObject->pvAiAnimation->iNextAnimation == ANIM_LAND_DEATH)
    {
        return;
    }

    iAnimationGroup = rand_() & 1;
    if (IsHoldingWeapon(pvObject) != 0)
    {
        if (iAnimationGroup != 0)
        {
            iAnimationGroup = ANIM_FIGHT_HURT_1;
        }
        else
        {
            iAnimationGroup = ANIM_FIGHT_HURT_2;
        }
    }
    else
    {
        if (iAnimationGroup != 0)
        {
            iAnimationGroup = ANIM_EXPLORE_HURT_1;
        }
        else
        {
            iAnimationGroup = ANIM_EXPLORE_HURT_2;
        }
    }

    SetAiAnimation(pvObject, iAnimationGroup, FALSE);
    WeaponState15Handler9D7C9(pvObject);
    ReleaseGateRecord(pvObject);
}

// Address: 0x000420B2
// Address: 0x000420B2
void zapplayernokill(ObjectRecord *pvObject, int iHealthAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHealth;

    (void)pvObject;

    if (iPlayerFlag1A38B1 != 0)
    {
        return;
    }

    if (perhaps_iPlayerFrameTimer1A4DBD < 50)
    {
        perhaps_iPlayerFrameTimer1A4DBD = 25;
    }

    iHealth = pvPlayerObject->pvFamily->Flags.bHealth + iHealthAmount;

    if (iHealth > recPlayerHealth1DEA2C.iHealthMax)
    {
        pvPlayerObject->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealthMax;
        iHealth = pvPlayerObject->pvFamily->Flags.bHealth;
    }
    else if (iHealth > 0)
    {
        pvPlayerObject->pvFamily->Flags.bHealth = (unsigned char)iHealth;
    }
    else
    {
        iHealth = 0;
        pvPlayerObject->pvFamily->Flags.bHealth = 0;
    }

    if (iHealthAmount < 0)
    {
        RunObjectTauntOfType(pvPlayerObject, TAUNT_TYPE_TOOK_HIT);
        PlayHurtAnimation(pvPlayerObject);
    }

    recPlayerHealth1DEA2C.iHealth = iHealth;
}

// Address: 0x00042188
void zapplayer(ObjectRecord *pvObject, int iHealthAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHealth;

    iHealth = pvPlayerObject->pvFamily->Flags.bHealth;

    if (iPlayerFlag1A38B1 != 0)
    {
        return;
    }

    iHealth += iHealthAmount;

    if (perhaps_iPlayerFrameTimer1A4DBD < 50)
    {
        perhaps_iPlayerFrameTimer1A4DBD = 25;
    }

    if (iHealthAmount < 0)
    {
        WeaponState15Handler9D7C9(pvPlayerObject);
        ReleaseGateRecord(pvPlayerObject);
    }

    if (iHealth > recPlayerHealth1DEA2C.iHealthMax)
    {
        pvPlayerObject->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealthMax;
        iHealth = pvPlayerObject->pvFamily->Flags.bHealth;
    }
    else if (iHealth > 0)
    {
        pvPlayerObject->pvFamily->Flags.bHealth = (unsigned char)iHealth;
    }
    else
    {
        pvPlayerObject->pvFamily->Flags.bHealth = 0;
        iHealth = pvPlayerObject->pvFamily->Flags.bHealth;
    }

    recPlayerHealth1DEA2C.iHealth = iHealth;

    if (iHealth == 0 && dwCheatDrevil1F29CC == 0)
    {
        RunObjectTauntOfType(pvPlayerObject, TAUNT_TYPE_DYING);
        iPlayerFlag1A38B1 = 1;
        perhaps_iPlayerDeathFrameCount1A38B9 = 0;
        recPlayerDeathPosition1DEA18.iX = pvPlayerObject->recPosition.iX;
        recPlayerDeathPosition1DEA18.iY = pvPlayerObject->recPosition.iY;
        recPlayerDeathPosition1DEA18.iZ = pvPlayerObject->recPosition.iZ;
        MarkObjectDead(pvPlayerObject);
        if (perhaps_iPlayerDeathAnimationGroup1A38B5 == 0)
        {
            if (pvObject != NULL && pvObject->pvFamily->Flags.bFlag6D != 0)
            {
                perhaps_iPlayerDeathAnimationGroup1A38B5 = pvObject->pvFamily->Flags.bFlag6D;
            }
            else
            {
                if (IsInDeepWater(pvPlayerObject) != 0)
                {
                    perhaps_iPlayerDeathMode1DEA14 = 2;
                }
                if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed != 1)
                {
                    if (IsCharacterKnockedDown(pvPlayerObject) != 0)
                    {
                        perhaps_iPlayerDeathAnimationGroup1A38B5 = ANIM_LAND_DEATH;
                    }
                    else if (IsHoldingWeapon(pvPlayerObject) != 0)
                    {
                        if (AiAnimationGroupIsLoaded(pvPlayerObject, ANIM_DEATH_FIGHT_HARD) != 0)
                        {
                            SetAiAnimation(pvPlayerObject, ANIM_DEATH_FIGHT_HARD, FALSE);
                            SetDialogMapFlag(pvPlayerObject, 124);
                        }
                        else
                        {
                            SetAiAnimation(pvPlayerObject, ANIM_DEATH_FIGHT_STAB, FALSE);
                            SetDialogMapFlag(pvPlayerObject, 123);
                        }
                        SetCombatField038(pvPlayerObject, COMBAT_MODE_NONE);
                    }
                    else
                    {
                        SetAiAnimation(pvPlayerObject, ANIM_DEATH_EXPLORE, FALSE);
                    }
                }
            }
        }
    }
    else
    {
        perhaps_iPlayerDeathAnimationGroup1A38B5 = 0;
        iPlayerFlag1A38B1 = 0;
        perhaps_iPlayerDeathFrameCount1A38B9 = 0;
        if (iHealthAmount < 0)
        {
            RunObjectTauntOfType(pvPlayerObject, TAUNT_TYPE_TOOK_HIT);
            PlayHurtAnimation(pvPlayerObject);
        }
    }
}

// Address: 0x000423FE
// Address: 0x000423FE
intptr_t zapobject(ObjectRecord *pvObject, int iHealthAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHealth;

    if (pvObject->pvFamily->Flags.bFlag78 != 0)
    {
        return TRUE;
    }

    if (pvObject->pvFamily->Flags.bFlag61 != 0
        && (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0))
    {
        return TRUE;
    }

    if (pvObject == pvPlayerObject)
    {
        zapplayer(NULL, iHealthAmount);

        return TRUE;
    }

    iHealth = pvObject->pvFamily->Flags.bHealth + iHealthAmount;

    if (iHealth > 255)
    {
        pvObject->pvFamily->Flags.bHealth = 0xFF;
        iHealth = pvObject->pvFamily->Flags.bHealth;
    }
    else if (iHealth > 0)
    {
        pvObject->pvFamily->Flags.bHealth = (unsigned char)iHealth;
    }
    else
    {
        pvObject->pvFamily->Flags.bHealth = 0;
        iHealth = pvObject->pvFamily->Flags.bHealth;
    }

    if (iHealth > 0)
    {
        return iHealth;
    }

    if (IsHoldingWeapon(pvObject) != 0)
    {
        if (AiAnimationGroupIsLoaded(pvObject, ANIM_DEATH_FIGHT_HARD) != 0)
        {
            SetAiAnimation(pvObject, ANIM_DEATH_FIGHT_HARD, FALSE);
            SetDialogMapFlag(pvObject, 124);
        }
        else
        {
            SetAiAnimation(pvObject, ANIM_DEATH_FIGHT_STAB, FALSE);
            SetDialogMapFlag(pvObject, 123);
        }

        SetCombatField038(pvObject, COMBAT_MODE_NONE);
    }
    else if (IsCharacterKnockedDown(pvObject) != 0)
    {
        SetAiAnimation(pvObject, ANIM_LAND_DEATH, FALSE);
    }
    else
    {
        SetAiAnimation(pvObject, ANIM_DEATH_EXPLORE, FALSE);
    }

    MarkObjectDead(pvObject);

    return TRUE;
}

// Address: 0x0004259B
// Address: 0x0004259B
void zapobjectnokill(ObjectRecord *pvObject, int iHealthAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHealth;

    if (pvObject->pvFamily->Flags.bFlag78 != 0)
    {
        return;
    }

    if (pvObject->pvFamily->Flags.bFlag61 != 0
        && (IsHoldingWeapon(pvObject) != 0 || GetDialogWeaponDrawnFlag(pvObject) != 0))
    {
        return;
    }

    if (pvObject == pvPlayerObject)
    {
        zapplayernokill(NULL, iHealthAmount);

        return;
    }

    iHealth = pvObject->pvFamily->Flags.bHealth + iHealthAmount;

    if (iHealth > 255)
    {
        pvObject->pvFamily->Flags.bHealth = 0xFF;
        iHealth = pvObject->pvFamily->Flags.bHealth;
    }
    else if (iHealth > 0)
    {
        pvObject->pvFamily->Flags.bHealth = (unsigned char)iHealth;
    }
    else
    {
        pvObject->pvFamily->Flags.bHealth = 0;
    }
}

// Address: 0x00042F77
// Address: 0x00042F77
intptr_t popplayer(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    iPlayerPopPending1A38D1 = TRUE;

    return 0;
}

// Address: 0x00042FA5
// Address: 0x00042FA5
intptr_t pushplayer(ObjectRecord *pvObject, int iUnused)
{
    LOG_INCOMPLETE_FUNCTION()

    iPlayerPushPending1A38C9 = TRUE;

    return 0;
}

// Address: 0x00042FD4
void ApplyPlayerPop42FD4()
{
    LOG_INCOMPLETE_FUNCTION()

    iPlayerPopPending1A38D1 = 0;

    if (bPlayerBActive1A3869 != FALSE)
    {
        pvPlayerObject = pvPlayerObjectA;
        bPlayerBActive1A3869 = FALSE;
        CopyPlayerState(pvPlayerObjectA, pvPlayerObjectB);
        PlayAnimation(pvPlayerObject, 0, 0);
        PlayAnimation(pvPlayerObject, 0, 0);
    }
}

// Address: 0x00043041
void ApplyPlayerPush43041()
{
    LOG_INCOMPLETE_FUNCTION()

    iPlayerPushPending1A38C9 = 0;

    if (bPlayerBActive1A3869 == FALSE)
    {
        pvPlayerObject = pvPlayerObjectB;
        bPlayerBActive1A3869 = TRUE;
        CopyPlayerState(pvPlayerObjectB, pvPlayerObjectA);
    }

}

// Address: 0x00043092
void CopyPlayerState(ObjectRecord *pvDstObject, ObjectRecord *pvSrcObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvDstObject->pvFamily->Flags.bHealth = pvSrcObject->pvFamily->Flags.bHealth;
    pvDstObject->bFallFlag = pvSrcObject->bFallFlag;
    pvDstObject->bJumpState = pvSrcObject->bJumpState;
    pvDstObject->bSlideFlag = pvSrcObject->bSlideFlag;
    pvDstObject->bWeaponState = pvSrcObject->bWeaponState;
    pvDstObject->iMoveFlags1CD = pvSrcObject->iMoveFlags1CD;
    pvDstObject->recPosition = pvSrcObject->recPosition;
    pvDstObject->iPositionX3 = pvSrcObject->iPositionX3;
    pvDstObject->iPositionY3 = pvSrcObject->iPositionY3;
    pvDstObject->iPositionZ3 = pvSrcObject->iPositionZ3;
    pvDstObject->recUnknown108 = pvSrcObject->recUnknown108;
    pvDstObject->recAngle = pvSrcObject->recAngle;
    pvDstObject->recAppliedAngle.iX = pvSrcObject->recAppliedAngle.iX;
    pvDstObject->recAppliedAngle.iY = pvSrcObject->recAppliedAngle.iY;
    pvDstObject->recAppliedAngle.iZ = pvSrcObject->recAppliedAngle.iZ;
    pvDstObject->recStartAngle.iX = pvSrcObject->recStartAngle.iX;
    pvDstObject->recStartAngle.iY = pvSrcObject->recStartAngle.iY;
    pvDstObject->recStartAngle.iZ = pvSrcObject->recStartAngle.iZ;
    pvDstObject->pv3DArtFrame = NULL;
    pvDstObject->recAnimation.pvSubBlock = NULL;
    pvDstObject->pvUnknown08 = pvSrcObject->pvUnknown08;
    pvDstObject->pvUnknown0C = pvSrcObject->pvUnknown0C;
    pwMapGridRemapActiveCell1A3796 = NULL;
    memcpy(&pvDstObject->recAnimation.rgfltMatrix2C[0], &pvSrcObject->recAnimation.rgfltMatrix2C[0],
           sizeof(pvDstObject->recAnimation.rgfltMatrix2C));
    SetObjectStartAngles(pvDstObject, &pvSrcObject->recAngle.iX);
    if (pvDstObject->iId == 1)
    {
        ApplyCameraParameters();
        UpdatePlayerViewAttrib(pvDstObject);
    }
    pvDstObject->bHidden = 0;
    pvSrcObject->bHidden = 1;
    RemapObject(pvDstObject);
}

// Address: 0x001A38C9
int iPlayerPushPending1A38C9;

// Address: 0x001A38D1
int iPlayerPopPending1A38D1;

// Address: 0x001DE9D8
int iPlayerDefendInterval1DE9D8;

// Address: 0x001DE9F0
UnknownTriple1DE9F0 recUnknownTriple1DE9F0;

// Address: 0x001DE9D0
int iPerhapsRopeTurnAmount1DE9D0;

// Address: 0x001A38D5
int16_t wPlayerFreeCameraActive1A38D5;


