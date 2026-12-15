#ifndef ROPE_H
#define ROPE_H

#ifdef __cplusplus
extern "C" {
#endif


#include "redguard.h"
#include "3dlib.h"

extern int iGameRopeJumpAdd;  // Address: 0x001A41DF
extern int iGameRopeAttachAngle;  // Address: 0x001A41E3


struct ObjectRecord;

struct GateRecord;


#pragma pack(push, 1)
typedef struct RopeSegmentEntryRecord
{
    unsigned char bState;  // 0x00
    unsigned char bUnknown01;  // 0x01
    unsigned char bUnknown02;  // 0x02
    int16_t wSegmentX;  // 0x03, 0x01
    int16_t wSegmentHeight;  // 0x05
    int16_t wSegmentZ;  // 0x07
    int16_t wRopeRadius;  // 0x09
} RopeSegmentEntryRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RopeSegmentEntryRecordSizeCheck, RopeSegmentEntryRecord, 11, 11);

#pragma pack(push, 1)
typedef struct RopeLinkRecord
{
    struct RopeLinkRecord *pNext;  // 0x00
    int iUnknown004;  // 0x04
    struct ObjectRecord *pvObject;  // 0x08
} RopeLinkRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RopeLinkRecordSizeCheck, RopeLinkRecord, 12, 20);

#pragma pack(push, 1)
typedef struct RopeRecord
{
    struct RopeRecord *pvMapChainNext;  // 0x00
    struct RopeRecord *pNext;  // 0x04
    struct RopeRecord *pPrev;  // 0x08
    unsigned char bRopeId;  // 0x0C
    unsigned char bRopeFlag;  // 0x0D, 0x10
    struct AnimationRecord *pvAnimation;  // 0x0E
    IntPoint recPosition;  // 0x12
    int iAngleY;  // 0x1E, 0x1
    int iRopeData;  // 0x22, 0xC
    unsigned char bSwingStartSegment;  // 0x26
    signed char bSwingTime;  // 0x27
    int iUnknown028;  // 0x28
    int iSwingHeight;  // 0x2C, 0x34
    int iUnknown030;  // 0x30
    int iSwingBaseHeight;  // 0x34
    unsigned char bRopeJumpDirection;  // 0x38, 0x1
    // 0x38
    unsigned char bRopeJumpDirectionCopy;  // 0x39
    int iRopeSpeed;  // 0x3A, 0x30
    int iSegmentCount;  // 0x3E
    int iRopeRadius;  // 0x42
    IntPointXY recFrameMax;  // 0x46
    int iRopeBuildMarker;  // 0x4E
    struct GateRecord *pvGateChainHead;  // 0x52, 0x00
    // 0x62
    int iRopeGateSpeed;  // 0x56, 0x20, 0x62
    int iGatePhaseRate;  // 0x5A, 0x3A
    int iRunningRopeAngle;  // 0x5E
    int iRopeGateSpeedBalance;  // 0x62
    int iGateOffset;  // 0x66
    int iGatePhase;  // 0x6A, 0x1B2, 0x1B3, 0x1CB
    struct RopeSegmentEntryRecord *pvSegmentTable;  // 0x6E
    int iRopeSoundEffectSlow;  // 0x72
    int iRopeSoundEffectMedium;  // 0x76
    int iRopeSoundEffectFast;  // 0x7A
    int iUnknown07E;  // 0x7E
    int16_t wLinkTextureIndex;  // 0x82
    int16_t wUnknown084;  // 0x84, 0x4A
    int iSegmentLength;  // 0x86
    AnimationRecord rgSegment[1];  // 0x8A
} RopeRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RopeRecordSizeCheck, RopeRecord, 294, 342);

// Address: 0x001A41D3
extern RopeRecord *pvRopeChain1A41D3;

// Address: 0x001A41D7
extern RopeRecord *pvMapRopeChain1A41D7;

// Address: 0x001A41CF
extern struct ResourceSubBlock *pvRopeLinkData1A41CF;

#define ROPE_CLEARANCE_NONE (-134217728)

#define CLEARANCE_DISTANCE_NONE 0x10000

#define WORLD_SHELL_CLEARANCE_MARGIN (-10.0f)

#define ROPE_SEGMENT_VERTICAL_ANGLE 512

#define ROPE_MAP_CHAIN_DISTANCE_LIMIT 0x100000

// Address: 0x00055FAA
void OpenRopeSystem(char *strFileName);

// Address: 0x001A41DB
extern int iRopeIdCounter1A41DB;

// Address: 0x00055FD6
void CloseRopeSystem();

// Address: 0x0005603C
void CloseRope(RopeRecord *pvRecord);

// Address: 0x000561B6
RopeRecord *CreateRope(char *strRopeName, char *strLinkName, int *pvPosition, int iSegmentCount, int iRopeData, int iRopeLength, int iRopeFlags);

// Address: 0x00056540
void InitializeRopeSegments(RopeRecord *pvRope, struct ResourceSubBlock *pvFrame);

// Address: 0x0005644C
void BuildRopeSegmentTable(RopeRecord *pvRope);

// Address: 0x00056D5E
void RopeSystem();

// Address: 0x00058751
void SwingRope(RopeRecord *pvRope);

// Address: 0x00058CB3
int FindRopeClearanceForAnimation(RopeRecord *pvRope, AnimationRecord *pvAnimation, int iHeightReference, int iHeightDelta);

// Address: 0x00058C36
void DrawRopeSwingSegmentFrames(RopeRecord *pvRope);

// Address: 0x0005612C
void BuildMapRopeChainNearCamera();

// Address: 0x00056F5B
void RunRopeScenePass(RopeRecord *pvRope, int iMode);

// Address: 0x000577FB
void MeasureRopeGate(RopeRecord *pvRope, int iGateAngle);

// Address: 0x00058299
int RunRopePassBackward58299(struct ObjectRecord *pvObject);

// Address: 0x00058363
int RunRopePassForward58363(struct ObjectRecord *pvObject);

// Address: 0x0005699A
void MeasureRopeSwingSpeed5699A();

#ifdef __cplusplus
}
#endif

#endif

