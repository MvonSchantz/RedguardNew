#ifndef OBJ_FMAN_H
#define OBJ_FMAN_H

#ifdef __cplusplus
extern "C" {
#endif


#include "redguard.h"

#include "obj_hash.h"
#include "obj_list.h"

#define FMAN_SHARED_FLAG 0x20

#define FMAN_SMOOTH_FLAG 0x10

#define FMAN_BUILD_MODE_SCALED_INT 0
#define FMAN_BUILD_MODE_BYTE_DELTA 1
#define FMAN_BUILD_MODE_WORD_DELTA 2
#define FMAN_BUILD_MODE_ABSOLUTE_INT 4

#define HASH_INDEX_DONE 98765

#pragma pack(push, 1)

typedef struct FmanBasePointer
{
    struct FmanBasePointer * pPrev;  // 0x00
    struct FmanHashIndex * pFirstIndex;  // 0x04
    int dwSize;  // 0x08
    int dwHashValue;  // 0x0C
    struct FmanHashEntry * pEntryList;  // 0x10
} FmanBasePointer;
RECORD_SIZE_CHECK(FmanBasePointerSize, FmanBasePointer, 20, 32);

typedef struct FmanHashIndex
{
    struct FmanHashIndex * pPrev;  // 0x00
    struct FmanHashIndex * pNext;  // 0x04
    int dwSize;  // 0x08
    int dwHashValue;  // 0x0C
    struct FmanHashEntry * pEntryList;  // 0x10
} FmanHashIndex;
RECORD_SIZE_CHECK(FmanHashIndexSize, FmanHashIndex, 20, 32);

typedef struct FmanHashEntry
{
    struct FmanHashEntry * pPrev;  // 0x00
    struct FmanHashEntry * pNext;  // 0x04
    int dwSize;  // 0x08
    char szName[LABEL_MAX_LENGTH];  // 0x0C
    struct Fman3DStr * pObject;  // 0x2F
    struct FmanHashIndex * pIndex;  // 0x33
} FmanHashEntry;
RECORD_SIZE_CHECK(FmanHashEntrySize, FmanHashEntry, 55, 71);

typedef struct FmanArrayRecord
{
    void * pvVertices;  // 0x00
    void * pvNormals;  // 0x04
} FmanArrayRecord;
RECORD_SIZE_CHECK(FmanArrayRecordSize, FmanArrayRecord, 8, 16);

typedef FloatPoint FmanVertex;
RECORD_SIZE_CHECK(FmanVertexSize, FmanVertex, 12, 12);

typedef FloatPoint FmanNormal;
RECORD_SIZE_CHECK(FmanNormalSize, FmanNormal, 12, 12);

typedef SignedBytePoint FmanByteDelta;
RECORD_SIZE_CHECK(FmanByteDeltaSize, FmanByteDelta, 3, 3);

typedef ShortPoint FmanWordDelta;
RECORD_SIZE_CHECK(FmanWordDeltaSize, FmanWordDelta, 6, 6);

typedef IntPoint FmanVertexValue;
RECORD_SIZE_CHECK(FmanVertexValueSize, FmanVertexValue, 12, 12);

typedef int FmanPackedNormal;
RECORD_SIZE_CHECK(FmanPackedNormalSize, FmanPackedNormal, 4, 4);

typedef struct FmanObjectArray
{
    void * pvVertices;  // 0x00
    void * pvNormals;  // 0x04
    int dwOffset8;  // 0x08
    int dwOffset12;  // 0x0C
} FmanObjectArray;
RECORD_SIZE_CHECK(FmanObjectArraySize, FmanObjectArray, 16, 24);

typedef struct FmanBuildRecord
{
    int dwOffset0;  // 0x00
    int dwVertexCount;  // 0x04
    int iNumberOfFaces;  // 0x08
    float fltOffsetC;  // 0x0C
    int dwArrayLength;  // 0x10
    FmanObjectArray * pObjectArray;  // 0x14
    int iAllocatedSize;  // 0x18
    void * pvCollisionRecords;  // 0x1C
    int dwSphereAmount;  // 0x20
    void * pvUvMap;  // 0x24
    void * pvSmoothPtrs;  // 0x28
    void * pvSmooths;  // 0x2C
    void * pvVertices;  // 0x30
    void * pvNormals;  // 0x34
    int dwVertexSum;  // 0x38
    void * pvFaces;  // 0x3C
} FmanBuildRecord;
RECORD_SIZE_CHECK(FmanBuildRecordSize, FmanBuildRecord, 64, 96);

typedef struct FmanBuildEntry
{
    FmanBuildRecord * pRecord;  // 0x00
    unsigned char byInUse;  // 0x04
} FmanBuildEntry;
RECORD_SIZE_CHECK(FmanBuildEntrySize, FmanBuildEntry, 5, 9);

typedef struct FmanObjectData
{
    int dwOffset0;  // 0x00
    int dwVertexCount;  // 0x04, 0x04
    int iNumberOfFaces;  // 0x08, 0x08
    float fltOffsetC;  // 0x0C, 0x0C
    int dwArrayLength;  // 0x10, 0x10
    void * pvBlockList;  // 0x14
    int iAllocatedSize;  // 0x18, 0x18
    void * pvCollisionRecords;  // 0x1C
    int dwSphereAmount;  // 0x20
    void * pvUvMap;  // 0x24
    void * pvSmoothPtrs;  // 0x28
    void * pvSmooths;  // 0x2C
    void * pvVertices;  // 0x30
    void * pvFNormals;  // 0x34
    int dwVertexSum;  // 0x38, 0x38
    void * pvFaces;  // 0x3C
} FmanObjectData;
RECORD_SIZE_CHECK(FmanObjectDataSize, FmanObjectData, 64, 96);

typedef struct Fman3DStr
{
    int dwOffset0;  // 0x00
    FmanHashEntry * pHashEntry;  // 0x04
    short wUseCount;  // 0x08
    int dwHandle;  // 0x0A
    FmanObjectData * pData;  // 0x0E
    FmanArrayRecord * pFarray;  // 0x12
    FmanBuildEntry * pBuildList;  // 0x16
    unsigned char byFlags;  // 0x1A
    unsigned char byOffset27;  // 0x1B
    unsigned char byOffset28;  // 0x1C
    unsigned char byOffset29;  // 0x1D
    int dwVirtualCount;  // 0x1E
    int dwFacesSize;  // 0x22
} Fman3DStr;
RECORD_SIZE_CHECK(Fman3DStrSize, Fman3DStr, 38, 54);

#pragma pack(pop)

// Address: 0x000F03A8
void Kill3DManager(void);

// Address: 0x000F0368
int StartFrameManager(int iMaxObjects);

// Address: 0x000F0BFF
int ClearFmanHandleTable(int iMaxObjects);

// Address: 0x00117D36
FmanBasePointer *CreateFmanBasePointer(void);

// Address: 0x0011806E
intptr_t FmanNextHashEntry(void *pvRecord, const char *szName);

// Address: 0x00118151
intptr_t RemoveFmanHashEntry(void *pvRecord, const char *szName);

// Address: 0x000F0CB8
Fman3DStr *GetFmanObjectByHandle(int iHandle);

// Address: 0x000F14B2
FmanBuildEntry *FreeFmanBuildRecord(Fman3DStr *pObject, int iFrame);

// Address: 0x000EE75D
int FlushFmanBuildLists();

// Address: 0x000F094D
int RemoveFmanObject(int iHandle);

// Address: 0x000F0C58
int AllocateFmanHandle();

// Address: 0x000F0693
int _Om_Add_3D_File(char *strFilePath);

// Address: 0x001A8554
extern FmanBasePointer *pvFmanBasePointer1A8554;

// Address: 0x001A8558
extern int iFmanAnimatingObjectCount1A8558;

// Address: 0x00331ED8
extern Fman3DStr *rgpvFmanHandleTable331ED8[2048];

#define FMAN_VERTEX_SCRATCH_COUNT 1024

// Address: 0x00333ED8
extern FmanVertex rgFmanVertexScratch333ED8[FMAN_VERTEX_SCRATCH_COUNT];

// Address: 0x00336ED8
extern int iFmanVertexScratchIndex336ED8;

#ifdef __cplusplus
}
#endif

#endif
