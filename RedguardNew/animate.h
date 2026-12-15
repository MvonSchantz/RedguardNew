#ifndef ANIMATE_H
#define ANIMATE_H

#include "redguard.h"

#include <stdint.h>

struct ObjectRecord;

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x0002F0BE
#define AI_ANIMATION_GROUP_COUNT 178
#define AI_ANIMATION_GROUP_NONE (-1)
#define ANIM_DRAW_SWORD 91
#define ANIM_SHEATH_SWORD 129

#define ANIM_LIGHT_TORCH 149
#define ANIM_UNLIGHT_TORCH 150

#define ANIM_ROPE_GRAB 84

#define ANIM_ROPE_UP 82
#define ANIM_ROPE_DOWN 83

#define ANIM_ROPE_PANIC 79

#define ANIM_TURN_LEFT 14
#define ANIM_TURN_RIGHT 15
#define ANIM_TURN_LEFT_TORCH 16
#define ANIM_TURN_RIGHT_TORCH 17
#define ANIM_FIGHT_TURN_LEFT 96
#define ANIM_FIGHT_TURN_RIGHT 97

#define ANIM_RUN 18
#define ANIM_RUN_TORCH 30
#define ANIM_FIGHT_FORW 92
#define ANIM_ATTACK_LUNGE 106
#define ANIM_SWIM_FORWARD 142


#define ANIM_WALK 20
#define ANIM_WALK_FORWARD_TORCH 21
#define ANIM_FIGHT_RUN 31

#define ANIM_RUN_BACKWARD 19

#define ANIM_FIGHT_BACKWARD 93
#define ANIM_SWIM_BACKWARD 143

#define ANIM_FIGHT_CIRCLE_LEFT 94
#define ANIM_FIGHT_CIRCLE_RIGHT 95

#define ANIM_WALK_BACKWARD 22
#define ANIM_WALK_BACKWARD_TORCH 23
#define ANIM_STEP_LEFT 24
#define ANIM_STEP_LEFT_TORCH 25
#define ANIM_STEP_RIGHT 26
#define ANIM_STEP_RIGHT_TORCH 27

#define ANIM_SHIMMY_LEFT_LEDGE 28
#define ANIM_SHIMMY_RIGHT_LEDGE 29

#define ANIM_FALL_UP_ARMS 58
#define ANIM_FALL 56
#define ANIM_FALL_TORCH 57
#define ANIM_FIGHT_FALL 113
#define ANIM_FIGHT_FALL_ATTACK 115

#define ANIM_MISC1 10
#define ANIM_LAND 65
#define ANIM_LAND_TORCH 66
#define ANIM_FIGHT_LAND 114

#define ANIM_FIGHT_JUMP_START 111
#define ANIM_FIGHT_JUMP 112

#define ANIM_JUMP_START 32
#define ANIM_JUMP_START_TORCH 33
#define ANIM_JUMP_RIGHT_START 34
#define ANIM_JUMP_RIGHT_START_TORCH 35
#define ANIM_JUMP_LEFT_START 36
#define ANIM_JUMP_LEFT_START_TORCH 37

#define ANIM_JUMP_TORCH 38
#define ANIM_JUMP 39
#define ANIM_JUMP_UP_ARMS 40
#define ANIM_JUMP_FORWARD_TORCH 41
#define ANIM_JUMP_FORWARD 42
#define ANIM_JUMP_FORWARD_ARMS 43
#define ANIM_JUMP_RUN 44
#define ANIM_JUMP_RIGHT_TORCH 45
#define ANIM_JUMP_LEFT 46
#define ANIM_JUMP_LEFT_TORCH 47
#define ANIM_JUMP_RUN_ARMS 48
#define ANIM_JUMP_BACKWARD 49
#define ANIM_JUMP_BACKWARD_TORCH 50

#define ANIM_ROPE_JUMP 85

#define ANIM_IDLE_TORCH 5
#define ANIM_IDLE_LEDGE 7
#define ANIM_FIGHT_PANIC 8

#define ANIM_LAND_HURT 73
#define ANIM_LAND_DEATH 74

#define ANIM_FIGHT_LAND_RIGHT 130
#define ANIM_FIGHT_LAND_LEFT 131

#define ANIM_LAND_LEFT 69
#define ANIM_LAND_LEFT_TORCH 70

#define ANIM_SLIDE 75
#define ANIM_SLIDE_BACKWARD 76
#define ANIM_SLIDE_FORWARD_TORCH 77
#define ANIM_SLIDE_BACKWARD_TORCH 78

#define ANIM_FIGHT_LAND_ATTACK 116

#define ANIM_FIGHT_HURT_1 117
#define ANIM_FIGHT_HURT_2 118
#define ANIM_FIGHT_HURT_FRONT 119
#define ANIM_FIGHT_HURT_BACK 120
#define ANIM_EXPLORE_HURT_1 132
#define ANIM_EXPLORE_HURT_2 133

#define ANIM_DEATH_FIGHT_STAB 121
#define ANIM_DEATH_FIGHT_HARD 122
#define ANIM_DEATH_FIGHT_STAB_END 123
#define ANIM_DEATH_FIGHT_HARD_END 124
#define ANIM_DEATH_EXPLORE 134

#define ANIM_SWIM_IDLE 141

// Address: 0x001A3366
#define AI_ANIMATION_COMBAT_STYLE_NONE 0
#define AI_ANIMATION_COMBAT_STYLE_FIGHT 1
#define AI_ANIMATION_COMBAT_STYLE_DEFEND 2

// Address: 0x001A3366
extern const int rgiAnimationGroupCombatStyle1A3366[144];

#pragma pack(push, 1)
typedef struct AiAnimationRecord
{
    int16_t iCurrentAnimation;  // 0x00
    int16_t iNextAnimation;  // 0x02
    char bAnimationFlag;  // 0x04
    int16_t iProgramCounter;  // 0x05
    char bFrameDelaySeed;  // 0x07
    char bFrameDelayCount;  // 0x08, 0x07
    char bUnknown9;  // 0x09
    char bAnimationRanOut;  // 0x0A
    char bUnknownB;  // 0x0B
    char bFrameDelay;  // 0x0C, 0xFF
    char bLoopCounter;  // 0x0D
    char bReversePlay;  // 0x0E
    char bCommandCounter;  // 0x0F
    char bSoundHandle;  // 0x10, 0xFF, 0xFF, 0xFF
    char bFramesPlayed;  // 0x11
    char bUnknown12;  // 0x12
    ShortPoint recPosition;  // 0x13
    ShortPoint recRotation;  // 0x19
    ShortPoint recAppliedRotation;  // 0x1F
    struct AiAnimationGroupRecord *rgpAnimationGroup[AI_ANIMATION_GROUP_COUNT];  // 0x25
} AiAnimationRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(AiAnimationRecordSizeCheck, AiAnimationRecord, 749, 1461);

#pragma pack(push, 1)
typedef struct AnimationFrameRecord
{
    unsigned char bFrameLow;  // 0x00
    unsigned char bFrameMiddle;  // 0x01
    unsigned char bFrameHigh;  // 0x02
} AnimationFrameRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(AnimationFrameRecordSizeCheck, AnimationFrameRecord, 3, 3);

#pragma pack(push, 1)
typedef struct AiAnimationGroupRecord
{
    int16_t iFrameCount;  // 0x00
    int16_t iLastProgramCounter;  // 0x02
    unsigned char bGroupType;  // 0x04
    AnimationFrameRecord rgFrame[1];  // 0x05
} AiAnimationGroupRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(AiAnimationGroupRecordSizeCheck, AiAnimationGroupRecord, 8, 8);

// Address: 0x00028F59
int ReadAnimationFrame(unsigned char *pvFrame);

// Address: 0x00028FB2
unsigned char *WriteAnimationFrame(unsigned char *pvFrame, int iValue);

// Address: 0x0002F0BE
void OpenAiAnim(char *strFileName, struct ObjectRecord *pvObject);

// Address: 0x0002F820
void SetAiAnimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag);

// Address: 0x0002F792
int EnsureAiAnimationGroup(struct ObjectRecord *pvObject);

// Address: 0x000308F4
// Address: 0x000308F4
int GetAnimationStopTime(struct ObjectRecord *pvObject);

// Address: 0x00030AB1
// Address: 0x00030AB1
struct AiAnimationRecord *RunAnimationCommands(struct ObjectRecord *pvObject);

// Address: 0x0002F9A9
void StepAiAnimation(struct ObjectRecord *pvObject);

// Address: 0x0002F5FB
int AiAnimationGroupIsLoaded(struct ObjectRecord *pvObject, int iAnimationGroup);

// Address: 0x0002F64C
void PlayAnimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag);

// Address: 0x00030525
void PlayAnimationGroupFrames(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag, int iFrameCount);

// Address: 0x00030F74
int RunAnimationCombatCommand(struct ObjectRecord *pvObject);

// Address: 0x000311AF
int GetAiAnimationGroup(struct ObjectRecord *pvObject);

// Address: 0x000311DB
int GetAiNextAnimationGroup(struct ObjectRecord *pvObject);

// Address: 0x00031263
int GetAiAnimationProgramCounter(struct ObjectRecord *pvObject);

// Address: 0x000312C0
int GetAiAnimationReversePlayFlag(struct ObjectRecord *pvObject);

// Address: 0x000312EE
void SetAiAnimationReversePlayFlag(struct ObjectRecord *pvObject, char bFlag);

// Address: 0x000314CE
void RunAnimationWaterCommand(struct ObjectRecord *pvObject, int iFlag);

// Address: 0x00160100
#define ANIMATION_COMMAND_FORMAT_COUNT 256

// Address: 0x00164800
int DecodeAnimationCommand(char *pFrameRecord);

// Address: 0x001A334E
extern int iAnimationCommand;

// Address: 0x001A3352
extern int iAnimationParameter0;
extern int iAnimationParameter1;
extern int iAnimationParameter2;
extern int iAnimationParameter3;

// Address: 0x0002ED05
#pragma pack(push, 1)
typedef struct AnimationNameRecord
{
    struct AnimationNameRecord *pNext;  // 0x00
    char *strName;  // 0x04
    int iValue;  // 0x08
} AnimationNameRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(AnimationNameRecordSizeCheck, AnimationNameRecord, 12, 20);

// Address: 0x001A333A
extern AnimationNameRecord *pAnimationNameRecord1A333A;

// Address: 0x0002ED05
void CloseAnimationSystem();

// Address: 0x001A3362
extern char *strArtPath;

#define ANIMATION_FRAME_HANDLE_COUNT_MIN 1
#define ANIMATION_FRAME_HANDLE_COUNT_MAX 255

// Address: 0x0002EE22
#define ANIMATION_FILE_FRAME_COUNT_OFFSET 0x10

// Address: 0x0002ED88
int16_t *LoadAnimation(char *strFileName, int16_t *pvFrameHandleList);

// Address: 0x0003159C
int CountModelFrames(char *strFileName);

// Address: 0x0002ECC1
void OpenAnimationSystem();

// Address: 0x00031209
int GetAiAnimationGroupFrameCount(struct ObjectRecord *pvObject, int iAnimationGroup);

// Address: 0x00030840
int ReadAnimationGroupParameterPair(struct ObjectRecord *pvObject, int iAnimationGroup);

#ifdef __cplusplus
}
#endif

#endif
