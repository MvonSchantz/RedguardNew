#ifndef COLLIDE_H
#define COLLIDE_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif

struct FmanBuildRecord;



// Address: 0x001A36F2
typedef struct SystemPostCollideHeights1A36F2
{
    int iPostCollideHeight;  // 0x00
    int iHPostCollideHeight;  // 0x04
} SystemPostCollideHeights1A36F2;

extern SystemPostCollideHeights1A36F2 recSystemPostCollideHeights1A36F2;

// Address: 0x001A36FA
typedef struct RopeClearanceSource1A36FA
{
    int bClearanceFromWorldShell;  // 0x00
    int bClearanceFromCollisionBlock;  // 0x04
} RopeClearanceSource1A36FA;

extern RopeClearanceSource1A36FA recRopeClearanceSource1A36FA;

extern int iSystemSphereObjectScale;  // Address: 0x001A372E
// Address: 0x001A3761
typedef struct CyrusSmoothPost1A3761
{
    int iDivisor;  // 0x00
    int iMin;  // 0x04
    int iMax;  // 0x08
} CyrusSmoothPost1A3761;

extern CyrusSmoothPost1A3761 recCyrusSmoothPost1A3761;

#pragma pack(push, 1)
typedef struct SphereEntry
{
    FloatPoint recCentre;  // 0x00
    float fSize;  // 0x0C
} SphereEntry;
#pragma pack(pop)
RECORD_SIZE_CHECK(SphereEntrySizeCheck, SphereEntry, 16, 16);

#define SPHERE_ENTRY_SIZE 16
#define SPHERE_BLOCK_HEADER_SIZE 0x1A

#define SPHERE_OBJECT_SCALE_DEFAULT 256

#define SPHERE_AXIS_Y 0
#define SPHERE_AXIS_X 1
#define SPHERE_AXIS_Z 2

#pragma pack(push, 1)
typedef struct SphereRecord
{
    FloatPoint recPosition;  // 0x00
    IntPoint recAngle;  // 0x0C
    int16_t iNumberOfSpheres;  // 0x18, 0x18, 0x16
    SphereEntry rgSphere[1];  // 0x1A
} SphereRecord;
#pragma pack(pop)

#define SPHERE_MEASURE_MAX 32

#pragma pack(push, 1)
typedef struct VcollideEntry
{
    SignedBytePoint recSphereOffset;  // 0x00
    int16_t wVertexIndex;  // 0x03
    int iSize;  // 0x05
} VcollideEntry;
#pragma pack(pop)
RECORD_SIZE_CHECK(VcollideEntrySizeCheck, VcollideEntry, 9, 9);


#define COLLISION_HIT_MAX 32

#define COLLISION_SPHERE_MAX 24

#define COLLISION_NORMAL_MAX 2048

#define COLLISION_PRECOLLIDE_MAX 64

#pragma pack(push, 1)
typedef struct CollisionVertex
{
    FloatPoint recPosition;  // 0x00
} CollisionVertex;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionVertexSizeCheck, CollisionVertex, 12, 12);

#pragma pack(push, 1)
typedef struct CollisionVertexLists
{
    CollisionVertex *pvPosition;  // 0x00
    CollisionVertex *pvNormal;  // 0x04
} CollisionVertexLists;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionVertexListsSizeCheck, CollisionVertexLists, 8, 16);

#pragma pack(push, 1)
typedef struct CollisionPolyVertexBlock
{
    unsigned char bNumberOfVertices;  // 0x00
    unsigned char bFadeAmount;  // 0x01
    unsigned int dwTextureRecord;  // 0x02
    unsigned char bObjectFrameCount;  // 0x06
    unsigned char bObjectFlags;  // 0x07
    int16_t iUnknown08;  // 0x08, 0x08
    ResourceFrameRecord rgVertex[1];  // 0x0A
} CollisionPolyVertexBlock;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionPolyVertexBlockSizeCheck, CollisionPolyVertexBlock, 18, 22);

#pragma pack(push, 1)
typedef struct CollisionPolyRecord
{
    CollisionPolyVertexBlock *pvVertexBlock;  // 0x00, 0x02
    int16_t iNormalIndex;  // 0x04
} CollisionPolyRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionPolyRecordSizeCheck, CollisionPolyRecord, 6, 10);

#pragma pack(push, 1)
typedef struct CollisionGroupRecord
{
    FloatPoint recCentre;  // 0x00
    float fRadius;  // 0x0C, 0x0C
    int16_t iNumberOfPolys;  // 0x10, 0x0E
    FloatPoint recExtent;  // 0x12
    CollisionPolyRecord rgPoly[1];  // 0x1E
} CollisionGroupRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionGroupRecordSizeCheck, CollisionGroupRecord, 36, 40);

#define COLLISION_GROUP_HEADER_SIZE (sizeof(CollisionGroupRecord) - sizeof(CollisionPolyRecord))

#pragma pack(push, 1)
typedef struct CollisionGeometryRecord
{
    int iUnknown00;  // 0x00
    int iUnknown04;  // 0x04
    int iNumberOfNormals;  // 0x08
    float fRadius;  // 0x0C
    int iUnknown10;  // 0x10
    CollisionVertexLists *pvVertexLists;  // 0x14
    int iAllocatedSize;  // 0x18
    CollisionGroupRecord *pvGroup;  // 0x1C
    int iNumberOfGroups;  // 0x20
} CollisionGeometryRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionGeometryRecordSizeCheck, CollisionGeometryRecord, 36, 44);

#pragma pack(push, 1)
typedef struct CollisionBlockRecord
{
    CollisionGeometryRecord *pvGeometry;  // 0x00
    ResourceVertex *pvPositionList;  // 0x04
    ResourceNormal *pvNormalList;  // 0x08
    ResourceUvTriple **pvNormalSourceList;  // 0x0C
    int *pvPackedColorList;  // 0x10
    FloatPoint recPosition;  // 0x14
    IntPoint recAngle;  // 0x20
    float rgfltTransform[3][3];  // 0x2C, 0x00, 0x0C, 0x18, 0x04, 0x10, 0x1C, 0x08, 0x14, 0x20
} CollisionBlockRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionBlockRecordSizeCheck, CollisionBlockRecord, 80, 100);

#pragma pack(push, 1)
typedef struct CollisionTestSphere
{
    FloatPoint recPosition;  // 0x00
    float fRadiusSquared;  // 0x0C
} CollisionTestSphere;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionTestSphereSizeCheck, CollisionTestSphere, 16, 16);

#pragma pack(push, 1)
typedef struct CollisionListEntry
{
    IntPoint recPosition;  // 0x00
    intptr_t ptrVertexBlock;  // 0x0C
    IntPoint recNormal;  // 0x10
    unsigned int dwDistance;  // 0x1C
} CollisionListEntry;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionListEntrySizeCheck, CollisionListEntry, 32, 36);

#pragma pack(push, 1)
typedef struct CollisionList
{
    int iHitCount;  // 0x00
    CollisionListEntry rgEntry[COLLISION_HIT_MAX];  // 0x04
} CollisionList;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionListSizeCheck, CollisionList, 4 + 32 * COLLISION_HIT_MAX, 4 + 36 * COLLISION_HIT_MAX);

// Address: 0x002BF4E4
extern CollisionList recCollisionList2BF4E4;

// Address: 0x00242D80
extern int rgdwCollisionNormalMask242D80[(COLLISION_NORMAL_MAX / 32) + 1];

#pragma pack(push, 1)
typedef struct CollisionHitRecord
{
    IntPoint recPosition;  // 0x00
    IntPoint recNormal;  // 0x0C
} CollisionHitRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CollisionHitRecordSizeCheck, CollisionHitRecord, 24, 24);

#pragma pack(push, 1)
typedef struct PreCollisionArguments
{
    IntPoint recPosition;  // 0x00
    int iDistance;  // 0x0C
    AnimationRecord *pvAnimation;  // 0x10
} PreCollisionArguments;
#pragma pack(pop)
RECORD_SIZE_CHECK(PreCollisionArgumentsSizeCheck, PreCollisionArguments, 20, 24);

// Address: 0x001EAA7C
extern CollisionHitRecord recNearestCollisionHit1EAA7C;

// Address: 0x001EAA94
extern CollisionHitRecord recFarthestCollisionHit1EAA94;

// Address: 0x001DDEE0
extern int iCollisionListCount1DDEE0;

// Address: 0x001DDCD8
extern intptr_t rgptrCollisionListIndex1DDCD8[130];

// Address: 0x001A3702
#pragma pack(push, 1)
typedef struct PreCollisionState1A3702
{
    int iDistance;  // 0x00
    AnimationRecord *pvAnimation;  // 0x04
    IntPoint recPosition;  // 0x08
} PreCollisionState1A3702;
#pragma pack(pop)
RECORD_SIZE_CHECK(PreCollisionStateSizeCheck, PreCollisionState1A3702, 20, 24);

extern PreCollisionState1A3702 recPreCollisionState1A3702;
extern PreCollisionState1A3702 recSavedPreCollisionState1A3716;

// Address: 0x001DDF15
extern SphereRecord recPreCollideSphere1DDF15;

// Address: 0x001DD8D8
extern unsigned char rgbPreCollideType1DD8D8[COLLISION_PRECOLLIDE_MAX];
extern unsigned char rgbPreCollideSecondFlag1DD918[COLLISION_PRECOLLIDE_MAX];
extern unsigned char rgbPreCollideFirstFlag1DD958[COLLISION_PRECOLLIDE_MAX];
extern ObjectRecord *rgpvPreCollideFirstObject1DD998[COLLISION_PRECOLLIDE_MAX];
extern ObjectRecord *rgpvPreCollideSecondObject1DDA98[COLLISION_PRECOLLIDE_MAX];
extern unsigned char rgbPreCollideFirstSlave1DDB98[COLLISION_PRECOLLIDE_MAX];
extern AnimationRecord *rgpvPreCollideSecondAnimation1DDBD8[COLLISION_PRECOLLIDE_MAX];

// Address: 0x000355AE
int BuildPreCollide(IntPoint *precPosition, int iDistance, AnimationRecord *pvSelfAnimation);

// Address: 0x00035A31
int RebuildSavedPreCollide();

// Address: 0x00035A7D
int RebuildPreCollide();

// Address: 0x002BF9A4
extern float rgfltCollisionMatrix2BF9A4[9];

// Address: 0x002BF95C
extern float rgfltCollisionMatrix2BF95C[9];

// Address: 0x002BF9C8
extern void *pvCollisionMatrix2BF9C8;

// Address: 0x001A7CC8
extern int iCollisionTransformSwitch1A7CC8;

// Address: 0x001DDEE4
extern ObjectSizeRecord recObjectSizeScratch1DDEE4;

// Address: 0x00035DB9
ObjectSizeRecord *ScanObjectSize(struct FmanBuildRecord *pvFrame);

// Address: 0x000360EE
SphereRecord *BuildSphereObject(ObjectSizeRecord *pvSizeRecord, int iScale);

// Address: 0x000368C7
SphereRecord *GetCollideSphereOfObject(ObjectRecord *pvObject);

// Address: 0x000B7C5E
CollisionList *CollisionListQuery(CollisionBlockRecord *pvBlock, SphereRecord *pvSphereRecord, int iFlags);

// Address: 0x000B7D60
CollisionList *CollisionListSegmentQuery(CollisionBlockRecord *pvBlock, int *piPositionStart, int *piPositionEnd, int iFlags);

// Address: 0x000DA700
CollisionList *CollisionSphereQuery(CollisionBlockRecord *pvBlock, SphereRecord *pvSphereRecord, int iFlags);

// Address: 0x000DAD5C
int CollisionSpherePolygonTest(CollisionBlockRecord *pvBlock, CollisionPolyRecord *piPoly, CollisionTestSphere *pvTestSphere);

// Address: 0x000D9E34
CollisionList *CollisionRayQuery(CollisionBlockRecord *pvBlock, float *pfPositionStart, float *pfPositionEnd, int iFlags);

// Address: 0x000DA31C
int CollisionRayPolygonTest(CollisionBlockRecord *pvBlock, CollisionPolyRecord *piPoly, float *pfPositionStart, float *pfPositionEnd);

// Address: 0x00036A12
void ReadSizeRecordOfObject(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
