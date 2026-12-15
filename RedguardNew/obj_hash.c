
#include "redguard.h"
#include "obj_hash.h"

#include "obj_fman.h"

#include <string.h>

// Address: 0x00340D3C
char strHashMessageBuffer340D3C[256];

// Address: 0x00117D88
int HashName(const char *pszName)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLength = (int)strlen(pszName);
    int iHash = (unsigned char)pszName[0];
    int i;

    for (i = 1; i < iLength; i++)
    {
        iHash = ((unsigned char)pszName[i] + (iHash << 7)) % HASH_NAME_MODULUS;
    }

    return iHash;
}

// Address: 0x00117E0D
FmanHashEntry *FindHashEntry(const char *szName, FmanBasePointer *pBasePointer)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanHashIndex *pIndex = (FmanHashIndex *)pBasePointer;
    FmanHashEntry *pvEntry = NULL;
    int iHashValue = HashName(szName);

    if (iHashValue == 0)
    {
        return NULL;
    }

    while (pIndex != NULL && pIndex->dwHashValue != iHashValue)
    {
        pIndex = pIndex->pNext;
    }

    if (pIndex != NULL)
    {
        pvEntry = pIndex->pEntryList->pNext;

        while (pvEntry != NULL && strcmp(szName, pvEntry->szName) != 0)
        {
            pvEntry = pvEntry->pNext;
        }
    }

    return pvEntry;
}

// Address: 0x00117EB3
FmanHashEntry *AddHashEntry(FmanBasePointer *pBasePointer, const char *szName)
{
    LOG_INCOMPLETE_FUNCTION()

    FmanHashIndex *pIndex;
    FmanHashEntry *pvEntry;
    int iHashValue = HashName(szName);

    if ((int)strlen(szName) >= LABEL_MAX_LENGTH)
    {
        sprintf(strHashMessageBuffer340D3C, "Error String: %s Exceeds LABEL_MAX_LENGTH length!", szName);
    }

    pIndex = pBasePointer->pFirstIndex;

    while (pIndex != NULL && pIndex->dwHashValue != iHashValue)
    {
        pIndex = pIndex->pNext;
    }

    if (pIndex == NULL)
    {
        pIndex = (FmanHashIndex *)AddListEntry((Link_List_Entry *)pBasePointer);
        pIndex->dwHashValue = iHashValue;
        pIndex->pEntryList = (FmanHashEntry *)CreateListHead(sizeof(FmanHashEntry));
        pIndex->pEntryList->pObject = NULL;
        pIndex->pEntryList->pIndex = NULL;

        pvEntry = (FmanHashEntry *)AddListEntry((Link_List_Entry *)pIndex->pEntryList);
        pvEntry->pIndex = pIndex;
        strcpy(pvEntry->szName, szName);
        pvEntry->pObject = NULL;

        return pvEntry;
    }

    pvEntry = pIndex->pEntryList->pNext;

    while (pvEntry != NULL && strcmp(szName, pvEntry->szName) != 0)
    {
        pvEntry = pvEntry->pNext;
    }

    if (pvEntry == NULL)
    {
        pvEntry = (FmanHashEntry *)AddListEntry((Link_List_Entry *)pIndex->pEntryList);
        strcpy(pvEntry->szName, szName);
        pvEntry->pObject = NULL;
        pvEntry->pIndex = pIndex;

        return pvEntry;
    }

    return NULL;
}
