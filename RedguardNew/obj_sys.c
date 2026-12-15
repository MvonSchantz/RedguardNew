
#include "redguard.h"
#include "obj_sys.h"
#include "obj_bld.h"
#include "obj_fman.h"
#include "obj_hash.h"
#include "obj_load.h"
#include "fxtex.h"
#include "memory.h"

// Address: 0x001A3FEF
char *strObjectManagerOrErrorDescription[23] =
{
    "No errors",
    "Manager already open",
    "Manager not open",
    "Out of memory",
    "Invalid handle",
    "Invalid object count",
    "Too many objects",
    "Invalid heap size",
    "File not found",
    "Heap full",
    "No loaded object",
    "Invalid redirect code",
    "File does not exist",
    "Unable to open file",
    "Invalid frame number",
    "Not a valid object",
    "Invalid buffersize",
    "Buffer full",
    "Invalid query",
    "Unknown control flag",
    "File save failed",
    "File read failed",
    "Unable to preprocess"
};

// Address: 0x00331A54
int dwObjectManagerError;

// Address: 0x001A8520
int bObjectManagerOpen;

// Address: 0x00331AAC
void *pvObjectManagerBufferMemory;

// Address: 0x00340D2C
int dwObjectManagerAllocatedBytes;

// Address: 0x00340D1C
int iObjectManagerBlockCount;

// Address: 0x00340D28
void *(*pvObjectManagerAllocateFunction)(size_t size);

// Address: 0x00340D34
int (*pvObjectManagerFreeFunction)(void *pvBlock);

// Address: 0x00340D24
int (*pvObjectManagerFileExistsFunction)(const char *strFileName);

// Address: 0x00340D20
int (*pvObjectManagerFileSizeFunction)(const char *strFileName);

// Address: 0x00340D30
int (*pvObjectManagerLoadFileFunction)(const char *strFileName, void *pvBuffer);

// Address: 0x00340D38
int dwObjectManagerLoadedFileSize;

// Address: 0x001A8524
int dwObjectManagerMaxObjects;

// Address: 0x001A8528
int dwObjectManagerHeapBytes;

// Address: 0x001A852C
int dwObjectManagerBufferBytes;

// Address: 0x003319D4
char strDebugMessageBuffer3319D4[128];

// Address: 0x00331AA0
char *pvObjectManager331AA0;

// Address: 0x00331AA8
int dwObjectManager331AA8;

// Address: 0x00331AB0
int dwObjectManager331AB0;

// Address: 0x00331AB8
int dwObjectManager331AB8;

// Address: 0x000EE38B
void CloseObjectManager(void)
{
    LOG_INCOMPLETE_FUNCTION()

    ResetObjectManagerHooks();
    bObjectManagerOpen = FALSE;
}

// Address: 0x0011788A
void ResetObjectManagerHooks(void)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObjectManagerAllocateFunction = AllocateMemory;
    pvObjectManagerFreeFunction = (int (*)(void *))FreeMemory;
    pvObjectManagerFileExistsFunction = ObjectManagerFileExists;
    pvObjectManagerFileSizeFunction = ObjectManagerFileSize;
    pvObjectManagerLoadFileFunction = ObjectManagerLoadFile;
}

// Address: 0x00117B73
int ObjectManagerFileExists(const char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file = fopen(strFileName, "rb");

    if (file == NULL)
    {
        return FALSE;
    }

    fclose(file);

    return TRUE;
}

// Address: 0x00117ADE
int ObjectManagerFileSize(const char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    if (ObjectManagerFileExists(strFileName) == FALSE)
    {
        return 0;
    }

    FILE *file = fopen(strFileName, "rb");
    fseek(file, 0, SEEK_END);
    int iSize = (int)ftell(file);
    fclose(file);

    return iSize;
}

// Address: 0x00117BE2
int ObjectManagerLoadFile(const char *strFileName, void *pvBuffer)
{
    LOG_INCOMPLETE_FUNCTION()

    dwObjectManagerLoadedFileSize = 0;

    int iSize = ObjectManagerFileSize(strFileName);

    if (iSize == 0)
    {
        dwObjectManagerError = 12;

        return FALSE;
    }

#if defined(PORTED)
    if (pvBuffer == NULL)
#else
    if (*(char *)pvBuffer == 0)
#endif
    {
        dwObjectManagerError = 21;

        return FALSE;
    }

    FILE *file = fopen(strFileName, "rb");

    if (file == NULL)
    {
        dwObjectManagerError = 13;

        return FALSE;
    }

    fread(pvBuffer, iSize, 1, file);
    fclose(file);

    dwObjectManagerLoadedFileSize = iSize;
    dwObjectManagerError = 0;

    return TRUE;
}

// Address: 0x000EE5A7
int SetObjectManagerRedirect(int iRedirectCode, void *pvFunction)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iRedirectCode < 1 || iRedirectCode > 5)
    {
        dwObjectManagerError = 11;

        return 11;
    }

    if (pvFunction != NULL)
    {
        switch (iRedirectCode)
        {
            case 1:
                pvObjectManagerAllocateFunction = (void *(*)(size_t))pvFunction;
                break;
            case 2:
                pvObjectManagerFreeFunction = (int (*)(void *))pvFunction;
                break;
            case 3:
                pvObjectManagerFileExistsFunction = (int (*)(const char *))pvFunction;
                break;
            case 4:
                pvObjectManagerFileSizeFunction = (int (*)(const char *))pvFunction;
                break;
            case 5:
                pvObjectManagerLoadFileFunction = (int (*)(const char *, void *))pvFunction;
                break;
            default:
                dwObjectManagerError = 11;

                return 11;
        }
    }
    else
    {
        switch (iRedirectCode)
        {
            case 1:
                pvObjectManagerAllocateFunction = AllocateMemory;
                break;
            case 2:
                pvObjectManagerFreeFunction = (int (*)(void *))FreeMemory;
                break;
            case 3:
                pvObjectManagerFileExistsFunction = ObjectManagerFileExists;
                break;
            case 4:
                pvObjectManagerFileSizeFunction = ObjectManagerFileSize;
                break;
            case 5:
                pvObjectManagerLoadFileFunction = ObjectManagerLoadFile;
                break;
            default:
                dwObjectManagerError = 11;

                return 11;
        }
    }

    dwObjectManagerError = 0;

    return 0;
}

// Address: 0x000ECC77
int GetObjectManagerError(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return dwObjectManagerError;
}

// Address: 0x000ECBD5
int CheckObjectManagerOpen(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bObjectManagerOpen != FALSE)
    {
        dwObjectManagerError = 0;

        return 0;
    }

    dwObjectManagerError = 2;

    return 2;
}

// Address: 0x00117954
int FreeObjectMemory(void *pvBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = (int)GetMemoryBlockSize(pvBlock);

    if (iResult <= 0)
    {
        dwObjectManagerError = 25;

        return iResult;
    }

    dwObjectManagerAllocatedBytes -= iResult;
    iObjectManagerBlockCount--;

    iResult = pvObjectManagerFreeFunction(pvBlock);
    dwObjectManagerError = 0;

    return iResult;
}

// Address: 0x000EE4FA
int FreeObjectBufferMemory(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (CheckObjectManagerOpen() != 0)
    {
        return GetObjectManagerError();
    }

    FreeObjectMemory(pvObjectManagerBufferMemory);

    if (GetObjectManagerError() != 0)
    {
        dwObjectManagerError = 32;

        return 32;
    }

    Kill3DManager();

    if (GetObjectManagerError() != 0)
    {
        return GetObjectManagerError();
    }

    dwObjectManagerError = 0;

    return 0;
}

// Address: 0x000EE708
// Address: 0x000EE708
char *GetObjectManagerVersionString()
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strDebugMessageBuffer3319D4, "%s", "4.00");

    return strDebugMessageBuffer3319D4;
}

// Address: 0x000EE8F3
// Address: 0x000EE8F3
int ObjmanCreateVirtual(int iParentHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    char strVirtualName[60];
    Fman3DStr *pParentObject;
    FmanHashEntry *pHashEntry;
    Fman3DStr *pVirtualObject;
    int iHandle;
    int iFacesSize;

    if (pvFmanBasePointer1A8554 == NULL)
    {
        return 0;
    }

    pParentObject = GetFmanObjectByHandle(iParentHandle);

    if (pParentObject == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot find parent object while creating a virtual object\n");
        dwObjectManagerError = 4;

        return 0;
    }

    pParentObject->dwVirtualCount++;
    sprintf(strVirtualName, "%s%d", pParentObject->pHashEntry->szName, pParentObject->dwVirtualCount);
    pHashEntry = AddHashEntry((FmanBasePointer *)pvFmanBasePointer1A8554, strVirtualName);
    pHashEntry->pObject = (Fman3DStr *)AllocateObjectMemory(sizeof(Fman3DStr));

    if (pHashEntry->pObject == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Trying to allocate FMAN_3D_STR structure for VIRTUAL %s in ObjmanCreateVirtual", strVirtualName);
        dwObjectManagerError = 3;

        return 0;
    }

    pVirtualObject = pHashEntry->pObject;
    memcpy(pVirtualObject, pParentObject, sizeof(Fman3DStr));
    pVirtualObject->wUseCount = 1;
    pVirtualObject->pHashEntry = pHashEntry;
    pVirtualObject->dwVirtualCount = 0;
    pVirtualObject->byFlags |= FMAN_SHARED_FLAG;

    pVirtualObject->pData = (FmanObjectData *)AllocateObjectMemory(sizeof(FmanObjectData));

    if (pVirtualObject->pData == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Trying to allocate OBJECTHEADER structure for VIRTUAL %s in ObjmanCreateVirtual", strVirtualName);
        dwObjectManagerError = 3;

        return 0;
    }

    memcpy(pVirtualObject->pData, pParentObject->pData, sizeof(FmanObjectData));
    pVirtualObject->pBuildList = CreateFmanBuildList(pVirtualObject->pData->dwArrayLength);

    if (pVirtualObject->pBuildList == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot Create Build List for Virtual Object %s\n", strVirtualName);
        dwObjectManagerError = 38;

        return 0;
    }

    iHandle = AllocateFmanHandle();

    if (iHandle == -1)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot Allocate a Handle for VIRTUAL Object %s\n", strVirtualName);
        dwObjectManagerError = 4;

        return 0;
    }

    pVirtualObject->dwHandle = iHandle;
    rgpvFmanHandleTable331ED8[iHandle] = pVirtualObject;
    iFacesSize = SizeFmanFaceBlock((FmanFaceRecord *)pParentObject->pData->pvFaces, pVirtualObject->pData->iNumberOfFaces);
    pVirtualObject->pData->pvFaces = AllocateObjectMemory(iFacesSize);

    if (pVirtualObject->pData->pvFaces == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot allocate memory for the face list in a VIRTUAL OBJECT\n");
        dwObjectManagerError = 3;

        return 0;
    }

    memcpy(pVirtualObject->pData->pvFaces, pParentObject->pData->pvFaces, iFacesSize);

    return iHandle;
}

// Address: 0x000EEC27
// Address: 0x000EEC27
void *AllocateBufferMemory(int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvBlock;

    dwObjectManager331AA8 += iSize;

    if (dwObjectManager331AA8 < dwObjectManagerBufferBytes)
    {
        pvBlock = pvObjectManager331AA0;
        pvObjectManager331AA0 += iSize;

        return pvBlock;
    }

    sprintf(strDebugMessageBuffer3319D4, "Cannot allocate any BUFFER memory\n");
    dwObjectManagerError = 3;

    return NULL;
}

// Address: 0x000EECB2
// Address: 0x000EECB2
unsigned short *GetTextureArray(int iUserHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    Fman3DStr *pObject;
    unsigned short *pwTextures;
    unsigned short *pwTextureArray;
    FmanFaceRecord *pFaceRecord;
    int i;

    if (pvFmanBasePointer1A8554 == NULL)
    {
        return NULL;
    }

    pObject = GetFmanObjectByHandle(iUserHandle);

    if (pObject == NULL || GetObjectManagerError() != 0)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot find parent object while creating a texture array\n");
        dwObjectManagerError = 4;

        return NULL;
    }

    pwTextures = AllocateBufferMemory(2 * pObject->pData->iNumberOfFaces);
    pwTextureArray = pwTextures;

    if (pwTextures == NULL || GetObjectManagerError() != 0)
    {
        return NULL;
    }

    pFaceRecord = (FmanFaceRecord *)pObject->pData->pvFaces;

    for (i = 0; i < pObject->pData->iNumberOfFaces; i++)
    {
        *pwTextures = pFaceRecord->wTextureIndex;
        pwTextures++;
        pFaceRecord = NextFmanFaceRecord(pFaceRecord);
    }

    return pwTextureArray;
}

// Address: 0x000EEDE0
// Address: 0x000EEDE0
int SetTextureArray(int iUserHandle, unsigned short *pwTextures)
{
    LOG_INCOMPLETE_FUNCTION()

    Fman3DStr *pObject;
    FmanFaceRecord *pFaceRecord;
    int i;
    int dwLoadedTextureCount = recTextureCounters3311AC.dwCounter0;

    if (pvFmanBasePointer1A8554 == NULL)
    {
        return recTextureCounters3311AC.dwCounter0;
    }

    pObject = GetFmanObjectByHandle(iUserHandle);

    if (pObject == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Cannot find parent object while modifying a texture array\n");
        dwObjectManagerError = 4;

        return recTextureCounters3311AC.dwCounter0;
    }

    pFaceRecord = (FmanFaceRecord *)pObject->pData->pvFaces;

    for (i = 0; i < pObject->pData->iNumberOfFaces; i++)
    {
        if (pwTextures[i] != 0)
        {
            pFaceRecord->wTextureIndex = (short)pwTextures[i];
            pFaceRecord->dwTextureHash = AcquireTexture(BuildBsiNameHash(pFaceRecord->wTextureIndex), 0);
            dwObjectManager331AB0 = 1;
        }

        pFaceRecord = NextFmanFaceRecord(pFaceRecord);
    }

    if (recTextureCounters3311AC.dwCounter0 > dwLoadedTextureCount)
    {
        dwObjectManager331AB0 = 1;
    }

    return recTextureCounters3311AC.dwCounter0;
}

// Address: 0x000EE8A8
// Address: 0x000EE8A8
FmanObjectData *GetObjectDataByHandle(int iHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    Fman3DStr *pObject = GetFmanObjectByHandle(iHandle);

    if (pObject == NULL)
    {
        return NULL;
    }

    return pObject->pData;
}

// Address: 0x000EE3B9
int OpenObjectManager(int iMaxObjects, int iHeapBytes, int iBufferBytes)
{
    LOG_INCOMPLETE_FUNCTION()

    if (CheckObjectManagerAlreadyOpen() != 0)
    {
        return 0;
    }

    iFmanVertexScratchIndex336ED8 = 0;
    bObjectManagerOpen = TRUE;
    dwObjectManager331AB8 = 0;
    dwObjectManagerError = 0;
    iObjectManagerBlockCount = 0;
    dwObjectManagerAllocatedBytes = 0;
    dwObjectManagerMaxObjects = iMaxObjects;
    dwObjectManagerHeapBytes = iHeapBytes;
    dwObjectManager331AB0 = 0;

    if (iBufferBytes > 0)
    {
        dwObjectManagerBufferBytes = iBufferBytes;
        dwObjectManager331AA8 = 0;
        pvObjectManager331AA0 = AllocateObjectMemory(iBufferBytes);
        pvObjectManagerBufferMemory = pvObjectManager331AA0;

        if (pvObjectManagerBufferMemory != NULL && GetObjectManagerError() == 0)
        {
            StartFrameManager(iMaxObjects);
            dwObjectManagerError = 0;

            return 1;
        }
        else
        {
            sprintf(strDebugMessageBuffer3319D4,
                    "Cannot Allocate memory for the Temp Mem Buffer size requested is %s\n",
                    (char *)(intptr_t)dwObjectManagerBufferBytes);
            dwObjectManagerError = 3;

            return 3;
        }
    }
    else
    {
        dwObjectManagerError = 16;

        return 0;
    }
}

// Address: 0x000ECC26
int CheckObjectManagerAlreadyOpen(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bObjectManagerOpen != FALSE)
    {
        dwObjectManagerError = 1;

        return 1;
    }

    dwObjectManagerError = 0;

    return 0;
}

// Address: 0x001178DB
void *AllocateObjectMemory(size_t size)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvBlock = pvObjectManagerAllocateFunction(size);

    if (pvBlock == NULL)
    {
        return NULL;
    }

    int iBlockSize = (int)GetMemoryBlockSize(pvBlock);

    if (iBlockSize <= 0 || iBlockSize < (int)size)
    {
        return NULL;
    }

    dwObjectManagerAllocatedBytes += iBlockSize;
    iObjectManagerBlockCount++;

    return pvBlock;
}
