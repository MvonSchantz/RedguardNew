
#include "redguard.h"
#include "3dlib.h"

#include "3dfx.h"
#include "andyvid.h"
#include "fileio.h"
#include "fxtex.h"
#include "log.h"
#include "main.h"
#include "system.h"
#include "3dobjman.h"
#include "heapman.h"
#include "memory.h"
#include "world.h"
#include "WatcomEmulation.h"

#include <math.h>

// Address: 0x001A4D5C
ResourceObjectBlockRecord *pvCommonResourceObjectBlock;

// Address: 0x001A4D60
ResourceObjectBlockRecord *pvGameResourceObjectBlock1A4D60;

// Address: 0x001A4D64
int iResourceObjectBlockState1A4D64;

// Address: 0x001848E6
char strResourceObjectName1848E6[130];

// Address: 0x00184764
char rgstrResourceArtPath184764[2][130];

// Address: 0x001A4D68
// Address: 0x001A4D6C
char *strResourceArtPath1A4D68 = rgstrResourceArtPath184764[0];
char *strResourceArtPath1A4D6C = rgstrResourceArtPath184764[1];

// Address: 0x001A4D70
int16_t wResourceObjectBlockFlag1A4D70;

// Address: 0x001A4D72
unsigned char **rgpFlatPalette1A4D72;

// Address: 0x001EFC38
int16_t rgwFlatColorCount1EFC38[FLAT_PALETTE_BLOCK_COUNT];

// Address: 0x000B95A5
float *SetIdentityMatrix(float *pvMatrix)
{
    LOG_INCOMPLETE_FUNCTION()

    pvMatrix[0] = 1.0f;
    pvMatrix[1] = 0.0f;
    pvMatrix[2] = 0.0f;
    pvMatrix[3] = 0.0f;
    pvMatrix[4] = 1.0f;
    pvMatrix[5] = 0.0f;
    pvMatrix[6] = 0.0f;
    pvMatrix[7] = 0.0f;
    pvMatrix[8] = 1.0f;

    return pvMatrix;
}

// Address: 0x000B96FF
int RotateMatrixX(float *pvMatrix, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    float fltSin = rgflt3dfxAngleTable2BF9E4[iAngle];
    float fltCos = rgflt3dfxCosTable1A7E00[iAngle];
    float fltRotated;

    fltRotated = pvMatrix[1] * fltCos + pvMatrix[2] * fltSin;
    pvMatrix[2] = pvMatrix[2] * fltCos - pvMatrix[1] * fltSin;
    pvMatrix[1] = fltRotated;

    fltRotated = pvMatrix[4] * fltCos + pvMatrix[5] * fltSin;
    pvMatrix[5] = pvMatrix[5] * fltCos - pvMatrix[4] * fltSin;
    pvMatrix[4] = fltRotated;

    fltRotated = pvMatrix[7] * fltCos + pvMatrix[8] * fltSin;
    pvMatrix[8] = pvMatrix[8] * fltCos - pvMatrix[7] * fltSin;
    pvMatrix[7] = fltRotated;

    return *(int *)&fltRotated;
}

// Address: 0x000B9618
int RotateMatrixY(float *pvMatrix, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    float fltSin = rgflt3dfxAngleTable2BF9E4[iAngle];
    float fltCos = rgflt3dfxCosTable1A7E00[iAngle];
    float fltRotated;

    fltRotated = pvMatrix[0] * fltCos - pvMatrix[2] * fltSin;
    pvMatrix[2] = pvMatrix[2] * fltCos + pvMatrix[0] * fltSin;
    pvMatrix[0] = fltRotated;

    fltRotated = pvMatrix[3] * fltCos - pvMatrix[5] * fltSin;
    pvMatrix[5] = pvMatrix[5] * fltCos + pvMatrix[3] * fltSin;
    pvMatrix[3] = fltRotated;

    fltRotated = pvMatrix[6] * fltCos - pvMatrix[8] * fltSin;
    pvMatrix[8] = pvMatrix[8] * fltCos + pvMatrix[6] * fltSin;
    pvMatrix[6] = fltRotated;

    return *(int *)&fltRotated;
}

// Address: 0x000B97E9
int RotateMatrixZ(float *pvMatrix, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    float fltSin = rgflt3dfxAngleTable2BF9E4[iAngle];
    float fltCos = rgflt3dfxCosTable1A7E00[iAngle];
    float fltRotated;

    fltRotated = pvMatrix[1] * fltSin + pvMatrix[0] * fltCos;
    pvMatrix[1] = pvMatrix[1] * fltCos - pvMatrix[0] * fltSin;
    pvMatrix[0] = fltRotated;

    fltRotated = pvMatrix[3] * fltCos + pvMatrix[4] * fltSin;
    pvMatrix[4] = pvMatrix[4] * fltCos - pvMatrix[3] * fltSin;
    pvMatrix[3] = fltRotated;

    fltRotated = pvMatrix[6] * fltCos + pvMatrix[7] * fltSin;
    pvMatrix[7] = pvMatrix[7] * fltCos - pvMatrix[6] * fltSin;
    pvMatrix[6] = fltRotated;

    return *(int *)&fltRotated;
}

// Address: 0x000B7C03
int DrawAnimationFrame(AnimationRecord *pvAnimation, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceTextureRecord *ptTextureRecord = pvAnimation->pvSubBlock->pvTextureRecordList;

    pvAnimation->fltFrameRate = (float)ptTextureRecord->bObjectFrameCount;
    pvAnimation->iFlags = ptTextureRecord->bObjectFlags;

    return AddAnimationFrame(pvAnimation, iFrame);
}

// Address: 0x000E46AC
// Address: 0x000E46AC
int AddAnimationFrame(AnimationRecord *pvAnimation, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvQueueRecord;
    ResourceSubBlock *pvSubBlock;
    FloatPoint *pQueuePosition;
    FloatPoint recDelta;
    FloatPointXY recExtent;
    int iCrossedPlanes;

    pvQueueRecord = pvAnimation;
    pQueuePosition = &rgrec3dfxDrawQueuePosition2C4254[dw3dfxDrawQueueCount2C2250];

    recDelta.fltX = pvQueueRecord->recPosition.fltX - rec3dfxCameraPosition2CA268.recPosition.fltX;
    recDelta.fltY = pvQueueRecord->recPosition.fltY - rec3dfxCameraPosition2CA268.recPosition.fltY;
    recDelta.fltZ = pvQueueRecord->recPosition.fltZ - rec3dfxCameraPosition2CA268.recPosition.fltZ;

    pQueuePosition->fltX = recDelta.fltY * rgflt3dfxScreenMatrix2C222C[1]
        + recDelta.fltX * rgflt3dfxScreenMatrix2C222C[0]
        + recDelta.fltZ * rgflt3dfxScreenMatrix2C222C[2];
    pQueuePosition->fltY = recDelta.fltY * rgflt3dfxScreenMatrix2C222C[4]
        + recDelta.fltX * rgflt3dfxScreenMatrix2C222C[3]
        + recDelta.fltZ * rgflt3dfxScreenMatrix2C222C[5];
    pQueuePosition->fltZ = recDelta.fltY * rgflt3dfxScreenMatrix2C222C[7]
        + recDelta.fltX * rgflt3dfxScreenMatrix2C222C[6]
        + recDelta.fltZ * rgflt3dfxScreenMatrix2C222C[8];

    pvSubBlock = pvQueueRecord->pvSubBlock;
    recExtent.fltX = pvSubBlock->fRadius * flt3dfxInvScale24AA58;
    recExtent.fltY = pvSubBlock->fRadius * flt3dfxAspect24AA54;

    iCrossedPlanes = CalculateViewFrustumVisibility(&pQueuePosition->fltX, recExtent.fltX, recExtent.fltY, pvSubBlock->fRadius);
    pvQueueRecord->iVisibilityResult80 = iCrossedPlanes;

    if (iCrossedPlanes == -1)
    {
        return 0;
    }

    if (IsAnimationRecordUnsorted(pvQueueRecord) != 0)
    {
        ++dw3dfxUnsortedQueueCount24AA3C;
    }

    pvQueueRecord->pvPositionList = pvSubBlock->pvBlockList[iFrame].pvVertices;
    pvQueueRecord->pvNormalList = pvSubBlock->pvBlockList[iFrame].pvNormals;
    pvQueueRecord->pvNormalSourceList = pvSubBlock->pvUvSlotList + iFrame * pvSubBlock->iFrameRecordCount;

    rg3dfxDrawQueue2C2254[dw3dfxDrawQueueCount2C2250] = pvQueueRecord;

    if ((pvQueueRecord->iFlags & ANIMATION_FLAG_REBUILT_UV_TRIPLES) != 0)
    {
        RebuildAnimationFrameUvFromCamera(pvQueueRecord);
    }

    if ((pvQueueRecord->iFlags & ANIMATION_FLAG_SECOND_MATRIX) != 0)
    {
        pvQueueRecord->pMatrix = &pvQueueRecord->rgfltMatrix50;
    }
    else
    {
        pvQueueRecord->pMatrix = &pvQueueRecord->rgfltMatrix2C;
    }

    ++dw3dfxDrawQueueCount2C2250;

    return 1;
}

// Address: 0x000E1974
void RebuildAnimationFrameUvFromCamera(AnimationRecord *pvAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceSubBlock *pvSubBlock = pvAnimation->pvSubBlock;
    ResourceTextureRecord *pvTextureRecord = pvSubBlock->pvTextureRecordList;
    ResourceUvTriple **pvUvSlot = pvAnimation->pvNormalSourceList;
    const float *rgfltMatrix = pvAnimation->rgfltMatrix2C;

    FloatPoint recEyeVector;
    recEyeVector.fltX = rec3dfxCameraPosition2CA268.recPosition.fltX - pvAnimation->recPosition.fltX;
    recEyeVector.fltY = rec3dfxCameraPosition2CA268.recPosition.fltY - pvAnimation->recPosition.fltY;
    recEyeVector.fltZ = rec3dfxCameraPosition2CA268.recPosition.fltZ - pvAnimation->recPosition.fltZ;
    FloatPoint recCameraVector;
    recCameraVector.fltX = recEyeVector.fltX * rgfltMatrix[0] + recEyeVector.fltY * rgfltMatrix[3] + recEyeVector.fltZ * rgfltMatrix[6];
    recCameraVector.fltY = recEyeVector.fltX * rgfltMatrix[1] + recEyeVector.fltY * rgfltMatrix[4] + recEyeVector.fltZ * rgfltMatrix[7];
    recCameraVector.fltZ = recEyeVector.fltX * rgfltMatrix[2] + recEyeVector.fltY * rgfltMatrix[5] + recEyeVector.fltZ * rgfltMatrix[8];

    for (int iTextureRecord = 0; iTextureRecord < pvSubBlock->iTextureRecordCount; iTextureRecord++)
    {
        int dwTextureRecord = pvTextureRecord->dwTextureRecord;

        if ((dwTextureRecord & 0x80000000) == 0
            && (pvAnimation->iTextureFrame88 == -1 || pvAnimation->iTextureFrame88 == dwTextureRecord))
        {
            ResourceFrameRecord *pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord
                                                                         + TEXTURE_RECORD_HEADER_SIZE);

            for (int iFrame = 0; (int)pvTextureRecord->bFrameCount > iFrame; iFrame++)
            {
                const ResourceVertex *pVertex = &pvAnimation->pvPositionList[pvFrameRecord->dwVertexIndex];
                FloatPoint recVertexDelta;
                recVertexDelta.fltX = pVertex->fltX - recCameraVector.fltX;
                recVertexDelta.fltY = pVertex->fltY - recCameraVector.fltY;
                recVertexDelta.fltZ = pVertex->fltZ - recCameraVector.fltZ;
                float fInvDistance = ReciprocalSqrt(recVertexDelta.fltX * recVertexDelta.fltX + recVertexDelta.fltY * recVertexDelta.fltY + recVertexDelta.fltZ * recVertexDelta.fltZ);
                recVertexDelta.fltX *= fInvDistance;
                recVertexDelta.fltY *= fInvDistance;
                recVertexDelta.fltZ *= fInvDistance;

                const ResourceUvTriple *pNormal = *pvUvSlot;
                float fNormalDot = recVertexDelta.fltX * pNormal->fltU + recVertexDelta.fltY * pNormal->fltV + recVertexDelta.fltZ * pNormal->fltW;
                FloatPoint recReflectVector;
                recReflectVector.fltX = (float)(recVertexDelta.fltX - fNormalDot * 2.0 * pNormal->fltU);
                recReflectVector.fltY = (float)(recVertexDelta.fltY - fNormalDot * 2.0 * pNormal->fltV);
                recReflectVector.fltZ = (float)(recVertexDelta.fltZ - fNormalDot * 2.0 * pNormal->fltW);

                FloatPoint recProjectVector;
                recProjectVector.fltX = recReflectVector.fltX * rgfltMatrix[0] + recReflectVector.fltY * rgfltMatrix[1] + recReflectVector.fltZ * rgfltMatrix[2];
                recProjectVector.fltY = recReflectVector.fltX * rgfltMatrix[3] + recReflectVector.fltY * rgfltMatrix[4] + recReflectVector.fltZ * rgfltMatrix[5];
                recProjectVector.fltZ = recReflectVector.fltX * rgfltMatrix[6] + recReflectVector.fltY * rgfltMatrix[7] + recReflectVector.fltZ * rgfltMatrix[8];
                float fDistanceSquared = recProjectVector.fltX * recProjectVector.fltX + recProjectVector.fltY * recProjectVector.fltY + recProjectVector.fltZ * recProjectVector.fltZ;

                int dwDistanceBits = FloatBits(fDistanceSquared);
                int dwExponent = (dwDistanceBits >> 23) - 127;
                int dwMantissa = dwDistanceBits & THREEDFX_SQRT_MANTISSA_MASK;

                if ((dwExponent & 1) != 0)
                {
                    dwMantissa |= 0x800000;
                }

                short wSqrtExponent = (short)dwExponent;
                float fDistance = FloatFromBits((((wSqrtExponent >> 1) + 127) << 23)
                                                | rgdw3dfxSqrtTable246000[dwMantissa >> 16]);
                float fInvLength = (float)(0.5 / fDistance);
                double fUvScaleU = (double)recProjectVector.fltX * fInvLength + 0.5;
                double fUvScaleV = 0.5 + (double)(-fInvLength) * recProjectVector.fltY;
                float *pfUvPair = pvFrameRecord->pvUvPair;
                pfUvPair[0] = (float)(rec3dfxTextureList2CA2C4.rgRecords[dwTextureRecord].fltScaleS
                                      * ((double)rec3dfxTextureList2CA2C4.rgRecords[dwTextureRecord].dwSourceHeight * fUvScaleU));
                pfUvPair[1] = (float)((double)rec3dfxTextureList2CA2C4.rgRecords[dwTextureRecord].dwSourceWidth * fUvScaleV
                                      * rec3dfxTextureList2CA2C4.rgRecords[dwTextureRecord].fltScaleT);

                pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
                pvUvSlot = pvUvSlot + 1;
            }

            pvTextureRecord = (ResourceTextureRecord *)pvFrameRecord;
        }
        else
        {
            int bFrameCount = pvTextureRecord->bFrameCount;

            pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                       + sizeof(ResourceFrameRecord) * bFrameCount);
            pvUvSlot += bFrameCount;
        }
    }
}

// Address: 0x0006674D
void OpenCommonROB(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseCommonROB();

    iResourceObjectBlockState1A4D64 = 1;

    SetTextScale(1, 1);

    iTextureGroup1A824C = FXTEX_GROUP_ART_LOAD;

    pvCommonResourceObjectBlock = LoadResourceObjectBlock(MakeArtPath(strFileName));

    SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);
}

// Address: 0x0006681E
int CloseCommonROB(void)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "CloseCommonROB Entry");

    if (pvCommonResourceObjectBlock != NULL)
    {
        CloseResourceObjectBlock(pvCommonResourceObjectBlock);
    }

    pvCommonResourceObjectBlock = NULL;

    if (pvGameResourceObjectBlock1A4D60 == NULL)
    {
        iResourceObjectBlockState1A4D64 = 0;
    }

    return Log("GENERAL.LOG", "CloseCommonROB Exit");
}

// Address: 0x0006688B
void CloseResourceObjectBlock(ResourceObjectBlockRecord *pvResourceObjectBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord;

    pvRecord = pvResourceObjectBlock;
    if (wResourceObjectBlockFlag1A4D70 == 0)
    {
        while (pvRecord != NULL)
        {
            if (pvRecord->bHasSubBlock != 0)
            {
                CloseResourceSubBlock(&pvRecord->recSubBlock);
            }
            pvRecord = pvRecord->pNext;
        }
    }

    FreeMemory(pvResourceObjectBlock);
}

#define RESOURCE_RECORD_FILE_HEADER_SIZE 0x50

typedef enum ResourceBlockSpanType
{
    ResourceBlockSpanTextures,
    ResourceBlockSpanVertices,
    ResourceBlockSpanNormals,
    ResourceBlockSpanBlocks,
    ResourceBlockSpanCollisions,
    ResourceBlockSpanTriples,
    ResourceBlockSpanUvSlots
} ResourceBlockSpanType;

typedef struct ResourceBlockSpan
{
    int iFileOffset;
    int iFileSize;
    int iExpandedOffset;
    int iExpandedSize;
    ResourceBlockSpanType eType;
} ResourceBlockSpan;

typedef struct ResourceBlockSpanSlot
{
    int iOffset;
    ResourceBlockSpanType eType;
} ResourceBlockSpanSlot;

#define RESOURCE_BLOCK_SPAN_SLOT_COUNT 7

#define RESOURCE_BLOCK_SPAN_MAX 64

static int MapResourceBlockOffset(const ResourceBlockSpan *ptSpan, char *pvFileRecord, int iSpanOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int iCursor = 0;
    int iExpandedCursor = 0;
    int iFrames;
    int iPoints;

    if (ptSpan->eType == ResourceBlockSpanVertices || ptSpan->eType == ResourceBlockSpanNormals
        || ptSpan->eType == ResourceBlockSpanTriples)
    {
        return iSpanOffset;
    }

    if (ptSpan->eType == ResourceBlockSpanTextures)
    {
        while (iCursor < iSpanOffset)
        {
            iFrames = (unsigned char)pvFileRecord[RESOURCE_RECORD_FILE_HEADER_SIZE + ptSpan->iFileOffset + iCursor];
            if (iSpanOffset < iCursor + TEXTURE_RECORD_HEADER_SIZE)
            {
                return iExpandedCursor + (iSpanOffset - iCursor);
            }
            if (iSpanOffset < iCursor + TEXTURE_RECORD_HEADER_SIZE + FRAME_RECORD_FILE_SIZE * iFrames)
            {
                iPoints = (iSpanOffset - iCursor - TEXTURE_RECORD_HEADER_SIZE) / FRAME_RECORD_FILE_SIZE;
                return iExpandedCursor + TEXTURE_RECORD_HEADER_SIZE
                       + iPoints * (int)sizeof(ResourceFrameRecord)
                       + (iSpanOffset - iCursor - TEXTURE_RECORD_HEADER_SIZE) % FRAME_RECORD_FILE_SIZE;
            }
            iCursor += TEXTURE_RECORD_HEADER_SIZE + FRAME_RECORD_FILE_SIZE * iFrames;
            iExpandedCursor += TEXTURE_RECORD_HEADER_SIZE + (int)sizeof(ResourceFrameRecord) * iFrames;
        }
        return iExpandedCursor;
    }

    if (ptSpan->eType == ResourceBlockSpanCollisions)
    {
        while (iCursor < iSpanOffset)
        {
            iPoints = *(int16_t *)(pvFileRecord + RESOURCE_RECORD_FILE_HEADER_SIZE + ptSpan->iFileOffset + iCursor + 0x10);
            if (iSpanOffset < iCursor + COLLISION_RECORD_FILE_HEADER_SIZE)
            {
                return iExpandedCursor + (iSpanOffset - iCursor);
            }
            if (iSpanOffset < iCursor + COLLISION_RECORD_FILE_HEADER_SIZE + COLLISION_POINT_FILE_SIZE * iPoints)
            {
                iFrames = (iSpanOffset - iCursor - COLLISION_RECORD_FILE_HEADER_SIZE) / COLLISION_POINT_FILE_SIZE;
                iPoints = (iSpanOffset - iCursor - COLLISION_RECORD_FILE_HEADER_SIZE) % COLLISION_POINT_FILE_SIZE;
                return iExpandedCursor + COLLISION_RECORD_FILE_HEADER_SIZE
                       + iFrames * (int)sizeof(CollisionPointRecord)
                       + (iPoints < 4 ? iPoints : iPoints + (int)sizeof(intptr_t) - 4);
            }
            iCursor += COLLISION_RECORD_FILE_HEADER_SIZE + COLLISION_POINT_FILE_SIZE * iPoints;
            iExpandedCursor += COLLISION_RECORD_FILE_HEADER_SIZE + (int)sizeof(CollisionPointRecord) * iPoints;
        }
        return iExpandedCursor;
    }

    if (ptSpan->eType == ResourceBlockSpanBlocks)
    {
        iPoints = iSpanOffset % (int)sizeof(SubBlockRecordFile);
        iSpanOffset = (iSpanOffset / (int)sizeof(SubBlockRecordFile)) * (int)sizeof(SubBlockRecord);
        if (iPoints < 4)
        {
            return iSpanOffset + iPoints;
        }
        if (iPoints < 8)
        {
            return iSpanOffset + (int)offsetof(SubBlockRecord, pvNormals) + (iPoints - 4);
        }
        if (iPoints < 12)
        {
            return iSpanOffset + (int)offsetof(SubBlockRecord, iUnknown008) + (iPoints - 8);
        }
        return iSpanOffset + (int)offsetof(SubBlockRecord, iUnknown00C) + (iPoints - 12);
    }

    return (iSpanOffset / 4) * (int)sizeof(intptr_t) + iSpanOffset % 4;
}

static int RemapResourceBlockOffset(const ResourceBlockSpan *ptSpans, int iSpanCount, char *pvFileBlock, int iFileOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSpan;

    for (iSpan = 0; iSpan < iSpanCount; iSpan++)
    {
        if (iFileOffset >= ptSpans[iSpan].iFileOffset
            && iFileOffset < ptSpans[iSpan].iFileOffset + ptSpans[iSpan].iFileSize)
        {
            return ptSpans[iSpan].iExpandedOffset
                   + MapResourceBlockOffset(&ptSpans[iSpan], pvFileBlock, iFileOffset - ptSpans[iSpan].iFileOffset);
        }
    }

    return iFileOffset;
}

static int BuildResourceBlockSpans(char *pvFileRecord, ResourceBlockSpan *ptSpans, int iMaxSpans)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceSubBlockFile *ptFileHeader = (ResourceSubBlockFile *)(pvFileRecord + RESOURCE_RECORD_FILE_HEADER_SIZE);
    char *pvFileSubBlock = pvFileRecord + RESOURCE_RECORD_FILE_HEADER_SIZE;
    int iSpanCount = 0;
    int iSlot;
    int iSpan;
    int iCursor;
    int iRecords;
    int iPoints;
    int iPointCount;
    int iRegionEnd = *(int *)pvFileRecord - RESOURCE_RECORD_FILE_HEADER_SIZE;

    ResourceBlockSpanSlot rgSlots[RESOURCE_BLOCK_SPAN_SLOT_COUNT] = {
        { ptFileHeader->iTextureRecordListOffset,  ResourceBlockSpanTextures   },
        { ptFileHeader->iVertexListOffset,         ResourceBlockSpanVertices   },
        { ptFileHeader->iNormalListOffset,         ResourceBlockSpanNormals    },
        { ptFileHeader->iBlockListOffset,          ResourceBlockSpanBlocks     },
        { ptFileHeader->iCollisionRecordsOffset,   ResourceBlockSpanCollisions },
        { ptFileHeader->iUvTripleListOffset,       ResourceBlockSpanTriples    },
        { ptFileHeader->iUvSlotListOffset,         ResourceBlockSpanUvSlots    }
    };

    for (iSlot = 0; iSlot < RESOURCE_BLOCK_SPAN_SLOT_COUNT; iSlot++)
    {
        if (rgSlots[iSlot].iOffset == 0)
        {
            continue;
        }
        if (iSpanCount >= iMaxSpans)
        {
            return -1;
        }
        ptSpans[iSpanCount].iFileOffset = rgSlots[iSlot].iOffset;
        ptSpans[iSpanCount].eType = rgSlots[iSlot].eType;
        ++iSpanCount;
    }

    for (iRecords = 0; iRecords < ptFileHeader->iBlockCount && ptFileHeader->iBlockListOffset != 0; iRecords++)
    {
        ResourceBlockSpanSlot rgBlockSlots[2] = {
            { *(int *)(pvFileSubBlock + ptFileHeader->iBlockListOffset
                       + iRecords * (int)sizeof(SubBlockRecordFile)),      ResourceBlockSpanVertices },
            { *(int *)(pvFileSubBlock + ptFileHeader->iBlockListOffset
                       + iRecords * (int)sizeof(SubBlockRecordFile) + 4),  ResourceBlockSpanNormals  }
        };

        for (iSlot = 0; iSlot < 2; iSlot++)
        {
            if (rgBlockSlots[iSlot].iOffset == 0)
            {
                continue;
            }
            for (iSpan = 0; iSpan < iSpanCount; iSpan++)
            {
                if (ptSpans[iSpan].iFileOffset == rgBlockSlots[iSlot].iOffset)
                {
                    break;
                }
            }
            if (iSpan < iSpanCount)
            {
                continue;
            }
            if (iSpanCount >= iMaxSpans)
            {
                return -1;
            }
            ptSpans[iSpanCount].iFileOffset = rgBlockSlots[iSlot].iOffset;
            ptSpans[iSpanCount].eType = rgBlockSlots[iSlot].eType;
            ++iSpanCount;
        }
    }

    for (iSpan = 0; iSpan < iSpanCount; iSpan++)
    {
        for (iSlot = iSpan + 1; iSlot < iSpanCount; iSlot++)
        {
            if (ptSpans[iSlot].iFileOffset < ptSpans[iSpan].iFileOffset)
            {
                ResourceBlockSpan recSwap = ptSpans[iSpan];
                ptSpans[iSpan] = ptSpans[iSlot];
                ptSpans[iSlot] = recSwap;
            }
        }
    }

    for (iSpan = 0; iSpan < iSpanCount; iSpan++)
    {
        ptSpans[iSpan].iFileSize = (iSpan + 1 < iSpanCount) ? ptSpans[iSpan + 1].iFileOffset - ptSpans[iSpan].iFileOffset
                                                             : iRegionEnd - ptSpans[iSpan].iFileOffset;
        ptSpans[iSpan].iExpandedSize = ptSpans[iSpan].iFileSize;

        if (ptSpans[iSpan].eType == ResourceBlockSpanTextures)
        {
            iCursor = ptSpans[iSpan].iFileOffset;
            iPoints = 0;
            for (iRecords = 0; iRecords < ptFileHeader->iTextureRecordCount; iRecords++)
            {
                iPoints += (unsigned char)pvFileRecord[RESOURCE_RECORD_FILE_HEADER_SIZE + iCursor];
                iCursor += TEXTURE_RECORD_HEADER_SIZE + FRAME_RECORD_FILE_SIZE * (unsigned char)pvFileRecord[RESOURCE_RECORD_FILE_HEADER_SIZE + iCursor];
            }
            ptSpans[iSpan].iExpandedSize = TEXTURE_RECORD_HEADER_SIZE * ptFileHeader->iTextureRecordCount
                                           + (int)sizeof(ResourceFrameRecord) * iPoints;
        }
        else if (ptSpans[iSpan].eType == ResourceBlockSpanCollisions)
        {
            iCursor = ptSpans[iSpan].iFileOffset;
            iPoints = 0;
            for (iRecords = 0; iRecords < ptFileHeader->iCollisionRecordCount; iRecords++)
            {
                iPointCount = *(int16_t *)(pvFileRecord + RESOURCE_RECORD_FILE_HEADER_SIZE + iCursor + 0x10);
                iPoints += iPointCount;
                iCursor += COLLISION_RECORD_FILE_HEADER_SIZE + COLLISION_POINT_FILE_SIZE * iPointCount;
            }
            ptSpans[iSpan].iExpandedSize = COLLISION_RECORD_FILE_HEADER_SIZE * ptFileHeader->iCollisionRecordCount
                                           + (int)sizeof(CollisionPointRecord) * iPoints;
        }
        else if (ptSpans[iSpan].eType == ResourceBlockSpanBlocks)
        {
            ptSpans[iSpan].iExpandedSize = ptSpans[iSpan].iFileSize / (int)sizeof(SubBlockRecordFile) * (int)sizeof(SubBlockRecord);
        }
        else if (ptSpans[iSpan].eType == ResourceBlockSpanUvSlots)
        {
            ptSpans[iSpan].iExpandedSize = ptSpans[iSpan].iFileSize / 4 * (int)sizeof(intptr_t);
        }
    }

    iCursor = (int)sizeof(ResourceSubBlock);
    for (iSpan = 0; iSpan < iSpanCount; iSpan++)
    {
        ptSpans[iSpan].iExpandedOffset = iCursor;
        iCursor += ptSpans[iSpan].iExpandedSize;
    }

    return iSpanCount;
}

static char *ExpandResourceObjectBlock(char *pvFileBlock, int iChunkSize, int iRecordCount)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceBlockSpan rgSpans[RESOURCE_BLOCK_SPAN_MAX];
    ResourceSubBlockFile *ptFileHeader;
    ResourceSubBlock *ptExpandedHeader;
    char *pvExpandedBlock = NULL;
    char *pvFileRecord;
    char *pvExpandedRecord;
    char *pvFileSubBlock;
    char *pvExpandedSubBlock;
    char *pvFileData;
    char *pvExpandedData;
    int iExpandedChunkSize = 0;
    int iPass;
    int iRecord;
    int iSpan;
    int iSpanCount;
    int iRecordSize;
    int iExpandedRecordSize;
    int iTexture;
    int iFrame;
    int iCollision;
    int iPoint;
    int iBlock;
    int iSlot;
    int iPoints;

    for (iPass = 0; iPass < 2; iPass++)
    {
        pvFileRecord = pvFileBlock;
        pvExpandedRecord = pvExpandedBlock;

        for (iRecord = 0; iRecord < iRecordCount; iRecord++)
        {
            if (pvFileRecord + RESOURCE_RECORD_FILE_HEADER_SIZE > pvFileBlock + iChunkSize)
            {
                return NULL;
            }

            iRecordSize = *(int *)pvFileRecord;
            if (iRecordSize <= 0)
            {
                return NULL;
            }

            iSpanCount = 0;
            iExpandedRecordSize = (int)sizeof(ResourceObjectBlockRecord) - (int)sizeof(ResourceSubBlock);
            if (*(int *)(pvFileRecord + 0x4C) != 0)
            {
                iExpandedRecordSize += (int)sizeof(ResourceSubBlock);
                iSpanCount = BuildResourceBlockSpans(pvFileRecord, rgSpans, RESOURCE_BLOCK_SPAN_MAX);
                if (iSpanCount < 0)
                {
                    return NULL;
                }
                for (iSpan = 0; iSpan < iSpanCount; iSpan++)
                {
                    iExpandedRecordSize += rgSpans[iSpan].iExpandedSize;
                }
            }

            if (iPass == 0)
            {
                iExpandedChunkSize += iExpandedRecordSize;
            }
            else
            {
                if (pvExpandedRecord == NULL)
                {
                    return NULL;
                }

                *(intptr_t *)pvExpandedRecord = iExpandedRecordSize;
                memcpy(pvExpandedRecord + offsetof(ResourceObjectBlockRecord, strName),
                       pvFileRecord + 4, RESOURCE_RECORD_FILE_HEADER_SIZE - 4);

                if (iSpanCount > 0)
                {
                    pvFileSubBlock = pvFileRecord + RESOURCE_RECORD_FILE_HEADER_SIZE;
                    pvExpandedSubBlock = pvExpandedRecord + offsetof(ResourceObjectBlockRecord, recSubBlock);
                    ptFileHeader = (ResourceSubBlockFile *)pvFileSubBlock;
                    ptExpandedHeader = (ResourceSubBlock *)pvExpandedSubBlock;

                    ptExpandedHeader->bUnknown000 = ptFileHeader->bUnknown000;
                    ptExpandedHeader->bType = ptFileHeader->bType;
                    ptExpandedHeader->bUnknown02 = ptFileHeader->bUnknown02;
                    ptExpandedHeader->bUnknown03 = ptFileHeader->bUnknown03;
                    ptExpandedHeader->iVertexCount = ptFileHeader->iVertexCount;
                    ptExpandedHeader->iTextureRecordCount = ptFileHeader->iTextureRecordCount;
                    *(int *)&ptExpandedHeader->fRadius = ptFileHeader->iRadius;
                    ptExpandedHeader->iBlockCount = ptFileHeader->iBlockCount;
                    ptExpandedHeader->iAllocatedSize = ptFileHeader->iAllocatedSize;
                    ptExpandedHeader->iCollisionRecordCount = ptFileHeader->iCollisionRecordCount;
                    ptExpandedHeader->iFrameRecordCount = ptFileHeader->iFrameRecordCount;

                    ptExpandedHeader->pvBlockList = (SubBlockRecord *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iBlockListOffset);
                    ptExpandedHeader->pvCollisionRecords = (CollisionRecord *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iCollisionRecordsOffset);
                    ptExpandedHeader->pvUvPairList = (float *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iUvPairListOffset);
                    ptExpandedHeader->pvUvSlotList = (ResourceUvTriple **)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iUvSlotListOffset);
                    ptExpandedHeader->pvUvTripleList = (ResourceUvTriple *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iUvTripleListOffset);
                    ptExpandedHeader->pvVertexList = (ResourceVertex *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iVertexListOffset);
                    ptExpandedHeader->pvNormalList = (ResourceNormal *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iNormalListOffset);
                    ptExpandedHeader->pvTextureRecordList = (ResourceTextureRecord *)(intptr_t)RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, ptFileHeader->iTextureRecordListOffset);

                    for (iSpan = 0; iSpan < iSpanCount; iSpan++)
                    {
                        pvFileData = pvFileSubBlock + rgSpans[iSpan].iFileOffset;
                        pvExpandedData = pvExpandedSubBlock + rgSpans[iSpan].iExpandedOffset;

                        if (rgSpans[iSpan].eType == ResourceBlockSpanVertices
                            || rgSpans[iSpan].eType == ResourceBlockSpanNormals
                            || rgSpans[iSpan].eType == ResourceBlockSpanTriples)
                        {
                            memcpy(pvExpandedData, pvFileData, rgSpans[iSpan].iFileSize);
                        }
                        else if (rgSpans[iSpan].eType == ResourceBlockSpanTextures)
                        {
                            for (iTexture = 0; iTexture < ptFileHeader->iTextureRecordCount; iTexture++)
                            {
                                memcpy(pvExpandedData, pvFileData, TEXTURE_RECORD_HEADER_SIZE);
                                iPoints = (unsigned char)pvFileData[0];
                                for (iFrame = 0; iFrame < iPoints; iFrame++)
                                {
                                    memcpy(pvExpandedData + TEXTURE_RECORD_HEADER_SIZE
                                           + iFrame * (int)sizeof(ResourceFrameRecord), pvFileData + TEXTURE_RECORD_HEADER_SIZE
                                           + iFrame * FRAME_RECORD_FILE_SIZE, FRAME_RECORD_FILE_SIZE);
                                    memset(pvExpandedData + TEXTURE_RECORD_HEADER_SIZE
                                           + iFrame * (int)sizeof(ResourceFrameRecord) + FRAME_RECORD_FILE_SIZE, 0,
                                           (size_t)((int)sizeof(ResourceFrameRecord) - FRAME_RECORD_FILE_SIZE));
                                }
                                pvFileData += TEXTURE_RECORD_HEADER_SIZE + FRAME_RECORD_FILE_SIZE * iPoints;
                                pvExpandedData += TEXTURE_RECORD_HEADER_SIZE + (int)sizeof(ResourceFrameRecord) * iPoints;
                            }
                        }
                        else if (rgSpans[iSpan].eType == ResourceBlockSpanCollisions)
                        {
                            for (iCollision = 0; iCollision < ptFileHeader->iCollisionRecordCount; iCollision++)
                            {
                                memcpy(pvExpandedData, pvFileData, COLLISION_RECORD_FILE_HEADER_SIZE);
                                iPoints = *(int16_t *)(pvFileData + 0x10);
                                for (iPoint = 0; iPoint < iPoints; iPoint++)
                                {
                                    *(intptr_t *)(pvExpandedData + COLLISION_RECORD_FILE_HEADER_SIZE
                                                  + iPoint * (int)sizeof(CollisionPointRecord))
                                        = RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord,
                                                                   *(int *)(pvFileData + COLLISION_RECORD_FILE_HEADER_SIZE
                                                                      + iPoint * COLLISION_POINT_FILE_SIZE));
                                    *(int16_t *)(pvExpandedData + COLLISION_RECORD_FILE_HEADER_SIZE
                                                 + iPoint * (int)sizeof(CollisionPointRecord)
                                                 + offsetof(CollisionPointRecord, iUnknown004))
                                        = *(int16_t *)(pvFileData + COLLISION_RECORD_FILE_HEADER_SIZE
                                                       + iPoint * COLLISION_POINT_FILE_SIZE + 4);
                                }
                                pvFileData += COLLISION_RECORD_FILE_HEADER_SIZE + COLLISION_POINT_FILE_SIZE * iPoints;
                                pvExpandedData += COLLISION_RECORD_FILE_HEADER_SIZE + (int)sizeof(CollisionPointRecord) * iPoints;
                            }
                        }
                        else if (rgSpans[iSpan].eType == ResourceBlockSpanBlocks)
                        {
                            for (iBlock = 0; iBlock < ptFileHeader->iBlockCount; iBlock++)
                            {
                                *(intptr_t *)(pvExpandedData + iBlock * (int)sizeof(SubBlockRecord))
                                    = RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, *(int *)(pvFileData + iBlock * (int)sizeof(SubBlockRecordFile)));
                                *(intptr_t *)(pvExpandedData + iBlock * (int)sizeof(SubBlockRecord)
                                             + offsetof(SubBlockRecord, pvNormals))
                                    = RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, *(int *)(pvFileData + iBlock * (int)sizeof(SubBlockRecordFile) + 4));
                                memcpy(pvExpandedData + iBlock * (int)sizeof(SubBlockRecord)
                                       + offsetof(SubBlockRecord, iUnknown008),
                                       pvFileData + iBlock * (int)sizeof(SubBlockRecordFile) + 8, 2 * sizeof(int));
                            }
                        }
                        else
                        {
                            for (iSlot = 0; iSlot < rgSpans[iSpan].iFileSize / 4; iSlot++)
                            {
                                *(intptr_t *)(pvExpandedData + iSlot * (int)sizeof(intptr_t))
                                    = RemapResourceBlockOffset(rgSpans, iSpanCount, pvFileRecord, *(int *)(pvFileData + iSlot * 4));
                            }
                        }
                    }
                }
            }

            pvFileRecord += iRecordSize;
            pvExpandedRecord += iExpandedRecordSize;
        }

        if (iPass == 0)
        {
            pvExpandedBlock = AllocateMemory(iExpandedChunkSize);
            if (pvExpandedBlock == NULL)
            {
                return NULL;
            }
        }
    }

    return pvExpandedBlock;
}

// Address: 0x00066C56
// Address: 0x00066C56
ResourceObjectBlockRecord *LoadResourceObjectBlock(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    char *pvBlock;
    char *pvExpandedBlock;
    ResourceObjectBlockRecord *pvBlockHead;
    ResourceObjectBlockRecord *pvRecord;
    ResourceObjectBlockRecord *pvLastRecord;
    ResourceSubBlock *pvSubBlock;
    intptr_t iRecordSize;
    int iRecordCount;
    int iChunkSize;
    int iTotalSteps;
    int iCurrentStep;

    Log("GENERAL.LOG", "OpenROB( %s ) Entry.", strFileName);

    SetResourceObjectName(strFileName);

    file = fopenRedguard(strFileName, "rb");

    if (file == NULL)
    {
        Log("GENERAL.LOG", "ERROR: OpenROB( %s ) Opening file.", strFileName);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dlib.c");
        SysExit(197);
        return NULL;
    }

    if (FindChunkSize("OARC", file) == 0)
    {
        Log("GENERAL.LOG", "ERROR: OpenROB( %s ) Finding OARC chunk.", strFileName);
        CloseFile(file);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dlib.c");
        SysExit(197);
        return NULL;
    }

    iRecordCount = ReadFileInt(file);
    rewind(file);

    iChunkSize = FindChunkSize("OARD", file);

    if (iChunkSize == 0)
    {
        Log("GENERAL.LOG", "ERROR: OpenROB( %s ) Finding OARD chunk.", strFileName);
        CloseFile(file);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dlib.c");
        SysExit(198);
        return NULL;
    }

    pvBlock = AllocateMemory(iChunkSize);
    pvBlockHead = (ResourceObjectBlockRecord *)pvBlock;

    if (pvBlock == NULL)
    {
        Log("GENERAL.LOG", "ERROR: OpenROB( %s ) Allocating memory. (Make sure you are running from the Redguard launcher.", strFileName);
        CloseFile(file);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dlib.c");
        SysExit(2);
        return NULL;
    }

    ReadBlockWithProgress(4, pvBlock, file, iChunkSize);
    CloseFile(file);

    pvExpandedBlock = ExpandResourceObjectBlock(pvBlock, iChunkSize, iRecordCount);
    FreeMemory(pvBlock);
    pvBlock = pvExpandedBlock;
    pvBlockHead = (ResourceObjectBlockRecord *)pvBlock;

    if (pvBlock == NULL)
    {
        Log("GENERAL.LOG", "ERROR: OpenROB( %s ) Allocating memory. (Make sure you are running from the Redguard launcher.", strFileName);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dlib.c");
        SysExit(2);
        return NULL;
    }

    pvRecord = pvBlockHead;
    pvLastRecord = pvBlockHead;
    iTotalSteps = 4 * iRecordCount;
    iCurrentStep = iRecordCount;

    while (--iRecordCount != -1)
    {
        iRecordSize = (intptr_t)pvRecord->pNext;

        Log("GENERAL.LOG", "OpenROB( %s ) Processing %s", strFileName, pvRecord->strName);
        ++iCurrentStep;
        DrawLoadingBar(iTotalSteps, iCurrentStep);

        if (wResourceObjectBlockFlag1A4D70 == 0 && pvRecord->bHasSubBlock != 0)
        {
            pvSubBlock = &pvRecord->recSubBlock;
            OpenResourceSubBlock(pvSubBlock);

            if (pvRecord->bObjectFrameCount != 0 && pvRecord->bObjectFrameCount < 0xFE)
            {
                pvSubBlock->pvTextureRecordList->bObjectFrameCount = pvRecord->bObjectFrameCount;
            }
            else
            {
                pvSubBlock->pvTextureRecordList->bObjectFrameCount = 0xFF;
            }
            pvSubBlock->pvTextureRecordList->bObjectFlags = pvRecord->bObjectFlags;

            if ((pvRecord->bObjectFlags & 2) != 0)
            {
                SetChromakeyValuesFromSubBlock(pvSubBlock);
            }
        }

        pvBlock = &pvBlock[iRecordSize];
        pvRecord->pNext = (ResourceObjectBlockRecord *)pvBlock;
        pvLastRecord = pvRecord;
        pvRecord = pvRecord->pNext;
    }

    pvLastRecord->pNext = NULL;

    Log("GENERAL.LOG", "OpenROB( %s ) Exit.", strFileName);

    return pvBlockHead;
}

// Address: 0x00066F86
// Address: 0x00066F86
char *ReadBlockWithProgress(int iBarDivisions, char *pvBuffer, FILE *file, int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvStart = pvBuffer;
    int iTotalSteps;
    int iCurrentStep;

    if (iBarDivisions < 1)
    {
        iBarDivisions = 1;
    }

    iTotalSteps = iBarDivisions * iSize;
    iCurrentStep = 0;

    while (iSize >= 0xFFFF)
    {
        DrawLoadingBar(iTotalSteps, iCurrentStep);
        iCurrentStep += 0xFFFF;

        if (fread(pvBuffer, 0xFFFF, 1, file) != 1)
        {
            return NULL;
        }

        iSize -= 0xFFFF;
        pvBuffer += 0xFFFF;
    }

    if (iSize != 0 && fread(pvBuffer, (size_t)iSize, 1, file) != 1)
    {
        return NULL;
    }

    if (iBarDivisions > 1)
    {
        iCurrentStep = iTotalSteps / iBarDivisions;
    }
    else
    {
        iCurrentStep = iTotalSteps;
    }

    DrawLoadingBar(iTotalSteps, iCurrentStep);

    return pvStart;
}

// Address: 0x00066712
// Address: 0x00066712
void OpenGameROB(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseGameROB();

    iResourceObjectBlockState1A4D64 = 1;

    pvGameResourceObjectBlock1A4D60 = LoadResourceObjectBlock(MakeArtPath(strFileName));
}

// Address: 0x000667B1
void CloseGameROB()
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "CloseGameROB Entry");

    if (pvGameResourceObjectBlock1A4D60 != NULL)
    {
        CloseResourceObjectBlock(pvGameResourceObjectBlock1A4D60);
    }

    pvGameResourceObjectBlock1A4D60 = NULL;

    if (pvCommonResourceObjectBlock == NULL)
    {
        iResourceObjectBlockState1A4D64 = 0;
    }

    Log("GENERAL.LOG", "CloseGameROB Exit");
}

// Address: 0x000E0C64
// Address: 0x000E0C64
void OpenResourceSubBlock(ResourceSubBlock *pvSubBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceTextureRecord *pvTextureRecord;
    ResourceTextureRecord *pvWalkTextureRecord;
    ResourceFrameRecord *pvFrameRecord;
    ResourceFrameRecord *pvWalkFrameRecord;
    SubBlockRecord *pvBlock;
    CollisionRecord *pvCollisionRecord;
    CollisionPointRecord *pvCollisionPoint;
    float *pfUvPair;
    ResourceUvTriple *pUvTriple;
    ResourceVertex *pVertex;
    ResourceNormal *pNormal;
    ResourceNormal *pWalkNormal;
    ResourceVertex *pFirstVertex;
    ResourceVertex *pSecondVertex;
    ResourceFixedTriple *pFixedVertex;
    ResourceFixedTriple *pFixedNormal;
    float *pfHeader;
    ResourceUvTriple **piUvSlot;
    ResourceUvTriple **piWalkSlot;
    int iFrameRecordCount;
    int iCollisionType;
    int iTexture;
    int iFirstIndex;
    int iSecondIndex;
    int iWalkSlotOffset;
    int iLength;
    int iBlock;
    int iRecord;
    int iFrame;
    int iWalkRecord;
    int iWalkFrame;
    int i;
    ResourceVertex recEdge;
    ResourceVertex recSecondEdge;
    float fltScale;

    pvSubBlock->fRadius = (float)(*(int *)&pvSubBlock->fRadius * 0.00390625);
    pvSubBlock->iAllocatedSize = 0;
    pvSubBlock->pvBlockList = (SubBlockRecord *)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvBlockList);
    iCollisionType = pvSubBlock->bType > 0x33;
    if (pvSubBlock->iBlockCount == 0)
    {
        pvSubBlock->pvBlockList = (SubBlockRecord *)AllocateMemory(sizeof(SubBlockRecord));
        pvSubBlock->iAllocatedSize += sizeof(SubBlockRecord);
        if (pvSubBlock->pvBlockList == NULL)
        {
            return;
        }
        pvSubBlock->pvBlockList->pvVertices = pvSubBlock->pvVertexList;
        pvSubBlock->pvBlockList->pvNormals = pvSubBlock->pvNormalList;
        pvSubBlock->pvBlockList->iUnknown008 = 0;
        pvSubBlock->pvBlockList->iUnknown00C = 0;
        pvSubBlock->iBlockCount = 1;
    }
    if (pvSubBlock->pvCollisionRecords != NULL)
    {
        pvSubBlock->pvCollisionRecords = (CollisionRecord *)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvCollisionRecords);
    }
    if (pvSubBlock->pvVertexList != NULL)
    {
        pvSubBlock->pvVertexList = (ResourceVertex *)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvVertexList);
    }
    if (pvSubBlock->pvNormalList != NULL)
    {
        pvSubBlock->pvNormalList = (ResourceNormal *)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvNormalList);
    }
    if (pvSubBlock->pvTextureRecordList != NULL)
    {
        pvSubBlock->pvTextureRecordList = (ResourceTextureRecord *)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvTextureRecordList);
    }
    for (iBlock = 0, pvBlock = pvSubBlock->pvBlockList; iBlock < pvSubBlock->iBlockCount; iBlock++, pvBlock = (SubBlockRecord *)((char *)pvBlock + sizeof(SubBlockRecord)))
    {
        pvBlock->pvVertices = (ResourceVertex *)((char *)pvBlock->pvVertices + (intptr_t)pvSubBlock);
        pvBlock->pvNormals = (ResourceNormal *)((char *)pvBlock->pvNormals + (intptr_t)pvSubBlock);
        pVertex = pvBlock->pvVertices;
        pFixedVertex = (ResourceFixedTriple *)pvBlock->pvVertices;
        for (i = 0; i < pvSubBlock->iVertexCount; i++)
        {
            pVertex->fltX = (float)(pFixedVertex->iX * 0.00390625);
            pVertex->fltY = (float)(pFixedVertex->iY * 0.00390625);
            pVertex->fltZ = (float)(pFixedVertex->iZ * 0.00390625);
            pVertex++;
            pFixedVertex++;
        }
    }

    iFrameRecordCount = 0;
    if (iCollisionType != 0)
    {
        iFrameRecordCount = pvSubBlock->iFrameRecordCount;
    }
    else if (pvSubBlock->iTextureRecordCount > 0)
    {
        pvTextureRecord = pvSubBlock->pvTextureRecordList;
        for (iRecord = 0; iRecord < pvSubBlock->iTextureRecordCount; iRecord++)
        {
            pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + 10);
            for (iFrame = 0; iFrame < pvTextureRecord->bFrameCount; iFrame++)
            {
                pvFrameRecord->dwVertexIndex /= 12;
                pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
                ++iFrameRecordCount;
            }
            pvTextureRecord = (ResourceTextureRecord *)pvFrameRecord;
        }
    }

    for (iBlock = 0, pvBlock = pvSubBlock->pvBlockList; iBlock < pvSubBlock->iBlockCount; iBlock++, pvBlock = (SubBlockRecord *)((char *)pvBlock + sizeof(SubBlockRecord)))
    {
        pvTextureRecord = pvSubBlock->pvTextureRecordList;
        pVertex = pvBlock->pvVertices;
        if (iCollisionType != 0)
        {
            pNormal = pvBlock->pvNormals;
            pFixedNormal = (ResourceFixedTriple *)pvBlock->pvNormals;
            for (iRecord = 0; iRecord < pvSubBlock->iTextureRecordCount; iRecord++)
            {
                pNormal->fltX = (float)(pFixedNormal->iX * 0.00390625);
                pNormal->fltY = (float)(pFixedNormal->iY * 0.00390625);
                pNormal->fltZ = (float)(pFixedNormal->iZ * 0.00390625);
                pNormal++;
                pFixedNormal++;
            }
        }
        else if (pvSubBlock->iTextureRecordCount > 0)
        {
            pNormal = pvBlock->pvNormals;
            for (iRecord = 0; iRecord < pvSubBlock->iTextureRecordCount; iRecord++)
            {
                pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + 10);
                iFirstIndex = pvFrameRecord[1].dwVertexIndex;
                iSecondIndex = pvFrameRecord[0].dwVertexIndex;
                pFirstVertex = &pVertex[iFirstIndex];
                pSecondVertex = &pVertex[iSecondIndex];
                recEdge.fltX = pFirstVertex->fltX - pSecondVertex->fltX;
                recEdge.fltY = pFirstVertex->fltY - pSecondVertex->fltY;
                recEdge.fltZ = pFirstVertex->fltZ - pSecondVertex->fltZ;
                iSecondIndex = pvFrameRecord[2].dwVertexIndex;
                pSecondVertex = &pVertex[iSecondIndex];
                recSecondEdge.fltX = pSecondVertex->fltX - pFirstVertex->fltX;
                recSecondEdge.fltY = pSecondVertex->fltY - pFirstVertex->fltY;
                recSecondEdge.fltZ = pSecondVertex->fltZ - pFirstVertex->fltZ;
                pNormal->fltX = recEdge.fltY * recSecondEdge.fltZ - recSecondEdge.fltY * recEdge.fltZ;
                pNormal->fltY = recSecondEdge.fltX * recEdge.fltZ - recEdge.fltX * recSecondEdge.fltZ;
                pNormal->fltZ = recEdge.fltX * recSecondEdge.fltY - recSecondEdge.fltX * recEdge.fltY;
                fltScale = (float)(1.0 / sqrt(pNormal->fltX * pNormal->fltX + pNormal->fltY * pNormal->fltY + pNormal->fltZ * pNormal->fltZ));
                pNormal->fltX *= fltScale;
                pNormal->fltY *= fltScale;
                pNormal->fltZ *= fltScale;
                pNormal++;
                pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                           + sizeof(ResourceFrameRecord) * pvTextureRecord->bFrameCount);
            }
        }
    }

    pvSubBlock->pvUvPairList = (float *)AllocateMemory(8 * iFrameRecordCount);
    pvSubBlock->iAllocatedSize += 8 * iFrameRecordCount;
    if (pvSubBlock->pvUvPairList == NULL)
    {
        return;
    }

    pvTextureRecord = pvSubBlock->pvTextureRecordList;
    pfUvPair = pvSubBlock->pvUvPairList;
    for (iRecord = 0; iRecord < pvSubBlock->iTextureRecordCount; iRecord++)
    {
        pvTextureRecord->bFadeAmount *= 4;
        if ((pvTextureRecord->dwTextureRecord & 0xFFF00000) == 0xFFF00000)
        {
            if (dwTextureFlags3311A8 != 0 || (pvTextureRecord->dwTextureRecord & 0xFFFF) == 0xFFFF)
            {
                pvTextureRecord->dwTextureRecord = ((pvTextureRecord->dwTextureRecord & 0x8F00) >> 8 << 16)
                                                  | ((pvTextureRecord->dwTextureRecord & 0x7C0) >> 3 << 8)
                                                  | ((pvTextureRecord->dwTextureRecord & 0x3E) << 2)
                                                  | 0x80000000;
            }
            else
            {
                pvTextureRecord->dwTextureRecord = rgPaletteBlocks226BE4[i3dfxPalette24AA68].rgDwords[((pvTextureRecord->dwTextureRecord & 0xFF00) >> 8) + 1] | 0x80000000;
            }
        }
        else
        {
            iTexture = AcquireTexture(pvTextureRecord->dwTextureRecord, 0);
            if (iTexture != -1)
            {
                pvTextureRecord->dwTextureRecord = iTexture;
                pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + 10);
                pfUvPair[0] = (float)(pvFrameRecord->iUOffset * 0.0625);
                pfUvPair[1] = (float)(pvFrameRecord->iVOffset * 0.0625);
                pvFrameRecord->pvUvPair = pfUvPair;
                for (iFrame = 1; ; ++iFrame)
                {
                    pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
                    if (iFrame >= pvTextureRecord->bFrameCount)
                    {
                        break;
                    }
                    pfUvPair[2] = pfUvPair[0];
                    pfUvPair[3] = pfUvPair[1];
                    pfUvPair[0] = rec3dfxTextureList2CA2C4.rgRecords[iTexture].fltScaleS * pfUvPair[0];
                    pfUvPair[1] = rec3dfxTextureList2CA2C4.rgRecords[iTexture].fltScaleT * pfUvPair[1];
                    pfUvPair[2] = (float)(pvFrameRecord->iUOffset * 0.0625 + pfUvPair[2]);
                    pfUvPair[3] = (float)(pvFrameRecord->iVOffset * 0.0625 + pfUvPair[3]);
                    pfUvPair += 2;
                    pvFrameRecord->pvUvPair = pfUvPair;
                }
                pfUvPair[0] = rec3dfxTextureList2CA2C4.rgRecords[iTexture].fltScaleS * pfUvPair[0];
                pfUvPair[1] = rec3dfxTextureList2CA2C4.rgRecords[iTexture].fltScaleT * pfUvPair[1];
                pfUvPair += 2;
                pvTextureRecord = (ResourceTextureRecord *)pvFrameRecord;
                continue;
            }
            pvTextureRecord->dwTextureRecord = 0x80FF0000;
        }
        pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + 10);
        for (iFrame = 0; iFrame < pvTextureRecord->bFrameCount; iFrame++)
        {
            pfUvPair[0] = (float)((double)iFrame * 16.0);
            pfUvPair[1] = (float)((double)iFrame * 16.0);
            pvFrameRecord->pvUvPair = pfUvPair;
            pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
            pfUvPair += 2;
        }
        pvTextureRecord = (ResourceTextureRecord *)pvFrameRecord;
    }

    if (pvSubBlock->bType == 53)
    {
        if (pvSubBlock->iCollisionRecordCount != 0)
        {
            pvCollisionRecord = pvSubBlock->pvCollisionRecords;
            for (i = 0; i < pvSubBlock->iCollisionRecordCount; i++)
            {
                pfHeader = (float *)pvCollisionRecord;
                pfHeader[0] = (float)(pvCollisionRecord->iUnknown000 * 0.00390625);
                pfHeader[1] = (float)(pvCollisionRecord->iUnknown004 * 0.00390625);
                pfHeader[2] = (float)(pvCollisionRecord->iUnknown008 * 0.00390625);
                pfHeader[3] = (float)(pvCollisionRecord->iUnknown00C * 0.00390625);
                pvCollisionPoint = (CollisionPointRecord *)((char *)pvCollisionRecord + 30);
                for (iFrame = 0; iFrame < pvCollisionRecord->iPointCount; iFrame++)
                {
                    pvCollisionPoint->iUnknown004 = pvCollisionPoint->iUnknown004 / 4;
                    pvCollisionPoint->pvUnknown000 = (char *)pvSubBlock + (intptr_t)pvCollisionPoint->pvUnknown000;
                    pvCollisionPoint = (CollisionPointRecord *)((char *)pvCollisionPoint + sizeof(CollisionPointRecord));
                }
                pvCollisionRecord = (CollisionRecord *)pvCollisionPoint;
            }
        }
        else
        {
            printf("Warning: No collision data on object %s!\n", strResourceObjectName1A7F04);
            pvSubBlock->pvCollisionRecords = NULL;
        }
    }
    else
    {
        pvSubBlock->pvCollisionRecords = NULL;
        pvSubBlock->iCollisionRecordCount = 0;
    }

    if (pvSubBlock->pvUvTripleList != NULL)
    {
        pvSubBlock->pvUvSlotList = (ResourceUvTriple **)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvUvSlotList);
        pvSubBlock->pvUvTripleList = (ResourceUvTriple *)((char *)pvSubBlock + (intptr_t)pvSubBlock->pvUvTripleList);
        piUvSlot = pvSubBlock->pvUvSlotList;
        for (i = pvSubBlock->iBlockCount * pvSubBlock->iFrameRecordCount; --i != -1;)
        {
            *piUvSlot = (ResourceUvTriple *)((char *)pvSubBlock + (intptr_t)*piUvSlot);
            ++piUvSlot;
        }
    }
    else
    {
        iLength = (int)((sizeof(ResourceUvTriple) + sizeof(ResourceUvTriple *)) * pvSubBlock->iBlockCount * iFrameRecordCount);
        pvSubBlock->pvUvTripleList = (ResourceUvTriple *)AllocateMemory(iLength);
        if (pvSubBlock->pvUvTripleList == NULL)
        {
            return;
        }
        pvSubBlock->iAllocatedSize += iLength;
        pvSubBlock->pvUvSlotList = (ResourceUvTriple **)(pvSubBlock->pvUvTripleList + pvSubBlock->iBlockCount * iFrameRecordCount);
        memset(pvSubBlock->pvUvSlotList, 0, sizeof(ResourceUvTriple *) * pvSubBlock->iBlockCount * iFrameRecordCount);

        piUvSlot = pvSubBlock->pvUvSlotList;
        pUvTriple = pvSubBlock->pvUvTripleList;
        iWalkSlotOffset = 0;
        for (iBlock = 0; iBlock < pvSubBlock->iBlockCount; iBlock++)
        {
            pvBlock = (SubBlockRecord *)((char *)pvSubBlock->pvBlockList + iBlock * sizeof(SubBlockRecord));
            pNormal = pvBlock->pvNormals;
            pvTextureRecord = pvSubBlock->pvTextureRecordList;
            for (iRecord = 0; iRecord < pvSubBlock->iTextureRecordCount; iRecord++)
            {
                pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + 10);
                for (iFrame = 0; iFrame < pvTextureRecord->bFrameCount; iFrame++)
                {
                    if (piUvSlot[0] == NULL)
                    {
                        piUvSlot[0] = pUvTriple;
                        pUvTriple->fltU = pNormal->fltX;
                        pUvTriple->fltV = pNormal->fltY;
                        pUvTriple->fltW = pNormal->fltZ;
                        pWalkNormal = pvBlock->pvNormals;
                        pvWalkTextureRecord = pvSubBlock->pvTextureRecordList;
                        piWalkSlot = (ResourceUvTriple **)((char *)pvSubBlock->pvUvSlotList + iWalkSlotOffset);
                        for (iWalkRecord = 0; iWalkRecord < pvSubBlock->iTextureRecordCount; iWalkRecord++)
                        {
                            pvWalkFrameRecord = (ResourceFrameRecord *)((char *)pvWalkTextureRecord + 10);
                            if (iWalkRecord == iRecord)
                            {
                                pvWalkFrameRecord = (ResourceFrameRecord *)((char *)pvWalkFrameRecord
                                                                           + sizeof(ResourceFrameRecord) * pvWalkTextureRecord->bFrameCount);
                                piWalkSlot += pvWalkTextureRecord->bFrameCount;
                            }
                            else
                            {
                                for (iWalkFrame = 0; iWalkFrame < pvWalkTextureRecord->bFrameCount; iWalkFrame++)
                                {
                                    if (pvFrameRecord->dwVertexIndex != pvWalkFrameRecord->dwVertexIndex
                                        || piWalkSlot[0] != NULL
                                        || pNormal->fltX * pWalkNormal->fltX
                                               + pNormal->fltY * pWalkNormal->fltY
                                               + pNormal->fltZ * pWalkNormal->fltZ < flt3dfxDrawValue24AA6C)
                                    {
                                        ++piWalkSlot;
                                        pvWalkFrameRecord = (ResourceFrameRecord *)((char *)pvWalkFrameRecord + sizeof(ResourceFrameRecord));
                                    }
                                    else
                                    {
                                        piWalkSlot[0] = pUvTriple;
                                        pUvTriple->fltU += pWalkNormal->fltX;
                                        pUvTriple->fltV += pWalkNormal->fltY;
                                        pUvTriple->fltW += pWalkNormal->fltZ;
                                        ++piWalkSlot;
                                        pvWalkFrameRecord = (ResourceFrameRecord *)((char *)pvWalkFrameRecord + sizeof(ResourceFrameRecord));
                                    }
                                }
                            }
                            pvWalkTextureRecord = (ResourceTextureRecord *)pvWalkFrameRecord;
                            pWalkNormal++;
                        }
                        fltScale = (float)(1.0 / sqrt(pUvTriple->fltU * pUvTriple->fltU
                                                      + pUvTriple->fltV * pUvTriple->fltV
                                                      + pUvTriple->fltW * pUvTriple->fltW));
                        pUvTriple->fltU *= fltScale;
                        pUvTriple->fltV *= fltScale;
                        pUvTriple->fltW *= fltScale;
                        pUvTriple++;
                    }
                    ++piUvSlot;
                    pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
                }
                pvTextureRecord = (ResourceTextureRecord *)pvFrameRecord;
                pNormal++;
            }
            iWalkSlotOffset += (int)sizeof(ResourceUvTriple *) * iFrameRecordCount;
        }
        dwUvTripleCount1A8008 = (int)(pUvTriple - pvSubBlock->pvUvTripleList);
        pvSubBlock->iFrameRecordCount = iFrameRecordCount;
    }

    dwSubBlockAllocatedSize1A8004 += pvSubBlock->iAllocatedSize;
}

// Address: 0x000E1860
// Address: 0x000E1860
void SetResourceObjectName(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    strcpy(strResourceObjectName1A7F04, strFileName);
}

// Address: 0x000E1890
void CloseResourceSubBlock(ResourceSubBlock *pvSubBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceTextureRecord *pvTextureRecord;
    int iTextureRecordCount;
    int i;

    if (pvSubBlock->iAllocatedSize != 0)
    {
        pvTextureRecord = pvSubBlock->pvTextureRecordList;
        iTextureRecordCount = pvSubBlock->iTextureRecordCount;
        for (i = 0; i < iTextureRecordCount; i++)
        {
            if ((pvTextureRecord->dwTextureRecord & 0x80000000u) == 0)
            {
                ReleaseTexture((int)pvTextureRecord->dwTextureRecord);
            }
            pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                       + sizeof(ResourceFrameRecord) * pvTextureRecord->bFrameCount);
        }

        if (pvSubBlock->pvUvPairList != NULL)
        {
            pfnFreeMemory1A7DD0(pvSubBlock->pvUvPairList);
            pvSubBlock->pvUvPairList = NULL;
        }
        if (pvSubBlock->bType <= 3)
        {
            if (pvSubBlock->iBlockCount == 1)
            {
                pfnFreeMemory1A7DD0(pvSubBlock->pvBlockList);
            }
            if (pvSubBlock->pvUvSlotList != NULL)
            {
                pfnFreeMemory1A7DD0(pvSubBlock->pvUvSlotList);
                pvSubBlock->pvUvSlotList = NULL;
            }
            if (pvSubBlock->pvUvTripleList != NULL)
            {
                pfnFreeMemory1A7DD0(pvSubBlock->pvUvTripleList);
                pvSubBlock->pvUvTripleList = NULL;
            }
        }

        dwSubBlockAllocatedSize1A8004 -= pvSubBlock->iAllocatedSize;
        pvSubBlock->iAllocatedSize = 0;
    }
}

// Address: 0x00066A70
// Address: 0x00066A70
void CloseOpenedResourceSubBlock(void *pvSubBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvSubBlock;
}

// Address: 0x0006706D
// Address: 0x0006706D
void OpenFlatP(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iChunkSize;
    int iColorCount;
    int iPaletteBlock;
    unsigned char **ppbPaletteBlock;

    Log("GENERAL.LOG", "OpenFlatP( %s ) Entry", strFileName);

    CloseFlatP();

    rgpFlatPalette1A4D72 = (unsigned char **)AllocateMemory(FLAT_PALETTE_BLOCK_COUNT * (int)sizeof(unsigned char *));
    ppbPaletteBlock = rgpFlatPalette1A4D72;
    memset(rgpFlatPalette1A4D72, 0, FLAT_PALETTE_BLOCK_COUNT * sizeof(unsigned char *));

    file = fopenRedguard(strFileName, "rb");

    if (file == NULL)
    {
        SysExit(105);
    }

    iChunkSize = FindChunkSize("FLAT", file);

    if (iChunkSize == 0)
    {
        CloseFile(file);
        return;
    }

    Log("GENERAL.LOG", "OpenFlatP( %s ) Length %d", strFileName, iChunkSize);

    ReadBlock((char *)rgwFlatColorCount1EFC38, FLAT_PALETTE_BLOCK_COUNT * sizeof(int16_t), file);

    for (iPaletteBlock = 0; iPaletteBlock < FLAT_PALETTE_BLOCK_COUNT; ++iPaletteBlock)
    {
        iColorCount = rgwFlatColorCount1EFC38[iPaletteBlock];

        if (iColorCount == 0)
        {
            *ppbPaletteBlock++ = NULL;
        }
        else
        {
            *ppbPaletteBlock = AllocateMemory(3 * iColorCount);
            ReadBlock(*ppbPaletteBlock++, 3 * iColorCount, file);
        }
    }

    Log("GENERAL.LOG", "OpenFlatP( %s ) Exit", strFileName);

    CloseFile(file);
}

// Address: 0x000671D7
void CloseFlatP()
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char **ppbPaletteBlock = rgpFlatPalette1A4D72;
    int i;

    if (rgpFlatPalette1A4D72 != NULL)
    {
        for (i = 0; i < FLAT_PALETTE_BLOCK_COUNT; i++)
        {
            if (ppbPaletteBlock[i] != NULL)
            {
                FreeMemory(ppbPaletteBlock[i]);
            }
        }

        FreeMemory(rgpFlatPalette1A4D72);
        rgpFlatPalette1A4D72 = NULL;
    }
}

// Address: 0x00067245
// Address: 0x00067245
FlatPaletteColorRecord *FindFlatPaletteColorRecord(int iColor)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPaletteIndex = (iColor & 0xFF80) >> 7;
    int iColorIndex = iColor & 0x7F;
    unsigned char **ppbPaletteBlock = rgpFlatPalette1A4D72;
    FlatPaletteColorRecord *pColor;
    int i;

    if (ppbPaletteBlock == NULL)
    {
        return NULL;
    }

    ppbPaletteBlock += iPaletteIndex;

    if (*ppbPaletteBlock == NULL)
    {
        return NULL;
    }

    pColor = (FlatPaletteColorRecord *)*ppbPaletteBlock;

    for (i = 0; i < rgwFlatColorCount1EFC38[iPaletteIndex]; i++)
    {
        if (pColor->bColorIndex == iColorIndex)
        {
            return pColor;
        }

        pColor = (FlatPaletteColorRecord *)((unsigned char *)pColor + 3);
    }

    return NULL;
}

// Address: 0x00066961
ResourceObjectBlockRecord *FindResourceObjectBlockRecordByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord;
    char *strUppercaseFileName = GetUppercaseFileName(strName);

    strcpy(strResourceObjectName1848E6, strUppercaseFileName);
    strupr(strResourceObjectName1848E6);

    for (pvRecord = pvCommonResourceObjectBlock; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (strcmp(pvRecord->strName, strResourceObjectName1848E6) == 0)
        {
            return pvRecord;
        }
    }

    for (pvRecord = pvGameResourceObjectBlock1A4D60; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (strcmp(pvRecord->strName, strResourceObjectName1848E6) == 0)
        {
            return pvRecord;
        }
    }

    return NULL;
}

// Address: 0x00066C0D
// Address: 0x00066C0D
unsigned char GetResourceObjectFrameCount(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord = FindResourceObjectBlockRecordByName(strName);

    if (pvRecord == NULL)
    {
        strFileAccessError = strName;
        SysExit(33);
    }

    return pvRecord->iFrameCount;
}

// Address: 0x00066A0C
ResourceSubBlock *GetResourceSubBlockByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord = FindResourceObjectBlockRecordByName(strName);

    if (pvRecord == NULL)
    {
        strFileAccessError = strName;
        SysExit(33);
    }
    if (pvRecord->bRecordState == 2)
    {
        strFileAccessError = strName;
        SysExit(34);
    }

    return &pvRecord->recSubBlock;
}

// Address: 0x00066A8A
// Address: 0x00066A8A
char *GetResourceSubBlockArtPath(ResourceSubBlock *pvSubBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord;

    for (pvRecord = pvCommonResourceObjectBlock; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (&pvRecord->recSubBlock == pvSubBlock)
        {
            return BuildResourceObjectArtPath(pvRecord);
        }
    }
    for (pvRecord = pvGameResourceObjectBlock1A4D60; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (&pvRecord->recSubBlock == pvSubBlock)
        {
            return BuildResourceObjectArtPath(pvRecord);
        }
    }

    return NULL;
}

// Address: 0x00066B16
// Address: 0x00066B16
char *BuildResourceObjectArtPath(ResourceObjectBlockRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strArtPath = MakeArtPath(pvRecord->strName);

    strcpy(strResourceArtPath1A4D68, strArtPath);
    if (pvRecord->bRecordState == 2)
    {
        ChangeFileExtension(strResourceArtPath1A4D68, "3DC");
    }

    return strResourceArtPath1A4D68;
}

// Address: 0x00066B6A
char *GetResourceSubBlockName(ResourceSubBlock *pvSubBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord;

    for (pvRecord = pvCommonResourceObjectBlock; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (&pvRecord->recSubBlock == pvSubBlock)
        {
            return pvRecord->strName;
        }
    }
    for (pvRecord = pvGameResourceObjectBlock1A4D60; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (&pvRecord->recSubBlock == pvSubBlock)
        {
            return pvRecord->strName;
        }
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "3dlib.c");
    SysExit(103);
    return NULL;
}

// Address: 0x00066921
char *FindResourceObjectDataByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord;

    pvRecord = FindResourceObjectBlockRecordByName(strName);
    if (pvRecord == NULL)
    {
        return NULL;
    }

    return (char *)pvRecord + RESOURCE_OBJECT_DATA_OFFSET;
}

// Address: 0x000E0C30
AnimationRecord *InitAnimationRecord(AnimationRecord *pvAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    pvAnimation->iFlags = 0;
    pvAnimation->iConstantColor84 = 0;
    pvAnimation->iTextureFrame88 = -1;
    pvAnimation->fltFrameRate = 255.0f;
    pvAnimation->pvPackedColorList = NULL;
    pvAnimation->iAnimationFrame78 = 0;

    return pvAnimation;
}

// Address: 0x000E3E34
int IsAnimationRecordUnsorted(AnimationRecord *pvAnimation)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvAnimation->fltFrameRate < 254.0f
        || (pvAnimation->iFlags & ANIMATION_FLAG_UNSORTED) == ANIMATION_FLAG_UNSORTED;
}
