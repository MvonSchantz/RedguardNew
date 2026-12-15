#ifndef NODE_H
#define NODE_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>

struct ObjectRecord;

#pragma pack(push, 1)

typedef struct NodeRouteRecord
{
    int16_t iNodeIndex;  // 0x00
    int16_t wRouteDistance;  // 0x02, 0x800
} NodeRouteRecord;

typedef struct NodeRecord
{
    ShortPoint recPosition;  // 0x00
    unsigned char bTag;  // 0x06
    unsigned char bRouteCount;  // 0x07
    NodeRouteRecord rgRoutes[1];  // 0x08
} NodeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(NodeRecordSizeCheck, NodeRecord, 12, 12);

#pragma pack(push, 1)
typedef struct NodeMapRecord
{
    struct NodeMapRecord *pNext;  // 0x00
    int iUnknown04;  // 0x04
    // 0x08
    union
    {
        int iUnknown08;  // 0x08
        unsigned char bDisabled;  // 0x08
    };
    char bUnknown0C;  // 0x0C
    int iId;  // 0x0D
    int iNodeCount;  // 0x11
    IntPoint recPosition;  // 0x15
    int iRadius;  // 0x21
    NodeRecord **rgpvNodes;  // 0x25
} NodeMapRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(NodeMapRecordSizeCheck, NodeMapRecord, 0x29, 49);

// Address: 0x001A4F3F
extern NodeMapRecord *pNodeMapChain1A4F3F;

// Address: 0x001A4F43
extern NodeMapRecord *pvCurrentNodeMap1A4F43;

// Address: 0x001A4F4F
extern NodeMapRecord *pvPlayerNodeMap1A4F4F;

// Address: 0x001F28A0
extern int iPlayerNodeIndex1F28A0;

// Address: 0x0007D67F
#define NODE_LOOKUP_START_DISTANCE 4096

// Address: 0x0007D733
#define NODE_NEAR_DISTANCE 12

// Address: 0x0007E29F
#define NODE_MARKER_MODE 0x9580

// Address: 0x00080160
#define NODE_MARKER_MODE_CURRENT_NODE 0x9501

// Address: 0x000800F8
#define NODE_MARKER_MODE_ROUTE_NEIGHBOUR 0x9500

// Address: 0x0008065D
#define NODE_COMBAT_SIGHT_RANGE 0x40000

// Address: 0x000808A2
#define NODE_POSITION_SIGHT_RANGE 0x20000

#define NODE_ROUTE_DISTANCE_MASK 0x3FFF
#define NODE_ROUTE_JUMP_FLAG 0x4000
#define NODE_ROUTE_CLIMB_FLAG 0x8000

// Address: 0x0007E0E0
#define NODE_PARENT_START_DISTANCE 999999

extern int *piNodeScratchIndex1A4F53;
extern char *rgbNodeScratchMark1A4F57;
extern int iNodeScratchLength1F289C;

// Address: 0x001A4F5F
extern int iNodeMapSerial1A4F5F;

// Address: 0x00081256
void ClearNodeTags(struct ObjectRecord *pvObject);

// Address: 0x0007D65C
int FindNodeInNodeMaps(int iX, int iY, int iZ);

// Address: 0x0007D79A
int FindNodeForPosition(int iX, int iY, int iZ);

// Address: 0x0007D105
int IsNodeRouteTo(NodeMapRecord *pMap, int iTargetNodeIndex, int iNodeIndex);

// Address: 0x0007CD06
void OpenNOO(char *strFileName, FILE *pFile);

// Address: 0x0007CB8A
void OpenNodeSystem();

// Address: 0x0007CBD6
void CloseNodeSystem();

// Address: 0x0007E244
NodeMapRecord *DisplayNodeMap7E244();

// Address: 0x0007E764
void ClearNodeMapTags7E764();

// Address: 0x0007E32B
void disablenodemaps();

// Address: 0x0007E361
void enablenodemaps();

// Address: 0x00080215
intptr_t playerinsight(struct ObjectRecord *pvObject);

// Address: 0x0007D4DA
int FindFreeNodeNearObject(struct ObjectRecord *pvObject);

// Address: 0x0008071C
int ObjectInSightRange(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget, int iRange);

// Address: 0x000805FB
int ObjectInCombatSightRange(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget);

// Address: 0x001A4F3B
extern int iNodePathTrace1A4F3B;

extern int iNodePathNeedsJump1A4F47;
extern int iNodePathNeedsClimb1A4F4B;

// Address: 0x001F2898
extern int iNodeRouteTraceGate1F2898;

// Address: 0x001F28A4
extern IntPoint recNodePosition1F28A4;

// Address: 0x0007E397
int ValidateObjectNodeMap(struct ObjectRecord *pvObject);

// Address: 0x0007E8BB
void StepAiDelayByAiType(struct ObjectRecord *pvObject);

// Address: 0x0007E9A4
int RunNodePathTravel(struct ObjectRecord *pvObject, int iTargetX, int iTargetY, int iTargetZ,
                      int iUnknown1, int iMode, char bRouteFlag5C, char bRouteFlag5B);

// Address: 0x0007F3B9
int MoveObjectToRandomNodeWithinRange(struct ObjectRecord *pvObject, int iRange, int iMode);

// Address: 0x0007F600
IntPoint *GetNodePosition(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x00080DD5
int SetDestinationNode(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x000810C2
int SetCurrentNode(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x0007E4B6
int IsNodeClearOfPlayer(NodeMapRecord *pMap, int iNodeIndex);

// Address: 0x0007DD77
int BreadthFirstRouteSearch(NodeMapRecord *pMap, int iStartNode, int iEndNode, int iObjectTag,
                            char bFamilyFlag5C, char bFamilyFlag5B);

// Address: 0x0007DFF5
int TraceNodeRouteFromEntry(NodeMapRecord *pMap, int *pQueueEntry);

// Address: 0x0007E0C9
// Address: 0x0007E0C9
int *FindNodeRouteParentEntry(NodeMapRecord *pMap, int *pQueueEntry, int iChildNodeIndex, int iParentLevel);

// Address: 0x0007E199
int FindNodeRouteDistance(NodeMapRecord *pMap, int iNodeIndex, int iTargetNodeIndex);

// Address: 0x0007D3B0
// Address: 0x0007D3B0
int FindNearestNodeInNodeMap(NodeMapRecord *pMap, int iX, int iY, int iZ);

// Address: 0x0007E5A5
// Address: 0x0007E5A5
int IsObjectTurnedAwayFromPlayer(struct ObjectRecord *pvObject);

// Address: 0x0007F6FB
// Address: 0x0007F6FB
int TurnToNode(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x0007FBDD
// Address: 0x0007FBDD
int MoveObjectOntoNodeWithinStep(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x0007FF0D
// Address: 0x0007FF0D
int MoveObjectToNodeWithinMovementStep(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x0007FFA2
// Address: 0x0007FFA2
int AtNodePos(struct ObjectRecord *pvObject, int iX, int iZ, int iMode);

// Address: 0x00080191
// Address: 0x00080191
int IsObjectAtNodeWithinStep(struct ObjectRecord *pvObject, int iNodeIndex, int iMode);

// Address: 0x00080861
// Address: 0x00080861
int IsPositionInObjectSight(struct ObjectRecord *pvObject, int iX, int iY, int iZ);

// Address: 0x000809B6
// Address: 0x000809B6
int IsDestinationNodeBeyondFrameStep(struct ObjectRecord *pvObject);

// Address: 0x00081364
// Address: 0x00081364
int FindDestinationNodeNearObject(struct ObjectRecord *pvObject);

// Address: 0x000813D9
// Address: 0x000813D9
int DistanceToNode(struct ObjectRecord *pvObject, int iNodeIndex);

// Address: 0x0007D8FF
int UpdatePlayerNode7D8FF();

// Address: 0x00080072
void ShowNodeAndNeighbourMarkers80072(struct NodeMapRecord *pvNodeMapRecord, int iNodeIndex);

// Address: 0x0008012B
void ShowNodeMarker8012B(struct NodeMapRecord *pvNodeMapRecord, int iNodeIndex);

#ifdef __cplusplus
}
#endif

#endif

