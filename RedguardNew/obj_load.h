#ifndef OBJ_LOAD_H
#define OBJ_LOAD_H

#ifdef __cplusplus
extern "C" {
#endif


#include "obj_fman.h"


#define FMAN_FILE_HEADER_SIZE 64

#pragma pack(push, 1)

typedef struct Fman3DFileHeader
{
    char szVersion[4];  // 0x00
    int dwVertexCount;  // 0x04
    int dwFaceCount;  // 0x08
    int dwOffsetC;  // 0x0C, 0x0C
    int dwFrameCount;  // 0x10
    int dwFrameBlockOffset;  // 0x14
    int dwOffset18;  // 0x18, 0x18, 0x38
    int dwOffset1C;  // 0x1C
    int dwOffset20;  // 0x20
    int dwOffset24;  // 0x24
    int dwOffset28;  // 0x28
    int dwSmoothBlockOffset;  // 0x2C
    int dwFrame0VertexOffset;  // 0x30
    int dwFrame0NormalOffset;  // 0x34
    int dwVertexSum;  // 0x38, 0x38
    int dwFaceBlockOffset;  // 0x3C
} Fman3DFileHeader;
RECORD_SIZE_CHECK(Fman3DFileHeaderSize, Fman3DFileHeader, 64, 64);

typedef struct FmanFrameBlockHeader
{
    int dwVertexOffset;  // 0x00
    int dwNormalOffset;  // 0x04
    int dwOffset8;  // 0x08
    unsigned char byModeFlags;  // 0x0C
    unsigned char byOffset0D;  // 0x0D
    unsigned char byOffset0E;  // 0x0E
    unsigned char byOffset0F;  // 0x0F
} FmanFrameBlockHeader;
RECORD_SIZE_CHECK(FmanFrameBlockHeaderSize, FmanFrameBlockHeader, 16, 16);

typedef struct FmanFrameEntry
{
    int dwVertexOffset;  // 0x00
    int dwNormalOffset;  // 0x04
    int dwOffset8;  // 0x08
    int dwOffsetC;  // 0x0C
} FmanFrameEntry;
RECORD_SIZE_CHECK(FmanFrameEntrySize, FmanFrameEntry, 16, 16);

typedef struct FmanFaceEntry
{
    int dwIndex;  // 0x00
    union
    {
        struct
        {
            ShortPointUV recDelta;  // 0x04
        };
        float * pvUv;  // 0x04
    };
} FmanFaceEntry;
RECORD_SIZE_CHECK(FmanFaceEntrySize, FmanFaceEntry, 8, 12);

typedef struct FmanFaceRecord
{
    unsigned char byVertexCount;  // 0x00
    unsigned char byFlags;  // 0x01
    int dwTextureHash;  // 0x02
    short wOffset6;  // 0x06
    short wTextureIndex;  // 0x08
    FmanFaceEntry rgEntries[1];  // 0x0A
} FmanFaceRecord;
RECORD_SIZE_CHECK(FmanFaceRecordSize, FmanFaceRecord, 18, 22);

typedef struct FmanSmoothRecord
{
    short wOffset0;  // 0x00
    short wOffset2;  // 0x02
    short wOffset4;  // 0x04
    short wOffset6;  // 0x06
    short wOffset8;  // 0x08
    short wOffsetA;  // 0x0A
} FmanSmoothRecord;
RECORD_SIZE_CHECK(FmanSmoothRecordSize, FmanSmoothRecord, 12, 12);

typedef FloatPointUV FmanUvPair;
RECORD_SIZE_CHECK(FmanUvPairSize, FmanUvPair, 8, 8);

#pragma pack(pop)

FmanFaceRecord *NextFmanFaceRecord(FmanFaceRecord *pFaceRecord);

int SizeFmanFaceBlock(FmanFaceRecord *pFaceRecord, int iFaceCount);

// Address: 0x001185ED
int _OmLoadAniObject(char *strFileName, Fman3DStr *pObject);

// Address: 0x00118469
void FreeObjectFarray(Fman3DStr *pObject);

// Address: 0x001182D0
void FreeObjectData(FmanObjectData *pData, Fman3DStr *pObject);

// Address: 0x001192AC
int BuildBsiNameHash(short wTextureIndex);

#ifdef __cplusplus
}
#endif

#endif
