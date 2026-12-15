#ifndef VECTOR_H
#define VECTOR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


struct ObjectRecord;

// Address: 0x000BA5FF
int SphereSegmentCollisionTest(int iX, int iY, int iZ, int iRadius, IntPoint *precPointA, IntPoint *precPointB);

// Address: 0x000BA8FC
int Distance(int iX, int iY, int iZ);

// Address: 0x00031800
int AddVectors(int *piResult, int *piAddendA, int *piAddendB);

// Address: 0x0003184F
int SubtractVectors(int *piResult, int *piMinuend, int *piSubtrahend);

// Address: 0x0003189E
int *ScaleVectorByPowerOfTwo(int *piVector, int iShift);

// Address: 0x00031901
int *WrapAngleTriple(int *piAngles);

// Address: 0x00031789
int RotateVectorByAngles(int *piVector, int *piAngles);

// Address: 0x000BA122
void RotateVectorByMatrix(int *piPositionX, int *piPositionY, int *piPositionZ, float *rgfMatrix);

// Address: 0x000B7EEA
void RotateFloatVectorByMatrix(float *pfPositionX, float *pfPositionY, float *pfPositionZ, float *rgfMatrix);

// Address: 0x001A3615
extern IntPoint recVectorOrigin1A3615;

// Address: 0x001B05CC
extern IntPoint recAngleTriple1B05CC;

// Address: 0x001BB352
extern IntPoint recAngleScratch1BB352;

// Address: 0x001BB35E
extern IntPoint recAngleResult1BB35E;

// Address: 0x001BB28C
extern IntPoint recMapPosition1BB28C;

// Address: 0x001BB280
extern IntPoint recFrameOffsetPosition1BB280;

// Address: 0x0002AC71
int AngleFromPositionDelta(int iDeltaX, int iDeltaZ);

// Address: 0x0002AEA8
IntPoint *GetAngleTripleFromPositionDelta(IntPoint *precPosition, IntPoint *precOrigin);

// Address: 0x0002AF4A
IntPoint *GetAimingAngleTripleFromPositionPair(IntPoint *precPosition, IntPoint *precOrigin);

// Address: 0x000BA961
void NormalizeVector(IntPoint *precVector);

// Address: 0x000316E0
void MergeNormalizedVector(IntPoint *precVector, IntPoint *precAddend);

// Address: 0x0003280B
IntPoint *GetAngleTripleFromVectorOrigin(IntPoint *precVector);

// Address: 0x00032846
IntPoint *GetAngleTripleFromDirection(IntPoint *precVector);

// Address: 0x0003299C
int TurnAngleTowardVectorOrigin(IntPoint *precVector, int iAngle);

// Address: 0x0003288D
void StoreMapPositionOfObject(struct ObjectRecord *pvObject);

// Address: 0x00032A3F
int IsVectorAngleWithinRightAngle(IntPoint *precVector, int iAngle);

// Address: 0x00032AC7
int IsVectorAngleWithinAngleRange(IntPoint *precVector, int iAngle, int iAngleRange);

// Address: 0x00032CEC
IntPoint *RotateOffsetIntoObjectFrame32CEC(struct ObjectRecord *pvObject, IntPoint *precOffset);

// Address: 0x000BCC4B
void RotateVectorByObjectAnglesMatrix(int *piVector, int *piAngles);

// Address: 0x000BCD46
void RotateVectorByCameraMatrix(int *piVector, int *piAngles);

// Address: 0x002BF900
extern FloatPoint recScapeNormal2BF900;

// Address: 0x002009B4
extern float fltScapeHeight2009B4;

// Address: 0x00200688
extern IntPoint recScapeRay200688;

// Address: 0x000BA1EC
IntPoint *ScapeRayFromPoint(int iPositionX, int iPositionZ);

// Address: 0x000B94C5
void OffsetPositionByAngle(int *piPositionX, int *piPositionZ, int iAngle, int iDistance);

// Address: 0x000B9546
void OffsetPositionByAngleFloat(float *pfltPositionX, float *pfltPositionZ, int iAngle, int iDistance);

// Address: 0x000BA088
void RotatePositionByAngle(int *piPositionX, int *piPositionZ, int iAngle);

// Address: 0x00061FC1
int ClassifyScapeSlope(IntPoint *precScapeRay);

// Address: 0x002BF90C
extern IntPointXZ recScapeCell2BF90C;

// Address: 0x000E3318
double ScapeHeightAtPoint(float fPositionX, float fPositionZ);

// Address: 0x000E377C
int ReadWorldSurfaceByteAtPoint(float fltPositionX, float fltPositionZ);

// Address: 0x00032475
int IntegerSquareRoot(unsigned int dwValue);

// Address: 0x00032300
int IntegerMagnitude(int iX, int iY, int iZ);

// Address: 0x000BCACA
int SphereIntersectsAnimation(int *piPosition, int iRadius, struct AnimationRecord *pvAnimation);

// Address: 0x0005D506
int SphereRayTest(int *piPositionStart, int *piPositionEnd, struct AnimationRecord *pvSelfAnimation);

// Address: 0x0005D78F
int SphereCollisionTest(int *piPositionStart, int *piPositionEnd, int iSphereSize);

// Address: 0x000BAF5B
IntPoint *GetCacheFrameVertexPosition(int iCacheIndex, int iFrame, int iVertex);

// Address: 0x000BBDEE
IntPoint *GetAttackVertexWorldPosition(struct ObjectRecord *pvObject, int iVertex);

#ifdef __cplusplus
}
#endif

#endif
