
#include "redguard.h"
#include "obj_bld.h"
#include "obj_fman.h"
#include "obj_hash.h"
#include "obj_load.h"
#include "obj_sys.h"

// Address: 0x001A8554
FmanBasePointer *pvFmanBasePointer1A8554;

// Address: 0x001A8558
int iFmanAnimatingObjectCount1A8558;

// Address: 0x00331ED8
Fman3DStr *rgpvFmanHandleTable331ED8[2048];

// Address: 0x00333ED8
FmanVertex rgFmanVertexScratch333ED8[FMAN_VERTEX_SCRATCH_COUNT];

// Address: 0x00336ED8
int iFmanVertexScratchIndex336ED8;

// Address: 0x000F0368
// Address: 0x000F0368
int StartFrameManager(int iMaxObjects)
{
    LOG_INCOMPLETE_FUNCTION()

    iFmanAnimatingObjectCount1A8558 = 0;
    pvFmanBasePointer1A8554 = CreateFmanBasePointer();

    return ClearFmanHandleTable(iMaxObjects);
}

// Address: 0x000F0BFF
// Address: 0x000F0BFF
int ClearFmanHandleTable(int iMaxObjects)
{
    LOG_INCOMPLETE_FUNCTION()

    int result = 4 * iMaxObjects;

    for (int i = 0; i < 2048; i++)
    {
        rgpvFmanHandleTable331ED8[i] = NULL;
        result = i;
    }

    return result;
}

// Address: 0x00117D36
// Address: 0x00117D36
FmanBasePointer *CreateFmanBasePointer(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanBasePointer *pvBase = (FmanBasePointer *)CreateListHead(sizeof(FmanHashIndex));
    pvBase->dwHashValue = 0;
    pvBase->pEntryList = NULL;

    return pvBase;
}

// Address: 0x000F03A8
// Address: 0x000F03A8
void Kill3DManager(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanHashIndex *pIndex;
    FmanHashEntry *pEntry;
    Fman3DStr *pObject;
    FmanBuildRecord *pRecord;
    intptr_t iNextEntry;
    int iFrame;

    if (pvFmanBasePointer1A8554 == NULL)
    {
        return;
    }

    pIndex = pvFmanBasePointer1A8554->pFirstIndex;

    if (pIndex == NULL && pvFmanBasePointer1A8554 != NULL)
    {
        FreeObjectMemory(pvFmanBasePointer1A8554);

        if (GetObjectManagerError() != 0)
        {
            dwObjectManagerError = 31;

            return;
        }
    }
    else
    {
        while (pIndex != NULL)
        {
            pIndex = pvFmanBasePointer1A8554->pFirstIndex;

            if (pIndex->pEntryList != NULL)
            {
                pEntry = pIndex->pEntryList->pNext;

                if (pEntry != NULL)
                {
                    while (pEntry != NULL)
                    {
                        pEntry = pIndex->pEntryList->pNext;
                        pObject = pEntry->pObject;

                        if (pObject == NULL)
                        {
                            continue;
                        }

                        if (pObject->pFarray != NULL && (pObject->byFlags & FMAN_SHARED_FLAG) == 0)
                        {
                            FreeObjectFarray(pObject);

                            if (GetObjectManagerError() != 0)
                            {
                                return;
                            }
                        }

                        if (pObject->pBuildList != NULL)
                        {
                            for (iFrame = 0; iFrame < pObject->pData->dwArrayLength; iFrame++)
                            {
                                pRecord = pObject->pBuildList[iFrame].pRecord;

                                if (pRecord != NULL)
                                {
                                    if (pRecord->pObjectArray != NULL)
                                    {
                                        FreeObjectMemory(pRecord->pObjectArray);
                                    }

                                    pRecord->pObjectArray = NULL;

                                    if (pRecord->pvVertices != NULL)
                                    {
                                        FreeObjectMemory(pRecord->pvVertices);
                                    }

                                    pRecord->pvVertices = NULL;

                                    if (pRecord->pvNormals != NULL)
                                    {
                                        FreeObjectMemory(pRecord->pvNormals);
                                    }

                                    pRecord->pvNormals = NULL;

                                    FreeObjectMemory(pRecord);

                                    pObject->pBuildList[iFrame].pRecord = NULL;
                                }
                            }

                            FreeObjectMemory(pObject->pBuildList);

                            if (GetObjectManagerError() != 0)
                            {
                                dwObjectManagerError = 28;

                                return;
                            }
                        }

                        if (pObject->pData != NULL)
                        {
                            FreeObjectData(pObject->pData, pObject);

                            if (GetObjectManagerError() != 0)
                            {
                                return;
                            }
                        }

                        FreeObjectMemory(pObject);

                        iNextEntry = FmanNextHashEntry(pEntry, NULL);

                        if (iNextEntry == HASH_INDEX_DONE)
                        {
                            pEntry = NULL;
                        }
                        else if (iNextEntry == (intptr_t)&wListEndSentinel10932)
                        {
                            pEntry = NULL;
                            pIndex = NULL;
                        }
                        else
                        {
                            pEntry = (FmanHashEntry *)iNextEntry;
                        }
                    }
                }
                else
                {
                    FreeObjectMemory(pIndex->pEntryList);

                    if (GetObjectManagerError() != 0)
                    {
                        dwObjectManagerError = 31;

                        return;
                    }
                }
            }
        }
    }

    pvFmanBasePointer1A8554 = NULL;
    iFmanAnimatingObjectCount1A8558 = 0;
    dwObjectManagerError = 0;
}

// Address: 0x0011806E
// Address: 0x0011806E
intptr_t FmanNextHashEntry(void *pvRecord, const char *szName)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvIndex = NULL;
    intptr_t iNextEntry = 0;

    if (pvRecord == NULL && szName == NULL)
    {
        return (intptr_t)&wListEndSentinel10932;
    }

    if (szName == NULL)
    {
        iNextEntry = (intptr_t)pvRecord;
        pvIndex = ((FmanHashEntry *)pvRecord)->pIndex;
        iNextEntry = (intptr_t)RemoveListEntry(pvRecord, TRUE);
    }
    else
    {
        pvIndex = pvRecord;
        iNextEntry = (intptr_t)FindHashEntry(szName, (FmanBasePointer *)pvRecord);

        if (iNextEntry != 0)
        {
            iNextEntry = (intptr_t)RemoveListEntry(pvRecord, TRUE);
        }
    }

    if (iNextEntry != HASH_LIST_EMPTY)
    {
        return iNextEntry;
    }

    pvIndex = RemoveListEntry(pvIndex, TRUE);

    if ((intptr_t)pvIndex == HASH_LIST_EMPTY)
    {
        return (intptr_t)&wListEndSentinel10932;
    }

    return HASH_INDEX_DONE;
}

// Address: 0x00118151
// Address: 0x00118151
intptr_t RemoveFmanHashEntry(void *pvRecord, const char *szName)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvIndex = NULL;
    intptr_t iNextEntry = 0;

    if (pvRecord == NULL && szName == NULL)
    {
        return (intptr_t)&wListEndSentinel10932;
    }

    if (szName == NULL)
    {
        pvIndex = ((FmanHashEntry *)pvRecord)->pIndex;
        iNextEntry = (intptr_t)RemoveListEntry(pvRecord, TRUE);
    }
    else
    {
        pvIndex = pvRecord;
        iNextEntry = (intptr_t)FindHashEntry(szName, (FmanBasePointer *)pvRecord);

        if (iNextEntry != 0)
        {
            iNextEntry = (intptr_t)RemoveListEntry(pvRecord, TRUE);
        }
    }

    if (iNextEntry != HASH_LIST_EMPTY)
    {
        return iNextEntry;
    }

    pvIndex = RemoveListEntry(pvIndex, FALSE);

    if ((intptr_t)pvIndex == HASH_LIST_EMPTY)
    {
        return (intptr_t)&wListEndSentinel10932;
    }

    return HASH_INDEX_DONE;
}

// Address: 0x000F0CB8
// Address: 0x000F0CB8
Fman3DStr *GetFmanObjectByHandle(int iHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    Fman3DStr *pObject;

    if (iHandle < 1 || iHandle > dwObjectManagerMaxObjects)
    {
        dwObjectManagerError = 4;


        return NULL;
    }

    pObject = rgpvFmanHandleTable331ED8[iHandle];

    if (pObject == NULL)
    {
        dwObjectManagerError = 36;


        return NULL;
    }

    return pObject;
}

// Address: 0x000F14B2
// Address: 0x000F14B2
FmanBuildEntry *FreeFmanBuildRecord(Fman3DStr *pObject, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanBuildEntry *pEntry = &pObject->pBuildList[iFrame];
    FmanBuildRecord *pRecord = pEntry->pRecord;

    if (pRecord == NULL)
    {
        return NULL;
    }

    FreeObjectMemory(pRecord->pvNormals);
    FreeObjectMemory(pRecord->pvVertices);
    FreeObjectMemory(pRecord->pObjectArray);
    FreeObjectMemory(pRecord);

    pEntry->pRecord = NULL;
    pEntry->byInUse = 0;

    return pEntry;
}

// Address: 0x000EE75D
// Address: 0x000EE75D
int FlushFmanBuildLists()
{
    LOG_INCOMPLETE_FUNCTION()

    FmanHashIndex *pIndex;
    FmanHashEntry *pEntry;
    Fman3DStr *pObject;
    FmanBuildEntry *pBuildEntry;
    int i;

    if (CheckObjectManagerAlreadyOpen() == 0 || pvFmanBasePointer1A8554 == NULL)
    {
        return GetObjectManagerError();
    }

    pIndex = pvFmanBasePointer1A8554->pFirstIndex;

    while (pIndex != NULL)
    {
        if (pIndex->pEntryList != NULL)
        {
            pEntry = pIndex->pEntryList->pNext;

            while (pEntry != NULL)
            {
                pObject = pEntry->pObject;

                if (pObject != NULL)
                {
                    for (i = 0; i < pObject->pData->dwArrayLength; i++)
                    {
                        pBuildEntry = &pObject->pBuildList[i];

                        if (pBuildEntry->pRecord != NULL)
                        {
                            if (pBuildEntry->byInUse == 1)
                            {
                                pBuildEntry->byInUse = 0;
                            }
                            else
                            {
                                FreeFmanBuildRecord(pObject, i);
                            }
                        }
                    }
                }

                pEntry = pEntry->pNext;
            }
        }

        pIndex = pIndex->pNext;
    }

    pvObjectManager331AA0 = pvObjectManagerBufferMemory;
    dwObjectManager331AA8 = 0;
    iFmanVertexScratchIndex336ED8 = 0;
    dwObjectManager331AB0 = 0;
    dwObjectManagerError = 0;

    return 0;
}

// Address: 0x000F094D
// Address: 0x000F094D
int RemoveFmanObject(int iHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    Fman3DStr *pObject = GetFmanObjectByHandle(iHandle);
    FmanHashEntry *pHashEntry;
    FmanBuildRecord *pRecord;
    int i;

    if (pObject == NULL)
    {
        dwObjectManagerError = 24;


        return 24;
    }

    pHashEntry = pObject->pHashEntry;
    pObject->wUseCount--;

    if (pObject->wUseCount > 0)
    {
        dwObjectManagerError = 0;

        return 0;
    }

    if ((pObject->byFlags & FMAN_SHARED_FLAG) == 0)
    {
        FreeObjectFarray(pObject);
    }

    if (pObject->pBuildList != NULL)
    {
        for (i = 0; i < pObject->pData->dwArrayLength; i++)
        {
            pRecord = pObject->pBuildList[i].pRecord;

            if (pRecord != NULL)
            {
                if (pRecord->pObjectArray != NULL)
                {
                    FreeObjectMemory(pRecord->pObjectArray);
                }
                pRecord->pObjectArray = NULL;

                if (pRecord->pvVertices != NULL)
                {
                    FreeObjectMemory(pRecord->pvVertices);
                }
                pRecord->pvVertices = NULL;

                if (pRecord->pvNormals != NULL)
                {
                    FreeObjectMemory(pRecord->pvNormals);
                }
                pRecord->pvNormals = NULL;

                if (pRecord != NULL)
                {
                    FreeObjectMemory(pRecord);
                }

                pObject->pBuildList[i].pRecord = NULL;
            }
        }

        FreeObjectMemory(pObject->pBuildList);

        if (GetObjectManagerError() != 0)
        {
            dwObjectManagerError = 28;

            return 28;
        }
    }

    FreeObjectData(pObject->pData, pObject);

    if (GetObjectManagerError() != 0)
    {

        return GetObjectManagerError();
    }

    iFmanAnimatingObjectCount1A8558--;
    FreeObjectMemory(pObject);

    if (GetObjectManagerError() != 0)
    {
        dwObjectManagerError = 31;

        return 31;
    }

    pHashEntry->pObject = NULL;
    RemoveFmanHashEntry(pHashEntry, NULL);
    rgpvFmanHandleTable331ED8[iHandle] = NULL;
    dwObjectManagerError = 0;

    return 0;
}

// Address: 0x000F0693
// Address: 0x000F0693
int _Om_Add_3D_File(char *strFilePath)
{
    LOG_INCOMPLETE_FUNCTION()

    char strObjectName[64];
    FmanHashEntry *pHashEntry;
    Fman3DStr *pObject;
    int iHandle;
    int iResult;

    pHashEntry = NULL;
    pObject = NULL;

    if (pvFmanBasePointer1A8554 == NULL)
    {
        dwObjectManagerError = 36;

        return 0;
    }

    iFmanAnimatingObjectCount1A8558++;

    if (iFmanAnimatingObjectCount1A8558 > dwObjectManagerMaxObjects)
    {
        sprintf(strDebugMessageBuffer3319D4, "Trying exceeding max number of animating objects with file %s\n", strFilePath);
        dwObjectManagerError = 5;

        return 0;
    }

    if ((int)strlen(strFilePath) > LABEL_MAX_LENGTH)
    {
        sprintf(strDebugMessageBuffer3319D4, "Filename ( %s ) is too long for the Object Manager\n", strFilePath);
        dwObjectManagerError = 37;

        return 0;
    }

    pHashEntry = FindHashEntry(strFilePath, (FmanBasePointer *)pvFmanBasePointer1A8554);

    if (pHashEntry != NULL)
    {
        pObject = pHashEntry->pObject;
        pObject->wUseCount++;
        iFmanAnimatingObjectCount1A8558--;

        return pObject->dwHandle;
    }

    pHashEntry = AddHashEntry((FmanBasePointer *)pvFmanBasePointer1A8554, strFilePath);
    pHashEntry->pObject = (Fman3DStr *)AllocateObjectMemory(sizeof(Fman3DStr));

    if (pHashEntry->pObject == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Trying to allocate FMAN_3D_STR structure for %s in _Om_Add_3D_File", strFilePath);
        dwObjectManagerError = 3;

        return 0;
    }

    pObject = pHashEntry->pObject;
    pObject->wUseCount = 1;
    pObject->pHashEntry = pHashEntry;
    pObject->pData = NULL;
    pObject->pFarray = NULL;
    pObject->dwVirtualCount = 0;
    pObject->byFlags &= ~FMAN_SHARED_FLAG;
    pObject->byFlags &= ~FMAN_SMOOTH_FLAG;

    strcpy(strObjectName, strFilePath);

    iResult = _OmLoadAniObject(strObjectName, pObject);

    if (iResult != 0 || GetObjectManagerError() != 0)
    {
        FreeObjectMemory(pObject);
        FmanNextHashEntry((void *)pHashEntry, NULL);

        return 0;
    }

    pObject->pBuildList = CreateFmanBuildList(pObject->pData->dwArrayLength);
    iHandle = AllocateFmanHandle();

    if (iHandle == -1)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot Allocate a Handle for the 3d Object %s\n", strFilePath);
        dwObjectManagerError = 4;

        return 0;
    }

    pObject->dwHandle = iHandle;
    rgpvFmanHandleTable331ED8[iHandle] = pObject;
    dwObjectManagerError = 0;

    return iHandle;
}

// Address: 0x000F0C58
// Address: 0x000F0C58
int AllocateFmanHandle()
{
    LOG_INCOMPLETE_FUNCTION()

    int iHandle;

    for (iHandle = 1; iHandle < dwObjectManagerMaxObjects; iHandle++)
    {
        if (rgpvFmanHandleTable331ED8[iHandle] == NULL)
        {
            return iHandle;
        }
    }

    return -1;
}
