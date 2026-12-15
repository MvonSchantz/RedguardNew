#ifndef FINDEDGE_H
#define FINDEDGE_H


#include "redguard.h"
#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EDGE_TYPE_NONE 0
#define EDGE_TYPE_HAND_PLANT 1
#define EDGE_TYPE_PULL_UP 2
#define EDGE_TYPE_HANGABLE 3

#define ECOL_PULL_UP 1
#define ECOL_DOOR_FIX 2

#pragma pack(push, 1)
typedef struct EdgeRecord
{
    unsigned char bWallIndex;  // 0x00
    unsigned char bEdgeType;  // 0x01
    unsigned char bPullUpValid;  // 0x02
    IntPoint recEdgeH;  // 0x03
    IntPoint recNormalH;  // 0x0F
    unsigned int dwHorizontalParam;  // 0x1B
    IntPoint recEdgeV;  // 0x1F
    IntPoint recNormalV;  // 0x2B
    unsigned int dwVerticalParam;  // 0x37
    struct AnimationRecord *pvAnimation;  // 0x3B
    IntPoint recPoint;  // 0x3F
    int iAngle;  // 0x4B
    struct ObjectRecord *pvUnknown4F;  // 0x4F, 0x0C
} EdgeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(EdgeRecordSizeCheck, EdgeRecord, 83, 91);

extern EdgeRecord rgrecEdgeList1F7104[4];
extern int iEdgeCount1F7250;

extern int rgiPreCollideCeilingHeight1F703C[32];
extern int iPreCollideCeilingCount1F70D4;
extern IntPoint recWallHitPosition1F70BC;
extern IntPoint recWallHitNormal1F70C8;
extern unsigned int dwWallHitParam1F70F0;
extern IntPoint recSlopeHitPosition1F70D8;
extern IntPoint recSlopeHitNormal1F70E4;
extern unsigned int dwSlopeHitParam1F70FC;
extern struct ObjectRecord *pvSlopeHitObject1F70F4;
extern struct AnimationRecord *pvSlopeHitAnimation1F70F8;

// Address: 0x001F7100
extern struct ObjectRecord *pvEdgeDefaultObject1F7100;

extern int perhaps_rgiFrameHeight1A6247[22];
extern int perhaps_rgiFrameHeight1A629F[22];
extern int perhaps_rgiFrameHeight1A62F7[26];
extern int perhaps_rgiFrameHeight1A635F[26];

// Address: 0x001A63C7
extern struct AnimationRecord *perhaps_pvHangingEdgeAnimation1A63C7;

// Address: 0x0009E252
int FindEdges(ObjectRecord *pvObject);

// Address: 0x0009E100
EdgeRecord *FindEdgeOfType(ObjectRecord *pvObject, int iEdgeType);

// Address: 0x0009E32C
int BuildEdgeList(ObjectRecord *pvObject, int iDistance);

// Address: 0x0009EBA4
int CheckVerticalEdge(ObjectRecord *pvObject, int iDistance);

// Address: 0x0009F5DC
int MeasureEdgePullUp(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ);

// Address: 0x0009F200
int FindLowestClearHeightAboveObject(ObjectRecord *pvObject);

// Address: 0x0009F11A
void SetObjectPositionAtHandPoint(ObjectRecord *pvObject);

// Address: 0x0009F39A
int GetAnimationRunHeight(ObjectRecord *pvObject);

// Address: 0x0009F426
void DisplayEdgeList();

// Address: 0x0009F857
int IsHangableEdgeLeftOfObject(ObjectRecord *pvObject);

// Address: 0x0009F91E
int IsHangableEdgeRightOfObject(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
