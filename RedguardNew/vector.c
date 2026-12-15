
#include "redguard.h"
#include "vector.h"

#include "3dlib.h"
#include "3dfx.h"
#include "3dobjman.h"
#include "obj_bld.h"
#include "tables.h"

#include "camera.h"
#include "collide.h"
#include "gentask.h"
#include "log.h"
#include "map.h"
#include "mapfam.h"
#include "object.h"

#include <math.h>

// Address: 0x001A3615
IntPoint recVectorOrigin1A3615 = {0, 0, 0};

// Address: 0x001B05CC
IntPoint recAngleTriple1B05CC;

// Address: 0x001BB352
IntPoint recAngleScratch1BB352;

// Address: 0x001BB35E
IntPoint recAngleResult1BB35E;

// Address: 0x001BB28C
IntPoint recMapPosition1BB28C;

// Address: 0x001BB280
IntPoint recFrameOffsetPosition1BB280;

// Address: 0x00200A4B
IntPoint recAttackVertexPosition200A4B;

// Address: 0x002BF900
FloatPoint recScapeNormal2BF900;

// Address: 0x002BF90C
IntPointXZ recScapeCell2BF90C;

// Address: 0x002009B4
float fltScapeHeight2009B4;

// Address: 0x00200688
IntPoint recScapeRay200688;

// Address: 0x000BA5FF
int SphereSegmentCollisionTest(int iX, int iY, int iZ, int iRadius, IntPoint *precPointA, IntPoint *precPointB)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRadiusSquared = iRadius * iRadius;

    FloatPoint recCenterDeltaA;
    recCenterDeltaA.fltX = (float)(precPointA->iX - iX);
    recCenterDeltaA.fltY = (float)(precPointA->iY - iY);
    recCenterDeltaA.fltZ = (float)(precPointA->iZ - iZ);

    float fltCenterDistanceSquaredA = recCenterDeltaA.fltX * recCenterDeltaA.fltX
        + recCenterDeltaA.fltY * recCenterDeltaA.fltY
        + recCenterDeltaA.fltZ * recCenterDeltaA.fltZ;

    if (iRadiusSquared - (int)fltCenterDistanceSquaredA >= 0)
    {
        return 1;
    }

    FloatPoint recCenterDeltaB;
    recCenterDeltaB.fltX = (float)(precPointB->iX - iX);
    recCenterDeltaB.fltY = (float)(precPointB->iY - iY);
    recCenterDeltaB.fltZ = (float)(precPointB->iZ - iZ);

    float fltCenterDistanceSquaredB = recCenterDeltaB.fltX * recCenterDeltaB.fltX
        + recCenterDeltaB.fltY * recCenterDeltaB.fltY
        + recCenterDeltaB.fltZ * recCenterDeltaB.fltZ;

    if (iRadiusSquared - (int)fltCenterDistanceSquaredB >= 0)
    {
        return 1;
    }

    FloatPoint recSegment;
    recSegment.fltX = (float)(precPointB->iX - precPointA->iX);
    recSegment.fltY = (float)(precPointB->iY - precPointA->iY);
    recSegment.fltZ = (float)(precPointB->iZ - precPointA->iZ);

    float fltSegmentSquared = recSegment.fltX * recSegment.fltX
        + recSegment.fltY * recSegment.fltY
        + recSegment.fltZ * recSegment.fltZ;

    if (fltSegmentSquared == 0.0f)
    {
        return 0;
    }

    float fltDotProduct = recCenterDeltaA.fltX * recSegment.fltX
        + recCenterDeltaA.fltY * recSegment.fltY
        + recCenterDeltaA.fltZ * recSegment.fltZ;

    if (fltDotProduct < 0.0f)
    {
        return 0;
    }

    if (fltSegmentSquared > fltDotProduct)
    {
        return 0;
    }

    iRadiusSquared -= (int)(fltCenterDistanceSquaredA - fltDotProduct / fltSegmentSquared);

    return (int)fltDotProduct;
}

// Address: 0x000BA8FC
int Distance(int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recPoint;
    recPoint.fltX = (float)iX;
    recPoint.fltY = (float)iY;
    recPoint.fltZ = (float)iZ;

    double dblSum = (double)recPoint.fltX * recPoint.fltX + (double)recPoint.fltY * recPoint.fltY + (double)recPoint.fltZ * recPoint.fltZ;

    return (int)(float)sqrt(dblSum);
}

// Address: 0x00031800
int AddVectors(int *piResult, int *piAddendA, int *piAddendB)
{
    LOG_INCOMPLETE_FUNCTION()

    *piResult = *piAddendA + *piAddendB;
    piResult[1] = piAddendA[1] + piAddendB[1];
    piResult[2] = piAddendA[2] + piAddendB[2];

    return piResult[2];
}

// Address: 0x0003184F
int SubtractVectors(int *piResult, int *piMinuend, int *piSubtrahend)
{
    LOG_INCOMPLETE_FUNCTION()

    *piResult = *piMinuend - *piSubtrahend;
    piResult[1] = piMinuend[1] - piSubtrahend[1];
    piResult[2] = piMinuend[2] - piSubtrahend[2];

    return piResult[2];
}

// Address: 0x0003189E
int *ScaleVectorByPowerOfTwo(int *piVector, int iShift)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iShift < 0)
    {
        *piVector >>= -iShift;
        piVector[1] >>= -iShift;
        piVector[2] >>= -iShift;
    }
    else if (iShift > 0)
    {
        *piVector <<= iShift;
        piVector[1] <<= iShift;
        piVector[2] <<= iShift;
    }

    return piVector;
}

// Address: 0x00031901
int *WrapAngleTriple(int *piAngles)
{
    LOG_INCOMPLETE_FUNCTION()

    if (piAngles[0] > 1024)
    {
        piAngles[0] = -(2048 - piAngles[0]);
    }
    else if (piAngles[0] < -1024)
    {
        piAngles[0] += 2048;
    }

    if (piAngles[1] > 1024)
    {
        piAngles[1] = -(2048 - piAngles[1]);
    }
    else if (piAngles[1] < -1024)
    {
        piAngles[1] += 2048;
    }

    if (piAngles[2] > 1024)
    {
        piAngles[2] = -(2048 - piAngles[2]);
    }
    else if (piAngles[2] < -1024)
    {
        piAngles[2] += 2048;
    }

    return piAngles;
}

// Address: 0x000316E0
void MergeNormalizedVector(IntPoint *precVector, IntPoint *precAddend)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recVector;

    if (precVector->iX == 0 && precVector->iY == 0 && precVector->iZ == 0)
    {
        *precVector = *precAddend;
        return;
    }

    recVector.iX = precAddend->iX + precVector->iX;
    recVector.iY = precAddend->iY + precVector->iY;
    recVector.iZ = precAddend->iZ + precVector->iZ;
    NormalizeVector(&recVector);
    precVector->iX = recVector.iX >> 8;
    precVector->iY = recVector.iY >> 8;
    precVector->iZ = recVector.iZ >> 8;
}

// Address: 0x00031789
int RotateVectorByAngles(int *piVector, int *piAngles)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];

    SetIdentityMatrix(rgfMatrix);
    RotateMatrixY(rgfMatrix, (-piAngles[1]) & 0x7FF);
    RotateMatrixX(rgfMatrix, piAngles[0] & 0x7FF);
    RotateMatrixZ(rgfMatrix, piAngles[2] & 0x7FF);

    RotateVectorByMatrix(piVector, piVector + 1, piVector + 2, rgfMatrix);

    return piVector[2];
}

// Address: 0x000BA122
void RotateVectorByMatrix(int *piPositionX, int *piPositionY, int *piPositionZ, float *rgfMatrix)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recPosition;
    FloatPoint recRotated;

    recPosition.fltX = (float)*piPositionX;
    recPosition.fltY = (float)*piPositionY;
    recPosition.fltZ = (float)*piPositionZ;

    recRotated.fltX = recPosition.fltX * rgfMatrix[0] + recPosition.fltY * rgfMatrix[1] + recPosition.fltZ * rgfMatrix[2];
    recRotated.fltY = recPosition.fltX * rgfMatrix[3] + recPosition.fltY * rgfMatrix[4] + recPosition.fltZ * rgfMatrix[5];
    recRotated.fltZ = recPosition.fltX * rgfMatrix[6] + recPosition.fltY * rgfMatrix[7] + recPosition.fltZ * rgfMatrix[8];

    *piPositionX = (int)recRotated.fltX;
    *piPositionY = (int)recRotated.fltY;
    *piPositionZ = (int)recRotated.fltZ;
}

// Address: 0x000B7EEA
void RotateFloatVectorByMatrix(float *pfPositionX, float *pfPositionY, float *pfPositionZ, float *rgfMatrix)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recRotated;

    recRotated.fltX = *pfPositionX * rgfMatrix[0] + *pfPositionY * rgfMatrix[1] + *pfPositionZ * rgfMatrix[2];
    recRotated.fltY = *pfPositionX * rgfMatrix[3] + *pfPositionY * rgfMatrix[4] + *pfPositionZ * rgfMatrix[5];
    recRotated.fltZ = *pfPositionX * rgfMatrix[6] + *pfPositionY * rgfMatrix[7] + *pfPositionZ * rgfMatrix[8];

    *pfPositionX = recRotated.fltX;
    *pfPositionY = recRotated.fltY;
    *pfPositionZ = recRotated.fltZ;
}

// Address: 0x0002AC71
int AngleFromPositionDelta(int iDeltaX, int iDeltaZ)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recAbsolute;
    int iSignFlags;
    int iAngle;

    recAbsolute.iX = iDeltaX;
    recAbsolute.iZ = iDeltaZ;
    iSignFlags = 0;

    if (iDeltaX < 0)
    {
        iSignFlags = 1;
        recAbsolute.iX = abs(iDeltaX);
    }

    if (iDeltaZ < 0)
    {
        iSignFlags |= 2;
        recAbsolute.iZ = abs(iDeltaZ);
    }

    while (recAbsolute.iX > 511 || recAbsolute.iZ > 511)
    {
        recAbsolute.iZ >>= 1;
        recAbsolute.iX >>= 1;
    }

    if (recAbsolute.iX == 0)
    {
        if ((iSignFlags & 2) != 0)
        {
            return 1024;
        }
        else
        {
            return 0;
        }
    }

    if (recAbsolute.iZ == 0)
    {
        if ((iSignFlags & 1) != 0)
        {
            return 1536;
        }
        else
        {
            return 512;
        }
    }

    if (recAbsolute.iZ > recAbsolute.iX)
    {
        iAngle = rgaiAtanTable[(((recAbsolute.iX << 10) >> 1) / recAbsolute.iZ) & 0x1FF];
    }
    else if (recAbsolute.iZ < recAbsolute.iX)
    {
        iAngle = 512 - rgaiAtanTable[(((recAbsolute.iZ << 10) >> 1) / recAbsolute.iX) & 0x1FF];
    }
    else
    {
        if (recAbsolute.iZ + recAbsolute.iX != 0)
        {
            iAngle = 256;
        }
        else
        {
            iAngle = 0;
        }
    }

    switch (iSignFlags)
    {
        case 1:
            iAngle = -iAngle;
            break;

        case 2:
            iAngle = 1024 - iAngle;
            break;

        case 3:
            iAngle += 1024;
            break;
    }

    return iAngle & 0x7FF;
}

// Address: 0x0002AEA8
IntPoint *GetAngleTripleFromPositionDelta(IntPoint *precPosition, IntPoint *precOrigin)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHorizontalDistance;
    int iDeltaY;

    recAngleTriple1B05CC.iY = (AngleFromPositionDelta(precPosition->iX - precOrigin->iX,
                                                       precPosition->iZ - precOrigin->iZ) - 1024) & 0x7FF;

    iDeltaY = precPosition->iY - precOrigin->iY;
    iHorizontalDistance = Distance(precPosition->iX - precOrigin->iX, 0, precPosition->iZ - precOrigin->iZ);

    recAngleTriple1B05CC.iX = (AngleFromPositionDelta(iHorizontalDistance, iDeltaY) - 512) & 0x7FF;
    recAngleTriple1B05CC.iZ = 0;

    return &recAngleTriple1B05CC;
}

// Address: 0x0002AF4A
IntPoint *GetAimingAngleTripleFromPositionPair(IntPoint *precPosition, IntPoint *precOrigin)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHorizontalDistance;
    int iDeltaY;

    recAngleTriple1B05CC.iY = (1024 - AngleFromPositionDelta(precPosition->iX - precOrigin->iX,
                                                              precPosition->iZ - precOrigin->iZ)) & 0x7FF;

    iDeltaY = precPosition->iY - precOrigin->iY;
    iHorizontalDistance = Distance(precPosition->iX - precOrigin->iX, 0, precPosition->iZ - precOrigin->iZ);

    recAngleTriple1B05CC.iX = (AngleFromPositionDelta(iHorizontalDistance, iDeltaY) - 512) & 0x7FF;
    recAngleTriple1B05CC.iZ = 0;

    return &recAngleTriple1B05CC;
}

// Address: 0x000BA961
void NormalizeVector(IntPoint *precVector)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recVector;
    double dblSumOfSquares;
    float fLength;
    FloatPoint recScaled;

    recVector.fltX = (float)precVector->iX;
    recVector.fltY = (float)precVector->iY;
    recVector.fltZ = (float)precVector->iZ;

    dblSumOfSquares = (double)recVector.fltX * recVector.fltX + (double)recVector.fltY * recVector.fltY + (double)recVector.fltZ * recVector.fltZ;

    fLength = (float)(sqrt(dblSumOfSquares) * 1.52587890625e-05);

    if (fLength != 0.0f)
    {
        recScaled.fltX = recVector.fltX / fLength;
        recScaled.fltY = recVector.fltY / fLength;
        recScaled.fltZ = recVector.fltZ / fLength;

#if defined(PORTED)
        precVector->iX = (int)nearbyintf(recScaled.fltX);
        precVector->iY = (int)nearbyintf(recScaled.fltY);
        precVector->iZ = (int)nearbyintf(recScaled.fltZ);
#else
        precVector->iX = (int)recScaled.fltX;
        precVector->iY = (int)recScaled.fltY;
        precVector->iZ = (int)recScaled.fltZ;
#endif
    }
    else
    {
        precVector->iX = 0;
        precVector->iY = 0;
        precVector->iZ = 0;
    }
}

// Address: 0x0003280B
IntPoint *GetAngleTripleFromVectorOrigin(IntPoint *precVector)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *precAngleTriple = GetAngleTripleFromPositionDelta(precVector, &recVectorOrigin1A3615);

    recAngleScratch1BB352.iX = precAngleTriple->iX;
    recAngleScratch1BB352.iY = precAngleTriple->iY;
    recAngleScratch1BB352.iZ = precAngleTriple->iZ;

    return &recAngleScratch1BB352;
}

// Address: 0x0003299C
int TurnAngleTowardVectorOrigin(IntPoint *precVector, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recVectorAngle = *GetAngleTripleFromVectorOrigin(precVector);
    int iAngleDifference;

    recVectorAngle.iY = (-recVectorAngle.iY) & 0x7FF;
    iAngleDifference = recVectorAngle.iY - iAngle;

    if (iAngleDifference < -1024)
    {
        iAngleDifference += 2047;
    }
    else if (iAngleDifference > 1024)
    {
        iAngleDifference -= 2047;
    }

    if (iAngleDifference >= 32)
    {
        return iAngle - 32;
    }

    if (iAngleDifference <= -32)
    {
        return iAngle + 32;
    }

    return iAngle - iAngleDifference;
}

// Address: 0x00032846
IntPoint *GetAngleTripleFromDirection(IntPoint *precVector)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recNormalizedVector;
    IntPoint *precAngleTriple;

    recNormalizedVector.iX = precVector->iX;
    recNormalizedVector.iY = precVector->iY;
    recNormalizedVector.iZ = precVector->iZ;

    NormalizeVector(&recNormalizedVector);
    precAngleTriple = GetAngleTripleFromVectorOrigin(&recNormalizedVector);

    recAngleResult1BB35E.iX = precAngleTriple->iX;
    recAngleResult1BB35E.iY = precAngleTriple->iY;
    recAngleResult1BB35E.iZ = precAngleTriple->iZ;

    return &recAngleResult1BB35E;
}

// Address: 0x0003288D
// Address: 0x0003288D
void StoreMapPositionOfObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piMapPositionBlock;

    if (pvObject != NULL)
    {
        piMapPositionBlock = GetMapPositionBlock(pvObject);
        recMapPosition1BB28C.iX = piMapPositionBlock[0] >> 8;
        recMapPosition1BB28C.iY = piMapPositionBlock[1] >> 8;
        recMapPosition1BB28C.iZ = piMapPositionBlock[2] >> 8;
    }
    else
    {
        recMapPosition1BB28C.iX = 0;
        recMapPosition1BB28C.iY = 0;
        recMapPosition1BB28C.iZ = 0;
    }
}

// Address: 0x00032A3F
int IsVectorAngleWithinRightAngle(IntPoint *precVector, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recAngleTriple;
    int iAngleDelta;

    recAngleTriple = *GetAngleTripleFromVectorOrigin(precVector);
    recAngleTriple.iY = (-recAngleTriple.iY) & 0x7FF;

    iAngleDelta = recAngleTriple.iY - iAngle;

    if (iAngleDelta < -1024)
    {
        iAngleDelta += 2047;
    }
    else if (iAngleDelta > 1024)
    {
        iAngleDelta -= 2047;
    }

    return iAngleDelta > -512 && iAngleDelta < 512;
}

// Address: 0x00032AC7
int IsVectorAngleWithinAngleRange(IntPoint *precVector, int iAngle, int iAngleRange)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recAngleTriple;
    int iAngleDelta;

    recAngleTriple = *GetAngleTripleFromVectorOrigin(precVector);
    recAngleTriple.iY = (-recAngleTriple.iY) & 0x7FF;

    iAngleDelta = recAngleTriple.iY - iAngle;

    if (iAngleDelta < -1024)
    {
        iAngleDelta += 2047;
    }
    else if (iAngleDelta > 1024)
    {
        iAngleDelta -= 2047;
    }

    return abs(iAngleDelta) <= iAngleRange;
}

// Address: 0x000BCC4B
// Address: 0x000BCC4B
void RotateVectorByObjectAnglesMatrix(int *piVector, int *piAngles)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];
    FloatPoint recVector;

    SetIdentityMatrix(rgfMatrix);
    RotateMatrixY(rgfMatrix, (-piAngles[1]) & 0x7FF);
    RotateMatrixX(rgfMatrix, (-piAngles[0]) & 0x7FF);
    RotateMatrixZ(rgfMatrix, (-piAngles[2]) & 0x7FF);

    recVector.fltX = (float)piVector[0];
    recVector.fltY = (float)piVector[1];
    recVector.fltZ = (float)piVector[2];

    piVector[0] = (int)(recVector.fltY * rgfMatrix[3] + recVector.fltX * rgfMatrix[0] + recVector.fltZ * rgfMatrix[6]);
    piVector[1] = (int)(recVector.fltX * rgfMatrix[1] + recVector.fltY * rgfMatrix[4] + recVector.fltZ * rgfMatrix[7]);
    piVector[2] = (int)(recVector.fltX * rgfMatrix[2] + recVector.fltY * rgfMatrix[5] + recVector.fltZ * rgfMatrix[8]);
}

// Address: 0x000BCD46
void RotateVectorByCameraMatrix(int *piVector, int *piAngles)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];
    FloatPoint recVector;
    FloatPoint recRotated;

    BuildCameraMatrix(piAngles[0] & 0x7FF, (-piAngles[1]) & 0x7FF, piAngles[2] & 0x7FF, rgfMatrix);

    recVector.fltX = (float)piVector[0];
    recVector.fltY = (float)piVector[1];
    recVector.fltZ = (float)piVector[2];

    recRotated.fltX = recVector.fltY * rgfMatrix[3] + recVector.fltX * rgfMatrix[0] + recVector.fltZ * rgfMatrix[6];
    recRotated.fltY = recVector.fltX * rgfMatrix[1] + recVector.fltY * rgfMatrix[4] + recVector.fltZ * rgfMatrix[7];
    recRotated.fltZ = recVector.fltX * rgfMatrix[2] + recVector.fltY * rgfMatrix[5] + recVector.fltZ * rgfMatrix[8];

#if defined(PORTED)
    piVector[0] = (int)nearbyintf(recRotated.fltX);
    piVector[1] = (int)nearbyintf(recRotated.fltY);
    piVector[2] = (int)nearbyintf(recRotated.fltZ);
#else
    piVector[0] = (int)recRotated.fltX;
    piVector[1] = (int)recRotated.fltY;
    piVector[2] = (int)recRotated.fltZ;
#endif
}

// Address: 0x000BA1EC
IntPoint *ScapeRayFromPoint(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recNormal;

    fltScapeHeight2009B4 = (float)ScapeHeightAtPoint((float)iPositionX, (float)iPositionZ);

    recNormal.fltX = recScapeNormal2BF900.fltX * 256.0f;
    recNormal.fltY = recScapeNormal2BF900.fltY * 256.0f;
    recNormal.fltZ = recScapeNormal2BF900.fltZ * 256.0f;

#if defined(PORTED)
    recScapeRay200688.iX = (int)nearbyintf(recNormal.fltX);
    recScapeRay200688.iY = (int)nearbyintf(recNormal.fltY);
    recScapeRay200688.iZ = (int)nearbyintf(recNormal.fltZ);
#else
    recScapeRay200688.iX = (int)recNormal.fltX;
    recScapeRay200688.iY = (int)recNormal.fltY;
    recScapeRay200688.iZ = (int)recNormal.fltZ;
#endif

    return &recScapeRay200688;
}

// Address: 0x000B94C5
// Address: 0x000B94C5
void OffsetPositionByAngle(int *piPositionX, int *piPositionZ, int iAngle, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    *piPositionX = (int)(rgflt3dfxAngleTable2BF9E4[-iAngle & 0x7FF] * iDistance + *piPositionX);
    *piPositionZ = (int)(rgflt3dfxCosTable1A7E00[-iAngle & 0x7FF] * iDistance + *piPositionZ);
}

// Address: 0x000B9546
// Address: 0x000B9546
void OffsetPositionByAngleFloat(float *pfltPositionX, float *pfltPositionZ, int iAngle, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    float fltDistance = (float)iDistance;

    iAngle = -iAngle & 0x7FF;
    *pfltPositionX = fltDistance * rgflt3dfxAngleTable2BF9E4[iAngle] + *pfltPositionX;
    *pfltPositionZ = fltDistance * rgflt3dfxCosTable1A7E00[iAngle] + *pfltPositionZ;
}

// Address: 0x000BA088
// Address: 0x000BA088
void RotatePositionByAngle(int *piPositionX, int *piPositionZ, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPointXZ recPosition;
    recPosition.fltX = (float)*piPositionX;
    recPosition.fltZ = (float)*piPositionZ;

    iAngle = -iAngle & 0x7FF;
    *piPositionX = (int)(recPosition.fltX * rgflt3dfxCosTable1A7E00[iAngle] + recPosition.fltZ * rgflt3dfxAngleTable2BF9E4[iAngle]);
    *piPositionZ = (int)(recPosition.fltZ * rgflt3dfxCosTable1A7E00[iAngle] - recPosition.fltX * rgflt3dfxAngleTable2BF9E4[iAngle]);
}

// Address: 0x00061FC1
// Address: 0x00061FC1
int ClassifyScapeSlope(IntPoint *precScapeRay)
{
    LOG_INCOMPLETE_FUNCTION()

    if (precScapeRay->iY <= -161)
    {
        return 4;
    }
    if (precScapeRay->iY >= 161)
    {
        return 8;
    }
    if (precScapeRay->iY > -42)
    {
        return 1;
    }
    return 2;
}

// Address: 0x000E3318
double ScapeHeightAtPoint(float fPositionX, float fPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPointXZ recCell;
    recCell.fltX = (float)(fPositionX * THREEDFX_SCAPE_CELL_RECIPROCAL - 0.5);
    recCell.fltZ = (float)(THREEDFX_SCAPE_CELL_RECIPROCAL * fPositionZ + 0.5);

#if defined(PORTED)
    recScapeCell2BF90C.iX = (int)nearbyintf(recCell.fltX);
    recScapeCell2BF90C.iZ = (int)nearbyintf(recCell.fltZ);
#else
    recScapeCell2BF90C.iX = (int)recCell.fltX;
    recScapeCell2BF90C.iZ = (int)recCell.fltZ;
#endif

    IntPointXZ recCellDelta;
    recCellDelta.iX = recScapeCell2BF90C.iX - recCameraPositionCache1A8120.recCell.iX;
    recCellDelta.iZ = recScapeCell2BF90C.iZ - recCameraPositionCache1A8120.recCell.iZ;

    FloatPointXZ recCellCorner;
    recCellCorner.fltX = (float)((double)recScapeCell2BF90C.iX * THREEDFX_SCAPE_CELL_SIZE);
    recCellCorner.fltZ = (float)((double)recScapeCell2BF90C.iZ * THREEDFX_SCAPE_CELL_SIZE);
    float fRightCornerX = (float)(recCellCorner.fltX + THREEDFX_SCAPE_CELL_SIZE);
    float fUpperCornerZ = (float)(recCellCorner.fltZ - THREEDFX_SCAPE_CELL_SIZE);

    float fCellCornerHaze;
    float fFirstCornerHaze;
    float fSecondCornerHaze;
    FloatPointXZ recFirstCorner;
    FloatPointXZ recSecondCorner;

    int iCellIndex;
    int iRowCellIndex;
    int iPointBelowCellDiagonal = -(fPositionZ - recCellCorner.fltZ) < (fPositionX - recCellCorner.fltX);

    if (recCellDelta.iX <= -16 || recCellDelta.iX >= 16 || recCellDelta.iZ <= -16 || recCellDelta.iZ >= 16)
    {
        const unsigned char *pubFirstBlock = (const unsigned char *)pv3dfxTextureBlock1A810C;

        iCellIndex = recScapeCell2BF90C.iZ * dw3dfxTextureWidth1A8114 + recScapeCell2BF90C.iX;
        iRowCellIndex = iCellIndex - dw3dfxTextureWidth1A8114;
#if defined(PORTED)
        int iCellIndexRight = iCellIndex + 1;
        int iRowCellIndexRight = iRowCellIndex + 1;

        if (iCellIndex > dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1)
        {
            iCellIndex = dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1;
        }
        if (iRowCellIndex > dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1)
        {
            iRowCellIndex = dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1;
        }
        if (iCellIndexRight > dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1)
        {
            iCellIndexRight = dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1;
        }
        if (iRowCellIndexRight > dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1)
        {
            iRowCellIndexRight = dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1;
        }
        if (iCellIndex < 0)
        {
            iCellIndex = 0;
        }
        if (iRowCellIndex < 0)
        {
            iRowCellIndex = 0;
        }
        if (iCellIndexRight < 0)
        {
            iCellIndexRight = 0;
        }
        if (iRowCellIndexRight < 0)
        {
            iRowCellIndexRight = 0;
        }
#endif
        fCellCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iCellIndex]];

        if (iPointBelowCellDiagonal)
        {
#if defined(PORTED)
            fFirstCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iRowCellIndexRight]];
            fSecondCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iCellIndexRight]];
#else
            fFirstCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iRowCellIndex + 1]];
            fSecondCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iCellIndex + 1]];
#endif
        }
        else
        {
            fFirstCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iRowCellIndex]];
#if defined(PORTED)
            fSecondCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iRowCellIndexRight]];
#else
            fSecondCornerHaze = rgfltScapeHaze211068[pubFirstBlock[iRowCellIndex + 1]];
#endif
        }
    }
    else
    {
        iCellIndex = THREEDFX_SCAPE_GRID_COUNT * (recCellDelta.iZ + 17) + (recCellDelta.iX + 17);
        iRowCellIndex = iCellIndex - THREEDFX_SCAPE_GRID_COUNT;
        fCellCornerHaze = rgrecScapeCell211428[iCellIndex].fHaze;

        if (iPointBelowCellDiagonal)
        {
            fFirstCornerHaze = rgrecScapeCell211428[iRowCellIndex + 1].fHaze;
            fSecondCornerHaze = rgrecScapeCell211428[iCellIndex + 1].fHaze;
        }
        else
        {
            fFirstCornerHaze = rgrecScapeCell211428[iRowCellIndex].fHaze;
            fSecondCornerHaze = rgrecScapeCell211428[iRowCellIndex + 1].fHaze;
        }
    }

    if (iPointBelowCellDiagonal)
    {
        recFirstCorner.fltX = fRightCornerX;
        recFirstCorner.fltZ = fUpperCornerZ;
        recSecondCorner.fltX = fRightCornerX;
        recSecondCorner.fltZ = recCellCorner.fltZ;
    }
    else
    {
        recFirstCorner.fltX = recCellCorner.fltX;
        recFirstCorner.fltZ = fUpperCornerZ;
        recSecondCorner.fltX = fRightCornerX;
        recSecondCorner.fltZ = fUpperCornerZ;
    }

    float fEdgeX = recFirstCorner.fltX - recCellCorner.fltX;
    float fEdgeHaze = fFirstCornerHaze - fCellCornerHaze;
    float fEdgeZ = recFirstCorner.fltZ - recCellCorner.fltZ;
    float fSecondEdgeX = recSecondCorner.fltX - recFirstCorner.fltX;
    float fSecondEdgeHaze = fSecondCornerHaze - fFirstCornerHaze;
    float fSecondEdgeZ = recSecondCorner.fltZ - recFirstCorner.fltZ;

    DoublePoint recNormal;
    recNormal.fltX = (double)fEdgeHaze * fSecondEdgeZ - (double)fSecondEdgeHaze * fEdgeZ;
    recNormal.fltY = (double)fSecondEdgeX * fEdgeZ - (double)fEdgeX * fSecondEdgeZ;
    recNormal.fltZ = (double)fEdgeX * fSecondEdgeHaze - (double)fSecondEdgeX * fEdgeHaze;

    recScapeNormal2BF900.fltX = (float)recNormal.fltX;
    recScapeNormal2BF900.fltY = (float)recNormal.fltY;
    recScapeNormal2BF900.fltZ = (float)recNormal.fltZ;

    float fStoredX = recScapeNormal2BF900.fltX;
    float fStoredHaze = recScapeNormal2BF900.fltY;
    float fStoredZ = recScapeNormal2BF900.fltZ;

    double fScale = 1.0 / sqrt(fStoredHaze * (double)fStoredHaze
        + fStoredX * (double)fStoredX
        + fStoredZ * (double)fStoredZ);

    recScapeNormal2BF900.fltX = (float)(fStoredX * fScale);
    recScapeNormal2BF900.fltZ = (float)(fScale * fStoredZ);
    double fHazeScale = fStoredHaze * fScale;
    recScapeNormal2BF900.fltY = (float)fHazeScale;

    return ((fPositionZ - recCellCorner.fltZ) * recScapeNormal2BF900.fltZ
        + (fPositionX - recCellCorner.fltX) * recScapeNormal2BF900.fltX) / -fHazeScale
        + fCellCornerHaze;
}

// Address: 0x000E377C
// Address: 0x000E377C
int ReadWorldSurfaceByteAtPoint(float fltPositionX, float fltPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    float fltCellColumn = (float)(fltPositionX * THREEDFX_SCAPE_CELL_RECIPROCAL - 0.5);
    float fltCellRow = (float)(fltPositionZ * THREEDFX_SCAPE_CELL_RECIPROCAL + 0.5);

#if defined(PORTED)
    recScapeCell2BF90C.iX = (int)nearbyintf(fltCellColumn);
    recScapeCell2BF90C.iZ = (int)nearbyintf(fltCellRow);
#else
    recScapeCell2BF90C.iX = (int)fltCellColumn;
    recScapeCell2BF90C.iZ = (int)fltCellRow;
#endif

    int iCellColumn = recScapeCell2BF90C.iX;
    int iCellRow = recScapeCell2BF90C.iZ;

    if (iCellColumn < 0 || iCellRow < 1 || (dw3dfxTextureWidth1A8114 - 1) <= iCellColumn || iCellRow >= dw3dfxTextureHeight1A8118)
    {
        return -1;
    }

    const unsigned char *pubSecondBlock = (const unsigned char *)pv3dfxTextureBlock2A8110;
    return pubSecondBlock[iCellRow * dw3dfxTextureWidth1A8114 + iCellColumn];
}

// Address: 0x00032475
int IntegerSquareRoot(unsigned int dwValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPair;
    unsigned int dwShifted;
    int iRoot;
    unsigned int dwPairBit;
    unsigned int dwSquare;
    unsigned int dwCandidateSquare;

    if (dwValue < 2)
    {
        return (int)dwValue;
    }

    dwShifted = dwValue;
    for (iPair = 0; ; iPair++)
    {
        dwShifted >>= 2;
        if (dwShifted == 0)
        {
            break;
        }
    }

    iRoot = 1 << iPair;
    dwPairBit = 1 << iPair;
    dwSquare = (1 << iPair) << iPair;

    while (--iPair != -1)
    {
        dwPairBit >>= 1;
        dwCandidateSquare = dwSquare + ((dwPairBit + 2 * iRoot) << iPair);
        if (dwCandidateSquare <= dwValue)
        {
            iRoot += (int)dwPairBit;
            dwSquare = dwCandidateSquare;
        }
    }

    return iRoot;
}

// Address: 0x00032300
int IntegerMagnitude(int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSumOfSquares;

    iSumOfSquares = abs(iX * iX) + abs(iY * iY);
    iSumOfSquares += abs(iZ * iZ);

    return IntegerSquareRoot((unsigned int)iSumOfSquares);
}

// Address: 0x000BCACA
int SphereIntersectsAnimation(int *piPosition, int iRadius, struct AnimationRecord *pvAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recDelta;
    float fltDistanceSquared;
    float fltRadiiSum;

    if (pvAnimation == NULL)
    {
        return FALSE;
    }

    recDelta.fltX = (float)piPosition[0] - pvAnimation->recPosition.fltX;
    recDelta.fltY = (float)piPosition[1] - pvAnimation->recPosition.fltY;
    recDelta.fltZ = (float)piPosition[2] - pvAnimation->recPosition.fltZ;
    fltDistanceSquared = recDelta.fltX * recDelta.fltX + recDelta.fltY * recDelta.fltY + recDelta.fltZ * recDelta.fltZ;

    fltRadiiSum = (float)iRadius + pvAnimation->pvSubBlock->fRadius;

    if (fltRadiiSum * fltRadiiSum >= fltDistanceSquared)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x0005D506
int SphereRayTest(int *piPositionStart, int *piPositionEnd, struct AnimationRecord *pvSelfAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord recSphere;
    float fltDiameter;
    IntPoint recDelta;
    IntPoint recSpherePosition;
    MapStaticRecord *pvStatic;
    ObjectRecord *pvObject;
    int iDiameter;

    recSphere.iNumberOfSpheres = 1;

    recSpherePosition.iX = piPositionStart[0] >> 8;
    recSpherePosition.iY = piPositionStart[1] >> 8;
    recSpherePosition.iZ = piPositionStart[2] >> 8;

    recDelta.iX = (piPositionEnd[0] - piPositionStart[0]) >> 8;
    recDelta.iY = (piPositionEnd[1] - piPositionStart[1]) >> 8;
    recDelta.iZ = (piPositionEnd[2] - piPositionStart[2]) >> 8;

    memcpy(&recSphere, &recSpherePosition, sizeof(recSpherePosition));

    recSphere.rgSphere[0].recCentre.fltX = 0.0f;
    recSphere.rgSphere[0].recCentre.fltY = 0.0f;
    recSphere.rgSphere[0].recCentre.fltZ = 0.0f;

    fltDiameter = (float)(2 * IntegerMagnitude(recDelta.iX, recDelta.iY, recDelta.iZ));
    iDiameter = (int)truncf(fltDiameter);

    iCollisionListCount1DDEE0 = 0;

    if (fltDiameter == 0.0f)
    {
        fltDiameter = 1.0f;
    }

    for (pvStatic = recMapSystemState1A37AE.pvStaticChainHead; pvStatic != NULL; pvStatic = pvStatic->pLast)
    {
        if (pvStatic->pvAnimation != pvSelfAnimation
            && pvStatic->pvDataBlock != NULL
            && (float)(recCameraState1DE95C.iObstacleSizeSHL8 >> 8) < pvStatic->pvDataBlock->fRadius
            && pvStatic->pvAnimation != NULL
            && SphereIntersectsAnimation((int *)&recSphere, iDiameter, pvStatic->pvAnimation) == 1)
        {
            if (iCollisionListCount1DDEE0 >= COLLISION_PRECOLLIDE_MAX)
            {
                Log("CAMERA.LOG", "Ran Out of space in static pre-collide");
                break;
            }

            rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0] = (intptr_t)pvStatic->pvAnimation;
            iCollisionListCount1DDEE0++;
        }
    }

    for (pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
    {
        if (pvObject->b3DArtObject != 0
            && pvObject->bHidden == 0
            && pvObject->pvAnimationBlock != NULL
            && pvObject->pvAnimationBlock != pvSelfAnimation
            && pvObject->pv3DArtFrame != NULL
            && (float)(recCameraState1DE95C.iObstacleSizeSHL8 >> 8) < pvObject->pv3DArtFrame->fRadius
            && SphereIntersectsAnimation((int *)&recSphere, iDiameter, pvObject->pvAnimationBlock) == 1)
        {
            if (iCollisionListCount1DDEE0 >= COLLISION_PRECOLLIDE_MAX)
            {
                Log("CAMERA.LOG", "Ran Out of space in object pre-collide");
                return iCollisionListCount1DDEE0;
            }

            rgptrCollisionListIndex1DDCD8[iCollisionListCount1DDEE0] = (intptr_t)pvObject->pvAnimationBlock;
            iCollisionListCount1DDEE0++;
        }
    }

#if defined(_DEBUG)
    static int iDebugCameraPreCollideReportCount = 0;

    if (iDebugCameraPreCollideReportCount < 40)
    {
        int iEntry;

        for (iEntry = 0; iEntry < iCollisionListCount1DDEE0; iEntry++)
        {
            AnimationRecord *pvEntryAnimation = (AnimationRecord *)rgptrCollisionListIndex1DDCD8[iEntry];
            ResourceSubBlock *pvEntryGeometry;

            if (pvEntryAnimation == NULL)
            {
                continue;
            }

            pvEntryGeometry = pvEntryAnimation->pvSubBlock;
            if (pvEntryGeometry == NULL)
            {
                continue;
            }

            iDebugCameraPreCollideReportCount++;
            Log("CAMERA.LOG", "CAMERAPRECOLLIDE %d animation=%p geometry=%p type=%d radius=%f recs=%d normals=%d blocks=%d frames=%d alloc=%d vtx=%p recslot=%p blocks=%p pair=%p slots=%p triple=%p nrm=%p tex=%p",
                iEntry, pvEntryAnimation, pvEntryGeometry, pvEntryGeometry->bType, pvEntryGeometry->fRadius,
                pvEntryGeometry->iCollisionRecordCount, pvEntryGeometry->iTextureRecordCount,
                pvEntryGeometry->iBlockCount, pvEntryGeometry->iFrameRecordCount, pvEntryGeometry->iAllocatedSize,
                pvEntryGeometry->pvVertexList, pvEntryGeometry->pvCollisionRecords, pvEntryGeometry->pvBlockList,
                pvEntryGeometry->pvUvPairList, pvEntryGeometry->pvUvSlotList, pvEntryGeometry->pvUvTripleList,
                pvEntryGeometry->pvNormalList, pvEntryGeometry->pvTextureRecordList);
        }
    }
#endif

    return iCollisionListCount1DDEE0;
}

// Address: 0x0005D78F
int SphereCollisionTest(int *piPositionStart, int *piPositionEnd, int iSphereSize)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    CollisionList *pvList;
    CollisionListEntry *pvEntry;
    int iUnused;
    short iNearestDistance;
    short iFarthestDistance;
    int iHitCount;

    iUnused = iSphereSize;
    iHitCount = 0;
    iNearestDistance = 0x7FFF;
    iFarthestDistance = 0;

    recPositionStart.iX = piPositionStart[0] >> 8;
    recPositionStart.iY = piPositionStart[1] >> 8;
    recPositionStart.iZ = piPositionStart[2] >> 8;

    recPositionEnd.iX = piPositionEnd[0] >> 8;
    recPositionEnd.iY = piPositionEnd[1] >> 8;
    recPositionEnd.iZ = piPositionEnd[2] >> 8;

    for (int iList = 0; iList < iCollisionListCount1DDEE0; iList++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iList], &recPositionStart.iX, &recPositionEnd.iX, 0);

        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (int iHit = 0; iHit < pvList->iHitCount; iHit++)
        {
            pvEntry = &pvList->rgEntry[iHit];

            if ((unsigned int)iNearestDistance > pvEntry->dwDistance)
            {
                iNearestDistance = (short)pvEntry->dwDistance;
                recNearestCollisionHit1EAA7C.recNormal.iX = pvEntry->recNormal.iX;
                recNearestCollisionHit1EAA7C.recNormal.iY = pvEntry->recNormal.iY;
                recNearestCollisionHit1EAA7C.recNormal.iZ = pvEntry->recNormal.iZ;
                recNearestCollisionHit1EAA7C.recPosition.iX = pvEntry->recPosition.iX << 8;
                recNearestCollisionHit1EAA7C.recPosition.iY = pvEntry->recPosition.iY << 8;
                recNearestCollisionHit1EAA7C.recPosition.iZ = pvEntry->recPosition.iZ << 8;
            }

            if ((unsigned int)iFarthestDistance < pvEntry->dwDistance)
            {
                iFarthestDistance = (short)pvEntry->dwDistance;
                recFarthestCollisionHit1EAA94.recNormal.iX = pvEntry->recNormal.iX;
                recFarthestCollisionHit1EAA94.recNormal.iY = pvEntry->recNormal.iY;
                recFarthestCollisionHit1EAA94.recNormal.iZ = pvEntry->recNormal.iZ;
                recFarthestCollisionHit1EAA94.recPosition.iX = pvEntry->recPosition.iX << 8;
                recFarthestCollisionHit1EAA94.recPosition.iY = pvEntry->recPosition.iY << 8;
                recFarthestCollisionHit1EAA94.recPosition.iZ = pvEntry->recPosition.iZ << 8;
            }

            iHitCount++;
        }
    }

    (void)iUnused;

    return iHitCount;
}

// Address: 0x000BAF5B
// Address: 0x000BAF5B
IntPoint *GetCacheFrameVertexPosition(int iCacheIndex, int iFrame, int iVertex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iObjectIndex;
    FmanVertex *pVertex;

    if (i3DManagerDummyManager == 1 || iCacheIndex <= 0)
    {
        recZeroPosition1A3FC7.iZ = 0;
        recZeroPosition1A3FC7.iY = 0;
        recZeroPosition1A3FC7.iX = 0;

        return &recZeroPosition1A3FC7;
    }

    iObjectIndex = GetCacheHandle(iCacheIndex);
    pVertex = GetFmanFrameVertex(iObjectIndex, iFrame, iVertex);

    if (pVertex != NULL)
    {
        pVertex->fltX = pVertex->fltX * 256.0f;
        pVertex->fltY = pVertex->fltY * 256.0f;
        pVertex->fltZ = pVertex->fltZ * 256.0f;

#if defined(PORTED)
        *(int *)&pVertex->fltX = (int)nearbyintf(pVertex->fltX);
        *(int *)&pVertex->fltY = (int)nearbyintf(pVertex->fltY);
        *(int *)&pVertex->fltZ = (int)nearbyintf(pVertex->fltZ);
#else
        *(int *)&pVertex->fltX = (int)pVertex->fltX;
        *(int *)&pVertex->fltY = (int)pVertex->fltY;
        *(int *)&pVertex->fltZ = (int)pVertex->fltZ;
#endif

        return (IntPoint *)pVertex;
    }

    return &recZeroPosition1A3FC7;
}

// Address: 0x00032CEC
// Address: 0x00032CEC
IntPoint *RotateOffsetIntoObjectFrame32CEC(ObjectRecord *pvObject, IntPoint *precOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    float rgfMatrix[9];
    IntPoint recBasePosition;

    if (IsSlave(pvObject) != 0)
    {
        recBasePosition.iX = pvObject->iPositionX2;
        recBasePosition.iY = pvObject->iPositionY2;
        recBasePosition.iZ = pvObject->iPositionZ2;

        SetIdentityMatrix(rgfMatrix);
        RotateMatrixY(rgfMatrix, (-pvObject->recAngle2.iY) & 0x7FF);
        RotateMatrixX(rgfMatrix, (-pvObject->recAngle2.iX) & 0x7FF);
        RotateMatrixZ(rgfMatrix, (-pvObject->recAngle2.iZ) & 0x7FF);
    }
    else
    {
        recBasePosition = pvObject->recPosition;

        SetIdentityMatrix(rgfMatrix);
        RotateMatrixY(rgfMatrix, (-pvObject->recAngle.iY) & 0x7FF);
        RotateMatrixX(rgfMatrix, (-pvObject->recAngle.iX) & 0x7FF);
        RotateMatrixZ(rgfMatrix, (-pvObject->recAngle.iZ) & 0x7FF);
    }

    recFrameOffsetPosition1BB280 = *precOffset;
    RotateVectorByMatrix(&recFrameOffsetPosition1BB280.iX, &recFrameOffsetPosition1BB280.iY,
                         &recFrameOffsetPosition1BB280.iZ, rgfMatrix);
    recFrameOffsetPosition1BB280.iX += recBasePosition.iX;
    recFrameOffsetPosition1BB280.iY += recBasePosition.iY;
    recFrameOffsetPosition1BB280.iZ += recBasePosition.iZ;

    return &recFrameOffsetPosition1BB280;
}

// Address: 0x000BBDEE
// Address: 0x000BBDEE
IntPoint *GetAttackVertexWorldPosition(ObjectRecord *pvObject, int iVertex)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint *pvScratchPosition = (FloatPoint *)&recAttackVertexPosition200A4B;

    if (pvObject->b3DArtObject != 0)
    {
        recAttackVertexPosition200A4B = *(IntPoint *)&pvObject->pv3DArtFrame->pvVertexList[iVertex];
    }
    else
    {
        recAttackVertexPosition200A4B = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame, iVertex);
    }

    pvScratchPosition->fltX = (float)recAttackVertexPosition200A4B.iX;
    pvScratchPosition->fltY = (float)recAttackVertexPosition200A4B.iY;
    pvScratchPosition->fltZ = (float)recAttackVertexPosition200A4B.iZ;

    RotateFloatVectorByMatrix(&pvScratchPosition->fltX, &pvScratchPosition->fltY, &pvScratchPosition->fltZ,
                              pvObject->recAnimation.rgfltMatrix2C);

    pvScratchPosition->fltX = (float)pvObject->recPosition.iX + pvScratchPosition->fltX;
    pvScratchPosition->fltY = (float)pvObject->recPosition.iY + pvScratchPosition->fltY;
    pvScratchPosition->fltZ = (float)pvObject->recPosition.iZ + pvScratchPosition->fltZ;

    recAttackVertexPosition200A4B.iX = (int)pvScratchPosition->fltX;
    recAttackVertexPosition200A4B.iY = (int)pvScratchPosition->fltY;
    recAttackVertexPosition200A4B.iZ = (int)pvScratchPosition->fltZ;

    return &recAttackVertexPosition200A4B;
}
