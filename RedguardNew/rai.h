#ifndef RAI_H
#define RAI_H

#include "object.h"

#include "codeobj.h"
#include "map.h"
#include "rope.h"

#include "animate.h"

#ifdef __cplusplus
extern "C" {
#endif


#define ART_PATH_SIZE 128

extern char *strPathFXART;  // Address: 0x001A6416
extern char *strPathSOUP386;  // Address: 0x001A641A
extern char *strGameRobPath1A641E;  // Address: 0x001A641E
extern char *strDebugMonitorObject;  // Address: 0x001A6426


// Address: 0x001A640A
extern int bRaiSystemOpen1A640A;

#pragma pack(push, 1)
typedef struct RaiExtraRecord
{
    int16_t wUnknown00;  // 0x00
    int16_t wUnknown02;  // 0x02
    int16_t wUnknown04;  // 0x04
    int16_t wUnknown06;  // 0x06
    int16_t wUnknown08;  // 0x08
    int16_t wVirtualTexture;  // 0x0A
    int16_t wAttackVertexIndex;  // 0x0C, 0x60
    int16_t wCombatSphereSize;  // 0x0E, 0x62
    int16_t wFirstTauntIndex;  // 0x10
    int16_t wSphereScale;  // 0x12
    int16_t wUnknown14;  // 0x14
    int16_t wUnknown16;  // 0x16
    int16_t wAttackMinRange;  // 0x18
    int16_t wAttackMidRange;  // 0x1A
    int16_t wAttackMaxRange;  // 0x1C
} RaiExtraRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RaiExtraRecordSizeCheck, RaiExtraRecord, 0x1e, 0x1e);

#pragma pack(push, 1)
typedef struct RaiAnimationGroupEntry
{
    int16_t wEntrySize;  // 0x00
    int16_t iGroupIndex;  // 0x02
    int16_t wUnknown4;  // 0x04
    unsigned char bGroupType;  // 0x06
    unsigned char bUnknown7;  // 0x07
    int16_t iFrameCount;  // 0x08
    AnimationFrameRecord rgFrameData[1];  // 0x0A
} RaiAnimationGroupEntry;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct RaiScriptRecord
{
    struct RaiScriptRecord *pNext;  // 0x00
    char strName[9];  // 0x04
    int iUseCountSource;  // 0x0D, 0x0D
    int iOpenCount;  // 0x11, 0x7D
    int iUnknown15;  // 0x15
    char *pvNameSpace;  // 0x19
    char *pvAttributes;  // 0x1D, 0x100
    int iAnimationFileCount;  // 0x21, 0x29
    int iUnknown25;  // 0x25
    char *pvAnimationFiles;  // 0x29, 0x21
    int iUnknown2D;  // 0x2D, 0x85
    struct RaiAnimationGroupEntry *pvAnimationGroups;  // 0x31
    int iSphereScaleCount;  // 0x35
    int iUnknown39;  // 0x39
    SphereScaleRecord *pvFsphere;  // 0x3D
    int iUnknown41;  // 0x41, 0x49, 0x49
    int iUnknown45;  // 0x45
    int iUnknown49;  // 0x49, 0x2C, 0x41
    int iUnknown4D;  // 0x4D
    char *pvScriptStart;  // 0x51, 0x12
    char *pvScriptExit;  // 0x55, 0x1A, 0x16
    int iUnknown59;  // 0x59
    char *pvHooks;  // 0x5D, 0x0E
    int iLocationCount;  // 0x61
    int iUnknown65;  // 0x65
    ObjectLocationRecord *pvLocations;  // 0x69
    int iUnknown6D;  // 0x6D
    RaiExtraRecord *pvExtra;  // 0x71
    int iScriptWordCount;  // 0x75
    int iUnknown79;  // 0x79
    int dwLocalVariableSourceOffset;  // 0x7D, 0x81
    int dwLocalVariableOffset;  // 0x81, 0x7D
    int iAnimationCount;  // 0x85
    int iSizeRecordIndex;  // 0x89, 0x31
    int iFightSizeRecordIndex;  // 0x8D
    int iDefendSizeRecordIndex;  // 0x91
    int iUnknown95;  // 0x95
    int iUnknown99;  // 0x99
    char *pvVcollide;  // 0x9D, 0xA1
    int iVcollideCount;  // 0xA1, 0x9D
} RaiScriptRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RaiScriptRecordSizeCheck, RaiScriptRecord, 165, 213);

#pragma pack(push, 1)
typedef struct SavedRaiScriptRecord
{
    int32_t dwNext;  // 0x00
    char strName[9];  // 0x04
    int32_t dwUseCountSource;  // 0x0D
    int32_t dwOpenCount;  // 0x11
    int32_t dwUnknown15;  // 0x15
    int32_t dwNameSpace;  // 0x19
    int32_t dwAttributes;  // 0x1D
    int32_t dwAnimationFileCount;  // 0x21
    int32_t dwUnknown25;  // 0x25
    int32_t dwAnimationFiles;  // 0x29
    int32_t dwUnknown2D;  // 0x2D
    int32_t dwAnimationGroups;  // 0x31
    int32_t dwSphereScaleCount;  // 0x35
    int32_t dwUnknown39;  // 0x39
    int32_t dwFsphere;  // 0x3D
    int32_t dwUnknown41;  // 0x41
    int32_t dwUnknown45;  // 0x45
    int32_t dwUnknown49;  // 0x49
    int32_t dwUnknown4D;  // 0x4D
    int32_t dwScriptStart;  // 0x51
    int32_t dwScriptExit;  // 0x55
    int32_t dwUnknown59;  // 0x59
    int32_t dwHooks;  // 0x5D
    int32_t dwLocationCount;  // 0x61
    int32_t dwUnknown65;  // 0x65
    int32_t dwLocations;  // 0x69
    int32_t dwUnknown6D;  // 0x6D
    int32_t dwExtra;  // 0x71
    int32_t dwScriptWordCount;  // 0x75
    int32_t dwUnknown79;  // 0x79
    int32_t dwLocalVariableSourceOffset;  // 0x7D, 0x81
    int32_t dwLocalVariableOffset;  // 0x81
    int32_t dwAnimationCount;  // 0x85
    int32_t dwSizeRecordIndex;  // 0x89
    int32_t dwFightSizeRecordIndex;  // 0x8D
    int32_t dwDefendSizeRecordIndex;  // 0x91
    int32_t dwUnknown95;  // 0x95
    int32_t dwUnknown99;  // 0x99
    int32_t dwVcollide;  // 0x9D
    int32_t dwVcollideCount;  // 0xA1
} SavedRaiScriptRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(SavedRaiScriptRecordSizeCheck, SavedRaiScriptRecord, 165, 165);

#pragma pack(push, 1)
typedef struct SavedMapStaticRecord
{
    int32_t dwNext;  // 0x00
    char strArtName[9];  // 0x04
    unsigned char bUnknown0D;  // 0x0D
    int16_t wUnknown0E;  // 0x0E
    IntPoint recPosition;  // 0x10
    int rgiMatrix1C[9];  // 0x1C
    unsigned char bFlag40;  // 0x40
    unsigned char bFlag41;  // 0x41
} SavedMapStaticRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(SavedMapStaticRecordSizeCheck, SavedMapStaticRecord, 0x42, 0x42);

#pragma pack(push, 1)
typedef struct SavedMapLightRecord
{
    int32_t dwNext;  // 0x00
    int32_t dwWorldNumber;  // 0x04
    IntPoint recPosition;  // 0x08
    int16_t wRadius;  // 0x14
    int16_t wIntensity;  // 0x16
    WordColor recColor;  // 0x18
    unsigned char bUnknown1E;  // 0x1E
    unsigned char bLightKeepFlag;  // 0x1F
    int32_t dwUnknown20;  // 0x20
    int32_t dwUnknown24;  // 0x24
    int16_t wUnknown28;  // 0x28
} SavedMapLightRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(SavedMapLightRecordSizeCheck, SavedMapLightRecord, 0x2A, 0x2A);

#pragma pack(push, 1)
typedef struct SavedMapFlatRecord
{
    int32_t dwNext;  // 0x00
    int32_t dwLast;  // 0x04, 0x00
    IntPoint recPosition;  // 0x08
    int16_t wFlatColor;  // 0x14
    int16_t wTextureIndex;  // 0x16
} SavedMapFlatRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(SavedMapFlatRecordSizeCheck, SavedMapFlatRecord, 0x18, 0x18);

#pragma pack(push, 1)
typedef struct RaiMapRecord
{
    struct RaiMapRecord *pNext;  // 0x00
    RaiScriptRecord *pvMapRecordBlock;  // 0x04
    int iMapRecordCount;  // 0x08
    char *pvAnimationFileBlock;  // 0x0C
    char *pvFsphereBlock;  // 0x10
    char *pvStringBlock;  // 0x14
    int iStringTableCount;  // 0x18
    char **pvStringTableBlock;  // 0x1C
    char *pvScriptBlock;  // 0x20
    char *pvHookBlock;  // 0x24
    char *pvLocationBlock;  // 0x28
    char *pvExtraBlock;  // 0x2C
    intptr_t *piLocalVariableBlock;  // 0x30
    int iLocalVariableCount;  // 0x34
    char *pvAttributeBlock;  // 0x38
    char *pvNameSpaceBlock;  // 0x3C
    char *pvAnimationGroupBlock;  // 0x40
    int iMarkerCount;  // 0x44
    char *pvMarkerBlock;  // 0x48
    char *pvMarkerFlagBlock;  // 0x4C
    int iFlatCount;  // 0x50
    char *pvFlatBlock;  // 0x54
    int iLightCount;  // 0x58
    char *pvLightBlock;  // 0x5C
    int iStaticCount;  // 0x60
    char *pvStaticBlock;  // 0x64
    int iRopeCount;  // 0x68
    char *pvRopeBlock;  // 0x6C
    int iObjectCount;  // 0x70
    char *pvObjectBlock;  // 0x74
    char *pvUnknown078;  // 0x78
    char *pvSizeBlock;  // 0x7C
    char *pvVcollideBlock;  // 0x80
    char *pvStaticComputedBlock;  // 0x84
} RaiMapRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RaiMapRecordSizeCheck, RaiMapRecord, 136, 236);

#pragma pack(push, 1)
typedef struct RaiObjectMarkerRecord
{
    int dwUnknown00;  // 0x00
    unsigned char bKind;  // 0x04
    unsigned char bActiveFlag;  // 0x05
    char strObjectName[9];  // 0x06
    char strArtFileName[9];  // 0x0F
    unsigned char bFrameCount;  // 0x18
    unsigned char bUnknown19;  // 0x19
    IntPoint recPosition;  // 0x1A
    IntPoint recAngle;  // 0x26
    int16_t wFlatTextureBits;  // 0x32
    int16_t wLightIntensity;  // 0x34
    int16_t wLightRadius;  // 0x36
    int16_t wSphereScale;  // 0x38
    int16_t wWorldNumber;  // 0x3A
    WordColor recColor;  // 0x3C
} RaiObjectMarkerRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RaiObjectMarkerRecordSizeCheck, RaiObjectMarkerRecord, 0x42, 66);

#pragma pack(push, 1)
typedef struct RopeMapMarkerRecord
{
    int dwUnknown00;  // 0x00
    IntPoint recPosition;  // 0x04
    int iAngleY;  // 0x10
    int iRopeFlags;  // 0x14
    int iRopeData;  // 0x18
    int iRopeLength;  // 0x1C
    int16_t wSegmentCount;  // 0x20
    char strLinkName[9];  // 0x22
    char strObjectName[9];  // 0x2B
    int iUnknown34;  // 0x34, 0x72
    int iUnknown38;  // 0x38, 0x76
    int iUnknown3C;  // 0x3C, 0x7A
    int iUnknown40;  // 0x40, 0x7E
    int bRopeHeightOffsetFlag44;  // 0x44
    int16_t wLinkFlatColor;  // 0x48
    int16_t wUnknown4A;  // 0x4A, 0x84
    int iSegmentLength;  // 0x4C
} RopeMapMarkerRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RopeMapMarkerRecordSizeCheck, RopeMapMarkerRecord, 0x50, 80);

// Address: 0x001A6406
extern RaiMapRecord *pvRaiChain1A6406;

extern int iPortedRaiScriptBlockSize;

#if defined(SCRIPT_DEBUG)
extern int iDebugScriptPositionReportCount;
#endif

// Address: 0x00192A0A
extern char strFirstTimeRaiRecordName192A0A[130];

// Address: 0x00192BA3
extern char strRaiRecordName192BA3[130];

// Address: 0x00192AD6
extern char strRaiRecordName192AD6[130];

extern int dwRaiCounter1F8290;
extern int dwRaiCounter1F8294;

// Address: 0x000A4CD7
void OpenRaiSystem(void);

// Address: 0x000A4FB4
void OpenRAI(char *strMapName, int iWorldNumber);

// Address: 0x000A5F9A
void SetRAI(RaiMapRecord *pMap);

// Address: 0x000A7E1E
int SetRaiMarkers(RaiMapRecord *pMap);

// Address: 0x000A72EE
CodeRecord *SetCodeScriptLinks(char *strName, CodeRecord *pvCode);

// Address: 0x000A7CB0
char *MakeFxArtPath(char *strFileName);

// Address: 0x000A8A63
void *MapRAIRope(RopeMapMarkerRecord *pvMapRopeRecord);

// Address: 0x000A870D
MapStaticRecord *AppendMapStatic(MapStaticRecord *pvStaticRecord);

void ExpandRaiScriptRecordBlock(RaiScriptRecord *pvRecord, const SavedRaiScriptRecord *pvSaved, int iCount);

void ExpandMapStaticRecordBlock(MapStaticRecord *pvRecord, const SavedMapStaticRecord *pvSaved, int iCount);

// Address: 0x000A884F
MapFlatRecord *AppendMapFlat(MapFlatRecord *pvFlatRecord);

// Address: 0x000A8966
MapLightRecord *AppendMapLight(MapLightRecord *pvLightRecord);

// Address: 0x000A8BF8
CodeRecord *AppendMapCode(unsigned short wCellX, unsigned short wCellZ);

// Address: 0x000A8D12
ObjectRecord *AppendMapObject(unsigned short wCellX, unsigned short wCellZ);

// Address: 0x000A946F
int CheckSoup386Checksum(int iChecksum);

// Address: 0x000A9824
int TakeRaiOpenCounter();

// Address: 0x000A4D37
void CloseRaiSystem(void);

// Address: 0x000A4D9C
void CloseRaiMap(RaiMapRecord *pvRecord);

// Address: 0x000A60D5
RaiScriptRecord *FirstTimeRAI(char *strName);

// Address: 0x000A6434
RaiScriptRecord *FindRaiRecordByName(char *strName);

// Address: 0x000A63A1
RaiScriptRecord *FindRaiRecordByScriptStart(char *pvScriptStart);

// Address: 0x000A624A
RaiScriptRecord *FindRAI(char *strName);

typedef struct MapMarkerRecord
{
    IntPoint recPosition;  // 0x00
} MapMarkerRecord;

// Address: 0x000A96A6
#define RAI_MARKER_MODE 0x9501

#define RAI_FALLBACK_MARKER_COUNT 128

extern MapMarkerRecord rgrecMarker1F7C8C[RAI_FALLBACK_MARKER_COUNT];
extern char rgbMarkerFlag1F7C0C[RAI_FALLBACK_MARKER_COUNT];

// Address: 0x000A957E
MapMarkerRecord *GetMapMarker(int iMarker);

// Address: 0x000A9646
int DisplayMarkersA9646();

// Address: 0x000A6530
ObjectRecord *OpenRAIObject(char *strName, ObjectRecord *pvObject, int iSphereScale, int bCreateNewObject);

// Address: 0x000A7558
ObjectRecord *OpenRaiAnimation(char *strName, ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
