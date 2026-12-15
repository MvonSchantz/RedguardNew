
#include "redguard.h"
#include "3dobjman.h"
#include "animate.h"

#include "combat.h"
#include "control.h"
#include "fileio.h"
#include "gentask.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "object.h"
#include "player.h"
#include "rai.h"
#include "speed.h"
#include "surface.h"
#include "system.h"
#include "task.h"
#include "xngine.h"

#include <stdio.h>
#include <string.h>

// Address: 0x001A333A
AnimationNameRecord *pAnimationNameRecord1A333A;

// Address: 0x0017A200
static char rgstrAnimationArtPath[130];

// Address: 0x001A3362
char *strArtPath = rgstrAnimationArtPath;

// Address: 0x001A3366
const int rgiAnimationGroupCombatStyle1A3366[144] =
    {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1,
    1, 1, 2, 1, 1, 1, 1, 1, 1, 0, 0, 0,
    };

// Address: 0x001A334E
int iAnimationCommand;

// Address: 0x001A3352
int iAnimationParameter0;
int iAnimationParameter1;
int iAnimationParameter2;
int iAnimationParameter3;

// Address: 0x00160100
static const unsigned char rgucAnimationCommandFormat160100[ANIMATION_COMMAND_FORMAT_COUNT] =
    {
        2, 1, 1, 1, 2, 0, 3, 5, 3, 5, 2, 1, 1, 1, 1, 6,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };

// Address: 0x0002ECC1
void OpenAnimationSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "OpenAnimationSystem() Open the Animation system");

    CloseAnimationSystem();

    Log("GENERAL.LOG", "OpenAnimationSystem() Finished");
}

// Address: 0x0002ED05
void CloseAnimationSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationNameRecord *pRecord = pAnimationNameRecord1A333A;
    AnimationNameRecord *pNextRecord;

    Log("GENERAL.LOG", "CloseAnimationSystem() Close the animation system");
    while (pRecord != NULL)
    {
        pNextRecord = pRecord->pNext;
        if (pRecord->strName != NULL)
        {
            FreeMemory(pRecord->strName);
        }
        FreeMemory(pRecord);
        pRecord = pNextRecord;
    }
    pAnimationNameRecord1A333A = NULL;
    Log("GENERAL.LOG", "CloseAnimationSystem() Finished");
}

// Address: 0x0002F0BE
void OpenAiAnim(char *strFileName, struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    AiAnimationRecord *pvAiAnimation;
    AiAnimationGroupRecord *pvAnimationGroup;
    int iChunkHeaderByte;
    int iAnimationGroup;
    int iFrameCount;
    int iGroupType;
    int iLastProgramCounter;
    int iFrameIndex;
    int iFrameScale;
    int iFrameSound;

    if (bRaiSystemOpen1A640A != 0)
    {
        OpenRaiAnimation(strFileName, pvObject);
        return;
    }

    if (pvObject->pvAnimation == NULL || pvObject->b3DArtObject == 1)
    {
        return;
    }

    Log("GENERAL.LOG", "OpenAiAnim( %s, %p ) Loading AI animation groups", strFileName, pvObject);

    if (pvObject->pvAiAnimation != NULL)
    {
        FreeMemory(pvObject->pvAiAnimation);
    }

    pvObject->pvAiAnimation = (struct AiAnimationRecord *)AllocateMemory(sizeof(AiAnimationRecord));
    pvAiAnimation = pvObject->pvAiAnimation;
    recMapSystemState1A37AE.iTotalObjectBytes += sizeof(AiAnimationRecord);
    memset(pvAiAnimation, 0, sizeof(AiAnimationRecord));
    pvAiAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "animate.c");
        SysExit(58);
    }

    if (FindChunkSize("AIAN", file) == 0)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "animate.c");
        SysExit(59);
    }

    iChunkHeaderByte = ReadFileInt(file);
    pvAiAnimation->bUnknown12 = (char)iChunkHeaderByte;

    while ((iAnimationGroup = ReadFileShort(file)) != 0)
    {
        if (iAnimationGroup >= AI_ANIMATION_GROUP_COUNT)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "animate.c");
            SysExit(61);
        }

        if (pvAiAnimation->rgpAnimationGroup[iAnimationGroup] != NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "animate.c");
            SysExit(62);
        }

        iFrameCount = ReadFileShort(file);
        iGroupType = ReadFileShort(file);
        iLastProgramCounter = ReadFileShort(file);

        pvAnimationGroup = (struct AiAnimationGroupRecord *)AllocateMemory(sizeof(AnimationFrameRecord) * iLastProgramCounter + offsetof(AiAnimationGroupRecord, rgFrame));
        pvAiAnimation->rgpAnimationGroup[iAnimationGroup] = pvAnimationGroup;
        recMapSystemState1A37AE.iTotalObjectBytes += sizeof(AnimationFrameRecord) * iLastProgramCounter + offsetof(AiAnimationGroupRecord, rgFrame);
        pvAnimationGroup->iFrameCount = iFrameCount;
        pvAnimationGroup->iLastProgramCounter = iLastProgramCounter;
        pvAnimationGroup->bGroupType = iGroupType;

        ReadBlock((char *)pvAnimationGroup->rgFrame, sizeof(AnimationFrameRecord) * pvAnimationGroup->iLastProgramCounter, file);

        for (iFrameIndex = 0; pvAnimationGroup->iLastProgramCounter > iFrameIndex; ++iFrameIndex)
        {
            if ((ReadAnimationFrame((unsigned char *)&pvAnimationGroup->rgFrame[iFrameIndex]) & 0xF) != 0)
            {
                continue;
            }

            iAnimationParameter0 = ReadAnimationFrame((unsigned char *)&pvAnimationGroup->rgFrame[iFrameIndex]) >> 4;
            if (pvObject->pvAnimation[0] <= iAnimationParameter0 || iAnimationParameter0 < 0)
            {
                strFileAccessError = strFileName;
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "animate.c");
                SysExit(60);
            }

            iFrameScale = (pvObject->pvAnimation[iAnimationParameter0 + 1] >> 8) & 0xFF;
            iFrameSound = pvObject->pvAnimation[iAnimationParameter0 + 1] & 0xFFFF;
            WriteAnimationFrame((unsigned char *)&pvAnimationGroup->rgFrame[iFrameIndex], (iFrameScale << 4) | (iFrameSound << 14));
        }
    }

    if (pvObject->pvFamily->Flags.bFlag0E != 0)
    {
        Log("GENERAL.LOG", "OpenAi( %s, %p ) Creating combat structure", strFileName, pvObject);

        if (FindChunkSize("AIEX", file) != 0)
        {
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            iFirstTauntIndex1F0590 = ReadFileShort(file);
        }

        BuildCombatRecord(pvObject);

        rewind(file);

        if (FindChunkSize("AIEX", file) != 0)
        {
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            ReadFileShort(file);
            pvObject->pvCombat->wAttackVertexIndex = ReadFileShort(file);
            pvObject->pvCombat->iCombatSphereSize = ReadFileShort(file);
        }
    }
    else
    {
        pvObject->pvCombat = NULL;
    }

    CloseFile(file);

    PlayAnimation(pvObject, 0, 0);
    PlayAnimation(pvObject, 0, 0);

    pvObject->pv3DArtFrame = NULL;
    FreeMemory(pvObject->pvAnimation);
    pvObject->pvAnimation = NULL;

    Log("GENERAL.LOG", "OpenAiAnim( %s, %p ) Finished", strFileName, pvObject);
}

// Address: 0x0002F792
// Address: 0x0002F792
int EnsureAiAnimationGroup(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAiAnimation;

    pvAiAnimation = pvObject->pvAiAnimation;

    if (recSystemTaskAnimation1F29BC.iAnimationSystem != 0 && pvAiAnimation != NULL
        && pvObject->b3DArtObject != 1 && pvAiAnimation->iCurrentAnimation != pvObject->iAnimationGroup)
    {
        SetAiAnimation(pvObject, pvObject->iAnimationGroup, 0);
    }

    return TRUE;
}

// Address: 0x0002F820
void SetAiAnimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    pvAnimation = pvObject->pvAiAnimation;

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 0)
    {
        return;
    }
    if (pvAnimation == NULL)
    {
        return;
    }
    if (pvObject->b3DArtObject == 1)
    {
        return;
    }

    if (pvAnimation->iCurrentAnimation == iAnimationGroup && pvAnimation->bAnimationRanOut == 0)
    {
        pvAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
        return;
    }

    pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
    pvAnimation->iNextAnimation = (int16_t)iAnimationGroup;
    pvAnimation->bAnimationFlag = bFlag;

    if (iAnimationGroup == AI_ANIMATION_GROUP_NONE)
    {
        return;
    }

    pvAnimation->bFrameDelayCount = pvAnimation->bFrameDelaySeed;
    pvAnimation->iProgramCounter = 0;
    pvAnimation->bUnknown9 = 0;
    pvAnimation->bAnimationRanOut = 0;
    pvAnimation->bUnknownB = 0;
    pvAnimation->bFrameDelay = 0;
    pvAnimation->bLoopCounter = 0;
    pvAnimation->bReversePlay = 0;
    pvAnimation->bCommandCounter = 0;
    pvAnimation->bSoundHandle = (char)0xFF;
    pvObject->wCharacterAnimationHandle = -1;
    pvObject->wCharacterAnimationFrame = -1;
    memset(&pvAnimation->recPosition.wX, 0, 6);
    memset(&pvAnimation->recRotation.wX, 0, 6);

    if (pvAnimation->rgpAnimationGroup[iAnimationGroup] == NULL)
    {
        if (pvAnimation->rgpAnimationGroup[pvObject->iAnimationGroup] == NULL)
        {
            pvAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
            return;
        }
        pvAnimation->iNextAnimation = pvObject->iAnimationGroup;
    }

    pvAnimation->bAnimationFlag = (char)(pvAnimation->bAnimationFlag
        + (unsigned char)pvAnimation->rgpAnimationGroup[pvAnimation->iNextAnimation]->iFrameCount);

    StepAiAnimation(pvObject);
}

// Address: 0x0002F9A9
// Address: 0x0002F9A9
void StepAiAnimation(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;
    AiAnimationGroupRecord *pvGroupRecord;
    int *piPosition;
    int iFrameCount;
    int iStep;
    int iCommand;
    int iCombatCommand;
    int iDelay;
    int iSoundHandle;
    int iVolume;
    int iPan;

    pvAnimation = pvObject->pvAiAnimation;
    iFrameCount = 0;

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 0)
    {
        return;
    }
    if (pvAnimation == NULL)
    {
        return;
    }
    if (pvObject->b3DArtObject == 1)
    {
        return;
    }

    if (pvAnimation->bFrameDelay != 0)
    {
        if (pvAnimation->bFrameDelay == (char)0xFF)
        {
            return;
        }
        iDelay = (unsigned char)pvAnimation->bFrameDelay - recFrameRateState1A461C.iFrameStep;
        if (iDelay > 0)
        {
            pvAnimation->bFrameDelay = (char)iDelay;
            return;
        }
        pvAnimation->bFrameDelay = 0;
    }

    if (pvAnimation->iCurrentAnimation == AI_ANIMATION_GROUP_NONE
        && pvAnimation->iNextAnimation == AI_ANIMATION_GROUP_NONE)
    {
        PlayAnimation(pvObject, pvObject->iAnimationGroup, FALSE);
        return;
    }

    if (pvAnimation->bSoundHandle != (char)0xFF
        && GetSoundStatus((unsigned char)pvAnimation->bSoundHandle) != SMP_PLAYING)
    {
        pvAnimation->bSoundHandle = (char)0xFF;
    }

    if (pvAnimation->bAnimationRanOut != 0
#if defined(PORTED)
        && pvAnimation->iCurrentAnimation != AI_ANIMATION_GROUP_NONE
#endif
        && pvAnimation->rgpAnimationGroup[pvAnimation->iCurrentAnimation]->bGroupType == 2
        && pvAnimation->iNextAnimation != pvObject->iAnimationGroup
        && pvAnimation->iNextAnimation != AI_ANIMATION_GROUP_NONE)
    {
        pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
    }
    else if (pvAnimation->bAnimationRanOut != 0
#if defined(PORTED)
             && pvAnimation->iCurrentAnimation != AI_ANIMATION_GROUP_NONE
#endif
             && pvAnimation->rgpAnimationGroup[pvAnimation->iCurrentAnimation]->bGroupType == 1
             && pvAnimation->iNextAnimation != AI_ANIMATION_GROUP_NONE
             && pvAnimation->iNextAnimation != pvObject->iAnimationGroup)
    {
        pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
    }

    if (pvAnimation->iCurrentAnimation == AI_ANIMATION_GROUP_NONE)
    {
        pvAnimation->iCurrentAnimation = pvAnimation->iNextAnimation;
        pvAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
        pvAnimation->bFrameDelaySeed = pvAnimation->bAnimationFlag;
        pvAnimation->bFrameDelayCount = pvAnimation->bFrameDelaySeed;
        pvAnimation->iProgramCounter = 0;
        pvAnimation->bUnknown9 = 0;
        pvAnimation->bAnimationRanOut = 0;
        pvAnimation->bUnknownB = 0;
        pvAnimation->bFrameDelay = 0;
        pvAnimation->bLoopCounter = 0;
        pvAnimation->bReversePlay = 0;
        pvAnimation->bSoundHandle = (char)0xFF;
        pvAnimation->bFramesPlayed = 0;
        pvAnimation->bCommandCounter = 0;
        pvObject->wCharacterAnimationHandle = -1;
        pvObject->wCharacterAnimationFrame = -1;
        memset(&pvAnimation->recPosition.wX, 0, 6);
        memset(&pvAnimation->recRotation.wX, 0, 6);
    }

    if (pvAnimation->bReversePlay == 1)
    {
        iStep = -1;
    }
    else
    {
        iStep = 1;
    }

    pvGroupRecord = pvAnimation->rgpAnimationGroup[pvAnimation->iCurrentAnimation];

    if (recFrameRateState1A461C.iFrameStep != 0)
    {
        if (pvAnimation->bFrameDelayCount == 0)
        {
            iFrameCount = recFrameRateState1A461C.iFrameStep - 1;
            pvAnimation->bFrameDelayCount = pvAnimation->bFrameDelaySeed;
            pvAnimation->iProgramCounter += iStep;
            pvAnimation->bFramesPlayed += iStep;
            pvAnimation->bUnknownB = 0;
            memset(&pvAnimation->recPosition.wX, 0, 6);
            memset(&pvAnimation->recRotation.wX, 0, 6);
        }
        --pvAnimation->bFrameDelayCount;
    }

    while (TRUE)
    {
        if (pvAnimation->bReversePlay == 1)
        {
            pvAnimation->bUnknownB = 0;
            pvAnimation->bAnimationRanOut = 0;
            memset(&pvAnimation->recPosition.wX, 0, 6);
            memset(&pvAnimation->recRotation.wX, 0, 6);
            if (pvAnimation->iProgramCounter <= 0)
            {
                break;
            }
        }

        iCommand = DecodeAnimationCommand((char *)pvGroupRecord + 5 + 3 * pvAnimation->iProgramCounter);

        switch (iCommand)
        {
            case 0:
                --iFrameCount;
                if (iFrameCount == -1)
                {
                    pvObject->wCharacterAnimationHandle = iAnimationParameter0;
                    pvObject->wCharacterAnimationFrame = iAnimationParameter1;
                    return;
                }
                pvAnimation->iProgramCounter += iStep;
                pvAnimation->bFramesPlayed += iStep;
                pvAnimation->bUnknownB = 0;
                memset(&pvAnimation->recPosition.wX, 0, 6);
                memset(&pvAnimation->recRotation.wX, 0, 6);
                continue;

            case 1:
                pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
                if (pvAnimation->bSoundHandle != (char)0xFF)
                {
                    StopSoundHandle((unsigned char)pvAnimation->bSoundHandle);
                    pvAnimation->bSoundHandle = (char)0xFF;
                }
                goto AnimationFinished;

            case 2:
                if (pvAnimation->bCommandCounter != 0)
                {
                    --pvAnimation->bCommandCounter;
                    if (pvAnimation->bCommandCounter == 0)
                    {
                        ++pvAnimation->iProgramCounter;
                        continue;
                    }
                    goto SetAnimationProgramCounter;
                }
                if (pvAnimation->bReversePlay != 1)
                {
                    goto SetAnimationProgramCounter;
                }
                --pvAnimation->iProgramCounter;
                continue;

            SetAnimationProgramCounter:
                pvAnimation->iProgramCounter = (int16_t)iAnimationParameter0;
                pvAnimation->bUnknownB = 0;
                memset(&pvAnimation->recPosition.wX, 0, 6);
                memset(&pvAnimation->recRotation.wX, 0, 6);
                continue;

            case 3:
                if (pvAnimation->bCommandCounter != 0)
                {
                    ++pvAnimation->iProgramCounter;
                }
                else if (pvAnimation->bReversePlay == 1)
                {
                    --pvAnimation->iProgramCounter;
                }
                else if (pvAnimation->bAnimationRanOut != 1
                         && (pvAnimation->iNextAnimation == AI_ANIMATION_GROUP_NONE
                             || pvAnimation->iNextAnimation == pvAnimation->iCurrentAnimation))
                {
                    ++pvAnimation->iProgramCounter;
                }
                else if (pvGroupRecord->bGroupType == 2
                         && pvAnimation->iNextAnimation == pvObject->iAnimationGroup)
                {
                    ++pvAnimation->iProgramCounter;
                }
                else
                {
                    pvAnimation->iProgramCounter = (int16_t)iAnimationParameter0;
                    pvAnimation->bAnimationRanOut = 1;
                    pvAnimation->bUnknownB = 0;
                    memset(&pvAnimation->recPosition.wX, 0, 6);
                    memset(&pvAnimation->recRotation.wX, 0, 6);
                }
                continue;

            case 4:
                piPosition = GetMapPositionBlock(pvObject);
                iPan = GetSoundPan(piPosition);
                iVolume = GetSoundVolume(&pvObject->recPosition.iX, 0);
                if (pvObject == pvPlayerObject)
                {
                    SetFirstSoundEffectHandle(0);
                }
                iSoundHandle = GetSoundEffectHandle(
                    GetSurfaceSoundNumber(pvObject, iAnimationParameter0), iAnimationParameter1 << 6,
                    iVolume, iPan);
                SetFirstSoundEffectHandle(SOUND_EFFECT_SEARCH_START_INDEX);
                SetSampleVolume(iSoundHandle, iVolume);
                SetSampleHandleUserData(iSoundHandle, 0, (intptr_t)pvObject);
                SetSampleHandleUserData(iSoundHandle, 7, iAnimationParameter0);
                pvAnimation->bSoundHandle = (char)iSoundHandle;
                pvAnimation->iProgramCounter += iStep;
                continue;

            case 5:
                pvAnimation->bUnknownB = 1;
                pvAnimation->iProgramCounter += iStep;
                continue;

            case 6:
                if (pvAnimation->bReversePlay == 1)
                {
                    --pvAnimation->iProgramCounter;
                }
                else
                {
                    pvAnimation->recPosition.wX = (int16_t)(iAnimationParameter0 << 8);
                    pvAnimation->recPosition.wY = (int16_t)(iAnimationParameter1 << 8);
                    pvAnimation->recPosition.wZ = (int16_t)(iAnimationParameter2 << 8);
                    ++pvAnimation->iProgramCounter;
                }
                continue;

            case 7:
                if (pvAnimation->bReversePlay == 1)
                {
                    --pvAnimation->iProgramCounter;
                }
                else
                {
                    if (iAnimationParameter0 == 0)
                    {
                        pvAnimation->recPosition.wX = (int16_t)iAnimationParameter1;
                    }
                    else if (iAnimationParameter0 == 1)
                    {
                        pvAnimation->recPosition.wY = (int16_t)iAnimationParameter1;
                    }
                    else
                    {
                        pvAnimation->recPosition.wZ = (int16_t)iAnimationParameter1;
                    }
                    ++pvAnimation->iProgramCounter;
                }
                continue;

            case 8:
                if (pvAnimation->bReversePlay == 1)
                {
                    --pvAnimation->iProgramCounter;
                }
                else
                {
                    pvAnimation->recRotation.wX = (int16_t)(iAnimationParameter0 * 8);
                    pvAnimation->recRotation.wY = (int16_t)(iAnimationParameter1 * 8);
                    pvAnimation->recRotation.wZ = (int16_t)(iAnimationParameter2 * 8);
                    ++pvAnimation->iProgramCounter;
                }
                continue;

            case 9:
                if (pvAnimation->bReversePlay == 1)
                {
                    --pvAnimation->iProgramCounter;
                }
                else
                {
                    if (iAnimationParameter0 == 0)
                    {
                        pvAnimation->recRotation.wX = (int16_t)iAnimationParameter1;
                    }
                    else if (iAnimationParameter0 == 1)
                    {
                        pvAnimation->recRotation.wY = (int16_t)iAnimationParameter1;
                    }
                    else
                    {
                        pvAnimation->recRotation.wZ = (int16_t)iAnimationParameter1;
                    }
                    ++pvAnimation->iProgramCounter;
                }
                continue;

            case 10:
                if (pvAnimation->bReversePlay == 1)
                {
                    --pvAnimation->iProgramCounter;
                }
                else if (pvAnimation->rgpAnimationGroup[iAnimationParameter0] != NULL
                         && pvAnimation->rgpAnimationGroup[iAnimationParameter0]->iLastProgramCounter
                            > iAnimationParameter1)
                {
                    pvAnimation->iCurrentAnimation = (int16_t)iAnimationParameter0;
                    pvAnimation->iProgramCounter = (int16_t)iAnimationParameter1;
                    pvGroupRecord = pvAnimation->rgpAnimationGroup[pvAnimation->iCurrentAnimation];
                }
                else
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "animate.c");
                    SysExit(63);
                    ++pvAnimation->iProgramCounter;
                }
                continue;

            case 11:
                RunAnimationWaterCommand(pvObject, iAnimationParameter0);
                pvAnimation->iProgramCounter += iStep;
                continue;

            case 12:
                pvAnimation->bFrameDelay = (char)iAnimationParameter0;
                pvAnimation->iProgramCounter += iStep;
                if (pvAnimation->bFrameDelay == 0)
                {
                    continue;
                }
                return;

            case 13:
                if (pvAnimation->bReversePlay != 0)
                {
                    --pvAnimation->iProgramCounter;
                }
                else
                {
                    ++pvAnimation->iProgramCounter;
                    pvAnimation->bLoopCounter = (char)iAnimationParameter0;
                }
                continue;

            case 14:
                if (pvAnimation->bReversePlay != 0)
                {
                    --pvAnimation->iProgramCounter;
                }
                else if (pvAnimation->bLoopCounter != 0)
                {
                    --pvAnimation->bLoopCounter;
                    pvAnimation->iProgramCounter = (int16_t)iAnimationParameter0;
                }
                else
                {
                    ++pvAnimation->iProgramCounter;
                }
                continue;

            case 15:
                if (pvAnimation->bReversePlay != 1)
                {
                    iCombatCommand = RunAnimationCombatCommand(pvObject);
                    switch (iCombatCommand)
                    {
                        case 0:
                            ++pvAnimation->iProgramCounter;
                            continue;

                        case 1:
                            return;

                        case 2:
                            pvAnimation->iProgramCounter = (int16_t)(pvGroupRecord->iLastProgramCounter - 2);
                            pvAnimation->bUnknownB = 0;
                            pvAnimation->bAnimationRanOut = 1;
                            memset(&pvAnimation->recPosition.wX, 0, 6);
                            memset(&pvAnimation->recRotation.wX, 0, 6);
                            pvObject->wCharacterAnimationHandle = pvObject->wUnknown255;
                            pvObject->wCharacterAnimationFrame = pvObject->wUnknown253;
                            break;

                        case 3:
                            pvAnimation->iProgramCounter = (int16_t)iAnimationParameter2;
                            pvAnimation->bUnknownB = 0;
                            pvAnimation->bAnimationRanOut = 1;
                            memset(&pvAnimation->recPosition.wX, 0, 6);
                            memset(&pvAnimation->recRotation.wX, 0, 6);
                            continue;

                        default:
                            ++pvAnimation->iProgramCounter;
                            continue;
                    }
                    return;
                }
                --pvAnimation->iProgramCounter;
                break;

            default:
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "animate.c");
                SysExit(44);
                return;
        }
    }

    pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
    if (pvAnimation->bSoundHandle != (char)0xFF)
    {
        StopSoundHandle((unsigned char)pvAnimation->bSoundHandle);
        pvAnimation->bSoundHandle = (char)0xFF;
    }

AnimationFinished:
    StepAiAnimation(pvObject);
}

// Address: 0x0002F5FB
// Address: 0x0002F5FB
int AiAnimationGroupIsLoaded(struct ObjectRecord *pvObject, int iAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvAiAnimation != NULL
        && pvObject->pvAiAnimation->rgpAnimationGroup[iAnimationGroup] != NULL;
}

// Address: 0x0002F64C
// Address: 0x0002F64C
void PlayAnimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    pvAnimation = pvObject->pvAiAnimation;

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 0)
    {
        return;
    }
    if (pvAnimation == NULL)
    {
        return;
    }
    if (pvObject->b3DArtObject == 1)
    {
        return;
    }

    if (pvAnimation->iCurrentAnimation == pvObject->iAnimationGroup)
    {
        if (pvObject->iAnimationGroup == iAnimationGroup)
        {
            return;
        }
        pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
    }

    if (pvAnimation->iCurrentAnimation == AI_ANIMATION_GROUP_NONE
        || pvAnimation->iNextAnimation == AI_ANIMATION_GROUP_NONE
        || pvAnimation->iNextAnimation <= iAnimationGroup
        || pvAnimation->iCurrentAnimation == pvAnimation->iNextAnimation)
    {
        pvAnimation->iNextAnimation = (int16_t)iAnimationGroup;
        pvAnimation->bAnimationFlag = bFlag;

        if (iAnimationGroup == AI_ANIMATION_GROUP_NONE)
        {
            return;
        }

        if (pvAnimation->rgpAnimationGroup[iAnimationGroup] == NULL)
        {
            if (pvAnimation->rgpAnimationGroup[pvObject->iAnimationGroup] == NULL)
            {
                pvAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
                return;
            }
            pvAnimation->iNextAnimation = pvObject->iAnimationGroup;
        }

        pvAnimation->bAnimationFlag = (char)(pvAnimation->bAnimationFlag
            + (unsigned char)pvAnimation->rgpAnimationGroup[pvAnimation->iNextAnimation]->iFrameCount);

        if (pvAnimation->iCurrentAnimation == AI_ANIMATION_GROUP_NONE)
        {
            StepAiAnimation(pvObject);
        }
    }
}

// Address: 0x00030525
// Address: 0x00030525
void PlayAnimationGroupFrames(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag, int iFrameCount)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;
    AiAnimationGroupRecord *pvGroupRecord;
    int iCommand;

    pvAnimation = pvObject->pvAiAnimation;

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 0)
    {
        return;
    }
    if (pvAnimation == NULL)
    {
        return;
    }
    if (pvObject->b3DArtObject == 1)
    {
        return;
    }

    if (pvAnimation->iCurrentAnimation == iAnimationGroup && pvAnimation->bAnimationRanOut == 0
        && (unsigned char)pvAnimation->bFramesPlayed >= iFrameCount)
    {
        pvAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
        return;
    }

    if (pvAnimation->bSoundHandle != (char)0xFF
        && GetSoundStatus((unsigned char)pvAnimation->bSoundHandle) != SMP_PLAYING)
    {
        pvAnimation->bSoundHandle = (char)0xFF;
    }

    pvAnimation->iCurrentAnimation = (int16_t)iAnimationGroup;
    pvAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
    pvAnimation->bFrameDelaySeed = (char)(bFlag
        + (unsigned char)pvAnimation->rgpAnimationGroup[iAnimationGroup]->iFrameCount);
    pvAnimation->bFrameDelayCount = pvAnimation->bFrameDelaySeed;
    pvAnimation->iProgramCounter = 0;
    pvAnimation->bAnimationRanOut = 0;
    pvAnimation->bUnknown9 = 0;
    pvAnimation->bUnknownB = 0;
    pvAnimation->bFrameDelay = 0;
    pvAnimation->bLoopCounter = 0;
    pvAnimation->bReversePlay = 0;
    pvAnimation->bSoundHandle = (char)0xFF;
    pvAnimation->bFramesPlayed = 0;
    pvAnimation->bCommandCounter = 0;
    pvObject->wCharacterAnimationHandle = -1;
    pvObject->wCharacterAnimationFrame = -1;
    memset(&pvAnimation->recPosition.wX, 0, 6);
    memset(&pvAnimation->recRotation.wX, 0, 6);

    pvGroupRecord = pvAnimation->rgpAnimationGroup[pvAnimation->iCurrentAnimation];

    for (;;)
    {
        iCommand = DecodeAnimationCommand((char *)pvGroupRecord + 5 + 3 * pvAnimation->iProgramCounter);

        switch (iCommand)
        {
            case 0:
                if (iFrameCount-- <= 0)
                {
                    pvObject->wCharacterAnimationHandle = iAnimationParameter0;
                    pvObject->wCharacterAnimationFrame = iAnimationParameter1;
                    return;
                }
                ++pvAnimation->bFramesPlayed;
                break;

            case 1:
                pvAnimation->iCurrentAnimation = AI_ANIMATION_GROUP_NONE;
                if (pvAnimation->bSoundHandle != (char)0xFF)
                {
                    StopSoundHandle((unsigned char)pvAnimation->bSoundHandle);
                    pvAnimation->bSoundHandle = (char)0xFF;
                }
                StepAiAnimation(pvObject);
                return;

            case 10:
                if (pvAnimation->rgpAnimationGroup[iAnimationParameter0] != NULL
                    && pvAnimation->rgpAnimationGroup[iAnimationParameter0]->iLastProgramCounter
                        < iAnimationParameter1)
                {
                    pvAnimation->iCurrentAnimation = (int16_t)iAnimationParameter0;
                    pvAnimation->iProgramCounter = (int16_t)iAnimationParameter1;
                    pvGroupRecord = pvAnimation->rgpAnimationGroup[pvAnimation->iCurrentAnimation];
                }
                else
                {
                    ++pvAnimation->iProgramCounter;
                }
                break;
        }

        ++pvAnimation->iProgramCounter;
    }
}

// Address: 0x00030FAD
// Address: 0x00030FAD
int RunAnimationCombatCommand(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (pvObject == NULL)
    {
        return 0;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL)
    {
        return 0;
    }

    switch (iAnimationParameter0)
    {
        case 1:
            if ((pvObject->iActionFlag & 3) != 0)
            {
                pvObject->iActionFlag &= ~2;
                pvObject->iAction &= ~2;
                pvObject->iAction |= pvObject->iActionFlag;
                return 2;
            }
            return 0;

        case 2:
            if ((pvObject->iActionFlag & 3) != 0)
            {
                pvObject->iActionFlag &= ~1;
                pvObject->iAction &= ~1;
                pvObject->iAction |= pvObject->iActionFlag;
                return 2;
            }
            return 0;

        case 3:
            return 0;

        case 4:
            if (pvObject->bFallFlag != 0)
            {
                return 3;
            }
            return 0;

        case 8:
            if (pvObject == pvPlayerObject && recControlKeys1AF260.iBackward != 0)
            {
                if (IsHoldingWeapon(pvPlayerObject) != 0)
                {
                    pvAnimation->bAnimationRanOut = 1;
                    PlayAnimationGroupFrames(pvObject, ANIM_FIGHT_RUN, 0, iAnimationParameter1);
                    pvObject->bMoveState |= 0x30;
                    WalkForward(pvObject, 1);
                    return 1;
                }

                pvAnimation->bAnimationRanOut = 1;
                if (pvObject->bTorchBurn != 0)
                {
                    PlayAnimationGroupFrames(pvObject, ANIM_RUN_TORCH, 0, iAnimationParameter1);
                }
                else
                {
                    PlayAnimationGroupFrames(pvObject, ANIM_RUN, 0, iAnimationParameter1);
                }
                pvObject->bMoveState |= 0x30;
                MoveForward(pvObject, 1);
                return 1;
            }
            return 0;

        default:
            return 0;
    }
}

// Address: 0x000311AF
// Address: 0x000311AF
int GetAiAnimationGroup(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvAiAnimation->iCurrentAnimation;
}

// Address: 0x000311DB
// Address: 0x000311DB
int GetAiNextAnimationGroup(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvAiAnimation->iNextAnimation;
}

// Address: 0x00031263
// Address: 0x00031263
int GetAiAnimationProgramCounter(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvAiAnimation->iProgramCounter;
}

// Address: 0x000312C0
// Address: 0x000312C0
int GetAiAnimationReversePlayFlag(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return (unsigned char)pvObject->pvAiAnimation->bReversePlay;
}

// Address: 0x000312EE
// Address: 0x000312EE
void SetAiAnimationReversePlayFlag(struct ObjectRecord *pvObject, char bFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->pvAiAnimation->bReversePlay = bFlag;
}

// Address: 0x000314CE
// Address: 0x000314CE
void RunAnimationWaterCommand(struct ObjectRecord *pvObject, int iFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    if ((iFlag & 1) != 0 && pvObject->bDeepWaterState == 5)
    {
        AddFlatEffectAtObject(pvObject, 9600);
    }
    if ((iFlag & 2) != 0 && pvObject->bDeepWaterState == 1)
    {
        AddFlatEffectAtObject(pvObject, 9472);
    }
    if ((iFlag & 4) != 0 && pvObject->bDeepWaterState == 1)
    {
        AddFlatEffectAtObject(pvObject, 9472);
    }
    if ((iFlag & 8) != 0 && pvObject->bDeepWaterState == 6)
    {
        AddFlatEffectAtObject(pvObject, 9984);
    }
    if ((iFlag & 0x10) != 0)
    {
        perhaps_iCameraAngleShake1A36B6 += 32;
        if (perhaps_iCameraAngleShake1A36B6 > 32)
        {
            perhaps_iCameraAngleShake1A36B6 = 32;
        }
    }
}

// Address: 0x00164800
// Address: 0x00164800
int DecodeAnimationCommand(char *pFrameRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned short usFrameWord;
    unsigned int dwParameterField;
    int iParameter;

    usFrameWord = *(unsigned short *)pFrameRecord;
    dwParameterField = ((unsigned int)(unsigned char)pFrameRecord[2] << 16) | (unsigned int)usFrameWord;
    dwParameterField >>= 4;

    iAnimationCommand = usFrameWord & 0xF;

    switch (rgucAnimationCommandFormat160100[iAnimationCommand])
    {
        case 1:
            if ((dwParameterField & 0x80000) != 0)
            {
                dwParameterField |= 0xFF000000;
            }
            iAnimationParameter0 = (int)dwParameterField;
            iAnimationParameter1 = 0;
            iAnimationParameter2 = 0;
            iAnimationParameter3 = 0;
            break;

        case 2:
            iParameter = dwParameterField & 0x3FF;
            if ((dwParameterField & 0x200) != 0)
            {
                iParameter |= 0xFFFFFC00;
            }
            iAnimationParameter0 = iParameter;
            iParameter = (dwParameterField >> 10) & 0x3FF;
            if (((dwParameterField >> 10) & 0x200) != 0)
            {
                iParameter |= 0xFFFFFC00;
            }
            iAnimationParameter1 = iParameter;
            iAnimationParameter2 = 0;
            iAnimationParameter3 = 0;
            break;

        case 3:
            iParameter = dwParameterField & 0x3F;
            if ((dwParameterField & 0x20) != 0)
            {
                iParameter |= 0xFFFFFFC0;
            }
            iAnimationParameter0 = iParameter;
            iParameter = (dwParameterField >> 6) & 0x3F;
            if (((dwParameterField >> 6) & 0x20) != 0)
            {
                iParameter |= 0xFFFFFFC0;
            }
            iAnimationParameter1 = iParameter;
            iParameter = (dwParameterField >> 12) & 0x3F;
            if (((dwParameterField >> 12) & 0x20) != 0)
            {
                iParameter |= 0xFFFFFFC0;
            }
            iAnimationParameter2 = iParameter;
            iAnimationParameter3 = (dwParameterField & 0xC00000) >> 18;
            break;

        case 4:
            iParameter = dwParameterField & 0x1F;
            if ((dwParameterField & 0x10) != 0)
            {
                iParameter |= 0xFFFFFE00;
            }
            iAnimationParameter0 = iParameter;
            iParameter = (dwParameterField >> 5) & 0x1F;
            if (((dwParameterField >> 5) & 0x10) != 0)
            {
                iParameter |= 0xFFFFFE00;
            }
            iAnimationParameter1 = iParameter;
            iParameter = (dwParameterField >> 10) & 0x1F;
            if (((dwParameterField >> 10) & 0x10) != 0)
            {
                iParameter |= 0xFFFFFE00;
            }
            iAnimationParameter2 = iParameter;
            iParameter = (dwParameterField >> 15) & 0x1F;
            if (((dwParameterField >> 15) & 0x10) != 0)
            {
                iParameter |= 0xFFFFFE00;
            }
            iAnimationParameter3 = iParameter;
            break;

        case 5:
            iAnimationParameter0 = dwParameterField & 3;
            iParameter = (dwParameterField >> 2) & 0x3FFFF;
            if ((iParameter & 0x20000) != 0)
            {
                iParameter |= 0xFFFC0000;
            }
            iAnimationParameter1 = iParameter;
            iAnimationParameter2 = 0;
            iAnimationParameter3 = 0;
            break;

        case 6:
            iParameter = dwParameterField & 0x3F;
            if ((dwParameterField & 0x20) != 0)
            {
                iParameter |= 0xFFFFFFC0;
            }
            iAnimationParameter0 = iParameter;
            iParameter = (dwParameterField >> 6) & 0x7F;
            if (((dwParameterField >> 6) & 0x40) != 0)
            {
                iParameter |= 0xFFFFF800;
            }
            iAnimationParameter1 = iParameter;
            iParameter = (dwParameterField >> 13) & 0x7F;
            if (((dwParameterField >> 13) & 0x40) != 0)
            {
                iParameter |= 0xFFFFF800;
            }
            iAnimationParameter2 = iParameter;
            iAnimationParameter3 = 0;
            break;

        default:
            iAnimationParameter0 = 0;
            iAnimationParameter1 = 0;
            iAnimationParameter2 = 0;
            iAnimationParameter3 = 0;
            break;
    }

    return iAnimationCommand;
}

// Address: 0x0002ED88
// Address: 0x0002ED88
int16_t *LoadAnimation(char *strFileName, int16_t *pvFrameHandleList)
{
    LOG_INCOMPLETE_FUNCTION()

    int iObjectHandle;
    char *strAnimationFile;
    FILE *file;
    int iFrameCount;
    int16_t *pvFrameHandle;
    int iFrameIndex;
    int iObjectHandlePart;

    Log("GENERAL.LOG", "LoadAnimation( %s, %p ) Loading animation file", strFileName, pvFrameHandleList);

    iObjectHandle = ManLoad3dObject(strFileName);

    strcpy(strArtPath, MakeArtPath(strFileName));
    ChangeFileExtension(strArtPath, "3DC");
    strAnimationFile = strArtPath;
    if (FileExists(strArtPath) == FALSE)
    {
        ChangeFileExtension(strArtPath, "3D");
    }

    file = fopenRedguard(strAnimationFile, "rb");
    fseek(file, ANIMATION_FILE_FRAME_COUNT_OFFSET, SEEK_SET);
    iFrameCount = ReadFileInt(file);
    CloseFile(file);

    if (iFrameCount < ANIMATION_FRAME_HANDLE_COUNT_MIN)
    {
        iFrameCount = ANIMATION_FRAME_HANDLE_COUNT_MIN;
    }
    if (iFrameCount > ANIMATION_FRAME_HANDLE_COUNT_MAX)
    {
        iFrameCount = ANIMATION_FRAME_HANDLE_COUNT_MAX;
    }

    if (pvFrameHandleList == NULL)
    {
        pvFrameHandleList = AllocateMemory(sizeof(int16_t) * (iFrameCount + 1));
        pvFrameHandleList[0] = (int16_t)iFrameCount;
        pvFrameHandle = pvFrameHandleList + 1;
    }
    else
    {
        pvFrameHandle = AllocateMemory(sizeof(int16_t) * (pvFrameHandleList[0] + iFrameCount + 1));
        memcpy(pvFrameHandle, pvFrameHandleList, sizeof(int16_t) * (pvFrameHandleList[0] + 1));
        FreeMemory(pvFrameHandleList);
        pvFrameHandleList = pvFrameHandle;
        pvFrameHandle += pvFrameHandleList[0] + 1;
        pvFrameHandleList[0] = (int16_t)(pvFrameHandleList[0] + iFrameCount);
    }

    iObjectHandlePart = (iObjectHandle & 0xFF) << 8;
    for (iFrameIndex = 0; iFrameIndex < iFrameCount; iFrameIndex++)
    {
        *pvFrameHandle = (int16_t)(iObjectHandlePart | iFrameIndex);
        pvFrameHandle++;
    }

    Log("GENERAL.LOG", "LoadAnimation( %s, %p ) Finished", strAnimationFile, pvFrameHandleList);

    return pvFrameHandleList;
}

// Address: 0x0003159C
// Address: 0x0003159C
int CountModelFrames(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strModelFile;
    FILE *file;
    int iFrameCount;

    strcpy(strArtPath, MakeArtPath(strFileName));
    ChangeFileExtension(strArtPath, "3DC");
    strModelFile = strArtPath;
    if (FileExists(strArtPath) == FALSE)
    {
        ChangeFileExtension(strArtPath, "3D");
        if (FileExists(strModelFile) == FALSE)
        {
            strFileAccessError = strModelFile;
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "animate.c");
            SysExit(33);
        }
    }

    file = fopenRedguard(strModelFile, "rb");
    fseek(file, ANIMATION_FILE_FRAME_COUNT_OFFSET, SEEK_SET);
    iFrameCount = ReadFileInt(file);
    CloseFile(file);

    if (iFrameCount < ANIMATION_FRAME_HANDLE_COUNT_MIN)
    {
        iFrameCount = ANIMATION_FRAME_HANDLE_COUNT_MIN;
    }
    if (iFrameCount > ANIMATION_FRAME_HANDLE_COUNT_MAX)
    {
        return ANIMATION_FRAME_HANDLE_COUNT_MAX;
    }

    return iFrameCount;
}

// Address: 0x00028F59
// Address: 0x00028F59
int ReadAnimationFrame(unsigned char *pvFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrameValue;

    iFrameValue = *pvFrame++;
    iFrameValue |= *pvFrame++ << 8;
    iFrameValue |= *pvFrame << 16;
    return iFrameValue;
}

// Address: 0x00028FB2
// Address: 0x00028FB2
unsigned char *WriteAnimationFrame(unsigned char *pvFrame, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    *pvFrame++ = (unsigned char)iValue;
    *pvFrame++ = (unsigned char)(iValue >> 8);
    *pvFrame++ = (unsigned char)(iValue >> 16);
    return pvFrame;
}

// Address: 0x00031209
// Address: 0x00031209
int GetAiAnimationGroupFrameCount(struct ObjectRecord *pvObject, int iAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationGroupRecord *pvAnimationGroup;

    pvAnimationGroup = pvObject->pvAiAnimation->rgpAnimationGroup[iAnimationGroup];
    if (pvAnimationGroup != NULL)
    {
        return pvAnimationGroup->iLastProgramCounter;
    }

    return 0;
}

// Address: 0x00030840
// Address: 0x00030840
int ReadAnimationGroupParameterPair(struct ObjectRecord *pvObject, int iAnimationGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationGroupRecord *pvAnimationGroup;
    int iFrame;

    if (pvObject->pvAiAnimation == NULL || pvObject->b3DArtObject == 1)
    {
        return -1;
    }

    pvAnimationGroup = pvObject->pvAiAnimation->rgpAnimationGroup[iAnimationGroup];
    if (pvAnimationGroup == NULL)
    {
        return -1;
    }

    iFrame = 0;

    while (DecodeAnimationCommand((char *)&pvAnimationGroup->rgFrame[iFrame]) != 1)
    {
        if (iAnimationCommand == 0)
        {
            return (iAnimationParameter0 << 8) | iAnimationParameter1;
        }

        iFrame++;
    }

    return -1;
}

// Address: 0x000308F4
// Address: 0x000308F4
int GetAnimationStopTime(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAiAnimation;
    AiAnimationGroupRecord *pvFrameBlock;
    int iFramesPlayed;
    int iFrameDelaySeed;
    int iStartProgramCounter;
    int iCommandIndex;
    int iCommand;

    pvAiAnimation = pvObject->pvAiAnimation;
    iFramesPlayed = 0;

    if (recSystemTaskAnimation1F29BC.iAnimationSystem == 0)
    {
        return 0;
    }

    if (pvObject->b3DArtObject == 1 || pvAiAnimation == NULL
        || pvAiAnimation->iCurrentAnimation == AI_ANIMATION_GROUP_NONE)
    {
        return 0;
    }

    pvFrameBlock = pvAiAnimation->rgpAnimationGroup[pvAiAnimation->iCurrentAnimation];
    if (pvFrameBlock == NULL)
    {
        return 0;
    }

    iFrameDelaySeed = (unsigned char)pvAiAnimation->bFrameDelaySeed;
    iStartProgramCounter = pvAiAnimation->iProgramCounter;
    iCommandIndex = iStartProgramCounter;

    while (TRUE)
    {
        iCommand = DecodeAnimationCommand((char *)pvFrameBlock + 5 + 3 * iCommandIndex);

        switch (iCommand)
        {
            case 0:
                ++iFramesPlayed;
                ++iCommandIndex;
                break;

            case 1:
                return (iFrameDelaySeed * iFramesPlayed << 8) >> 8;

            case 2:
            case 3:
                iCommandIndex = iAnimationParameter0;
                break;

            case 5:
                --iFramesPlayed;
                ++iCommandIndex;
                break;

            case 10:
                if (pvAiAnimation->rgpAnimationGroup[iAnimationParameter0] != NULL
                    && pvAiAnimation->rgpAnimationGroup[iAnimationParameter0]->iLastProgramCounter
                       < iAnimationParameter1)
                {
                    iCommandIndex = iAnimationParameter1;
                    pvFrameBlock = pvAiAnimation->rgpAnimationGroup[iAnimationParameter0];
                }
                else
                {
                    ++iCommandIndex;
                }
                break;

            default:
                ++iCommandIndex;
                break;
        }

        if (iCommandIndex == iStartProgramCounter)
        {
            return 0;
        }
    }
}

// Address: 0x00030AB1
#pragma warning(push)
#pragma warning(disable : 4702)
#pragma warning(disable : 4701)
#pragma warning(disable : 4703)
// Address: 0x00030AB1
struct AiAnimationRecord *RunAnimationCommands(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrameNumber;
    int iCommandIndex;
    int iCommandCount;
    int iSavedIndex;
    struct AiAnimationGroupRecord *pvFrameBlock;
    struct AiAnimationRecord *pvAiAnimation;
    int iCommand;

    pvAiAnimation = pvObject->pvAiAnimation;
    iCommandCount = 0;

    return pvAiAnimation;

    while (TRUE)
    {
        iCommand = DecodeAnimationCommand((char *)pvFrameBlock + 5 + 3 * iCommandIndex);

        switch (iCommand)
        {
            case 0:
                iSavedIndex = iCommandIndex;
                pvObject->wCharacterAnimationHandle = (int16_t)iAnimationParameter0;
                pvObject->wCharacterAnimationFrame = (int16_t)iAnimationParameter1;
                ++iCommandCount;
                ++iCommandIndex;
                continue;

            case 1:
                if (iSavedIndex == -1)
                {
                    pvAiAnimation->iProgramCounter = (int16_t)iFrameNumber;
                }
                else
                {
                    pvAiAnimation->iProgramCounter = (int16_t)iSavedIndex;
                }
                return (struct AiAnimationRecord *)(intptr_t)pvAiAnimation->iProgramCounter;

            case 2:
                iCommandIndex = iAnimationParameter0;
                continue;

            case 3:
                pvAiAnimation->iProgramCounter = (int16_t)iAnimationParameter0;
                if (iSavedIndex != -1)
                {
                    return pvAiAnimation;
                }
                pvAiAnimation->bAnimationRanOut = TRUE;
                continue;

            case 5:
                ++iCommandCount;
                ++iCommandIndex;
                continue;

            case 10:
                if (pvAiAnimation->rgpAnimationGroup[iAnimationParameter0] != NULL
                    && pvAiAnimation->rgpAnimationGroup[iAnimationParameter0]->iLastProgramCounter
                       < iAnimationParameter1)
                {
                    iCommandIndex = iAnimationParameter1;
                    pvFrameBlock = pvAiAnimation->rgpAnimationGroup[iAnimationParameter0];
                }
                else
                {
                    ++iCommandIndex;
                }
                continue;

            default:
                ++iCommandIndex;
                continue;
        }
    }

}
#pragma warning(pop)
