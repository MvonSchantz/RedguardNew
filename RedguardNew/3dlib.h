#ifndef LIB3D_H
#define LIB3D_H

#include "redguard.h"

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif



// Address: 0x000B95A5
float *SetIdentityMatrix(float *pvMatrix);

int RotateMatrixX(float *pvMatrix, int iAngle);
int RotateMatrixY(float *pvMatrix, int iAngle);
int RotateMatrixZ(float *pvMatrix, int iAngle);


// Address: 0x0006674D
void OpenCommonROB(char *strFileName);

// Address: 0x0006681E
int CloseCommonROB(void);

#pragma pack(push, 1)
typedef struct ResourceTextureRecord
{
    unsigned char bFrameCount;  // 0x00
    unsigned char bFadeAmount;  // 0x01
    unsigned int dwTextureRecord;  // 0x02
    unsigned char bObjectFrameCount;  // 0x06, 0xFF
    unsigned char bObjectFlags;  // 0x07
    int16_t iUnknown008;  // 0x08
} ResourceTextureRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(ResourceTextureRecordSizeCheck, ResourceTextureRecord, 10, 10);

#pragma pack(push, 1)
typedef struct ResourceFrameRecord
{
    unsigned int dwVertexIndex;  // 0x00
    union
    {
        struct
        {
            int16_t iUOffset;  // 0x04
            int16_t iVOffset;  // 0x06
        };
        float *pvUvPair;  // 0x04
    };
} ResourceFrameRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(ResourceFrameRecordSizeCheck, ResourceFrameRecord, 8, 12);

typedef IntPoint ResourceFixedTriple;
RECORD_SIZE_CHECK(ResourceFixedTripleSizeCheck, ResourceFixedTriple, 12, 12);

typedef FloatPoint ResourceVertex;
RECORD_SIZE_CHECK(ResourceVertexSizeCheck, ResourceVertex, 12, 12);

typedef FloatPoint ResourceNormal;
RECORD_SIZE_CHECK(ResourceNormalSizeCheck, ResourceNormal, 12, 12);

typedef FloatPointUVW ResourceUvTriple;
RECORD_SIZE_CHECK(ResourceUvTripleSizeCheck, ResourceUvTriple, 12, 12);

#pragma pack(push, 1)
typedef struct SubBlockRecord
{
    ResourceVertex *pvVertices;  // 0x00
    ResourceNormal *pvNormals;  // 0x04
    int iUnknown008;  // 0x08
    int iUnknown00C;  // 0x0C
} SubBlockRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(SubBlockRecordSizeCheck, SubBlockRecord, 16, 24);

#pragma pack(push, 1)
typedef struct CollisionRecord
{
    int iUnknown000;  // 0x00
    int iUnknown004;  // 0x04
    int iUnknown008;  // 0x08
    int iUnknown00C;  // 0x0C
    int16_t iPointCount;  // 0x10
    int16_t iUnknown012;  // 0x12
    int16_t iUnknown014;  // 0x14
    int16_t iUnknown016;  // 0x16
    int16_t iUnknown018;  // 0x18
    int16_t iUnknown01A;  // 0x1A
    int16_t iUnknown01C;  // 0x1C
} CollisionRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionRecordSizeCheck, CollisionRecord, 30, 30);

#pragma pack(push, 1)
typedef struct CollisionPointRecord
{
    char *pvUnknown000;  // 0x00
    int16_t iUnknown004;  // 0x04
} CollisionPointRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionPointRecordSizeCheck, CollisionPointRecord, 6, 10);

#pragma pack(push, 1)
typedef struct FlatPaletteColorRecord
{
    unsigned char bColorIndex;  // 0x00
    unsigned char bFlags;  // 0x01
    unsigned char bScale;  // 0x02
} FlatPaletteColorRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(FlatPaletteColorRecordSizeCheck, FlatPaletteColorRecord, 3, 3);

#pragma pack(push, 1)
typedef struct ResourceSubBlockFile
{
    unsigned char bUnknown000;  // 0x00
    unsigned char bType;  // 0x01
    unsigned char bUnknown02;  // 0x02
    unsigned char bUnknown03;  // 0x03
    int iVertexCount;  // 0x04
    int iTextureRecordCount;  // 0x08
    int iRadius;  // 0x0C, 0x0C
    int iBlockCount;  // 0x10
    int iBlockListOffset;  // 0x14
    int iAllocatedSize;  // 0x18
    int iCollisionRecordsOffset;  // 0x1C
    int iCollisionRecordCount;  // 0x20
    int iUvPairListOffset;  // 0x24
    int iUvSlotListOffset;  // 0x28
    int iUvTripleListOffset;  // 0x2C
    int iVertexListOffset;  // 0x30
    int iNormalListOffset;  // 0x34
    int iFrameRecordCount;  // 0x38
    int iTextureRecordListOffset;  // 0x3C
} ResourceSubBlockFile;
#pragma pack(pop)
RECORD_SIZE_CHECK(ResourceSubBlockFileSizeCheck, ResourceSubBlockFile, 64, 64);

#pragma pack(push, 1)
typedef struct SubBlockRecordFile
{
    int iVerticesOffset;  // 0x00
    int iNormalsOffset;  // 0x04
    int iUnknown008;  // 0x08
    int iUnknown00C;  // 0x0C
} SubBlockRecordFile;
#pragma pack(pop)
RECORD_SIZE_CHECK(SubBlockRecordFileSizeCheck, SubBlockRecordFile, 16, 16);

#define SUB_BLOCK_HEADER_FILE_SIZE 64
#define TEXTURE_RECORD_HEADER_SIZE 10
#define FRAME_RECORD_FILE_SIZE 8
#define COLLISION_RECORD_FILE_HEADER_SIZE 30
#define COLLISION_POINT_FILE_SIZE 6

#pragma pack(push, 1)
typedef struct ResourceSubBlock
{
    unsigned char bUnknown000;  // 0x00
    unsigned char bType;  // 0x01, 0x33
    unsigned char bUnknown02;  // 0x02
    unsigned char bUnknown03;  // 0x03
    int iVertexCount;  // 0x04
    int iTextureRecordCount;  // 0x08
    float fRadius;  // 0x0C
    int iBlockCount;  // 0x10
    SubBlockRecord *pvBlockList;  // 0x14
    int iAllocatedSize;  // 0x18
    CollisionRecord *pvCollisionRecords;  // 0x1C
    int iCollisionRecordCount;  // 0x20
    float *pvUvPairList;  // 0x24
    ResourceUvTriple **pvUvSlotList;  // 0x28
    ResourceUvTriple *pvUvTripleList;  // 0x2C
    ResourceVertex *pvVertexList;  // 0x30
    ResourceNormal *pvNormalList;  // 0x34
    int iFrameRecordCount;  // 0x38
    ResourceTextureRecord *pvTextureRecordList;  // 0x3C
} ResourceSubBlock;
#pragma pack(pop)
RECORD_SIZE_CHECK(ResourceSubBlockSizeCheck, ResourceSubBlock, 64, 96);

#pragma pack(push, 1)
typedef struct AnimationRecord
{
    ResourceSubBlock *pvSubBlock;  // 0x00
    ResourceVertex *pvPositionList;  // 0x04
    ResourceNormal *pvNormalList;  // 0x08
    ResourceUvTriple **pvNormalSourceList;  // 0x0C
    int *pvPackedColorList;  // 0x10
    FloatPoint recPosition;  // 0x14
    IntPoint recAngle;  // 0x20
    float rgfltMatrix2C[9];  // 0x2C
    float rgfltMatrix50[9];  // 0x50
    float (*pMatrix)[9];  // 0x74
    int iAnimationFrame78;  // 0x78, 0x04
    int iFlags;  // 0x7C
    int iVisibilityResult80;  // 0x80
    int iConstantColor84;  // 0x84, 0x08
    int iTextureFrame88;  // 0x88
    float fltFrameRate;  // 0x8C
    int iUnknown90;  // 0x90, 0x9C, 0x9C
    int iUnknown94;  // 0x94
    int iUnknown98;  // 0x98
} AnimationRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(AnimationRecordSizeCheck, AnimationRecord, 156, 180);

#define ANIMATION_FLAG_POINT_SAMPLED_FILTER 0x01
#define ANIMATION_FLAG_CHROMAKEY            0x02
#define ANIMATION_FLAG_ANIMATION_FRAME      0x04
#define ANIMATION_FLAG_CONSTANT_COLOR       0x08
#define ANIMATION_FLAG_DEPTH_ALWAYS         0x10
#define ANIMATION_FLAG_NO_DEPTH_WRITE       0x20
#define ANIMATION_FLAG_REBUILT_UV_TRIPLES   0x40
#define ANIMATION_FLAG_UNSORTED             (ANIMATION_FLAG_CHROMAKEY | ANIMATION_FLAG_ANIMATION_FRAME)
#define ANIMATION_FLAG_SECOND_MATRIX        0x100

// Address: 0x000E3E34
int IsAnimationRecordUnsorted(AnimationRecord *pvAnimation);

// Address: 0x000E0C30
AnimationRecord *InitAnimationRecord(AnimationRecord *pvAnimation);

// Address: 0x000B7C03
int DrawAnimationFrame(AnimationRecord *pvAnimation, int iFrame);

// Address: 0x000E46AC
int AddAnimationFrame(AnimationRecord *pvAnimation, int iFrame);

// Address: 0x000E1974
void RebuildAnimationFrameUvFromCamera(AnimationRecord *pvAnimation);

#pragma pack(push, 1)
typedef struct ResourceObjectBlockRecord
{
    struct ResourceObjectBlockRecord *pNext;  // 0x00
    char strName[9];  // 0x04
    unsigned char bRecordState;  // 0x0D
    char bUnknown0E;  // 0x0E
    unsigned char bObjectFrameCount;  // 0x0F, 0xFF, 0xFE
    unsigned char bObjectFlags;  // 0x10
    char bUnknown11;  // 0x11
    char bUnknown12;  // 0x12
    int iFaceCount;  // 0x13
    int iFrameCount;  // 0x17
    char bUnknown1B;  // 0x1B
    char bUnknown1C;  // 0x1C
    char bUnknown1D;  // 0x1D
    char bUnknown1E;  // 0x1E
    char bUnknown1F;  // 0x1F
    char bUnknown20;  // 0x20
    char bUnknown21;  // 0x21
    char bUnknown22;  // 0x22
    char bUnknown23;  // 0x23
    char bUnknown24;  // 0x24
    char bUnknown25;  // 0x25
    char bUnknown26;  // 0x26
    char bUnknown27;  // 0x27
    char bUnknown28;  // 0x28
    char bUnknown29;  // 0x29
    char bUnknown2A;  // 0x2A
    char bUnknown2B;  // 0x2B
    char bUnknown2C;  // 0x2C
    char bUnknown2D;  // 0x2D
    char bUnknown2E;  // 0x2E
    char bUnknown2F;  // 0x2F
    char bUnknown30;  // 0x30
    char bUnknown31;  // 0x31
    char bUnknown32;  // 0x32
    char bUnknown33;  // 0x33
    char bUnknown34;  // 0x34
    char bUnknown35;  // 0x35
    char bUnknown36;  // 0x36
    char bUnknown37;  // 0x37
    char bUnknown38;  // 0x38
    char bUnknown39;  // 0x39
    char bUnknown3A;  // 0x3A
    char bUnknown3B;  // 0x3B
    char bUnknown3C;  // 0x3C
    char bUnknown3D;  // 0x3D
    char bUnknown3E;  // 0x3E
    char bUnknown3F;  // 0x3F
    char bUnknown40;  // 0x40
    char bUnknown41;  // 0x41
    char bUnknown42;  // 0x42
    char bUnknown43;  // 0x43
    char bUnknown44;  // 0x44
    char bUnknown45;  // 0x45
    char bUnknown46;  // 0x46
    char bUnknown47;  // 0x47
    char bUnknown48;  // 0x48
    char bUnknown49;  // 0x49
    char bUnknown4A;  // 0x4A
    char bUnknown4B;  // 0x4B
    int bHasSubBlock;  // 0x4C, 0x50
    ResourceSubBlock recSubBlock;  // 0x50
} ResourceObjectBlockRecord;
#pragma pack(pop)

// Address: 0x00066952
#define RESOURCE_OBJECT_DATA_OFFSET 0x1F
#define RESOURCE_SUB_BLOCK_DATA_OFFSET 0x35

// Address: 0x001A4D70
extern int16_t wResourceObjectBlockFlag1A4D70;

// Address: 0x0006688B
void CloseResourceObjectBlock(ResourceObjectBlockRecord *pvResourceObjectBlock);

// Address: 0x000E1890
void CloseResourceSubBlock(ResourceSubBlock *pvSubBlock);

// Address: 0x00066A70
void CloseOpenedResourceSubBlock(void *pvSubBlock);

// Address: 0x00066C56
ResourceObjectBlockRecord *LoadResourceObjectBlock(char *strFileName);

// Address: 0x00066F86
char *ReadBlockWithProgress(int iBarDivisions, char *pvBuffer, FILE *file, int iSize);

// Address: 0x00067245
FlatPaletteColorRecord *FindFlatPaletteColorRecord(int iColor);

// Address: 0x001A7F04
void SetResourceObjectName(char *strFileName);

// Address: 0x000E0C64
void OpenResourceSubBlock(ResourceSubBlock *pvSubBlock);

// Address: 0x001A4D5C
extern ResourceObjectBlockRecord *pvCommonResourceObjectBlock;

extern ResourceObjectBlockRecord *pvGameResourceObjectBlock1A4D60;
extern int iResourceObjectBlockState1A4D64;

// Address: 0x00184764
extern char rgstrResourceArtPath184764[2][130];

extern char *strResourceArtPath1A4D68;
extern char *strResourceArtPath1A4D6C;

// Address: 0x00066712
void OpenGameROB(char *strFileName);

// Address: 0x000667B1
void CloseGameROB(void);

// Address: 0x000671FA
#define FLAT_PALETTE_BLOCK_COUNT 512

// Address: 0x001A4D72
extern unsigned char **rgpFlatPalette1A4D72;

// Address: 0x001EFC38
extern int16_t rgwFlatColorCount1EFC38[FLAT_PALETTE_BLOCK_COUNT];

// Address: 0x0006706D
void OpenFlatP(char *strFileName);

// Address: 0x000671D7
void CloseFlatP();

// Address: 0x001848E6
extern char strResourceObjectName1848E6[130];

// Address: 0x00066961
ResourceObjectBlockRecord *FindResourceObjectBlockRecordByName(char *strName);

// Address: 0x00066C0D
unsigned char GetResourceObjectFrameCount(char *strName);

// Address: 0x00066A0C
ResourceSubBlock *GetResourceSubBlockByName(char *strName);

// Address: 0x00066A8A
char *GetResourceSubBlockArtPath(ResourceSubBlock *pvSubBlock);

// Address: 0x00066B16
char *BuildResourceObjectArtPath(ResourceObjectBlockRecord *pvRecord);

// Address: 0x00066B6A
char *GetResourceSubBlockName(ResourceSubBlock *pvSubBlock);

// Address: 0x00066921
char *FindResourceObjectDataByName(char *strName);

#ifdef __cplusplus
}
#endif

#endif
