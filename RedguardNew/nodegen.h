#ifndef NODEGEN_H
#define NODEGEN_H

#ifdef __cplusplus
extern "C" {
#endif


#pragma pack(push, 1)
typedef struct WalkMapLinkRecord
{
    int16_t iTargetRow;  // 0x00
    int16_t wLinkFlags;  // 0x02, 0x4000, 0x8000
} WalkMapLinkRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(WalkMapLinkRecordSizeCheck, WalkMapLinkRecord, 4, 4);

#define WALK_MAP_LINK_RECORD_SIZE 4

#define WALK_MAP_ROW_HEADER_SIZE 8

#define WALK_MAP_ROW_RECORD_SIZE 12

#define WALK_MAP_MAX_ROW_LINKS 0xFE

#define WALK_MAP_ROUTE_BUDGET 25
#define WALK_MAP_LONG_ROUTE_DISTANCE 0x800
#define WALK_MAP_SEED_DISTANCE 999999
#define WALK_MAP_LINK_DISTANCE 10
#define WALK_MAP_ROUTE_DISTANCE_MASK 0x3FFF
#define WALK_MAP_ANGLE_STEP_DISTANCE 64
#define WALK_MAP_NODE_STEP_DISTANCE 8
#define WALK_MAP_NODE_REACH_DISTANCE 200
#define WALK_MAP_ROUTE_VIEW_HEIGHT 0x3200
#define WALK_MAP_POSITION_LIMIT 0x10000

#define WALK_MAP_CAMERA_START_ANGLE 512
#define WALK_MAP_CAMERA_BACK_ANGLE 0x400
#define WALK_MAP_CAMERA_BACK_DISTANCE 0x4000
#define WALK_MAP_ANGLE_MASK 0x7FF
#define WALK_MAP_ANGLE_ADJUST 16
#define WALK_MAP_CAMERA_HEIGHT_MIN 50
#define WALK_MAP_CAMERA_HEIGHT_MAX 10000
#define WALK_MAP_CAMERA_HEIGHT_STEP 25

#pragma pack(push, 1)
typedef struct WalkMapRowRecord
{
    ShortPoint recPosition;  // 0x00
    int8_t bUnknown06;  // 0x06
    uint8_t bLinkCount;  // 0x07
    WalkMapLinkRecord rgLink[1];  // 0x08
} WalkMapRowRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(WalkMapRowRecordSizeCheck, WalkMapRowRecord, WALK_MAP_ROW_RECORD_SIZE, WALK_MAP_ROW_RECORD_SIZE);

// Address: 0x001F2860
extern IntPoint recWalkMapCentre1F2860;

// Address: 0x001F286C
extern int iWalkMapDataSize;

// Address: 0x001F2870
extern int iNumberOfWalkMapRows;

// Address: 0x001F2874
extern int iNodeSurfaceKeyIndex1F2874;

// Address: 0x001F2878
extern WalkMapRowRecord **rgpWalkMapRows;

// Address: 0x001A4EE2
extern int iWalkMapRenderMode1A4EE2;

// Address: 0x001A4EF6
extern int iNodeCameraHeightOffset1A4EF6;

// Address: 0x001A4F02
extern int iUnknown1A4F02;

// Address: 0x001A4F12
extern char *strWalkMapFileName1A4F12;

// Address: 0x001A4F16
extern int iWalkMapStartRow1A4F16;

// Address: 0x001A4F1A
extern int iLinkFlag8000Count1A4F1A;

// Address: 0x001A4F22
extern int iLinkFlag4000Count1A4F22;

// Address: 0x001A4F2E
extern struct SphereRecord *pvNodeValidationSphere;

// Address: 0x0007933F
void LoadWalkMap(char *strFileName);

// Address: 0x00079D22
void WriteWalkMap(char *strFileName, int iStartRow);

// Address: 0x00079E18
void ReadWalkMap(char *strFileName);

// Address: 0x00079F11
int GetWalkMapRowSize(int iRow);

// Address: 0x00079F84
int TestWalkMapLink(int iRow, int iTargetRow);

// Address: 0x0007A03A
void AddWalkMapLink(int iRow, int iTargetRow, int wLinkFlags);

// Address: 0x0007CAD7
void BuildNodeValidationSphere();

// Address: 0x0007BB27
int ValidateNode(int *piPosition, int *piOldPosition);

// Address: 0x0007B597
int MeasureNodeSurfaceUnder(int *piPosition);


#ifdef __cplusplus
}
#endif

#endif
