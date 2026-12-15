
#include "redguard.h"
#include "obj_bld.h"
#include "obj_sys.h"

#define FMAN_VERTEX_SCALE (1.0 / 256.0)

// Address: 0x0019A573
#define FMAN_NORMAL_SCALE (1.0 / 256.0)

#define FMAN_VERTEX_READ_SCALE (1.0 / 256.0)

// Address: 0x000F10A2
// Address: 0x000F10A2
FmanVertex *BuildFmanFrameVertices(Fman3DStr *pObject, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    int iVertexCount = pObject->pData->dwVertexCount;
    FmanVertex *pVertexList = (FmanVertex *)AllocateObjectMemory(sizeof(FmanVertex) * iVertexCount);
    FmanVertex *pVertices;
    FmanArrayRecord *pArrayRecord;
    FmanVertex *pBaseVertices;
    int i;

    if (pVertexList == NULL)
    {
        return NULL;
    }

    pVertices = pVertexList;
    pArrayRecord = &pObject->pFarray[iFrame];

    if (iFrame == 0)
    {
        memcpy(pVertices, pArrayRecord->pvVertices, sizeof(FmanVertex) * iVertexCount);

        return pVertexList;
    }

    pBaseVertices = (FmanVertex *)pObject->pFarray->pvVertices;

    switch (pObject->byFlags & 0xF)
    {
        case FMAN_BUILD_MODE_BYTE_DELTA:
        {
            FmanByteDelta *pByteDeltas = (FmanByteDelta *)pArrayRecord->pvVertices;

            for (i = 0; i < iVertexCount; i++)
            {
                pVertices->fltX = pBaseVertices->fltX - pByteDeltas->bX;
                pVertices->fltY = pBaseVertices->fltY - pByteDeltas->bY;
                pVertices->fltZ = pBaseVertices->fltZ - pByteDeltas->bZ;
                pVertices++;
                pByteDeltas++;
                pBaseVertices++;
            }
            break;
        }

        case FMAN_BUILD_MODE_WORD_DELTA:
        {
            FmanWordDelta *pWordDeltas = (FmanWordDelta *)pArrayRecord->pvVertices;

            if ((pObject->byFlags & FMAN_SMOOTH_FLAG) != 0)
            {
                for (i = 0; i < iVertexCount; i++)
                {
                    pVertices->fltX = pBaseVertices->fltX - pWordDeltas->wX;
                    pVertices->fltY = pBaseVertices->fltY - pWordDeltas->wY;
                    pVertices->fltZ = pBaseVertices->fltZ - pWordDeltas->wZ;
                    pVertices++;
                    pWordDeltas++;
                    pBaseVertices++;
                }
            }
            else
            {
                for (i = 0; i < iVertexCount; i++)
                {
                    pVertices->fltX = (float)(pBaseVertices->fltX - pWordDeltas->wX * FMAN_VERTEX_SCALE);
                    pVertices->fltY = (float)(pBaseVertices->fltY - pWordDeltas->wY * FMAN_VERTEX_SCALE);
                    pVertices->fltZ = (float)(pBaseVertices->fltZ - pWordDeltas->wZ * FMAN_VERTEX_SCALE);
                    pVertices++;
                    pWordDeltas++;
                    pBaseVertices++;
                }
            }
            break;
        }

        default:
        {
            FmanVertexValue *pVertexValues = (FmanVertexValue *)pArrayRecord->pvVertices;

            for (i = 0; i < iVertexCount; i++)
            {
                pVertices->fltX = (float)(pVertexValues->iX * FMAN_VERTEX_SCALE);
                pVertices->fltY = (float)(pVertexValues->iY * FMAN_VERTEX_SCALE);
                pVertices->fltZ = (float)(pVertexValues->iZ * FMAN_VERTEX_SCALE);
                pVertices++;
                pVertexValues++;
            }
            break;
        }
    }

    return pVertexList;
}

// Address: 0x000F1370
// Address: 0x000F1370
FmanNormal *BuildFmanFrameNormals(Fman3DStr *pObject, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    int iNormalCount = pObject->pData->iNumberOfFaces;
    FmanNormal *pNormalList = (FmanNormal *)AllocateObjectMemory(sizeof(FmanNormal) * iNormalCount);
    FmanNormal *pNormals;
    FmanArrayRecord *pArrayRecord;
    FmanPackedNormal *pPackedNormals;
    int i;

    if (pNormalList == NULL)
    {
        return NULL;
    }

    pNormals = pNormalList;
    pArrayRecord = &pObject->pFarray[iFrame];

    if (iFrame == 0)
    {
        memcpy(pNormals, pArrayRecord->pvNormals, sizeof(FmanNormal) * iNormalCount);

        return pNormalList;
    }

    pPackedNormals = (FmanPackedNormal *)pArrayRecord->pvNormals;

    for (i = 0; i < iNormalCount; i++)
    {
#if defined(PORTED)
        pNormals->fltX = (float)((*pPackedNormals << 22 >> 22) * FMAN_NORMAL_SCALE);
        pNormals->fltY = (float)((*pPackedNormals << 12 >> 22) * FMAN_NORMAL_SCALE);
        pNormals->fltZ = (float)((*pPackedNormals << 2 >> 22) * FMAN_NORMAL_SCALE);
#else
        pNormals->fltX = (float)((*pPackedNormals << 16 >> 16) * FMAN_NORMAL_SCALE);
        pNormals->fltY = (float)((*pPackedNormals << 12 >> 16) * FMAN_NORMAL_SCALE);
        pNormals->fltZ = (float)((*pPackedNormals << 2 >> 16) * FMAN_NORMAL_SCALE);
#endif
        pNormals++;
        pPackedNormals++;
    }

    return pNormalList;
}

// Address: 0x000F0F7F
// Address: 0x000F0F7F
FmanBuildRecord *BuildFmanFrameRecord(Fman3DStr *pObject, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanBuildEntry *pEntry = &pObject->pBuildList[iFrame];
    FmanBuildRecord *pRecord;
    FmanObjectArray *pObjectArray;

    pEntry->pRecord = AllocateObjectMemory(sizeof(FmanBuildRecord));
    pRecord = pEntry->pRecord;

    memcpy(pRecord, pObject->pData, sizeof(FmanBuildRecord));

    pRecord->dwArrayLength = 1;
    pRecord->iAllocatedSize = 0;

    pObjectArray = AllocateObjectMemory(sizeof(FmanObjectArray));
    pRecord->pObjectArray = pObjectArray;

    if (pObjectArray == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4,
                "Cannot Allocate memory for 1 Object Array for object %s frame %d\n",
                pObject->pHashEntry->szName,
                iFrame);
        dwObjectManagerError = 3;

        return NULL;
    }

    pRecord->pvVertices = BuildFmanFrameVertices(pObject, iFrame);
    pObjectArray->pvVertices = pRecord->pvVertices;
    pRecord->pvNormals = BuildFmanFrameNormals(pObject, iFrame);
    pObjectArray->pvNormals = pRecord->pvNormals;

    return pRecord;
}

// Address: 0x000F0E6A
// Address: 0x000F0E6A
FmanBuildRecord *BuildFmanFrame(int iHandle, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    Fman3DStr *pObject = GetFmanObjectByHandle(iHandle);
    FmanBuildRecord *pRecord;

    if (pObject == NULL)
    {
        return NULL;
    }

    if (iFrame < 0 || iFrame > pObject->pData->dwArrayLength)
    {
        sprintf(strDebugMessageBuffer3319D4, "Invalid Frame Number used for object %s\n",
                pObject->pHashEntry->szName);

        return NULL;
    }

    if (pObject->pBuildList[iFrame].pRecord != NULL)
    {
        pObject->pBuildList[iFrame].byInUse = TRUE;

        return pObject->pBuildList[iFrame].pRecord;
    }

    pRecord = BuildFmanFrameRecord(pObject, iFrame);

    if (pRecord == NULL)
    {
        return NULL;
    }

    pObject->pBuildList[iFrame].pRecord = pRecord;
    pObject->pBuildList[iFrame].byInUse = TRUE;

    return pRecord;
}

// Address: 0x000F0D81
// Address: 0x000F0D81
FmanBuildEntry *CreateFmanBuildList(int iArrayLength)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanBuildEntry *pBuildList;
    int i;

    if (iArrayLength <= 0)
    {
        sprintf(strDebugMessageBuffer3319D4, "Invalid Array Length for generating the Build List\n");
        dwObjectManagerError = 14;

        return NULL;
    }

    pBuildList = (FmanBuildEntry *)AllocateObjectMemory(sizeof(FmanBuildEntry) * iArrayLength);

    if (pBuildList == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot Allocate memory for ObjMan Build List\n");
        dwObjectManagerError = 3;

        return NULL;
    }

    for (i = 0; i < iArrayLength; i++)
    {
        pBuildList[i].pRecord = NULL;
        pBuildList[i].byInUse = 0;
    }

    return pBuildList;
}

// Address: 0x000F153F
// Address: 0x000F153F
FmanVertex *GetFmanFrameVertex(int iHandle, int iFrame, int iVertex)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanVertex *pVertexSlot = &rgFmanVertexScratch333ED8[iFmanVertexScratchIndex336ED8];
    Fman3DStr *pObject = GetFmanObjectByHandle(iHandle);
    FmanVertex *pBaseVertices;

    if (pObject == NULL || iFrame >= pObject->pData->dwArrayLength || iVertex >= pObject->pData->dwVertexCount
        || iFrame < 0)
    {
        pVertexSlot->fltX = pVertexSlot->fltY = pVertexSlot->fltZ = 0;
    }
    else
    {
        pBaseVertices = (FmanVertex *)pObject->pFarray->pvVertices;

        if (iFrame == 0)
        {
            pVertexSlot->fltX = pBaseVertices[iVertex].fltX;
            pVertexSlot->fltY = pBaseVertices[iVertex].fltY;
            pVertexSlot->fltZ = pBaseVertices[iVertex].fltZ;
        }
        else
        {
            switch (pObject->byFlags & 0xF)
            {
                case FMAN_BUILD_MODE_BYTE_DELTA:
                {
                    FmanByteDelta *pByteDeltas = (FmanByteDelta *)pObject->pFarray[iFrame].pvVertices;

                    pVertexSlot->fltX = pBaseVertices[iVertex].fltX - pByteDeltas[iVertex].bX;
                    pVertexSlot->fltY = pBaseVertices[iVertex].fltY - pByteDeltas[iVertex].bY;
                    pVertexSlot->fltZ = pBaseVertices[iVertex].fltZ - pByteDeltas[iVertex].bZ;
                    break;
                }

                case FMAN_BUILD_MODE_WORD_DELTA:
                {
                    FmanWordDelta *pWordDeltas = (FmanWordDelta *)pObject->pFarray[iFrame].pvVertices;

                    if ((pObject->byFlags & FMAN_SMOOTH_FLAG) != 0)
                    {
                        pVertexSlot->fltX = pBaseVertices[iVertex].fltX - pWordDeltas[iVertex].wX;
                        pVertexSlot->fltY = pBaseVertices[iVertex].fltY - pWordDeltas[iVertex].wY;
                        pVertexSlot->fltZ = pBaseVertices[iVertex].fltZ - pWordDeltas[iVertex].wZ;
                    }
                    else
                    {
                        pVertexSlot->fltX = (float)(pBaseVertices[iVertex].fltX - pWordDeltas[iVertex].wX * FMAN_VERTEX_READ_SCALE);
                        pVertexSlot->fltY = (float)(pBaseVertices[iVertex].fltY - pWordDeltas[iVertex].wY * FMAN_VERTEX_READ_SCALE);
                        pVertexSlot->fltZ = (float)(pBaseVertices[iVertex].fltZ - pWordDeltas[iVertex].wZ * FMAN_VERTEX_READ_SCALE);
                    }
                    break;
                }

                default:
                {
                    FmanVertexValue *pVertexValues = (FmanVertexValue *)pObject->pFarray[iFrame].pvVertices;

                    pVertexSlot->fltX = (float)(pVertexValues[iVertex].iX * FMAN_VERTEX_READ_SCALE);
                    pVertexSlot->fltY = (float)(pVertexValues[iVertex].iY * FMAN_VERTEX_READ_SCALE);
                    pVertexSlot->fltZ = (float)(pVertexValues[iVertex].iZ * FMAN_VERTEX_READ_SCALE);
                    break;
                }
            }
        }
    }

    if (++iFmanVertexScratchIndex336ED8 >= FMAN_VERTEX_SCRATCH_COUNT)
    {
        iFmanVertexScratchIndex336ED8 = FMAN_VERTEX_SCRATCH_COUNT;
    }

    return pVertexSlot;
}
