#ifndef PVOLIST_H
#define PVOLIST_H

#include "3dlib.h"

#ifdef __cplusplus
extern "C" {
#endif


struct PvoTreeRecord;
struct PvoPatchListRecord;
struct PvoMapListRecord;
struct PvoPatchRecord;
struct PvoPatchListBlock;

// Address: 0x000C530B
#define PVO_HEADER_SIZE 52

#define PVO_HEADER_INT_COUNT 9

#define PVO_HEADER_DWORD_COUNT 13

#define PVO_MAP_LIST_RECORD_SIZE 2
#define PVO_PATCH_RECORD_SIZE 6

#define PVO_PATCH_HEADROOM_SIZE 768
#define PVO_PATCH_HEADROOM_RECORD_COUNT 128

#define PVO_TREE_RECORD_FILE_FIXED_SIZE 5
#define PVO_TREE_RECORD_FILE_POINTER_SIZE 4
#define PVO_TREE_RECORD_MEMORY_FIXED_SIZE (1 + (int)sizeof(struct PvoPatchListRecord *))
#define PVO_TREE_RECORD_MEMORY_POINTER_SIZE ((int)sizeof(struct PvoTreeRecord *))

#define PVO_TREE_RECORD_FILE_PATCH_OFFSET 1

// Address: 0x000C44D3
#define PVO_PATCH_LIST_RECORD_RUN_COUNT 10

#pragma pack(push, 1)
typedef struct PvoTreeRecord
{
    unsigned char bPatchFlagMask;  // 0x00
    struct PvoPatchListRecord *pPatchListRecord;  // 0x01
    struct PvoTreeRecord *rgpTreeRecord[1];  // 0x05
} PvoTreeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(PvoTreeRecordSizeCheck, PvoTreeRecord, 9, 17);

#pragma pack(push, 1)
typedef struct PvoListState
{
    int bPvoListOpen;  // 0x00
    int iTreeRecordCount;  // 0x04
    int iPatchListRecordCount;  // 0x08
    int iMapListRecordCount;  // 0x0C
    int iPatchRecordCount;  // 0x10
    int iOctTreeBaseSize14;  // 0x14
    IntPoint recOctTreeOrigin18;  // 0x18
    struct PvoTreeRecord *pTreeBlock;  // 0x24
    struct PvoPatchListRecord *pPatchListBlock;  // 0x28
    struct PvoMapListRecord *pMapListBlock;  // 0x2C
    struct PvoPatchRecord *pPatchBlock;  // 0x30
} PvoListState;
#pragma pack(pop)

RECORD_SIZE_CHECK(PvoListStateSizeCheck, PvoListState, 0x34, 68);


typedef union PvoOctNodeLeafLink
{
    struct PvoOctNode *pvLeafRecordNode;
    int iEntryCount;
} PvoOctNodeLeafLink;

typedef struct PvoOctNode
{
    struct PvoOctNode *pvNextNodeBlock00;  // 0x00
    struct PvoOctNode *pvPrevNodeBlock04;  // 0x04
    PvoOctNodeLeafLink recLeafLink08;  // 0x08
    int iPatchCount0C;  // 0x0C
    struct PvoPatchListBlock *pvOwnerPatchList10;  // 0x10
    struct PvoOctNode *rgpvChildNode14[8];  // 0x14
} PvoOctNode;

RECORD_SIZE_CHECK(PvoOctNodeSizeCheck, PvoOctNode, 52, 104);

#pragma pack(push, 1)
typedef struct PvoPatchListBlock
{
    struct PvoPatchListBlock *pvNextListBlock00;  // 0x00
    struct PvoPatchListBlock *pvPrevListBlock04;  // 0x04
    struct PvoOctNode *pvLeafRecordNode08;  // 0x08
    struct PvoPatchRecord *pvPatchRecordBlock0C;  // 0x0C
    short wPatchRecordCount10;  // 0x10
    short wEntryCount12;  // 0x12
    int iPatchListRecordOffset14;  // 0x14
    short rgwEntryIndex18[1];  // 0x18
} PvoPatchListBlock;
#pragma pack(pop)

RECORD_SIZE_CHECK(PvoPatchListBlockSizeCheck, PvoPatchListBlock, 26, 42);

#pragma pack(push, 1)
typedef struct PvoMapListRecord
{
    short wObjectIndex;  // 0x00
} PvoMapListRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(PvoMapListRecordSizeCheck, PvoMapListRecord, 2, 2);

#pragma pack(push, 1)
typedef struct PvoPatchListRun
{
    short wEntryCount;  // 0x00
    int iMapListStartIndex;  // 0x02
} PvoPatchListRun;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct PvoPatchListRecord
{
    unsigned char bRunCount;  // 0x00
    PvoPatchListRun rgRuns[1];  // 0x01
} PvoPatchListRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(PvoPatchListRecordSizeCheck, PvoPatchListRecord, 7, 7);

#pragma pack(push, 1)
typedef struct PvoPatchRecord
{
    int iTreeRecordIndex;  // 0x00
    short wObjectIndex;  // 0x04
} PvoPatchRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(PvoPatchRecordSizeCheck, PvoPatchRecord, 6, 6);

// Address: 0x001A7386
extern PvoListState recPvoListState1A7386;

// Address: 0x001A73BA
extern short *rgwPvoObjectIndex1A73BA;

// Address: 0x001A73BE
extern int iPvoEntryCount1A73BE;

// Address: 0x001A73C2
extern IntPoint rgrecPvoOctantOffset1A73C2[8];

// Address: 0x001A744C
extern int perhaps_bPvoMovieDebugTreeBuild1A744C;

// Address: 0x001A7450
extern int bPvoTreeWalkDebug1A7450;

// Address: 0x00204984
extern int bPvoListModified204984;

// Address: 0x0020498C
extern int iPvoTreeBlockSize20498C;

// Address: 0x00204990
extern int iPvoPatchListSize204990;

// Address: 0x00204978
extern struct PvoTreeRecord *pvPvoTreeWalkRecord204978;

// Address: 0x00204988
extern int bPvoPatchFlag204988;

// Address: 0x00204718
extern struct PvoOctNode *pvPvoOctTreeRootNode204718;

// Address: 0x0020471C
extern int iPvoOctTreeBaseSize20471C;

// Address: 0x00204720
extern IntPoint recPvoOctTreeOrigin204720;

// Address: 0x0020472C
extern IntPoint recPvoOctTreeVolumeMin20472C;

// Address: 0x00204738
extern IntPoint recPvoOctTreeVolumeMax204738;

// Address: 0x00204744
extern IntPoint recPvoOctTreeVolumeSize204744;

// Address: 0x00204750
extern short *rgwPvoOctTreePatchIndexBuffer204750;

// Address: 0x00204754
extern int iPvoOctTreePatchCount204754;

// Address: 0x00204758
extern int rgiPvoOctantPath204758[16];

// Address: 0x002048D8
extern short *pvPvoOctTreeObjectRecordBuffer2048D8;

// Address: 0x00204950
extern short *pwPvoOctTreeObjectIndexBuffer204950;

// Address: 0x002048DC
extern int iPvoOctTreeWalkNodeCount2048DC;

// Address: 0x002048F0
extern int iPvoOctTreeWalkListCount2048F0;

// Address: 0x0020492C
extern int iPvoOctTreeRecordStampMask20492C;

// Address: 0x00204930
extern int iPvoOctTreeWalkListSize204930;

// Address: 0x00204938
extern int iPvoOctTreeFileRecordCount204938;

// Address: 0x0020493C
extern int iPvoOctTreeFilePatchListCount20493C;

// Address: 0x00204958
extern struct PvoOctNode *pvPvoOctTreeBlockChainHead204958;

// Address: 0x00204954
extern struct PvoPatchListBlock *pvPvoPatchListBlockChainHead204954;

// Address: 0x002048E8
extern int iPvoOctTreeStaticObjectCount2048E8;

// Address: 0x00204940
extern int iPvoOctTreeFlaggedObjectCount204940;

// Address: 0x00204948
extern int bPvoPatchListBlockMissing204948;

// Address: 0x0020494C
extern int iPvoOctTreePatchListChunkSize20494C;

// Address: 0x002048E0
extern int iPvoOctTreeObjectCount2048E0;

// Address: 0x002048EC
extern int iPvoOctTreeRecordCount2048EC;

// Address: 0x002048E4
extern int iPvoOctTreeWalkSamplesLeft2048E4;

// Address: 0x00204970
extern int iPvoOctantPathDepth204970;

// Address: 0x00204974
extern int iPvoNodePatchCount204974;

// Address: 0x00204980
extern int iPvoTreeRecordIndex204980;

// Address: 0x002048B8
extern int rgiPvoTreeDescendPath2048B8[8];

// Address: 0x0020497C
extern int iPvoPatchStampDepth20497C;

// Address: 0x002048F4
extern PvoListState recPvoLoadedTreeState2048F4;

// Address: 0x000C22EA
void OpenPvoList();

// Address: 0x000C220B
void ClosePvoList();

// Address: 0x000C526E
void SavePvoFile();

// Address: 0x000C51AC
void ConvertPvoPointersToOffsets();

// Address: 0x000C2157
void ConvertPvoOffsetsToPointers();

PvoTreeRecord *ReadPvoTreeBlock(FILE *file, int iChunkSize, PvoListState *precState);

int FindPvoTreeRecordIndex(struct PvoTreeRecord *pTreeRecord, PvoListState *precState);

void WritePvoTreeBlock(FILE *file);

// Address: 0x000C2872
void DrawFrameObjectAnimations();

// Address: 0x000C29EB
int MapListTakesObject(struct ObjectRecord *pvObject);

// Address: 0x000C2A30
int FramePvoListTakesObject(struct ObjectRecord *pvObject);

// Address: 0x000C5E05
void RunObjectPickLoop();

// Address: 0x000C5FC6
void RunPvoDebugFlyThrough();

// Address: 0x000C2664
int BuildPvoTreeRecordEntries();

// Address: 0x000C5724
int AddPvoPatchForPickedObject(struct AnimationRecord *pvAnimationRecord);

// Address: 0x000C57F5
int DeletePvoPatchForPickedObject(struct AnimationRecord *pvAnimationRecord);

// Address: 0x000C5528
int PvoAddPatchRecord(int iObjectIndex);

// Address: 0x000C5630
int PvoDeletePatchRecord(int iObjectIndex);

// Address: 0x000C2517
int CollectPvoTreeRecordEntries(struct PvoTreeRecord *pTreeRecord, short *pwObjectIndex);

// Address: 0x000C58C6
void ResolvePvoPatchRecordTreeEntry(struct PvoPatchRecord *pvPatchRecord);

// Address: 0x000C59D3
void StampLoadedPvoPatchRecordsOfSubtree(struct PvoTreeRecord *pTreeRecord);

// Address: 0x000C5AB3
void FixUpLoadedPvoTreePatches();

// Address: 0x000C5B92
void AppendPvoPatchRecordsMissingFromList();

// Address: 0x000C5C37
int LoadPvoPatchFile(char *strFileName);

// Address: 0x000C5491
void RebuildPvoPatchBlockAfterSave();

// Address: 0x000C6738
int RunPvoOctTreeMovieDebug();

// Address: 0x000C4F90
void BuildPvoOctTreeVolume();

// Address: 0x000C3C8B
void CollapsePvoOctTreeRootNode();

// Address: 0x000C2C08
struct PvoOctNode *AllocatePvoOctTreeBlock();

// Address: 0x000C2CA5
void UnlinkPvoOctTreeBlock(struct PvoOctNode *pvNodeBlock);

// Address: 0x000C2E7F
void UnlinkPvoPatchListBlock(struct PvoPatchListBlock *pvListBlock);

// Address: 0x000C4A02
void FreePvoOctTreeWalk();

// Address: 0x000C65B4
void BuildPvoOctTreeWalkFrame(IntPoint *precPosition);

// Address: 0x000C64AC
int SortAndCompactPvoObjectIndexArray(short *pwObjectIndex, int iEntryCount);

// Address: 0x000C2D0B
struct PvoPatchListBlock *FindPvoPatchListBlock(short *pwObjectIndex, int iEntryCount);

// Address: 0x000C2FA5
struct PvoOctNode *PlacePvoOctTreeLeafRecord(int iX, int iY, int iZ, struct PvoOctNode *pvLeafRecordBlock);

// Address: 0x000C4A6D
void CollectPvoObjectBounds(IntPoint *precMin, IntPoint *precMax);

// Address: 0x000C4133
void WriteOctTreePatchListBlock(struct PvoPatchListBlock *pvListBlock, FILE *file);

// Address: 0x000C474C
void WritePvoOctTreeFile(char *strFileName);

#ifdef __cplusplus
}
#endif

#endif

