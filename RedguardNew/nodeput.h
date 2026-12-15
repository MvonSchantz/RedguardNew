#ifndef NODEPUT_H
#define NODEPUT_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A5A46
extern int iNodePutMode1A5A46;

// Address: 0x001A5A3E
typedef struct NodeMarkerRecord
{
    IntPoint recPosition;  // 0x00
} NodeMarkerRecord;

RECORD_SIZE_CHECK(NodeMarkerRecordSizeCheck, NodeMarkerRecord, 0x0C, 12);

#define NODE_MARKER_RECORD_SIZE 12

// Address: 0x00084F20
#define DEBUG_NODE_MARKER_MODE 0x9580

// Address: 0x00084CB3
#define DEBUG_NODE_MARKER_DISTANCE 0x4000

// Address: 0x001A5A3E
extern NodeMarkerRecord *pvNodeMarkerList1A5A3E;

// Address: 0x001A5A42
extern int iNodeMarkerCount1A5A42;

#define NODE_PUT_FILE_NAME_SIZE 0x80

// Address: 0x001880A8
extern char rgbNodePutFileNameBuffer[NODE_PUT_FILE_NAME_SIZE];

// Address: 0x001A5A4A
extern char *pvNodePutFileName;

// Address: 0x001F3028
extern int iNodeMarkerIndex1F3028;

// Address: 0x001F302C
extern IntPoint recWalkMapCentre1F302C;

// Address: 0x00084975
void OpenPutNode(char *strFileName);

// Address: 0x00084AC5
void ClosePutNode();

// Address: 0x00084B4F
int SavePutNode(char *strFileName);

// Address: 0x00084EDC
int ShowDebugNodeMarkers84EDC();

// Address: 0x00084C84
void AddDebugNodeMarker84C84(struct ObjectRecord *pvObject);

// Address: 0x00084D4F
void RemoveDebugNodeMarker84D4F(struct ObjectRecord *pvObject);

// Address: 0x00084E2E
struct NodeMarkerRecord *FindNearestDebugNodeMarker84E2E(struct ObjectRecord *pvObject, int iMaxDistance);

#ifdef __cplusplus
}
#endif

#endif
