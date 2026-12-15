#ifndef OBJECT_H
#define OBJECT_H

#include "redguard.h"
#include "node.h"

#include "3dlib.h"

#include <stdint.h>
#include <stddef.h>

struct SphereRecord;

struct RopeRecord;

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x0005C009
// Address: 0x000AA3C5
// Address: 0x00046666
#define FAMILY_FLAG_LAST 125
#define FAMILY_RECORD_SIZE 0x100
#define FAMILY_FLAG_PLAYER_SHEATHED 105
#define FAMILY_FLAG_COMBAT_CAPABLE 110
#define FAMILY_FLAG_MIRROR_115 115
#define FAMILY_FLAG_MIRROR_119 119

// Address: 0x00163890
#define SCRIPT_RUN_SLOT_COUNT 6

#pragma pack(push, 1)

// Address: 0x00074234
typedef struct FamilyFlagField
{
    unsigned char bFlag00;  // 0x00
    unsigned char bFlag01;  // 0x01
    unsigned char bUnknown02;  // 0x02, 0x58
    unsigned char bHealth;  // 0x03
    unsigned char bUnknown04;  // 0x04, 0x5C
    unsigned char bFlag05;  // 0x05
    unsigned char bFlag06;  // 0x06
    unsigned char bFlag07;  // 0x07
    unsigned char bMoveSpeed;  // 0x08
    unsigned char bBackwardRunSpeed;  // 0x09
    unsigned char bStrafeSpeed;  // 0x0A
    unsigned char bMoveSpeedType;  // 0x0B
    unsigned char bWalkSpeed;  // 0x0C
    unsigned char bBackwardSpeed;  // 0x0D
    unsigned char bFlag0E;  // 0x0E
    unsigned char bTurnSpeed;  // 0x0F
    unsigned char bSidestepSpeed;  // 0x10
    unsigned char bDrawnMoveSpeed;  // 0x11
    unsigned char bBackwardWalkSpeed;  // 0x12
    unsigned char bDrawnWalkSpeed;  // 0x13
    unsigned char bDrawnBackwardSpeed;  // 0x14
    unsigned char bDrawnTurnSpeed;  // 0x15
    unsigned char bFlag16;  // 0x16
    unsigned char bWeaponItemKey;  // 0x17
    unsigned char bFlag18;  // 0x18
    unsigned char bMasterId;  // 0x19
    unsigned char bSlaveId;  // 0x1A
    unsigned char bFlag1B;  // 0x1B
    unsigned char bFlag1C;  // 0x1C
    unsigned char bGroupIndex;  // 0x1D
    unsigned char bUserIndex;  // 0x1E
    unsigned char bJumpTime;  // 0x1F
    unsigned char bJumpHeight;  // 0x20
    unsigned char bFlag21;  // 0x21
    unsigned char bWeaponSheathFrameCount;  // 0x22
    unsigned char bWeaponDrawFrameCount;  // 0x23
    unsigned char bFlag24;  // 0x24
    unsigned char bFlag25;  // 0x25, 0x150
    unsigned char bFlag26;  // 0x26, 0x150
    unsigned char bFlag27;  // 0x27, 0x150
    unsigned char bFlag28;  // 0x28
    unsigned char bFlag29;  // 0x29
    unsigned char bFlag2A;  // 0x2A
    unsigned char bFlag2B;  // 0x2B
    unsigned char bFlag2C;  // 0x2C
    unsigned char bCameraAimMode;  // 0x2D
    unsigned char bCameraPanEndMode;  // 0x2E
    UnsignedBytePoint recCameraTargetOffset;  // 0x2F
    UnsignedBytePoint recCameraPositionOffset;  // 0x32
    unsigned char bFlag35;  // 0x35
    unsigned char bFlag36;  // 0x36
    unsigned char bFlag37;  // 0x37
    unsigned char bFlag38;  // 0x38
    unsigned char bFlag39;  // 0x39
    unsigned char bUnknown3A;  // 0x3A, 0x169
    unsigned char bUnknown3B;  // 0x3B, 0x16D
    unsigned char bFlag3C;  // 0x3C
    unsigned char bFlag3D;  // 0x3D
    unsigned char bUnknown3E;  // 0x3E, 0x161
    unsigned char bUnknown3F;  // 0x3F, 0x165
    unsigned char bUnknown40;  // 0x40, 0x171
    unsigned char bUnknown41;  // 0x41, 0x15D
    unsigned char bUnknown42;  // 0x42, 0x175
    unsigned char bFlag43;  // 0x43
    unsigned char bFlag44;  // 0x44
    unsigned char bFlag45;  // 0x45
    unsigned char rgAttackIndex[9];  // 0x46
    unsigned char rgDefendIndex[4];  // 0x4F
    unsigned char bDrawnStrafeSpeed;  // 0x53
    unsigned char bDrawnStrafeTurnSpeed;  // 0x54
    unsigned char bFlag55;  // 0x55
    unsigned char bFlag56;  // 0x56
    unsigned char bUnknown57;  // 0x57, 0x185
    unsigned char bUnknown58;  // 0x58, 0x189
    unsigned char bFlag59;  // 0x59
    unsigned char bFlag5A;  // 0x5A
    unsigned char bFlag5B;  // 0x5B
    unsigned char bFlag5C;  // 0x5C
    unsigned char bFlag5D;  // 0x5D
    unsigned char bFlag5E;  // 0x5E
    unsigned char bFlag5F;  // 0x5F
    unsigned char bFlag60;  // 0x60
    unsigned char bFlag61;  // 0x61
    unsigned char bFlag62;  // 0x62
    unsigned char bFlag63;  // 0x63
    unsigned char bFlag64;  // 0x64
    unsigned char bFlag65;  // 0x65
    unsigned char bFlag66;  // 0x66
    unsigned char bFlag67;  // 0x67
    unsigned char bFlag68;  // 0x68
    unsigned char bPlayerSheathed;  // 0x69
    unsigned char bFlag6A;  // 0x6A
    unsigned char bFlag6B;  // 0x6B
    unsigned char bFlag6C;  // 0x6C
    unsigned char bFlag6D;  // 0x6D
    unsigned char bCombatCapable;  // 0x6E
    unsigned char bFlag6F;  // 0x6F
    unsigned char bFlag70;  // 0x70
    unsigned char bFlag71;  // 0x71
    unsigned char bFlag72;  // 0x72
    unsigned char bFlag6Mirror;  // 0x73
    unsigned char bFlag74;  // 0x74
    unsigned char bFlag75;  // 0x75
    unsigned char bFlag76;  // 0x76
    unsigned char bFlag1Mirror;  // 0x77
    unsigned char bFlag78;  // 0x78
    unsigned char bFlag79;  // 0x79
    unsigned char bFlag7A;  // 0x7A
    unsigned char bUnknown7B;  // 0x7B
    unsigned char bUnknown7C;  // 0x7C
    unsigned char bFlag7D;  // 0x7D
    unsigned char bFlag7E;  // 0x7E
    unsigned char bUnknown7F;  // 0x7F
    int iUnknown080;  // 0x80
    int iUnknown084;  // 0x84
    int iUnknown088;  // 0x88
    int iUnknown08C;  // 0x8C
    int iUnknown090;  // 0x90
    int iUnknown094;  // 0x94
    int iUnknown098;  // 0x98
    int iUnknown09C;  // 0x9C
    int iUnknown0A0;  // 0xA0
    int iUnknown0A4;  // 0xA4
    int iUnknown0A8;  // 0xA8
    int iUnknown0AC;  // 0xAC
    int iUnknown0B0;  // 0xB0
    int iUnknown0B4;  // 0xB4
    int iUnknown0B8;  // 0xB8
    int iUnknown0BC;  // 0xBC
    int iUnknown0C0;  // 0xC0
    int iUnknown0C4;  // 0xC4
    int iUnknown0C8;  // 0xC8
    int iUnknown0CC;  // 0xCC
    int iUnknown0D0;  // 0xD0
    int iUnknown0D4;  // 0xD4
    int iUnknown0D8;  // 0xD8
    int iUnknown0DC;  // 0xDC
    int iUnknown0E0;  // 0xE0
    int iUnknown0E4;  // 0xE4
    int iUnknown0E8;  // 0xE8
    int iUnknown0EC;  // 0xEC
    int iUnknown0F0;  // 0xF0
    int iUnknown0F4;  // 0xF4
    int iUnknown0F8;  // 0xF8
    int iUnknown0FC;  // 0xFC
} FamilyFlagField;

typedef union FamilyRecord
{
    FamilyFlagField Flags;  // 0x00
    unsigned char rgFlag[FAMILY_RECORD_SIZE];  // 0x00
} FamilyRecord;

// Address: 0x00000174
#pragma pack(push, 1)
typedef struct ObjectSizeRecord
{
    unsigned char bSphereAxis;  // 0x00
    IntPoint recRadius;  // 0x01
    IntPoint recCenter;  // 0x0D
    IntPoint recMax;  // 0x19
    IntPoint recMin;  // 0x25
} ObjectSizeRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(ObjectSizeRecordSizeCheck, ObjectSizeRecord, 0x31, 0x31);

#define OBJECT_SIZE_RECORD_SIZE 0x31

#pragma pack(push, 1)
typedef struct ObjectLocationRecord
{
    IntPoint recPosition;  // 0x00
} ObjectLocationRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(ObjectLocationRecordSizeCheck, ObjectLocationRecord, 12, 12);

#define OBJECT_LOCATION_RECORD_SIZE 12

// Address: 0x000001A5
#pragma pack(push, 1)
typedef struct ObjectLocationList
{
    int iCount;  // 0x00
    ObjectLocationRecord rgLocation[1];  // 0x04
} ObjectLocationList;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct SphereScaleRecord
{
    unsigned char bFlags;  // 0x00
    int16_t iFrameIndex;  // 0x01
    ShortPoint recSphere;  // 0x03, 0x01
    int16_t wSphereRadius;  // 0x09
} SphereScaleRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(SphereScaleRecordSizeCheck, SphereScaleRecord, 11, 11);

#define SPHERE_SCALE_RECORD_SIZE 11

#pragma pack(push, 1)
typedef struct PositionBlock
{
    struct ObjectRecord *pvOwner;  // 0x00
    IntPoint recOffset;  // 0x04
    IntPoint recPosition;  // 0x10
    IntPoint recTargetPosition;  // 0x1C
    intptr_t ptrScriptRunHandle;  // 0x28
    int iScriptRunState2C;  // 0x2C
    int iScriptRunState30;  // 0x30
    int16_t wScriptRunState34;  // 0x34
    unsigned char bScriptRunState36;  // 0x36, 0x34
    unsigned char bScriptRunState37;  // 0x37, 0x36
    int iScriptRunFramesElapsed;  // 0x38
} PositionBlock;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct SavedPositionBlock
{
    int32_t dwOwner;  // 0x00
    IntPoint recOffset;  // 0x04
    IntPoint recPosition;  // 0x10
    IntPoint recTargetPosition;  // 0x1C
    int32_t dwScriptRunHandle;  // 0x28
    int iScriptRunState2C;  // 0x2C
    int iScriptRunState30;  // 0x30
    int16_t wScriptRunState34;  // 0x34
    unsigned char bScriptRunState36;  // 0x36
    unsigned char bScriptRunState37;  // 0x37
    int iScriptRunFramesElapsed;  // 0x38
} SavedPositionBlock;
#pragma pack(pop)
RECORD_SIZE_CHECK(SavedPositionBlockSizeCheck, SavedPositionBlock, 0x3C, 60);

#pragma pack(push, 1)
typedef struct GateRecord
{
    struct GateRecord *pNext;  // 0x00
    struct GateRecord *pPrev;  // 0x04
    struct ObjectRecord *pvObject;  // 0x08
    int iSegmentIndex;  // 0x0C
    int iGateVelocity;  // 0x10
} GateRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(GateRecordSizeCheck, GateRecord, 0x14, 32);

#pragma pack(push, 1)
typedef struct FlatBlock
{
    unsigned char bFlatOn;  // 0x00
    unsigned char bFlatOffFrames;  // 0x01
    ShortPoint recOffset;  // 0x02
    int16_t wTextureBits;  // 0x08
    int16_t wTextureIndex;  // 0x0A
    int16_t wCharacterAnimationFrame;  // 0x0C
    int16_t wAnimationEndFrame;  // 0x0E
    int16_t wAnimationStartFrame;  // 0x10
    unsigned char bAnimationSpeed;  // 0x12
    unsigned char bAnimationLoopFlag;  // 0x13, 0x80
} FlatBlock;
#pragma pack(pop)
RECORD_SIZE_CHECK(FlatBlockSizeCheck, FlatBlock, 0x14, 20);

#pragma pack(push, 1)
typedef struct LightBlock
{
    unsigned char bLightOnRequest;  // 0x00
    unsigned char bLightOn;  // 0x01
    unsigned char bLightOffFrames;  // 0x02
    ShortPoint recOffset;  // 0x03
    int16_t wIntensity;  // 0x09
    int16_t wIntensityTarget;  // 0x0B
    int16_t wRadius;  // 0x0D
    int16_t wRadiusTarget;  // 0x0F
    int16_t wFlickerAmount;  // 0x11
    int16_t wFlickerTimer;  // 0x13
    int16_t wFlickerInterval;  // 0x15
    int16_t wSizeAmount;  // 0x17
    int16_t wSizeTimer;  // 0x19
    int16_t wSizeInterval;  // 0x1B
    WordColor recColor;  // 0x1D
    int16_t wColorRedTarget;  // 0x23
    int16_t wColorGreenTarget;  // 0x25
    int16_t wColorBlueTarget;  // 0x27
} LightBlock;
#pragma pack(pop)
RECORD_SIZE_CHECK(LightBlockSizeCheck, LightBlock, 0x29, 41);

RECORD_SIZE_CHECK(PositionBlockSizeCheck, PositionBlock, 0x3C, 68);

typedef struct ObjectRecord
{
    struct ObjectRecord * pNext;  // 0x00
    struct ObjectRecord * pLast;  // 0x04
    struct ObjectRecord *pvUnknown08;  // 0x08
    struct ObjectRecord *pvUnknown0C;  // 0x0C
    int iMapGridIndex;  // 0x10
    int16_t iId;  // 0x14, 0x12
    char *pvNameBlock;  // 0x16
    unsigned char bSlaveId;  // 0x1A
    unsigned char bFlag1B;  // 0x1B, 0x08
    intptr_t *pvRuntimeLocalList;  // 0x1C
    unsigned char bRuntimeLocalCount;  // 0x20, 0x1C
    PositionBlock * pvPositionBlock;  // 0x21
    AnimationRecord recAnimation;  // 0x25, 0xC1, 0xC3
    unsigned char b3DArtObject;  // 0xC1
    unsigned char bUnknown0C2;  // 0x0C2
    struct AnimationRecord *pvAnimationBlock;  // 0x0C3, 0x25, 0xC1, 0xC7
    ResourceSubBlock *pv3DArtFrame;  // 0x0C7
    IntPoint recPosition;  // 0x0CB
    int iPositionX2;  // 0x0D7, 0x0D7
    int iPositionY2;  // 0x0DB
    int iPositionZ2;  // 0x0DF
    IntPoint recTargetPosition;  // 0x0E3
    IntPoint recLocation;  // 0x0EF
    int iPositionX3;  // 0x0FB
    int iPositionY3;  // 0x0FF
    int iPositionZ3;  // 0x103
    unsigned char bUnknown107;  // 0x107
    IntPoint recUnknown108;  // 0x108
    IntPoint recUnknown114;  // 0x114
    IntPoint recAngle;  // 0x120
    IntPoint recAngle2;  // 0x12C
    IntPoint recAngle3;  // 0x138
    IntPoint recStartAngle;  // 0x144
    IntPoint recAppliedAngle;  // 0x150
    int iUnknown15C;  // 0x15C
    int iAngle160;  // 0x160, 0x15C
    int iVelocity;  // 0x164, 0x15C
    IntPoint recUnknown168;  // 0x168
    ObjectSizeRecord recSize;  // 0x174
    ObjectLocationList *pvLocation;  // 0x1A5
    int16_t wUnknown1A9;  // 0x1A9, 0x150
    struct GateRecord *pvGateRecord;  // 0x1AB
    unsigned char bRopeId;  // 0x1AF
    unsigned char bUnknown1B0;  // 0x1B0
    unsigned char bSlideFlag;  // 0x1B1, 0x1B2, 0x1B3, 0x1C7
    unsigned char bFallFlag;  // 0x1B2, 0x1B3, 0x80, 0x1B3, 0x80
    unsigned char bJumpState;  // 0x1B3, 0x1B2, 0x80, 0x1B0, 0x80, 0x1B2
    unsigned char bWeaponState;  // 0x1B4
    unsigned char bWeaponStateNext;  // 0x1B5
    // 0x1BA
    // 0x1BA
    // 0x1B3
    // 0x1BA
    // 0x1B1
    // 0x1B3
    int iActionFlag;  // 0x1B6, 0x1BA
    // 0x1B6
    // 0x1B6
    int iAction;  // 0x1BA, 0x1B6
    // 0x1B6
    // 0x1BA
    // 0x1B6
    unsigned char bUnknown1BE;  // 0x1BE
    unsigned char bUnknown1BF;  // 0x1BF
    unsigned char bUnknown1C0;  // 0x1C0
    unsigned char bUnknown1C1;  // 0x1C1
    int iJumpTargetY1C2;  // 0x1C2
    signed char bJumpTimer1C6;  // 0x1C6
    // 0x1C7
    // 0x1C7
    // 0x1B1
    // 0x1B1
    int iMoveDistance1C7;  // 0x1C7
    unsigned char bTravelDirection;  // 0x1CB, 0x6A
    // 0x30
    // 0x30
    // 0xC0
    unsigned char bMoveState;  // 0x1CC
    union
    {
        int iMoveFlags1CD;  // 0x1CD, 0x1D2
        int16_t wMoveFlags1CD;  // 0x1CD, 0xA82
        struct
        {
            unsigned char bMoveFlag1CD;  // 0x1CD
            unsigned char bMoveFlag1CE;  // 0x1CE, 0x10, 0x1B3, 0x20, 0x1B2, 0x40, 0x80
            unsigned char bUnknown1CF;  // 0x1CF
            unsigned char bUnknown1D0;  // 0x1D0
        };
    };
    unsigned char bUnknown1D1;  // 0x1D1, 0x1CD, 0xC8, 0x10
    int16_t wUnknown1D2;  // 0x1D2, 0x1CD
    struct ObjectRecord *pvCollideObject1D4;  // 0x1D4
    struct ObjectRecord *pvCollideBlock1D8;  // 0x1D8
    unsigned char bDeepWaterState;  // 0x1DC
    unsigned char bUnknown1DD;  // 0x1DD
    unsigned char bAiType;  // 0x1DE
    unsigned char bAiMode;  // 0x1DF
    unsigned char bAiDelay;  // 0x1E0
    int16_t iAiVariable1;  // 0x1E1
    int16_t iAiVariable2;  // 0x1E3
    // 0x1E5
    // 0x1E8
    int iAiLength;  // 0x1E5
    struct NodeMapRecord *pvNodeMap;  // 0x1E9
    int iNodeIndex;  // 0x1ED
    int iDestinationNodeIndex;  // 0x1F1
    int iPreviousDestinationNodeIndex;  // 0x1F5
    int iNodeIndex1F9;  // 0x1F9
    unsigned char bWeaponDrawn;  // 0x1FD
    unsigned char bTorchBurn;  // 0x1FE, 0x1FF
    unsigned char bTorchBurnLeft;  // 0x1FF
    unsigned char bTorchItemKey;  // 0x200
    // 0x219
    // 0x217
    IntPoint recSpawnPosition201;  // 0x201
    IntPoint recSpawnAngles20D;  // 0x20D
    int16_t wVertexIndex;  // 0x219, 0x217
    int16_t wVertexIndex2;  // 0x21B
    int16_t wVertexIndex3;  // 0x21D
    int16_t wVertexIndex4;  // 0x21F
    struct SphereRecord *pvSphere;  // 0x221
    struct SphereRecord *pvVSphere;  // 0x225
    SphereScaleRecord *pvSphereScaleBlock;  // 0x229
    int16_t iSphereScaleHeader;  // 0x22D, 0x22B
    struct VcollideEntry *pvVcollideEntries;  // 0x22F
    int iVSphereCount;  // 0x233
    unsigned char bActive;  // 0x237
    unsigned char bHidden;  // 0x238
    unsigned char bDead;  // 0x239
    unsigned char bUnknown23A;  // 0x23A
    struct CombatRecord * pvCombat;  // 0x23B
    struct LightBlock *pvLight;  // 0x23F
    struct FlatBlock *pvFlat;  // 0x243
    struct AiAnimationRecord * pvAiAnimation;  // 0x247
    int16_t * pvAnimation;  // 0x24B
    // 0x253
    // 0x255
    // 0x24F
    // 0x24D
    // 0x251
    // 0x24F
    // 0x219
    // 0x217
    int16_t wCharacterAnimationFrame;  // 0x24F
    int16_t wCharacterAnimationHandle;  // 0x251
    // 0x24F
    // 0x251
    int16_t wUnknown253;  // 0x253, 0x24F
    int16_t wUnknown255;  // 0x255, 0x251
    int16_t iAnimationGroup;  // 0x257, 0x255
    unsigned char bMessageReadIndex;  // 0x259
    unsigned char bBroadcastReadIndex;  // 0x25A
    unsigned char bUnknown25B;  // 0x25B
    void *pvAiHookBlock;  // 0x25C
    void * pvScript;  // 0x260
    unsigned char *pbScriptDataStart;  // 0x264
    unsigned char *pbScriptDataEnd;  // 0x268
    unsigned char *pvScriptReturnPosition;  // 0x26C
    unsigned char bUnknown270;  // 0x270, 0x271
    unsigned char bUnknown271;  // 0x271, 0x270
    FamilyRecord * pvFamily;  // 0x272
    int iScriptStackOffset;  // 0x276
    int iRecordStackOffset;  // 0x27A
    unsigned char bObjectFlags;  // 0x27E
    unsigned char *pbStringBlock[SCRIPT_RUN_SLOT_COUNT];  // 0x27F
    intptr_t rgiScriptRunHandle297[SCRIPT_RUN_SLOT_COUNT];  // 0x297
    unsigned char rgbScriptRunFrames2AF[SCRIPT_RUN_SLOT_COUNT];  // 0x2AF
    unsigned char rgbScriptRunFlags2B5[SCRIPT_RUN_SLOT_COUNT];  // 0x2B5
    int16_t rgwScriptRunCounter2BB[SCRIPT_RUN_SLOT_COUNT];  // 0x2BB
    int rgiScriptRunState2C7[SCRIPT_RUN_SLOT_COUNT];  // 0x2C7
    int rgiScriptRunState2DF[SCRIPT_RUN_SLOT_COUNT];  // 0x2DF
    int rgiScriptRunState2F7[SCRIPT_RUN_SLOT_COUNT];  // 0x2F7
} ObjectRecord;

#pragma pack(pop)

RECORD_SIZE_CHECK(ObjectRecordSizeCheck, ObjectRecord, 0x30F, 971);
RECORD_SIZE_CHECK(FamilyFlagFieldSizeCheck, FamilyFlagField, FAMILY_RECORD_SIZE, FAMILY_RECORD_SIZE);

// Address: 0x000AA36F
#define WEAPON_STATE_ON_EDGE_FIRST 0x0A
#define WEAPON_STATE_ON_EDGE_LAST 0x13
#define WEAPON_STATE_SHEATHING 21
#define WEAPON_STATE_DRAWING 20
#define WEAPON_STATE_BOUNCING_FIRST 0x1B
#define WEAPON_STATE_BOUNCING_LAST 0x20

#define WEAPON_STATE_BOUNCING_START 0x1B
#define WEAPON_STATE_BOUNCING_ARC (0x1B + 1)
#define WEAPON_STATE_BOUNCING_FALL (0x1B + 2)

// Address: 0x0005CA46
#define WEAPON_STATE_LIGHTING_TORCH 0x21
#define WEAPON_STATE_UNLIGHTING_TORCH 0x22

// Address: 0x00062E0C
#define JUMP_STATE_JUMP 1
#define JUMP_STATE_JUMP_FORWARD 2
#define JUMP_STATE_JUMP_BACKWARD 3
#define JUMP_STATE_JUMP_RIGHT 8
#define JUMP_STATE_JUMP_LEFT 9
#define JUMP_STATE_JUMP_OFF_ROPE 24
#define JUMP_STATE_ARMS_FLAG 0x80

// Address: 0x0005C009
#define WEAPON_STATE_UNKNOWN_15 15

// Address: 0x0009D812
#define WEAPON_STATE_UNKNOWN_17 17

// Address: 0x0003A0C4
#define OBJECT_POOL_DEFAULT_COUNT 128

// Address: 0x000388F3
#define OBJECT_POOL_RESERVED_OBJECTS 3

// Address: 0x0004DC2C
#define OBJECT_ID_PLAYER -1
#define OBJECT_ID_CAMERA -2

#define OBJECT_COPY_BLOCK_SLOTS 48
#define OBJECT_COPY_BLOCK_MIN_SLOTS 2
#define OBJECT_COPY_BLOCK_HEADER_SIZE 26
#define OBJECT_COPY_BLOCK_SLOT_SIZE 16
#define OBJECT_COPY_BLOCK_SLOT_COUNT_OFFSET 0x18

#define OBJECT_RUNTIME_LOCAL_COUNT_MAX 255

extern ObjectRecord **pvObjectPool1A3745;
extern int iObjectPoolCount1A3749;
extern ObjectRecord *pvActiveObjectChain1A3741;

extern void *pvObjectCopyBlock1A3755;
extern void *pvObjectCopyBlock1A3759;

// Address: 0x001A3732
extern struct SphereRecord *pvDefaultSphereObject1A3732;

// Address: 0x001A376D
extern int iUnknown1A376D;

// Address: 0x001A3771
extern int iUnknown1A3771;

extern int iSavedMoveState1DDF6C;
extern int iSavedUnknown24F1DDF70;
extern int iSavedUnknown2511DDF8C;

// Address: 0x001DDF98
extern struct AiAnimationRecord recSavedAiAnimationRecord1DDF98;

// Address: 0x001DDF90
extern int iUnknown1DDF90;

// Address: 0x001DDF94
extern int iUnknown1DDF94;

// Address: 0x000386A3
void nop_386A3(void *pvObject, int iValue);

// Address: 0x00038944
void CloseObjectSystem();

// Address: 0x0003A689
void FreeObjectBlocks(ObjectRecord *pvObject);

// Address: 0x0003A633
void CloseObject(ObjectRecord *pvObject);

// Address: 0x0003A099
ObjectRecord *OpenActiveObject();

// Address: 0x0003882D
void OpenObjectSystem(int iPoolCount);

// Address: 0x0003A1FE
ObjectRecord *InitObjectRecord(ObjectRecord *pvObject);

// Address: 0x00035D5B
void *BuildObjectCopyBlock(int iSlotCount);

// Address: 0x0003AFF8
void *CloneObjectCollideSphere3AFF8(ObjectRecord *pvObject);

// Address: 0x0003B81A
IntPoint *GetObjectBoundingBoxCenter(ObjectRecord *pvObject);

// Address: 0x0003AC04
ObjectLocationRecord *AddObjectLocation(ObjectRecord *pvObject);

// Address: 0x0003A30F
int SetObjectStartAngles(ObjectRecord *pvObject, int *rgAngles);

// Address: 0x0005680D
struct RopeRecord *FindRopeForGate(GateRecord *pvGateRecord);

// Address: 0x00045419
int AngleDifference(int iAngle, int iBaseAngle);

// Address: 0x00056B50
void ReleaseGate(GateRecord *pvGateRecord);

// Address: 0x00056920
void ReleaseGateRecord(ObjectRecord *pvObject);

// Address: 0x000565C0
struct GateRecord *OpenGate(struct RopeRecord *pvRope, ObjectRecord *pvObject, int iGateIndex);

// Address: 0x00057C68
int AngleToNearestRopeAxis(struct RopeRecord *pvRope, ObjectRecord *pvObject);

// Address: 0x00057CF7
int AttachPlayerToRopeGate(ObjectRecord *pvObject);

// Address: 0x00058432
int FindWorldHeightUnderObject(ObjectRecord *pvObject);

// Address: 0x00057F60
int FindRopeSegmentForPosition(struct RopeRecord *pvRope, ObjectRecord *pvObject, int iGateIndex);

// Address: 0x000580F5
int FindRopeSegmentForLiftedPosition(struct RopeRecord *pvRope, ObjectRecord *pvObject, int iGateIndex);

// Address: 0x00057B39
void OffsetObjectPositionByRopeAnimationVertex(ObjectRecord *pvObject);

// Address: 0x00049AF2
void SetObjectFlag1(ObjectRecord *pvObject);

void ClearObjectFlag1(ObjectRecord *pvObject);

void SetObjectFlag2(ObjectRecord *pvObject);

void ClearObjectFlag2(ObjectRecord *pvObject);

void SetObjectFlag4(ObjectRecord *pvObject);

void ClearObjectFlag4(ObjectRecord *pvObject);

void SetObjectFlag8(ObjectRecord *pvObject);

void ClearObjectFlag8(ObjectRecord *pvObject);

void SetObjectFlag0x10(ObjectRecord *pvObject);

void ClearObjectFlag0x10(ObjectRecord *pvObject);

// Address: 0x00039C6F
void PostProcessObjects();

// Address: 0x00038A5B
void ObjectSystem();

// Address: 0x00037A0A
void RunPreCollideMeasures(ObjectRecord *pvObject);

// Address: 0x00036AE7
struct SphereRecord *PrepareVCollide(ObjectRecord *pvObject);

// Address: 0x00036E58
int MeasureObjectPairCollision(ObjectRecord *pvObject, ObjectRecord *pvSecondObject);

// Address: 0x000373A8
int MeasureAnimationCollision(ObjectRecord *pvObject, AnimationRecord *pvAnimation);

// Address: 0x000399E7
void RestorePresetObjectState(ObjectRecord *pvObject);

// Address: 0x00039B93
void RestoreInWaterObjectState(ObjectRecord *pvObject);

// Address: 0x00039D05
void RunObjectScriptPass(ObjectRecord *pvObject);

// Address: 0x00039F75
void RestoreObjectPositionAndAngle(ObjectRecord *pvObject);

// Address: 0x0003B0C3
void MoveObjectWithAttachedObject(ObjectRecord *pvObject);

// Address: 0x0003AA18
int ObjectPositionDiffersFromThirdPosition(ObjectRecord *pvObject);

// Address: 0x0003AA8A
int ObjectAnimationAngleDiffersFromAppliedAngle(ObjectRecord *pvObject);

// Address: 0x0003AB45
int ObjectAnimationTurnDirection(ObjectRecord *pvObject);

// Address: 0x0003B7C6
void SetObjectAnimationGroup(ObjectRecord *pvObject, int iAnimationGroup);

// Address: 0x000367DF
struct SphereRecord *FillSphereBlockFromObject(ObjectRecord *pvObject);

// Address: 0x0003AD63
void SelectObjectAnimationGroup(ObjectRecord *pvObject);

// Address: 0x00037F8A
int IsObjectAboveWorldScape(struct ObjectRecord *pvObject, int iMargin);

// Address: 0x00080D5E
int DistanceBetweenObjects(struct ObjectRecord *pvObjectA, struct ObjectRecord *pvObjectB);

#if defined(PORTED)
float PortedArtFrameRadius(struct ObjectRecord *pvObject);

void CachePortedArtFrameRadius(struct ObjectRecord *pvObject, ResourceSubBlock *pvArtFrame);
#endif

#ifdef __cplusplus
}
#endif

#endif
