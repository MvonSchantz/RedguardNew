#ifndef MAP_H
#define MAP_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


#define MAP_GRID_CELL_ARRAY_SIZE 0x8000
#define MAP_GRID_CELL_COUNT (MAP_GRID_CELL_ARRAY_SIZE / (int)sizeof(unsigned short))

#define MAP_GRID_CELL_SIDE 128

#define MAP_GRID_CELL_ROW_STRIDE 64

#define MAP_WINDOW_ROW_STRIDE 128

#define MAP_WINDOW_CELL_COUNT 18

#define MAP_WINDOW_QUERY_MARGIN 4608
#define MAP_GRID_COORDINATE_MAX 0xFFFF

typedef IntPointXZ MapQueryPosition;
RECORD_SIZE_CHECK(MapQueryPositionSizeCheck, MapQueryPosition, 8, 8);

#define MAP_OBJECT_RECORD_SIZE 783
#define MAP_STATIC_RECORD_SIZE 66
#define MAP_LIGHT_RECORD_SIZE 42
#define MAP_FLAT_RECORD_SIZE 24
#define MAP_CODE_RECORD_SIZE 204

#pragma pack(push, 1)
typedef struct CodeRecord
{
    struct CodeRecord *pNext;  // 0x00
    struct CodeRecord *pLast;  // 0x04, 0x00
    int iSerial;  // 0x08
    int iGridIndex;  // 0x0C
    IntPoint recPosition;  // 0x10
    char bMessageReadIndex;  // 0x1C, 0x259
    char bBroadcastReadIndex;  // 0x1D, 0x25A
    char bUnknown1E;  // 0x1E
    char *pvScriptHookBlock;  // 0x1F
    char *pvScript;  // 0x23
    char *pvScriptDataStart;  // 0x27
    char *pvScriptDataEnd;  // 0x2B
    char *pvScriptReturnPosition;  // 0x2F, 0x26C
    char bUnknown33;  // 0x33, 0x270
    char bUnknown34;  // 0x34, 0x271
    char bGateByte;  // 0x35, 0x36
    char *pvLightBlock;  // 0x36
    int iScriptStackOffset;  // 0x3A
    int iRecordStackOffset;  // 0x3E
    char *pvStringBlock[6];  // 0x42, 0x27F, 0x2B5
    intptr_t rgiScriptRunHandle297[SCRIPT_RUN_SLOT_COUNT];  // 0x5A, 0x297
    unsigned char rgbScriptRunFrames2AF[SCRIPT_RUN_SLOT_COUNT];  // 0x72, 0x2AF
    int16_t rgwScriptRunCounter2BB[SCRIPT_RUN_SLOT_COUNT];  // 0x78, 0x2BB
    int rgiScriptRunState2C7[SCRIPT_RUN_SLOT_COUNT];  // 0x84, 0x2C7, 0x2C7
    int rgiScriptRunState2DF[SCRIPT_RUN_SLOT_COUNT];  // 0x9C, 0x2DF, 0x2DF
    int rgiScriptRunState2F7[SCRIPT_RUN_SLOT_COUNT];  // 0xB4, 0x2F7, 0x2F7
} CodeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(CodeRecordSizeCheck, CodeRecord, 0xCC, 284);

// Address: 0x001A3786
extern unsigned short *rgwMapGridCell;

// Address: 0x001A3782
extern ObjectRecord **rgpvMapRemapQueue;

#pragma pack(push, 1)
typedef struct MapChainLink
{
    struct MapChainLink *pNext;  // 0x00
    struct MapChainLink *pLast;  // 0x04
} MapChainLink;
#pragma pack(pop)

RECORD_SIZE_CHECK(MapChainLinkSizeCheck, MapChainLink, 0x08, 16);

#pragma pack(push, 1)
typedef struct MapStaticRecord
{
    struct MapStaticRecord *pNext;  // 0x00
    struct MapStaticRecord *pLast;  // 0x04, 0x00
    struct AnimationRecord *pvAnimation;  // 0x08
    ResourceSubBlock *pvDataBlock;  // 0x0C, 0x08
    IntPoint recPosition;  // 0x10
    int rgiMatrix1C[9];  // 0x1C
    unsigned char bFlag40;  // 0x40, 0x1A
    unsigned char bFlag41;  // 0x41, 0x1B, 0x02, 0x01
} MapStaticRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(MapStaticRecordSizeCheck, MapStaticRecord, 0x42, 82);

#pragma pack(push, 1)
typedef struct MapLightRecord
{
    struct MapLightRecord *pNext;  // 0x00
    intptr_t ptrLastChain;  // 0x04
    IntPoint recPosition;  // 0x08
    int16_t wRadius;  // 0x14
    int16_t wIntensity;  // 0x16
    WordColor recColor;  // 0x18
    unsigned char bUnknown1E;  // 0x1E, 0x1E, 0x29
    unsigned char bLightKeepFlag;  // 0x1F
    int iUnknown20;  // 0x20
    int iUnknown24;  // 0x24
    int16_t wUnknown28;  // 0x28
} MapLightRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(MapLightRecordSizeCheck, MapLightRecord, 0x2A, 50);

#pragma pack(push, 1)
typedef struct MapFlatRecord
{
    struct MapFlatRecord *pNext;  // 0x00
    struct MapFlatRecord *pLast;  // 0x04, 0x00
    IntPoint recPosition;  // 0x08
    int16_t wFlatColor;  // 0x14
    int16_t wTextureIndex;  // 0x16
} MapFlatRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(MapFlatRecordSizeCheck, MapFlatRecord, 0x18, 32);

#pragma pack(push, 1)
typedef struct MapGridRecord
{
    ObjectRecord *pvObjectChainHead;  // 0x00
    MapStaticRecord *pvStaticChainHead;  // 0x04
    MapLightRecord *pvLightChainHead;  // 0x08
    MapFlatRecord *pvFlatChainHead;  // 0x0C
    CodeRecord *pvCodeChainHead;  // 0x10
} MapGridRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(MapGridRecordSizeCheck, MapGridRecord, 0x14, 40);

// Address: 0x001A378A
extern MapGridRecord **rgpvMapGridChain;

// Address: 0x001A378E
extern int iMapGridCount;

// Address: 0x001A3792
extern int iMapGridNextFree;

// Address: 0x001A377E
extern int iMapRemapQueueCount;

// Address: 0x001A3796
extern unsigned short *pwMapGridRemapActiveCell1A3796;

extern MapQueryPosition recMapQueryPosition1A379A;

#pragma pack(push, 1)
typedef struct
{
    ObjectRecord *pvMapChainHead;  // 0x00
    MapStaticRecord *pvStaticChainHead;  // 0x04
    MapLightRecord *pvLightChainHead;  // 0x08
    MapFlatRecord *pvFlatChainHead;  // 0x0C
    CodeRecord *pvCodeChainHead;  // 0x10
    ObjectRecord *pvMapChainTail;  // 0x14
    MapStaticRecord *pvStaticChainTail;  // 0x18
    void *pvLightChainTail;  // 0x1C
    void *pvFlatChainTail;  // 0x20
    CodeRecord *pvCodeChainTail;  // 0x24
    int iTotalObjects;  // 0x28
    int iTotalStatics;  // 0x2C
    int iTotalLights;  // 0x30
    int iTotalFlats;  // 0x34
    int iTotalCodes;  // 0x38
    int iLightBlockCount1A37EA;  // 0x3C
    int iFlatBlockCount1A37EE;  // 0x40
    int iUnknown1A37F2;  // 0x44
    int iUnknown1A37F6;  // 0x48
    int iTotalObjectBytes;  // 0x4C
    int iTotalStaticBytes;  // 0x50
    int iTotalLightBytes;  // 0x54
    int iTotalFlatBytes;  // 0x58
    int iTotalCodeBytes;  // 0x5C
    int iLightBlockBytes1A380E;  // 0x60
    int iFlatBlockBytes1A3812;  // 0x64
    int iUnknown1A3816;  // 0x68
    int iUnknown1A381A;  // 0x6C
    int bEntireMapBuilt;  // 0x70
    int bSaveGameMapBuild;  // 0x74
} MapSystemState;
#pragma pack(pop)

RECORD_SIZE_CHECK(MapSystemStateSizeCheck, MapSystemState, 0x78, 160);

// Address: 0x001A37AE
extern MapSystemState recMapSystemState1A37AE;

extern int iMapTotalObjectCount1DE294;  // Address: 0x001DE294
extern int iMapChainObjectCount1DE298;  // Address: 0x001DE298
extern int iMapFlaggedObjectCount1DE29C;  // Address: 0x001DE29C
extern int iCombatChainCount1DE2A0;  // Address: 0x001DE2A0
extern int iRopeChainCount1DE2A4;  // Address: 0x001DE2A4
extern int iCodeChainCount1DE2A8;  // Address: 0x001DE2A8

// Address: 0x001A37A2
extern int iMapPlaneDepth1A37A2;

// Address: 0x001A37A6
extern int iUnknown1A37A6;

// Address: 0x001A37AA
extern int bMapChainFlaggedObjectsOnly1A37AA;

// Address: 0x001DE2B0
extern unsigned short *pwMapGridCellEnd;

// Address: 0x001A1DEB
extern int iSystemMaxRemapObjects;

// Address: 0x00046666
intptr_t SetAttribute(ObjectRecord *pvObject, int iFlag, char bValue);

// Address: 0x000466FC
intptr_t GetAttribute(ObjectRecord *pvObject, int iFlag);

// Address: 0x00046742
intptr_t IsDead(ObjectRecord *pvObject);

// Address: 0x0004679A
void MarkObjectDead(ObjectRecord *pvObject);

// Address: 0x00077794
int SetDialogMapFlag(ObjectRecord *pvObject, int iValue);

// Address: 0x000777C9
int GetDialogMapFlag(ObjectRecord *pvObject);

// Address: 0x0009C1BA
void ClearMapFlags(void);

// Address: 0x0003B553
int ProjectObjectPositionToScreen(ObjectRecord *pvObject, int *piScreenX, int *piScreenY, int *piScreenBottomY);

// Address: 0x0003B6C2
ObjectRecord *SpawnObjectFromScriptFile(char *strFileName, int iUnused, int *rgPosition, int *rgAngles);

// Address: 0x0003B8DD
void OpenMapSystem(int iGridCount);

// Address: 0x0003D4EA
int ResetMapSystem();

// Address: 0x0003BEED
void GrowMapGridChain(int iExtraGrids);

// Address: 0x0003BD69
int AllocateMapGrid();

// Address: 0x0003C069
MapStaticRecord *AllocateMapStaticInGrid(int iGridIndex);

// Address: 0x0003C1DD
MapLightRecord *AllocateMapLightInGrid(int iGridIndex);

// Address: 0x0003C292
MapStaticRecord *AllocateMapStatic(unsigned short iPositionX, unsigned short iPositionZ);

// Address: 0x0003C47E
MapLightRecord *AllocateMapLight(unsigned short iPositionX, unsigned short iPositionZ);

// Address: 0x0003D244
MapStaticRecord *BuildMapStaticFromAnimation(AnimationRecord *pvAnimation);

// Address: 0x0003C522
void RemapObject(ObjectRecord *pvObject);

// Address: 0x0003C752
void UnmapObject(ObjectRecord *pvObject);

// Address: 0x0003D339
void AddObjectToMapRemapQueue(ObjectRecord *pvObject);

// Address: 0x0003D3FC
void RemoveObjectFromRemapQueue(ObjectRecord *pvObject);

// Address: 0x0003D466
int RemapQueuedObjects();

// Address: 0x0003A9EB
void FreeMapStatic(void *pvStatic);

// Address: 0x0003A9BE
void FreeMapLight(void *pvLight);

// Address: 0x0003A991
void FreeMapFlat(void *pvFlat);

// Address: 0x00083CC5
void FreeMapCode(CodeRecord *pvCode);

// Address: 0x0003BC7B
void FreeMapGrid(MapGridRecord *pvGrid);

// Address: 0x0003B9E9
void CloseMapSystem();

// Address: 0x0003CFF4
ObjectRecord *BuildEntireMap();

// Address: 0x0003D187
intptr_t iswithinmap(struct ObjectRecord *pvObject);

// Address: 0x0003D1AB
intptr_t iswithinview(struct ObjectRecord *pvObject);

// Address: 0x0003D5AA
void CountMapChains();

// Address: 0x0003C876
void AppendMapGridChain(int iGridNumber, int bAllObjects);

// Address: 0x0003D682
void BuildMapChainFromGridChains();

// Address: 0x0003BBB6
void ClearMapGridObjectChains();

// Address: 0x0003BC2E
void ClearObjectChainLinks(ObjectRecord *pvChainHead);

// Address: 0x0004DC1B
ObjectRecord *FindObjectById(int iId);

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x0003ACFF
IntPoint *FindObjectLocation3ACFF(struct ObjectRecord *pvObject, int iFlags);

// Address: 0x0003CB2C
void BuildMapChainAtPosition(int iWorldX, int iWorldZ, int iSceneAngleY);

// Address: 0x0003D77C
void UpdatePlayerViewAttrib(struct ObjectRecord *pvPlayerObject);

// Address: 0x000331E3
void NewScene();

// Address: 0x0003337C
void RenderMapList();

// Address: 0x00033948
void SetObjectAnimationPosition(struct ObjectRecord *pvObject);

// Address: 0x00033DC8
void DrawMapLists();

// Address: 0x00033F8A
int SetObjectAnimationOrientation(struct ObjectRecord *pvObject);

// Address: 0x00034251
void RotateObjectAnimationMatrix(struct ObjectRecord *pvObject);

