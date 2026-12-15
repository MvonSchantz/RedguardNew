#ifndef TASK_H
#define TASK_H

#include "object.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x00175728
#define AI_ART_NAME_BUFFER_SIZE 130

#define AI_HEADER_RECORD_SIZE 0x20
#define AI_HEADER_BUFFER_SIZE 0x21

// Address: 0x00025847
#define AI_ART_LOCK_MARK 's'

// Address: 0x0016002D
#define SCRIPT_ARGUMENT_SIZE_COUNT 11

// Address: 0x00025F55
#define AI_SPHERE_SCALE_FRAME_FLAG 0x04

#define AI_DEFAULT_SIZE_RADIUS 50
#define AI_DEFAULT_SIZE_MIN_MAX 25

// Address: 0x000260E1
#define AI_SPHERE_OBJECT_SCALE 256

extern int iDebugNodeMarker;  // Address: 0x001F29B4

// Address: 0x001F29BC
typedef struct SystemTaskAnimation1F29BC
{
    int iTaskSystem;  // 0x00
    int iAnimationSystem;  // 0x04
} SystemTaskAnimation1F29BC;

extern SystemTaskAnimation1F29BC recSystemTaskAnimation1F29BC;

// Address: 0x001F29D8
extern int iUnknown1F29D8;


#pragma pack(push, 1)
typedef struct TaskScriptRecord1A2103
{
    struct TaskScriptRecord1A2103 * pNext;  // 0x00
    char * strName;  // 0x04
    void * pvScript;  // 0x08
    void * pvOffset0C;  // 0x0C
    void * pvOffset10;  // 0x10
    int16_t iUseCount;  // 0x14
    int iSerial;  // 0x16
} TaskScriptRecord1A2103;
#pragma pack(pop)

RECORD_SIZE_CHECK(TaskScriptRecord1A2103SizeCheck, TaskScriptRecord1A2103, 26, 46);

#define TASK_SCRIPT_RECORD_SIZE 26

// Address: 0x001A2103
extern TaskScriptRecord1A2103 *pvTaskScriptChain1A2103;

extern void *pvTaskScriptStack1A2107;
extern int iTaskScriptStackCount1A210B;
extern int iTaskScriptStackOffset1A211B;

extern intptr_t *piTaskFunctionTable1A20FB;
extern int iTaskFunctionCount1A20FF;

// Address: 0x001A211F
#pragma pack(push, 1)
typedef struct TaskFunctionEntry
{
    char *strName;  // 0x00
    intptr_t ptrFunction;  // 0x04
} TaskFunctionEntry;
#pragma pack(pop)

RECORD_SIZE_CHECK(TaskFunctionEntrySizeCheck, TaskFunctionEntry, 8, 16);

// Address: 0x001A211F
extern TaskFunctionEntry rgTaskFunctionName1A211F[380];

extern void **pvTaskRecordStack1A210F;
extern char *rgbTaskRecordStackMark1A2113;
extern int iTaskRecordStackCount1A2117;

// Address: 0x00160000
extern ObjectRecord *pvScriptRunObject160000;

// Address: 0x00160004
extern intptr_t (*pfScriptFunction160004)(ObjectRecord *pvObject, ...);

// Address: 0x0016000C
extern intptr_t ptrScriptRunHandle16000C;

extern int iScriptRunState160010;
extern int iScriptRunState160014;

extern int16_t wScriptRunState160018;
extern unsigned char bScriptRunState16001A;
extern unsigned char bScriptRunState16001B;

// Address: 0x0016001C
extern unsigned char bScriptRunState16001C;

typedef enum AiMode
{
    AI_NONE = 0,
    AI_TURN_TO = 1,
    AI_MOVE_TO = 2,
    AI_TURN_NEAREST = 3,
    AI_MOVE_NEAREST = 4,
    AI_FIND_PLAYER = 5,
    AI_PLAYER_TURN_TO = 6,
    AI_PLAYER_MOVE_TO = 7,
    AI_FIND = 8,
    AI_IDLE = 9,
    AI_FIND_LOCATION = 10,
    AI_MOVE_IN_SIGHT = 11,
    AI_TURN_TO_JUMP = 12,
    AI_TURN_TO_CLIMB = 13,
    AI_ASIDE_WAIT = 14,
    AI_ASIDE_CHECK = 15,
    AI_ASIDE_TURN_LEFT = 16,
    AI_ASIDE_TURN_RIGHT = 17,
    AI_ASIDE_MOVE = 18,
    AI_ASIDE_MOVE_WAIT = 19,
    AI_WAIT_PANIC_END = 20,
    AI_ARRIVED = 21,
    AI_TURN_IN_SIGHT = 22,
    AI_TURN_IN_SIGHT_PANIC = 23,
    AI_STEP_BACKWARD = 24,
    AI_WAIT_PANIC = 25,
    AI_PICK_CHILD = 26,
    AI_TURN_BACK = 27
} AiMode;

typedef enum AiNodeTravelResult
{
    TRV_NO_ERROR = 0,
    TRV_TASK_NOT_COMPLETED = 1,
    TRV_DESTINATION_NODE_NOT_FOUND = 2,
    TRV_DESTINATION_NODE_NOT_FOUND2 = 3,
    TRV_DESTINATION_NOT_IN_SIGHT = 4,
    TRV_NOT_ON_NODE_MAP = 5,
    TRV_COLLIDE = 6,
    TRV_FAIL_SETTING_DESTINATION_NODE = 7
} AiNodeTravelResult;

// Address: 0x00071154
#define AI_TARGET_MARKER_MODE 0x9581

// Address: 0x000713D8
#define AI_DESTINATION_NODE_MARKER_MODE 0x9501

// Address: 0x001A4538
extern const char *const rgstrAiModeNames[];

// Address: 0x001A45DC
extern const char *const rgstrAiNodeTravelExitNames[];

// Address: 0x00072102
int NodeTravelExit(ObjectRecord *pvObject, int iTravelResult);

// Address: 0x0016001D
extern ObjectRecord *pvScriptObject16001D;

// Address: 0x0016002D
extern char rgbScriptArgumentSizes16002D[SCRIPT_ARGUMENT_SIZE_COUNT];

// Address: 0x0016006C
extern int iScriptRunShellOpen16006C;

// Address: 0x0002691E
char *GetScriptName(void *pvScript);

// Address: 0x00045C24
intptr_t spacepressed();

// Address: 0x00048865
intptr_t printparms(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
               int iParameter4, int iParameter5, int iParameter6, int iParameter7, int iParameter8);

// Address: 0x000487EC
intptr_t logparms(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
             int iParameter4, int iParameter5, int iParameter6, int iParameter7, int iParameter8);

// Address: 0x00048926
intptr_t printsingleparm(struct ObjectRecord *pvObject, int iParameter1);

// Address: 0x000489C7
intptr_t printstringparm(struct ObjectRecord *pvObject, char *pstrText);

// Address: 0x0004B35E
intptr_t testtask(struct ObjectRecord *pvObject);

// Address: 0x0016397A
intptr_t waitontasks(struct ObjectRecord *pvObject);

// Address: 0x001639BE
intptr_t waitnonmulti(struct ObjectRecord *pvObject);

// Address: 0x00163A0F
intptr_t countnonmulti(struct ObjectRecord *pvObject);

// Address: 0x0009C208
intptr_t waitondialog();

// Address: 0x00025557
void CloseTaskSystem();

// Address: 0x00026C1E
void FreeTaskRecordStack();

// Address: 0x00025675
ObjectRecord *OpenAi(char *strFileName, ObjectRecord *pvObject);

// Address: 0x00026A22
void *PushTaskScriptStack(void *pvValue);

// Address: 0x00026B5E
void **AllocTaskRecordStackSlot(int iMark);

// Address: 0x00026A96
char *PushTaskRecordString(char *strRecord);

// Address: 0x00026AE1
char *PushTaskRecordStringDeduped(char *strRecord);

// Address: 0x00026F13
char *GetTaskFunctionName(unsigned char *pbScriptPosition);

#define TASK_SYSTEM_TASK_KEYWORD "task"
#define TASK_SYSTEM_FUNCTION_KEYWORD "function"
#define TASK_SYSTEM_MULTITASK_KEYWORD "multitask"

// Address: 0x000252C9
void OpenTaskSystem(char *strFileName);

// Address: 0x000267DA
TaskScriptRecord1A2103 *AddScriptRecord(char *strName, void *pvScript, void *pvThirdValue);

// Address: 0x00026872
TaskScriptRecord1A2103 *FindScriptRecordByName(char *strName);

// Address: 0x001AF280
extern int dwTaskScriptSerial1AF280;

// Address: 0x00068347
int ScaleSpeedByFamilyType(ObjectRecord *pvObject, int iSpeed, int iRunCounter);

// Address: 0x00080B0D
intptr_t GetMovementSpeed(ObjectRecord *pvObject);

// Address: 0x00047B31
intptr_t playermoved();

// Address: 0x00047B5B
intptr_t playerturned();

// Address: 0x00047B85
intptr_t playerturneddirection();

// Address: 0x00047BAF
intptr_t playermovementspeed();

// Address: 0x00047F4E
intptr_t playerhealth();

// Address: 0x00047F7E
intptr_t playerarmed();

// Address: 0x00064325
intptr_t playerstand(struct ObjectRecord *pvObject);

// Address: 0x00047CAD
intptr_t playerstatus();

// Address: 0x00047FA8
intptr_t getmyattr(struct ObjectRecord *pvObject, int iFlag);

// Address: 0x00048003
intptr_t setmyattr(struct ObjectRecord *pvObject, int iFlag, unsigned char bValue);

// Address: 0x00080C7F
int FindLowestFamilyMoveSpeed(ObjectRecord *pvObject);

// Address: 0x00065683
int IsPositionCollided(ObjectRecord *pvObject, int *piPosition);

// Address: 0x0006E4AB
int IsForwardStepClear(ObjectRecord *pvObject);

// Address: 0x00071E7D
void SaveObjectScriptRunState(struct ObjectRecord *pvObject);

// Address: 0x00071ED1
void RestoreObjectScriptRunState(struct ObjectRecord *pvObject);

// Address: 0x0007205D
int MoveNodePositionWithScriptState(struct ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ, int iMode);

// Address: 0x0006EE3E
int CanMoveForwardThroughDeepWater(ObjectRecord *pvObject);

// Address: 0x0006B155
int MoveCharacterInDirection(ObjectRecord *pvObject, char bDirectionCode, int iDistance);

// Address: 0x0006E8FD
void BeginBounceAction(ObjectRecord *pvObject, ObjectRecord *pvActor);

// Address: 0x0006EA23
int StepBounceAction(ObjectRecord *pvObject);

// Address: 0x0006EF7D
intptr_t bounceobject(ObjectRecord *pvObject, int iDeceleration, int iSpeed, int bTurnFlag);

// Address: 0x00072E69
void begincombat(struct ObjectRecord *pvObject);

// Address: 0x00072FCB
void endcombat(struct ObjectRecord *pvObject);

// Address: 0x0004A126
intptr_t isfighting(struct ObjectRecord *pvObject);

// Address: 0x0006E0E2
int IsWalkStepClear(ObjectRecord *pvObject);

// Address: 0x0006DE73
int IsLeftStepClear(ObjectRecord *pvObject);

// Address: 0x0006DFAC
int IsRightStepClear(ObjectRecord *pvObject);

// Address: 0x0006E372
int IsBackStepClear(ObjectRecord *pvObject);

// Address: 0x00063AEA
int StepSphereIsClear(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ);

// Address: 0x00064094
int StepPostCollideIsClear(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ);

// Address: 0x00064EE6
int IsModelStepClear(ObjectRecord *pvObject);

// Address: 0x001EFC18
#pragma pack(push, 1)
typedef struct IncompleteSurfaceUnderBlock
{
    intptr_t ptrSurfaceBlock;  // 0x00
    intptr_t ptrPreCollideFirstObject;  // 0x04
    IntPoint recSurfaceNormal;  // 0x08
    unsigned char bSurfaceReadClass;  // 0x14, 0x1A
    unsigned char bSurfaceSlopeClass;  // 0x15
    int iSurfaceHeight;  // 0x16
    int16_t wSurfaceColorKey;  // 0x1A
    unsigned char bFlag01C;  // 0x1C
} IncompleteSurfaceUnderBlock;
#pragma pack(pop)

RECORD_SIZE_CHECK(IncompleteSurfaceUnderBlockSizeCheck, IncompleteSurfaceUnderBlock, 0x1D, 0x25);

// Address: 0x001EFC18
extern IncompleteSurfaceUnderBlock recSurfaceUnderBlock1EFC18;

// Address: 0x001DEA42
extern IncompleteSurfaceUnderBlock recPlayerSurfaceUnderBlock1DEA42;

// Address: 0x001EF8EC
extern IncompleteSurfaceUnderBlock rgrecSurfaceAround1EF8EC[27];

// Address: 0x001EFBFC
extern int iSurfaceAroundCount1EFBFC;

#define PLAYER_COLLIDE_OBJECT_MAX 32

#define PLAYER_COLLIDE_STATIC_MAX 44

// Address: 0x001EFABC
extern ObjectRecord *rgpvPlayerCollideObject1EFABC[PLAYER_COLLIDE_OBJECT_MAX];

// Address: 0x001EFB3C
extern ObjectRecord *rgpvPlayerCollideStatic1EFB3C[PLAYER_COLLIDE_STATIC_MAX];

// Address: 0x001EFC08
extern int iUnknown1EFC08;

// Address: 0x001EFC0C
extern int iPlayerCollideObjectCount1EFC0C;

// Address: 0x001EFC14
extern int iPlayerCollideStaticCount1EFC14;

// Address: 0x00061582
int SurfaceUnder(ObjectRecord *pvObject, int iHeight);

// Address: 0x000612BD
int GetJumpRiseHeight(ObjectRecord *pvObject);

// Address: 0x000611D2
void ApplyJumpHeightMeasure(ObjectRecord *pvObject);

// Address: 0x000610B2
void ApplyArtObjectJumpHeightMeasure(ObjectRecord *pvObject);

// Address: 0x00047A2D
void StartPannedSoundEffect(int *piPosition, int iEffectNumber, int iVolumeBase, int iRateOffset);

// Address: 0x00047AA5
int StartPannedSoundEffectAndAnswerHandle(int *piPosition, int iEffectNumber, int iVolumeBase, int iRateOffset);

// Address: 0x0004524E
int GetMapDistanceBetweenObjects(ObjectRecord *pvObjectA, ObjectRecord *pvObjectB);

// Address: 0x000452B2
int GetMapPlanDistanceBetweenObjects(ObjectRecord *pvObjectA, ObjectRecord *pvObjectB);

// Address: 0x00061335
void SurfaceAround(ObjectRecord *pvObject);

// Address: 0x000618B8
int MeasureSurfaceUnder(ObjectRecord *pvObject, int iHeight);

// Address: 0x0006414C
void AddPlayerCollideObject(ObjectRecord *pvObject);

// Address: 0x000641BE
void AddPlayerCollideStaticObject(ObjectRecord *pvObject);

// Address: 0x0006429E
intptr_t PlayerCollide(ObjectRecord *pvObject);

// Address: 0x00064230
intptr_t PlayerCollideStatic(ObjectRecord *pvObject);

// Address: 0x001A4C52
extern int dwJumpHeightScale1A4C52;

// Address: 0x00064725
void LandObject(ObjectRecord *pvObject);

// Address: 0x0006B2DE
intptr_t WalkForward(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x0006B5FD
intptr_t WalkBackward(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x0006872A
intptr_t MoveForward(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x00068455
int RunCombatMoveForwardMeasure(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x00068A0D
intptr_t MoveBackward(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x00068CEC
intptr_t MoveLeft(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x00069179
intptr_t MoveRight(ObjectRecord *pvObject, int iScriptDepth);

// Address: 0x000695CC
intptr_t jump(struct ObjectRecord *pvObject);

// Address: 0x000699C0
int StartDirectionJump699C0(struct ObjectRecord *pvObject, int iMoveMode);

// Address: 0x0009AA5D
void setaction(struct ObjectRecord *pvObject, int iActionMode);

// Address: 0x00069D6E
void StartJumpAnimation69D6E(struct ObjectRecord *pvObject, int iMode);

// Address: 0x0006387D
void RestoreObjectAfterWorldLoad6387D(struct ObjectRecord *pvObject);

// Address: 0x00040291
intptr_t xresetcamera(struct ObjectRecord *pvObject);

// Address: 0x000467C4
intptr_t killme(struct ObjectRecord *pvObject);

// Address: 0x00045B7B
intptr_t setobjectlocation(struct ObjectRecord *pvObject, int iLocation, int bSetX, int bSetY, int bSetZ);

// Address: 0x000498EA
intptr_t endsound(struct ObjectRecord *pvObject, int iEffectNumber);

// Address: 0x0004979D
intptr_t endmysound(struct ObjectRecord *pvObject, int iEffectNumber);

// Address: 0x000471DD
intptr_t setglobalflag(struct ObjectRecord *pvObject, int iFlagIndex);

// Address: 0x0004720A
intptr_t testglobalflag(struct ObjectRecord *pvObject, int iFlagIndex);

// Address: 0x00047233
intptr_t resetglobalflag(struct ObjectRecord *pvObject, int iFlagIndex);

// Address: 0x000473B2
intptr_t faceplayer(struct ObjectRecord *pvObject, int iFrames);

// Address: 0x0004750D
intptr_t faceplayerinertia(struct ObjectRecord *pvObject, int iFrames);

// Address: 0x00047260
intptr_t facelocation(struct ObjectRecord *pvObject, int iLocation, int iFrames);

// Address: 0x00049F5D
intptr_t SetHealth(struct ObjectRecord *pvObject, int iHealth);

// Address: 0x00049E7D
intptr_t health(struct ObjectRecord *pvObject);

// Address: 0x00049FBD
intptr_t replenishhealth(struct ObjectRecord *pvObject);

// Address: 0x0004A026
intptr_t adjuststrength(struct ObjectRecord *pvObject, int iAmount);

// Address: 0x0004A050
intptr_t setstrength(struct ObjectRecord *pvObject, int iAmount);

// Address: 0x0004A07A
intptr_t strength(struct ObjectRecord *pvObject);

// Address: 0x0004A0A6
intptr_t adjustarmor(struct ObjectRecord *pvObject, int iAmount);

// Address: 0x0004A0D0
intptr_t setarmor(struct ObjectRecord *pvObject, int iAmount);

// Address: 0x0004A0FA
intptr_t armor(struct ObjectRecord *pvObject);

// Address: 0x0004A177
intptr_t shoot(struct ObjectRecord *pvObject, char *strFileName, int iOffsetX, int iOffsetY, int iOffsetZ, int iAngleX, int iAngleY, int iAngleZ);

// Address: 0x0004A23A
intptr_t shootplayer(struct ObjectRecord *pvObject, char *strFileName, int iOffsetX, int iOffsetY, int iOffsetZ);

// Address: 0x00048A68
void setrotation(struct ObjectRecord *pvObject, int iAngleX, int iAngleY, int iAngleZ);

// Address: 0x00048D98
void setposition(struct ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ);

// Address: 0x00048B73
void resetrotation(struct ObjectRecord *pvObject, int bResetAngleX, int bResetAngleY, int bResetAngleZ);

// Address: 0x00048C8D
void resetposition(struct ObjectRecord *pvObject, int bResetPositionX, int bResetPositionY, int bResetPositionZ);

// Address: 0x00048F4C
void reloadrotation(struct ObjectRecord *pvObject);

// Address: 0x00048ECB
void reloadposition(struct ObjectRecord *pvObject);

// Address: 0x00048E7F
void setlocation(struct ObjectRecord *pvObject, int iLocation);

// Address: 0x0004ADE4
intptr_t spare0parm0(struct ObjectRecord *pvObject);

// Address: 0x0004AE16
intptr_t spare1parm0(struct ObjectRecord *pvObject);

// Address: 0x0004AE48
intptr_t spare0parm1(struct ObjectRecord *pvObject, int iParameter1);

// Address: 0x0004AE7B
intptr_t spare1parm1(struct ObjectRecord *pvObject, int iParameter1);

// Address: 0x0004AEAE
intptr_t spare0parm2(struct ObjectRecord *pvObject, int iParameter1, int iParameter2);

// Address: 0x0004AEE2
intptr_t spare1parm2(struct ObjectRecord *pvObject, int iParameter1, int iParameter2);

// Address: 0x0004AF16
intptr_t spare0parm3(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3);

// Address: 0x0004AF4B
intptr_t spare1parm3(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3);

// Address: 0x0004AF80
intptr_t spare0parm4(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4);

// Address: 0x0004AFB7
intptr_t spare1parm4(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4);

// Address: 0x0004AFEE
intptr_t spare0parm5(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5);

// Address: 0x0004B025
intptr_t spare1parm5(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5);

// Address: 0x0004B05C
intptr_t spare0parm6(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6);

// Address: 0x0004B093
intptr_t spare1parm6(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6);

// Address: 0x0004B0CA
intptr_t spare0parm7(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6, int iParameter7);

// Address: 0x0004B101
intptr_t spare1parm7(struct ObjectRecord *pvObject, int iParameter1, int iParameter2, int iParameter3,
                 int iParameter4, int iParameter5, int iParameter6, int iParameter7);

// Address: 0x0004A399
intptr_t chargeweapon(struct ObjectRecord *pvObject, short bChargeWeapon);

// Address: 0x0004A42F
int IsWeaponCharged(struct ObjectRecord *pvObject);

// Address: 0x00045C5B
intptr_t rotatebyaxis(struct ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames);

// Address: 0x00045DA7
intptr_t rotate(struct ObjectRecord *pvObject, int iAngleX, int iAngleY, int iAngleZ, int iFrames);

// Address: 0x00045EF3
intptr_t rotatetoaxis(struct ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames);

// Address: 0x00046045
intptr_t wait(struct ObjectRecord *pvObject, int iFrames);

// Address: 0x0004607F
intptr_t distancefromstart(struct ObjectRecord *pvObject, int iAxis);

// Address: 0x00046104
intptr_t movebyaxis(struct ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames);

// Address: 0x0004622B
intptr_t move(struct ObjectRecord *pvObject, int iDeltaX, int iDeltaY, int iDeltaZ, int iFrames);

// Address: 0x000462C6
intptr_t movealongaxis(struct ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames);

// Address: 0x00046455
intptr_t moveobjectaxis(struct ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames);

// Address: 0x00083442
intptr_t srotatebyaxis(struct ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames);

// Address: 0x000835E9
intptr_t srotate(struct ObjectRecord *pvObject, int iAngleX, int iAngleY, int iAngleZ, int iFrames);

// Address: 0x00083735
intptr_t srotatetoaxis(struct ObjectRecord *pvObject, int iAxis, int iAngle, int iFrames);

// Address: 0x00083A12
intptr_t smove(struct ObjectRecord *pvObject, int iDeltaX, int iDeltaY, int iDeltaZ, int iFrames);

// Address: 0x00083AB6
intptr_t smovealongaxis(struct ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames);

// Address: 0x000838C0
intptr_t smovebyaxis(struct ObjectRecord *pvObject, int iAxis, int iDelta, int iFrames);

// Address: 0x00049EAB
void adjusthealth(struct ObjectRecord *pvObject, int iHealthAmount, int bKillAllowed);

// Address: 0x00042188
void zapplayer(struct ObjectRecord *pvObject, int iHealthAmount);

// Address: 0x000420B2
void zapplayernokill(struct ObjectRecord *pvObject, int iHealthAmount);

// Address: 0x000423FE
intptr_t zapobject(struct ObjectRecord *pvObject, int iHealthAmount);

// Address: 0x0004259B
void zapobjectnokill(struct ObjectRecord *pvObject, int iHealthAmount);

// Address: 0x001FA3C8
typedef struct ShowItemRequest1FA3C8
{
    IntPointXY recTarget;  // 0x00
    int iSectionIndex;  // 0x08
    int16_t wNoRtxLabel;  // 0x0C
    int16_t wShowItemModelRequest;  // 0x0E
    int16_t wRequestFlag;  // 0x10
} ShowItemRequest1FA3C8;

// Address: 0x001FA3C8
extern ShowItemRequest1FA3C8 recShowItemRequest1FA3C8;

// Address: 0x00063C05
int IsSegmentClear(int *piPositionStart, int *piPositionEnd);

// Address: 0x00064362
void MeasureObjectLanding(ObjectRecord *pvObject);

// Address: 0x00064456
int IsStepAtHeightClear(ObjectRecord *pvObject, int iHeight, int iFlag);

// Address: 0x0006488C
int PushCharacterOffWalkableSlopes(ObjectRecord *pvObject);

// Address: 0x00065B30
void StepObjectOntoWorldSurface(ObjectRecord *pvObject);

// Address: 0x00065BF7
int StepForwardOntoWorld(ObjectRecord *pvObject);

// Address: 0x0006607A
int GetHeadingAngleToTargetPosition(ObjectRecord *pvObject);

// Address: 0x00066515
int IsObjectPushoutNeeded(ObjectRecord *pvObject, int iDistance);

// Address: 0x00045158
intptr_t distancetolocation(struct ObjectRecord *pvObject, int iLocation);

// Address: 0x00045B15
intptr_t distancefromlocation(struct ObjectRecord *pvObject, int iLocation);

// Address: 0x00047637
intptr_t hideme(struct ObjectRecord *pvObject);

// Address: 0x00047672
intptr_t showme(struct ObjectRecord *pvObject);

// Address: 0x000476DA
intptr_t rnd(struct ObjectRecord *pvUnusedObject, int iRange);

// Address: 0x00047809
intptr_t quickrnd(struct ObjectRecord *pvUnusedObject, int iRange);

// Address: 0x0004783B
intptr_t myid(struct ObjectRecord *pvObject);

// Address: 0x00047927
intptr_t playerhanging(struct ObjectRecord *pvObject);

// Address: 0x00047975
intptr_t setaitype(struct ObjectRecord *pvObject, unsigned char bAiType);

// Address: 0x000479A6
intptr_t setaimode(struct ObjectRecord *pvObject, unsigned char bAiMode);

// Address: 0x000479D7
intptr_t myaitype(struct ObjectRecord *pvObject);

// Address: 0x00047A02
intptr_t myaimode(struct ObjectRecord *pvObject);

// Address: 0x0004500D
intptr_t truefunction(int iValue, int iSubtrahend);

// Address: 0x000465F7
intptr_t setstartposition(struct ObjectRecord *pvObject, int bSetPositionX, int bSetPositionY, int bSetPositionZ);

// Address: 0x00048098
intptr_t speedscale(struct ObjectRecord *pvUnusedObject, int iSpeed);

// Address: 0x000480C6
intptr_t getframepassed();

// Address: 0x000480EB
intptr_t inkey(struct ObjectRecord *pvUnusedObject, int iKeySpec);

// Address: 0x0004823A
intptr_t presskey(struct ObjectRecord *pvUnusedObject, int iKeySpec);

// Address: 0x00048397
intptr_t activate(struct ObjectRecord *pvObject, int iLabel);

// Address: 0x00048500
intptr_t torchactivate(struct ObjectRecord *pvObject, int iLabel);

// Address: 0x00048689
intptr_t deactivate(struct ObjectRecord *pvObject);

// Address: 0x00030466
struct AiAnimationRecord *releaseanimation(struct ObjectRecord *pvObject);

// Address: 0x000304AC
struct AiAnimationRecord *holdanimation(struct ObjectRecord *pvObject);

// Address: 0x000304E7
struct AiAnimationRecord *pauseanimation(struct ObjectRecord *pvObject, char bFlag);

// Address: 0x00031318
intptr_t waitanimframe(struct ObjectRecord *pvObject, int iAnimationGroup, int iFrame);

// Address: 0x000313EF
intptr_t waitplayeranimframe(struct ObjectRecord *pvUnusedObject, int iAnimationGroup, int iFrame);

// Address: 0x000486CB
intptr_t waitpanic(struct ObjectRecord *pvObject);

// Address: 0x00048725
intptr_t pipeanimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag);

// Address: 0x000495BC
intptr_t pushanimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag);

// Address: 0x0004964E
intptr_t pushcontrolanimation(struct ObjectRecord *pvObject, int iAnimationGroup, char bFlag);

// Address: 0x0006B969
intptr_t gotolocation(struct ObjectRecord *pvObject, int iLocation);

// Address: 0x000817E8
intptr_t wander(struct ObjectRecord *pvObject, int iRange, int iMode);

// Address: 0x00081A6C
intptr_t guard(struct ObjectRecord *pvObject, int iUnused2, int iUnused3, int iUnused4);

// Address: 0x00081AAC
intptr_t animal(struct ObjectRecord *pvUnusedObject, int iUnused2, int iUnused3);

// Address: 0x000507AF
void loadworld(struct ObjectRecord *pvUnusedObject, int iWorldNumber, int iMarkerNumber, int iLoadFlags);

// Address: 0x0004A738
intptr_t offsetlocation(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget, int iOffsetX, int iOffsetY,
                   int iOffsetZ);

// Address: 0x0006C373
intptr_t faceangle(struct ObjectRecord *pvObject, int iBaseAngle);

// Address: 0x0006C3C8
intptr_t facepos(struct ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0006C421
intptr_t faceobject(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget);

// Address: 0x0007F9E7
intptr_t turntoangle(ObjectRecord *pvObject, int iBaseAngle);

// Address: 0x0007F8EC
int TurnObjectToFaceObject(ObjectRecord *pvObject, ObjectRecord *pvTarget);

// Address: 0x0007FDD9
int MoveObjectToPositionWithinMovementStep(ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0007F976
intptr_t turntopos(ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0007FE72
int MoveObjectToPositionWithinFrameMovementStep(ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0007FD00
intptr_t atpos(ObjectRecord *pvObject, int iX, int iY, int iZ);

// Address: 0x00080A58
intptr_t movepos(ObjectRecord *pvObject, int iX, int iUnused, int iZ);

// Address: 0x000381A0
int AnswerObjectMoveDirectionFlags(ObjectRecord *pvObject);

// Address: 0x000814B7
void RunObjectMoveMeasure(ObjectRecord *pvObject);

// Address: 0x000B4C4D
void RemapPositionBlock(ObjectRecord *pvObject);

// Address: 0x001637F3
int HasFreeScriptStringBlock(ObjectRecord *pvObject);

// Address: 0x0016348A
intptr_t RunScriptFunction(ObjectRecord *pvObject, unsigned char *pbScript);

// Address: 0x00163106
void RunObjectScript(ObjectRecord *pvObject);

// Address: 0x0016313D
void RunFlaggedObjectScript(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif

