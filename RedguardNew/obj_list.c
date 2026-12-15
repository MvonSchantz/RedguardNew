
#include "redguard.h"
#include "obj_list.h"
#include "obj_sys.h"

// Address: 0x00010932
short wListEndSentinel10932;

// Address: 0x00130630
Link_List_Entry *CreateListHead(int dwSize)
{
    LOG_INCOMPLETE_FUNCTION()

    Link_List_Entry *pvHead = (Link_List_Entry *)AllocateObjectMemory(dwSize);

    if (pvHead == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Can't allocate memory for Link_List_Entry %d\n", dwSize);
    }

    pvHead->pNext = NULL;
    pvHead->pPrev = NULL;
    pvHead->dwSize = dwSize;

    return pvHead;
}

// Address: 0x0013072A
Link_List_Entry *AddListEntry(Link_List_Entry *pvHead)
{
    LOG_INCOMPLETE_FUNCTION()

    Link_List_Entry *pvEntry = (Link_List_Entry *)AllocateObjectMemory(pvHead->dwSize);

    if (pvEntry == NULL)
    {
        sprintf(strDebugMessageBuffer3319D4, "Can't allocate memory for Link_List_Entry %d\n", pvHead->dwSize);
    }

    if (pvHead->pNext != NULL)
    {
        pvEntry->pNext = pvHead->pNext;
        pvEntry->pPrev = pvHead;
        pvEntry->dwSize = pvHead->dwSize;

        Link_List_Entry *pvFirst = pvHead->pNext;
        pvHead->pNext = pvEntry;
        pvFirst->pPrev = pvEntry;
    }
    else
    {
        pvEntry->pNext = NULL;
        pvEntry->pPrev = pvHead;
        pvEntry->dwSize = pvHead->dwSize;
        pvHead->pNext = pvEntry;
    }

    return pvEntry;
}

// Address: 0x00130801
void *RemoveListEntry(void *pvEntry, int bWalkRemoval)
{
    LOG_INCOMPLETE_FUNCTION()

    Link_List_Entry *pvPrev = ((Link_List_Entry *)pvEntry)->pPrev;
    Link_List_Entry *pvNext = ((Link_List_Entry *)pvEntry)->pNext;

    if (pvNext != NULL)
    {
        pvPrev->pNext = pvNext;
        pvNext->pPrev = pvPrev;
    }
    else if (pvPrev != NULL)
    {
        pvPrev->pNext = NULL;
    }

    FreeObjectMemory(pvEntry);

    if (pvPrev->pNext != NULL || pvPrev->pPrev != NULL || bWalkRemoval == 0)
    {
        return pvPrev;
    }

    FreeObjectMemory(pvPrev);

    return (void *)HASH_LIST_EMPTY;
}
