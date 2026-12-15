#ifndef DEBUG_H
#define DEBUG_H

#include "redguard.h"

#ifdef __cplusplus
extern "C" {
#endif


struct ObjectRecord;
struct RopeRecord;
struct AnimationRecord;

// Address: 0x001A424C
extern struct AnimationRecord *pvCursorSegmentRecord1A424C;

// Address: 0x001A4250
extern struct ObjectRecord *pvCursorObjectRecord1A4250;

// Address: 0x001A4254
extern char *strCursorScriptName1A4254;

// Address: 0x001A4258
extern struct RopeRecord *pvCursorRopeRecord1A4258;

// Address: 0x0005DD9F
struct ObjectRecord *SelectMapObjectByMouse();

// Address: 0x0005DEA8
int KillMapObjectsByMouse();

// Address: 0x0005DFE3
struct RopeRecord *SelectRopeByMouse();

// Address: 0x0005E0EC
void RunScenePickLoop();

// Address: 0x0005E1F8
void DrawCursorObjectPanel();

// Address: 0x0005E300
void DrawResourceObjectPanel(char *strName);

// Address: 0x0005E402
void DrawCursorRopePanel();

// Address: 0x0005E4D5
struct ObjectRecord *FindMapObjectUnderScreenPosition(int iScreenX, int iScreenY);

// Address: 0x0005E591
char *FindObjectArtPathUnderScreenPosition(int iScreenX, int iScreenY);

// Address: 0x0005E63B
struct RopeRecord *FindRopeUnderScreenPosition(int iScreenX, int iScreenY);

// Address: 0x000B8030
struct AnimationRecord **PerhapsAnimationRecordUnderScreenPosition(int iScreenX, int iScreenY);

// Address: 0x0005E7CD
int OpenDebugSystem(void);

// Address: 0x0005E83A
int CloseDebugSystem(void);

#define DEBUG_TEXT_LINE_COUNT 66
#define DEBUG_TEXT_LINE_LENGTH 0x100

// Address: 0x001EAAAC
extern char *rgstrDebugTextLines1EAAAC[DEBUG_TEXT_LINE_COUNT];

// Address: 0x001A427C
extern int bDebugTextOpen1A427C;

// Address: 0x0005E94D
int PrintDebugTextLines(void);

// Address: 0x001A4280
extern char *strDebugArtName1A4280;

// Address: 0x0005EEC7
char *GetAnimationRecordArtName(struct AnimationRecord *pvSegmentRecord);



#define TRACK_TEXT_LENGTH 0x400

#pragma pack(push, 1)
typedef struct TrackRecord
{
    struct TrackRecord *pNext;  // 0x00
    void *pvAddress;  // 0x04
    int bOpen;  // 0x08
    char *strText;  // 0x0C
} TrackRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(TrackRecordSizeCheck, TrackRecord, 16, 28);

// Address: 0x001A4260
extern TrackRecord *pTrackRecord1A4260;

// Address: 0x001A4264
extern int bTrackEnabled1A4264;

// Address: 0x001A4268
extern int bTrackAllocating1A4268;

// Address: 0x0005EFE6
int OpenTrackLog();

// Address: 0x0005F037
void CloseTrackChain(void);


// Address: 0x0005F0A6
TrackRecord *FindTrackRecord(void *pvAddress);


// Address: 0x0005F116
void ClearTrackAllocationGuard(void);

// Address: 0x0005F16A
void SetTrackAllocationGuard();


// Address: 0x0005F1BE
void OpenTrackRecord(void *pvAddress, const char *pszFormat, ...);


// Address: 0x0005F2F4
void CloseTrackRecord(void *pvAddress, const char *pszFormat, ...);

// Address: 0x001A4290
extern const char **rgAnimationNames1A4290;

#define DEBUG_STRING_LENGTH 128

#if defined(_DEBUG)
#define DEBUG_STRING_PRINT_LENGTH 35

extern char strDebugString[DEBUG_STRING_LENGTH];

void ComposeDebugString();

void ComposeScriptWindowDebugString();

#endif

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x0005E89E
void DebugPrint5E89E(char *strFormat, ...);

