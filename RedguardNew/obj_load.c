
#include "redguard.h"
#include "obj_load.h"
#include "obj_sys.h"
#include "obj_file.h"
#include "fxtex.h"
#include "3dfx.h"
#include "WatcomEmulation.h"

#define FMAN_FACE_FILE_RECORD_HEADER_SIZE 10

#define FMAN_FACE_FILE_ENTRY_SIZE 8

#define FMAN_FACE_RECORD_HEADER_SIZE offsetof(FmanFaceRecord, rgEntries)

#define FMAN_FRAME_BLOCK_HEADER_SIZE 16

// Address: 0x001A014D
#define FMAN_FILE_HEADER_SCALE (1.0 / 256.0)

// Address: 0x001A0155
#define FMAN_FRAME_VERTEX_SCALE (1.0 / 256.0)

// Address: 0x001A015D
#define FMAN_FRAME_NORMAL_SCALE (1.0 / 256.0)

// Address: 0x001A0165
#define FMAN_PLANE_UV_SCALE 16.0

// Address: 0x001A016D
#define FMAN_FIRST_UV_SCALE (1.0 / 16.0)

// Address: 0x001A0175
#define FMAN_UV_DELTA_SCALE (1.0 / 16.0)

// Address: 0x00340E3C
static void *pvObjectLoaderFileBlock;

// Address: 0x00340E40
static char *strObjectLoaderFileName340E40;

// Address: 0x00118469
// Address: 0x00118469
void FreeObjectFarray(Fman3DStr *pObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanArrayRecord *pFrame;
    int iFrame;

    if (pObject == NULL)
    {
        return;
    }

    pFrame = pObject->pFarray;

    if (pFrame == NULL)
    {
        return;
    }

    for (iFrame = 0; iFrame < pObject->pData->dwArrayLength; iFrame++)
    {
        if (pFrame[iFrame].pvVertices != NULL)
        {
            FreeObjectMemory(pFrame[iFrame].pvVertices);

            if (GetObjectManagerError() != 0)
            {
                dwObjectManagerError = 33;

                return;
            }
        }

        if (pFrame[iFrame].pvNormals != NULL)
        {
            FreeObjectMemory(pFrame[iFrame].pvNormals);

            if (GetObjectManagerError() != 0)
            {
                dwObjectManagerError = 34;

                return;
            }
        }
    }

    FreeObjectMemory(pFrame);

    if (GetObjectManagerError() != 0)
    {
        dwObjectManagerError = 35;

        return;
    }

    dwObjectManagerError = 0;
}

// Address: 0x001182D0
// Address: 0x001182D0
void FreeObjectData(FmanObjectData *pData, Fman3DStr *pObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pData == NULL || pObject == NULL)
    {
        dwObjectManagerError = 30;

        return;
    }

    if ((pObject->byFlags & FMAN_SHARED_FLAG) == 0)
    {
        FreeObjectMemory(pData->pvSmooths);

        if (GetObjectManagerError() != 0)
        {
            dwObjectManagerError = 27;

            return;
        }

        FreeObjectMemory(pData->pvSmoothPtrs);

        if (GetObjectManagerError() != 0)
        {
            dwObjectManagerError = 26;

            return;
        }
    }

    FreeObjectMemory(pData->pvFaces);

    if (GetObjectManagerError() != 0)
    {
        dwObjectManagerError = 26;

        return;
    }

    if ((pObject->byFlags & FMAN_SHARED_FLAG) == 0)
    {
        FreeObjectMemory(pData->pvUvMap);

        if (GetObjectManagerError() != 0)
        {
            dwObjectManagerError = 29;

            return;
        }
    }

    FreeObjectMemory(pData);

    dwObjectManagerError = 0;
}

// Address: 0x001192AC
// Address: 0x001192AC
int BuildBsiNameHash(short wTextureIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[16];

    sprintf(strTextureName, "%03d%03d.bsi", (wTextureIndex & 0xFF80) >> 7, wTextureIndex & 0x7F);
    strTextureName[0] += 17;

    return TextureNameHash(strTextureName);
}

FmanFaceRecord *NextFmanFaceRecord(FmanFaceRecord *pFaceRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    return (FmanFaceRecord *)((char *)pFaceRecord + FMAN_FACE_RECORD_HEADER_SIZE + sizeof(FmanFaceEntry) * pFaceRecord->byVertexCount);
}

int SizeFmanFaceBlock(FmanFaceRecord *pFaceRecord, int iFaceCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFace;
    int iFacesSize = 0;

    for (iFace = 0; iFace < iFaceCount; iFace++)
    {
        iFacesSize += (int)(FMAN_FACE_RECORD_HEADER_SIZE + sizeof(FmanFaceEntry) * pFaceRecord->byVertexCount);
        pFaceRecord = NextFmanFaceRecord(pFaceRecord);
    }

    return iFacesSize;
}

// Address: 0x001191F6
// Address: 0x001191F6
static short GetBsiTextureIndexFromHash(unsigned int dwHash)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[8];
    int iTextureIndex;

    WriteTextureNameFromHash(strTextureName, dwHash);

    strTextureName[0] -= FXTEX_GROUP_DIGIT_BASE;
    strTextureName[FXTEX_NAME_LENGTH] = '\0';

    iTextureIndex = 0;
    iTextureIndex |= (atoi_(strTextureName) & 0x1FF) << 7;
    iTextureIndex |= atoi_(strTextureName + 3) & 0x7F;

    return (short)iTextureIndex;
}

static FmanUvPair *BuildFmanFacePlaneUv(FmanFaceRecord *pFaceRecord, FmanUvPair *pUvMap)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanFaceEntry *pFaceEntry;
    int iVertex;

    pFaceEntry = pFaceRecord->rgEntries;

    for (iVertex = 0; iVertex < pFaceRecord->byVertexCount; iVertex++)
    {
        pUvMap[iVertex].fltU = (float)((double)iVertex * FMAN_PLANE_UV_SCALE);
        pUvMap[iVertex].fltV = (float)((double)iVertex * FMAN_PLANE_UV_SCALE);
        pFaceEntry[iVertex].pvUv = (float *)&pUvMap[iVertex];
    }

    return &pUvMap[pFaceRecord->byVertexCount];
}

// Address: 0x00118875
// Address: 0x00118875
static FmanObjectData *ReadFmanObjectData(Fman3DStr *pObject, Fman3DFileHeader *pFileHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanObjectData *pData;

    pData = (FmanObjectData *)AllocateObjectMemory(sizeof(FmanObjectData));
    pObject->pData = pData;

    if (pData == NULL)
    {
        return pData;
    }

    if ((unsigned char)pFileHeader->szVersion[1] > '3')
    {
        pData->dwVertexCount = pFileHeader->dwVertexCount;
        pData->iNumberOfFaces = pFileHeader->dwFaceCount;
        pData->fltOffsetC = (float)((double)pFileHeader->dwOffsetC * FMAN_FILE_HEADER_SCALE);
        pData->dwArrayLength = pFileHeader->dwFrameCount;
        pData->iAllocatedSize = pFileHeader->dwOffset18;
        pData->pvBlockList = NULL;
        pData->pvCollisionRecords = NULL;
        pData->dwSphereAmount = 0;
        pData->pvVertices = NULL;
        pData->pvFNormals = NULL;
        pData->dwVertexSum = pFileHeader->dwVertexSum;
    }
    else
    {
        sprintf(strDebugMessageBuffer3319D4, "Trying to Load a Object which is an incorrect version %s", pObject->pHashEntry->szName);
        dwObjectManagerError = 39;
    }

    return pData;
}

// Address: 0x001189C1
// Address: 0x001189C1
static FmanArrayRecord *ReadFmanFrameBlock(Fman3DStr *pObject, Fman3DFileHeader *pFileHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanArrayRecord *pFarray;
    FmanFrameBlockHeader *pFrameBlockHeader;
    FmanFrameEntry *pFrameEntry;
    int *piSource;
    float *pfVertex;
    int iVertex;
    int iNormal;
    int iFrame;
    int iFrameVertexSize;
    int iFrameNormalSize;

    pFarray = (FmanArrayRecord *)AllocateObjectMemory(sizeof(FmanArrayRecord) * pFileHeader->dwFrameCount);
    pObject->pFarray = pFarray;

    if (pFarray == NULL)
    {
        return pFarray;
    }

    pFrameBlockHeader = (FmanFrameBlockHeader *)((char *)pFileHeader + pFileHeader->dwFrameBlockOffset);

    pObject->byFlags &= 0xF0;
    pObject->byFlags |= pFrameBlockHeader->byModeFlags & 0xF;

    if ((pFrameBlockHeader->byModeFlags & FMAN_SMOOTH_FLAG) != 0)
    {
        pObject->byFlags |= FMAN_SMOOTH_FLAG;
    }
    else
    {
        pObject->byFlags &= (unsigned char)~FMAN_SMOOTH_FLAG;
    }

    switch (pObject->byFlags & 0xF)
    {
        case FMAN_BUILD_MODE_BYTE_DELTA:
            iFrameVertexSize = 3 * pFileHeader->dwVertexCount;
            break;

        case FMAN_BUILD_MODE_WORD_DELTA:
            iFrameVertexSize = 6 * pFileHeader->dwVertexCount;
            break;

        case FMAN_BUILD_MODE_ABSOLUTE_INT:
            iFrameVertexSize = 12 * pFileHeader->dwVertexCount;
            break;

        default:
            iFrameVertexSize = 12 * pFileHeader->dwVertexCount;
            break;
    }

    iFrameNormalSize = 4 * pFileHeader->dwFaceCount;

    pFarray[0].pvVertices = AllocateObjectMemory(sizeof(FmanVertex) * pFileHeader->dwVertexCount);

    if (pFarray[0].pvVertices == NULL)
    {
        return pFarray;
    }

    pFarray[0].pvNormals = AllocateObjectMemory(sizeof(FmanNormal) * pFileHeader->dwFaceCount);

    if (pFarray[0].pvNormals == NULL)
    {
        return pFarray;
    }

    piSource = (int *)((char *)pFileHeader + pFrameBlockHeader->dwVertexOffset);
    pfVertex = (float *)pFarray[0].pvVertices;

    for (iVertex = 0; iVertex < pFileHeader->dwVertexCount; iVertex++)
    {
        pfVertex[0] = (float)((double)piSource[0] * FMAN_FRAME_VERTEX_SCALE);
        pfVertex[1] = (float)((double)piSource[1] * FMAN_FRAME_VERTEX_SCALE);
        pfVertex[2] = (float)((double)piSource[2] * FMAN_FRAME_VERTEX_SCALE);
        piSource += 3;
        pfVertex += 3;
    }

    piSource = (int *)((char *)pFileHeader + pFrameBlockHeader->dwNormalOffset);
    pfVertex = (float *)pFarray[0].pvNormals;

    for (iNormal = 0; iNormal < pFileHeader->dwFaceCount; iNormal++)
    {
        pfVertex[0] = (float)((double)piSource[0] * FMAN_FRAME_NORMAL_SCALE);
        pfVertex[1] = (float)((double)piSource[1] * FMAN_FRAME_NORMAL_SCALE);
        pfVertex[2] = (float)((double)piSource[2] * FMAN_FRAME_NORMAL_SCALE);
        piSource += 3;
        pfVertex += 3;
    }

    pFrameEntry = (FmanFrameEntry *)((char *)pFrameBlockHeader + FMAN_FRAME_BLOCK_HEADER_SIZE);

    for (iFrame = 1; iFrame < pFileHeader->dwFrameCount; iFrame++)
    {
        pFarray[iFrame].pvVertices = AllocateObjectMemory(iFrameVertexSize);

        if (pFarray[iFrame].pvVertices == NULL)
        {
            break;
        }

        pFarray[iFrame].pvNormals = AllocateObjectMemory(iFrameNormalSize);

        if (pFarray[iFrame].pvNormals == NULL)
        {
            break;
        }

        memcpy(pFarray[iFrame].pvVertices, (char *)pFileHeader + pFrameEntry->dwVertexOffset, iFrameVertexSize);
        memcpy(pFarray[iFrame].pvNormals, (char *)pFileHeader + pFrameEntry->dwNormalOffset, iFrameNormalSize);
        pFrameEntry++;
    }

    return pFarray;
}

// Address: 0x00118E29
// Address: 0x00118E29
static FmanUvPair *ReadFmanFaceBlock(Fman3DStr *pObject, Fman3DFileHeader *pFileHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanObjectData *pData;
    FmanFaceRecord *pFaceRecord;
    FmanFaceRecord *pFileFaceRecord;
    FmanFaceEntry *pFaceEntry;
    FmanFaceEntry *pFileFaceEntry;
    FmanUvPair *pUvMap;
    FmanUvPair *pUv;
    int dwFileFacesSize;
    int dwFacesSize;
    int dwFileFaceSize;
    int iFace;
    int iVertex;
    int iRecord;
    int dwLoadedTextureCount;

    dwLoadedTextureCount = recTextureCounters3311AC.dwCounter0;
    pData = pObject->pData;

    dwFileFacesSize = 0;
    dwFacesSize = 0;
    pFileFaceRecord = (FmanFaceRecord *)((char *)pFileHeader + pFileHeader->dwFaceBlockOffset);

    for (iFace = 0; iFace < pFileHeader->dwFaceCount; iFace++)
    {
        dwFileFaceSize = FMAN_FACE_FILE_RECORD_HEADER_SIZE + FMAN_FACE_FILE_ENTRY_SIZE * pFileFaceRecord->byVertexCount;
        dwFileFacesSize += dwFileFaceSize;
        dwFacesSize += (int)(FMAN_FACE_RECORD_HEADER_SIZE + sizeof(FmanFaceEntry) * pFileFaceRecord->byVertexCount);
        pFileFaceRecord = (FmanFaceRecord *)((char *)pFileFaceRecord + dwFileFaceSize);
    }

    pFaceRecord = (FmanFaceRecord *)AllocateObjectMemory(dwFacesSize);
    pData->pvFaces = pFaceRecord;
    pObject->dwFacesSize = dwFileFacesSize;

    if (pFaceRecord == NULL)
    {
        return NULL;
    }

    pFileFaceRecord = (FmanFaceRecord *)((char *)pFileHeader + pFileHeader->dwFaceBlockOffset);

    for (iFace = 0; iFace < pFileHeader->dwFaceCount; iFace++)
    {
        dwFileFaceSize = FMAN_FACE_FILE_RECORD_HEADER_SIZE + FMAN_FACE_FILE_ENTRY_SIZE * pFileFaceRecord->byVertexCount;

        memcpy(pFaceRecord, pFileFaceRecord, FMAN_FACE_FILE_RECORD_HEADER_SIZE);
        pFileFaceEntry = (FmanFaceEntry *)((char *)pFileFaceRecord + FMAN_FACE_FILE_RECORD_HEADER_SIZE);
        pFaceEntry = pFaceRecord->rgEntries;

        for (iVertex = 0; iVertex < pFileFaceRecord->byVertexCount; iVertex++)
        {
            memcpy(pFaceEntry, pFileFaceEntry, FMAN_FACE_FILE_ENTRY_SIZE);
            pFileFaceEntry = (FmanFaceEntry *)((char *)pFileFaceEntry + FMAN_FACE_FILE_ENTRY_SIZE);
            pFaceEntry++;
        }

        pFileFaceRecord = (FmanFaceRecord *)((char *)pFileFaceRecord + dwFileFaceSize);
        pFaceRecord = NextFmanFaceRecord(pFaceRecord);
    }

    pUvMap = (FmanUvPair *)AllocateObjectMemory(sizeof(FmanUvPair) * pFileHeader->dwVertexSum);
    pData->pvUvMap = pUvMap;

    if (pUvMap == NULL)
    {
        return pUvMap;
    }

    pFaceRecord = (FmanFaceRecord *)pData->pvFaces;
    pUv = pUvMap;

    for (iFace = 0; iFace < pFileHeader->dwFaceCount; iFace++)
    {
        pFaceRecord->byFlags *= 4;

        if ((pFaceRecord->dwTextureHash & (int)0xFFF00000) == (int)0xFFF00000)
        {
            if (dwTextureFlags3311A8 != 0 || (pFaceRecord->dwTextureHash & (int)0xFFFF0000) == (int)0xFFFF0000)
            {
                pFaceRecord->dwTextureHash = (int)(((pFaceRecord->dwTextureHash & 0x7C0) >> 3 << 8)
                                                 | ((pFaceRecord->dwTextureHash & 0x8F00) >> 8 << 16)
                                                 | (int)0x80000000
                                                 | ((pFaceRecord->dwTextureHash & 0x3E) << 2));
                pFaceRecord->wTextureIndex = 0;
            }
            else
            {
                pFaceRecord->dwTextureHash = (int)(GetPaletteEntry((pFaceRecord->dwTextureHash & 0xFF00) >> 8) | (int)0x80000000);
                pFaceRecord->wTextureIndex = 0;
            }

            pUv = BuildFmanFacePlaneUv(pFaceRecord, pUv);
        }
        else
        {
            iRecord = AcquireTexture(pFaceRecord->dwTextureHash, 0);

            if (iRecord == -1)
            {
                pFaceRecord->dwTextureHash = (int)0x80FF0000;
                pFaceRecord->wTextureIndex = 0;

                pUv = BuildFmanFacePlaneUv(pFaceRecord, pUv);
            }
            else
            {
                pFaceRecord->wTextureIndex = GetBsiTextureIndexFromHash((unsigned int)pFaceRecord->dwTextureHash);
                pFaceRecord->dwTextureHash = iRecord;

                pFaceEntry = pFaceRecord->rgEntries;
                pUv->fltU = (float)((double)pFaceEntry->recDelta.wU * FMAN_FIRST_UV_SCALE);
                pUv->fltV = (float)((double)pFaceEntry->recDelta.wV * FMAN_FIRST_UV_SCALE);
                pFaceEntry->pvUv = (float *)pUv;

                for (iVertex = 1; iVertex < pFaceRecord->byVertexCount; iVertex++)
                {
                    pFaceEntry++;
                    pUv++;
                    pUv[0].fltU = pUv[-1].fltU;
                    pUv[0].fltV = pUv[-1].fltV;
                    pUv[-1].fltU *= GetTextureRecordScaleS(iRecord);
                    pUv[-1].fltV *= GetTextureRecordScaleT(iRecord);
                    pUv[0].fltU += (float)((double)pFaceEntry->recDelta.wU * FMAN_UV_DELTA_SCALE);
                    pUv[0].fltV += (float)((double)pFaceEntry->recDelta.wV * FMAN_UV_DELTA_SCALE);
                    pFaceEntry->pvUv = (float *)pUv;
                }

                pUv->fltU *= GetTextureRecordScaleS(iRecord);
                pUv->fltV *= GetTextureRecordScaleT(iRecord);

                pFaceEntry++;
                pUv++;
            }
        }

        pFaceRecord = NextFmanFaceRecord(pFaceRecord);
    }

    if (dwLoadedTextureCount < recTextureCounters3311AC.dwCounter0)
    {
        dwObjectManager331AB0 = 1;
    }

    return pUvMap;
}

// Address: 0x00118CFB
// Address: 0x00118CFB
static int **ReadFmanSmoothBlock(Fman3DStr *pObject, Fman3DFileHeader *pFileHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanSmoothRecord *pSmoothRecords;
    FmanFaceRecord *pFaceRecord;
    FmanFaceEntry *pFaceEntry;
    int **ppiSmoothPtrs;
    int iFace;
    int iVertex;

    pSmoothRecords = (FmanSmoothRecord *)AllocateObjectMemory(sizeof(FmanSmoothRecord) * pFileHeader->dwVertexCount);
    pObject->pData->pvSmooths = pSmoothRecords;

    if (pSmoothRecords == NULL)
    {
        return (int **)pSmoothRecords;
    }

    memcpy(pSmoothRecords, (char *)pFileHeader + pFileHeader->dwSmoothBlockOffset, sizeof(FmanSmoothRecord) * pFileHeader->dwVertexCount);

    ppiSmoothPtrs = (int **)AllocateObjectMemory(sizeof(int *) * pFileHeader->dwVertexSum);
    pObject->pData->pvSmoothPtrs = ppiSmoothPtrs;

    if (ppiSmoothPtrs == NULL)
    {
        return ppiSmoothPtrs;
    }

    pFaceRecord = (FmanFaceRecord *)pObject->pData->pvFaces;

    for (iFace = 0; iFace < pFileHeader->dwFaceCount; iFace++)
    {
        pFaceEntry = pFaceRecord->rgEntries;

        for (iVertex = 0; iVertex < pFaceRecord->byVertexCount; iVertex++)
        {
            *ppiSmoothPtrs = (int *)((char *)pSmoothRecords + (intptr_t)((int)sizeof(FmanSmoothRecord) * pFaceEntry->dwIndex));
            pFaceEntry++;
            ppiSmoothPtrs++;
        }

        pFaceRecord = NextFmanFaceRecord(pFaceRecord);
    }

    return ppiSmoothPtrs;
}

// Address: 0x001185ED
// Address: 0x001185ED
int _OmLoadAniObject(char *strFileName, Fman3DStr *pObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char strObjectName[32];
    int iName;
    int dwFileSize;

    pvObjectLoaderFileBlock = NULL;
    strObjectLoaderFileName340E40 = strFileName;

    strcpy(strObjectName, strFileName);

    for (iName = 0; iName < (int)sizeof(strObjectName); iName++)
    {
        if (strObjectName[iName] == '.')
        {
            strObjectName[iName + 1] = '3';
            strObjectName[iName + 2] = 'd';
            strObjectName[iName + 3] = 'c';
            strObjectName[iName + 4] = '\0';
            break;
        }
    }

    if (DispatchObjectManagerFileExists(strFileName) == 0)
    {
        sprintf(strDebugMessageBuffer3319D4, "File %s does not exist in _OmLoadAniObject", strFileName);
        dwObjectManagerError = 12;

        return 12;
    }

    dwFileSize = DispatchObjectManagerFileSize(strFileName);

    if (dwFileSize < FMAN_FILE_HEADER_SIZE)
    {
        sprintf(strDebugMessageBuffer3319D4, "File %s has an incorrect file size of %d\n", strFileName, dwFileSize);
        dwObjectManagerError = 13;

        return 13;
    }

    pvObjectLoaderFileBlock = AllocateObjectMemory(dwFileSize);

    if (pvObjectLoaderFileBlock == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot Allocate mem for File %s\n", strFileName);
        dwObjectManagerError = 3;

        return 3;
    }

    if (DispatchObjectManagerLoadFile(strFileName, pvObjectLoaderFileBlock) == 0)
    {
        FreeObjectMemory(pvObjectLoaderFileBlock);

        sprintf(strDebugMessageBuffer3319D4, "Error Loading File %s\n", strFileName);

        return GetObjectManagerError();
    }

    ReadFmanObjectData(pObject, (Fman3DFileHeader *)pvObjectLoaderFileBlock);

    if (GetObjectManagerError() != 0)
    {
        return GetObjectManagerError();
    }

    ReadFmanFrameBlock(pObject, (Fman3DFileHeader *)pvObjectLoaderFileBlock);

    if (GetObjectManagerError() != 0)
    {
        return GetObjectManagerError();
    }

    ReadFmanFaceBlock(pObject, (Fman3DFileHeader *)pvObjectLoaderFileBlock);

    if (GetObjectManagerError() != 0)
    {
        return GetObjectManagerError();
    }

    ReadFmanSmoothBlock(pObject, (Fman3DFileHeader *)pvObjectLoaderFileBlock);

    if (GetObjectManagerError() != 0)
    {
        return GetObjectManagerError();
    }

    FreeObjectMemory(pvObjectLoaderFileBlock);
    dwObjectManagerError = 0;

    return 0;
}
