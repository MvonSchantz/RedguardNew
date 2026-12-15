
#include "redguard.h"
#include "library.h"
#include "log.h"
#include "memory.h"
#include "object.h"
#include "rai.h"

#include <string.h>

// Address: 0x001A6196
LibraryRecord *pLibraryRecord1A6196;

// Address: 0x001A619A
int iLibraryObjectCount1A619A;

// Address: 0x001A619E
int bLibraryOpen1A619E;

// Address: 0x001A61A2
int iLibraryUnknown1A61A2;

// Address: 0x00097EA3
void CloseObjectLibrary()
{
    LOG_INCOMPLETE_FUNCTION()

    LibraryRecord *pRecord = pLibraryRecord1A6196;
    LibraryRecord *pNextRecord;

    while (pRecord != NULL)
    {
        pNextRecord = pRecord->pNext;
        if (bRaiSystemOpen1A640A == FALSE)
        {
            if (pRecord->strName != NULL)
            {
                FreeMemory(pRecord->strName);
            }
        }
        FreeMemory(pRecord);
        pRecord = pNextRecord;
    }
    pLibraryRecord1A6196 = NULL;
    iLibraryObjectCount1A619A = 0;
    bLibraryOpen1A619E = 0;
    iLibraryUnknown1A61A2 = 0;
}

// Address: 0x00097E61
// Address: 0x00097E61
void OpenObjectLibrary()
{
    LOG_INCOMPLETE_FUNCTION()

    CloseObjectLibrary();

    pLibraryRecord1A6196 = NULL;
    iLibraryObjectCount1A619A = 0;
    bLibraryOpen1A619E = TRUE;
    iLibraryUnknown1A61A2 = 0;
}

// Address: 0x00097F27
// Address: 0x00097F27
void AddLibraryRecord(struct ObjectRecord *pvObject, char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    LibraryRecord *pvRecord;
    LibraryRecord *pvWalk;
    LibraryRecord **pppLink;

    if (bLibraryOpen1A619E == FALSE)
    {
        return;
    }

    pvRecord = AllocateMemory(sizeof(LibraryRecord));
    pvRecord->pvObject = pvObject;
    pvRecord->wSortKey = pvObject->iId;
    pvRecord->pNext = NULL;

    if (bRaiSystemOpen1A640A != FALSE)
    {
        pvObject->pvNameBlock = strName;
        pvRecord->strName = pvObject->pvNameBlock;
    }
    else
    {
        pvRecord->strName = AllocateMemory(strlen(strName) + 1);
        pvObject->pvNameBlock = AllocateMemory(strlen(strName) + 1);
        strcpy(pvRecord->strName, strName);
        strcpy(pvObject->pvNameBlock, strName);
    }

    if (pLibraryRecord1A6196 == NULL)
    {
        pLibraryRecord1A6196 = pvRecord;
        pvRecord->pNext = NULL;
        return;
    }

    pppLink = NULL;
    for (pvWalk = pLibraryRecord1A6196; ; pvWalk = pvWalk->pNext)
    {
        if (pvWalk == NULL)
        {
            *pppLink = pvRecord;
            return;
        }
        if (pvWalk->pvObject->iId == pvObject->iId)
        {
            break;
        }
        if (pvWalk->pvObject->iId > pvObject->iId)
        {
            pvRecord->pNext = pvWalk;
            if (pppLink != NULL)
            {
                *pppLink = pvRecord;
            }
            else
            {
                pLibraryRecord1A6196 = pvRecord;
            }
            return;
        }
        pppLink = &pvWalk->pNext;
    }

    if (bRaiSystemOpen1A640A == FALSE)
    {
        FreeMemory(pvRecord->strName);
    }
    FreeMemory(pvRecord);
}

// Address: 0x0009809C
ObjectRecord *FindObjectByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    LibraryRecord *pRecord;

    pRecord = pLibraryRecord1A6196;
    Log("GENERAL.LOG", "FindObjectByName( %s ) Entry", strName);
    if (pRecord == NULL || bLibraryOpen1A619E == FALSE)
    {
        Log("GENERAL.LOG", "FindObjectByName( %s ) Exit, library closed or bad entry name", strName);
        return NULL;
    }

    while (pRecord != NULL)
    {
        if (stricmp(strName, pRecord->strName) == 0)
        {
            Log("GENERAL.LOG", "FindObjectByName( %s ) Exit, object found at 0x%p", strName, pRecord->pvObject);
            return pRecord->pvObject;
        }

        pRecord = pRecord->pNext;
    }

    Log("GENERAL.LOG", "FindObjectByName( %s ) Exit, object not found", strName);
    return NULL;
}
