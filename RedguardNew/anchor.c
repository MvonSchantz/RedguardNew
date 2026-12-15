
#include "redguard.h"
#include "anchor.h"
#include "memory.h"

#include "task.h"

#include <windows.h>

// Address: 0x001A6221
int bGroupSystemOpen1A6221;

// Address: 0x001F663C
GroupMemberRecord *ppUserGroupAnchorChain1F663C[GROUP_ANCHOR_COUNT];

// Address: 0x001F6A3C
char rgbUserGroupAnchorFlag1F6A3C[GROUP_ANCHOR_COUNT];

// Address: 0x001F6B3C
GroupMemberRecord *ppGroupAnchorChain1F6B3C[GROUP_ANCHOR_COUNT];

// Address: 0x001F6F3C
char rgbGroupAnchorFlag1F6F3C[GROUP_ANCHOR_COUNT];

// Address: 0x0009C365
// Address: 0x0009C365
void OpenGroupSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    CloseGroupSystem();
    bGroupSystemOpen1A6221 = TRUE;
}

// Address: 0x0009C44B
void *FreeRecordChain(void *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pRecord = (GroupMemberRecord *)pvRecord;
    GroupMemberRecord *pNextRecord = (GroupMemberRecord *)pvRecord;

    while (pRecord != NULL)
    {
        pNextRecord = pRecord->pNext;
        FreeMemory(pRecord);
        pRecord = pNextRecord;
    }
    return pNextRecord;
}

// Address: 0x0009C389
void CloseGroupSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    int iAnchor;

    if (bGroupSystemOpen1A6221 == TRUE)
    {
        for (iAnchor = 0; iAnchor < GROUP_ANCHOR_COUNT; iAnchor++)
        {
            FreeRecordChain(ppGroupAnchorChain1F6B3C[iAnchor]);
            FreeRecordChain(ppUserGroupAnchorChain1F663C[iAnchor]);
        }
    }
    bGroupSystemOpen1A6221 = FALSE;
    for (iAnchor = 0; iAnchor < GROUP_ANCHOR_COUNT; iAnchor++)
    {
        ppUserGroupAnchorChain1F663C[iAnchor] = NULL;
        ppGroupAnchorChain1F6B3C[iAnchor] = ppUserGroupAnchorChain1F663C[iAnchor];
        rgbUserGroupAnchorFlag1F6A3C[iAnchor] = 0;
        rgbGroupAnchorFlag1F6F3C[iAnchor] = rgbUserGroupAnchorFlag1F6A3C[iAnchor];
    }
}

// Address: 0x0009C5F6
GroupMemberRecord *FindGroupAnchor(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pRecord;
    int iGroupIndex = pvObject->pvFamily->Flags.bGroupIndex;

    if (bGroupSystemOpen1A6221 == FALSE || iGroupIndex == 0)
    {
        return NULL;
    }

    for (pRecord = ppGroupAnchorChain1F6B3C[iGroupIndex]; pRecord != NULL; pRecord = pRecord->pNext)
    {
        if (pRecord->pvObject == pvObject)
        {
            return pRecord;
        }
    }

    return NULL;
}

// Address: 0x0009C675
GroupMemberRecord *FindUserGroupAnchor(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pRecord;
    int iUserIndex = pvObject->pvFamily->Flags.bUserIndex;

    if (bGroupSystemOpen1A6221 == FALSE || iUserIndex == 0)
    {
        return NULL;
    }

    for (pRecord = ppUserGroupAnchorChain1F663C[iUserIndex]; pRecord != NULL; pRecord = pRecord->pNext)
    {
        if (pRecord->pvObject == pvObject)
        {
            return pRecord;
        }
    }

    return NULL;
}

// Address: 0x0009C483
GroupMemberRecord *AddGroupAnchor(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pvRecord;
    int iGroupIndex = pvObject->pvFamily->Flags.bGroupIndex;

    if (bGroupSystemOpen1A6221 == FALSE || iGroupIndex == 0)
    {
        return NULL;
    }

    pvRecord = FindGroupAnchor(pvObject);
    if (pvRecord != NULL)
    {
        return pvRecord;
    }

    pvRecord = AllocateMemory(sizeof(GroupMemberRecord));
    memset(pvRecord, 0, sizeof(GroupMemberRecord));
    pvRecord->pNext = ppGroupAnchorChain1F6B3C[iGroupIndex];
    if (ppGroupAnchorChain1F6B3C[iGroupIndex] != NULL)
    {
        ppGroupAnchorChain1F6B3C[iGroupIndex]->pPrev = pvRecord;
    }
    pvRecord->pPrev = NULL;
    pvRecord->pvObject = pvObject;
    pvRecord->bAnchorIndex = 0;
    ppGroupAnchorChain1F6B3C[iGroupIndex] = pvRecord;

    return pvRecord;
}

// Address: 0x0009C544
GroupMemberRecord *AddUserGroupAnchor(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pvRecord;
    int iUserIndex = pvObject->pvFamily->Flags.bUserIndex;

    if (bGroupSystemOpen1A6221 == FALSE || iUserIndex == 0)
    {
        return NULL;
    }

    pvRecord = FindUserGroupAnchor(pvObject);
    if (pvRecord != NULL)
    {
        return pvRecord;
    }

    pvRecord = AllocateMemory(sizeof(GroupMemberRecord));
    pvRecord->pNext = ppUserGroupAnchorChain1F663C[iUserIndex];
    if (ppUserGroupAnchorChain1F663C[iUserIndex] != NULL)
    {
        ppUserGroupAnchorChain1F663C[iUserIndex]->pPrev = pvRecord;
    }
    pvRecord->pPrev = NULL;
    pvRecord->pvObject = pvObject;
    pvRecord->bAnchorIndex = 0;
    ppUserGroupAnchorChain1F663C[iUserIndex] = pvRecord;

    return pvRecord;
}

// Address: 0x0009C878
void UpdateGroupSystem9C878()
{
    LOG_INCOMPLETE_FUNCTION()

    int iGroupIndex;

    for (iGroupIndex = 1; iGroupIndex < GROUP_ANCHOR_COUNT; ++iGroupIndex)
    {
        UpdateGroupAnchorFlag9C8BB(iGroupIndex);
        UpdateUserGroupAnchorFlag9CA0B(iGroupIndex);
    }
}

// Address: 0x0009C8BB
void UpdateGroupAnchorFlag9C8BB(int iGroupIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char rgAnchorSlotMark[GROUP_ANCHOR_COUNT];
    GroupMemberRecord *pvMember;
    int iAnchorSlot;
    int bSyncedMark;
    int iCount;

    bSyncedMark = GROUP_ANCHOR_IN_USE_MARK;

    if (bGroupSystemOpen1A6221 != FALSE && iGroupIndex != 0 && iGroupIndex < GROUP_ANCHOR_COUNT)
    {
        for (iCount = 0; iCount < GROUP_ANCHOR_COUNT; ++iCount)
        {
            rgAnchorSlotMark[iCount] = 0;
        }

        for (pvMember = ppGroupAnchorChain1F6B3C[iGroupIndex]; pvMember != NULL; pvMember = pvMember->pNext)
        {
            if (pvMember->pvObject->pvFamily->Flags.bFlag2B == 0 &&
                (pvMember->bAnchorIndex & GROUP_ANCHOR_IN_USE_MARK) == 0)
            {
                bSyncedMark = 0;
                break;
            }
        }

        for (pvMember = ppGroupAnchorChain1F6B3C[iGroupIndex]; pvMember != NULL; pvMember = pvMember->pNext)
        {
            if (pvMember->pvObject->pvFamily->Flags.bFlag2B == 0)
            {
                rgAnchorSlotMark[pvMember->bAnchorIndex & GROUP_ANCHOR_SLOT_MASK] = 1;
            }
        }

        iAnchorSlot = (unsigned char)rgbGroupAnchorFlag1F6F3C[iGroupIndex];

        for (iCount = 0; iCount < GROUP_ANCHOR_COUNT; ++iCount)
        {
            if (rgAnchorSlotMark[iAnchorSlot] != 0)
            {
                rgbGroupAnchorFlag1F6F3C[iGroupIndex] = (char)(bSyncedMark | iAnchorSlot);
                return;
            }

            iAnchorSlot = (iAnchorSlot + 1) & GROUP_ANCHOR_SLOT_MASK;
        }

        rgbGroupAnchorFlag1F6F3C[iGroupIndex] = (char)bSyncedMark;
    }
}

// Address: 0x0009CA0B
void UpdateUserGroupAnchorFlag9CA0B(int iUserIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char rgAnchorSlotMark[GROUP_ANCHOR_COUNT];
    GroupMemberRecord *pvMember;
    int iAnchorSlot;
    int iCount;

    if (bGroupSystemOpen1A6221 != FALSE && iUserIndex != 0 && iUserIndex < GROUP_ANCHOR_COUNT)
    {
        for (iCount = 0; iCount < GROUP_ANCHOR_COUNT; ++iCount)
        {
            rgAnchorSlotMark[iCount] = 0;
        }

        for (pvMember = ppUserGroupAnchorChain1F663C[iUserIndex]; pvMember != NULL; pvMember = pvMember->pNext)
        {
            if (pvMember->pvObject->pvFamily->Flags.bFlag2B == 0)
            {
                rgAnchorSlotMark[pvMember->bAnchorIndex] = 1;
            }
        }

        iAnchorSlot = (unsigned char)rgbUserGroupAnchorFlag1F6A3C[iUserIndex];

        for (iCount = 0; iCount < GROUP_ANCHOR_COUNT; ++iCount)
        {
            if (rgAnchorSlotMark[iAnchorSlot] != 0)
            {
                rgbUserGroupAnchorFlag1F6A3C[iUserIndex] = (char)iAnchorSlot;
                return;
            }

            iAnchorSlot = (iAnchorSlot + 1) & GROUP_ANCHOR_SLOT_MASK;
        }

        rgbUserGroupAnchorFlag1F6A3C[iUserIndex] = 0;
    }
}

// Address: 0x0009C6F4
intptr_t changegroup(ObjectRecord *pvObject, int iNewGroupIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iGroupIndex = pvObject->pvFamily->Flags.bGroupIndex;
    GroupMemberRecord *pvMember;
    GroupMemberRecord *pvPrev;
    GroupMemberRecord *pvNext;

    if (bGroupSystemOpen1A6221 == FALSE)
    {
        return FALSE;
    }

    if (iGroupIndex != 0)
    {
        pvMember = FindGroupAnchor(pvObject);
        if (pvMember != NULL)
        {
            pvPrev = pvMember->pPrev;
            pvNext = pvMember->pNext;
            if (pvPrev != NULL)
            {
                pvPrev->pNext = pvNext;
            }
            else
            {
                ppGroupAnchorChain1F6B3C[iGroupIndex] = pvNext;
            }
            if (pvNext != NULL)
            {
                pvNext->pPrev = pvPrev;
            }
            FreeMemory(pvMember);
        }
    }

    pvObject->pvFamily->Flags.bGroupIndex = (unsigned char)iNewGroupIndex;
    AddGroupAnchor(pvObject);
    return FALSE;
}

// Address: 0x0009C7B6
intptr_t changeuser(ObjectRecord *pvObject, int iNewUserIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iUserIndex = pvObject->pvFamily->Flags.bUserIndex;
    GroupMemberRecord *pvMember;
    GroupMemberRecord *pvPrev;
    GroupMemberRecord *pvNext;

    if (bGroupSystemOpen1A6221 == FALSE)
    {
        return FALSE;
    }

    if (iUserIndex != 0)
    {
        pvMember = FindUserGroupAnchor(pvObject);
        if (pvMember != NULL)
        {
            pvPrev = pvMember->pPrev;
            pvNext = pvMember->pNext;
            if (pvPrev != NULL)
            {
                pvPrev->pNext = pvNext;
            }
            else
            {
                ppUserGroupAnchorChain1F663C[iUserIndex] = pvNext;
            }
            if (pvNext != NULL)
            {
                pvNext->pPrev = pvPrev;
            }
            FreeMemory(pvMember);
        }
    }

    pvObject->pvFamily->Flags.bUserIndex = (unsigned char)iNewUserIndex;
    AddUserGroupAnchor(pvObject);
    return FALSE;
}

// Address: 0x0009CB08
intptr_t syncwithgroup(ObjectRecord *pvObject, int iAnchorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iGroupIndex = pvObject->pvFamily->Flags.bGroupIndex;
    GroupMemberRecord *pvMember;

    if (bGroupSystemOpen1A6221 == FALSE || iGroupIndex == 0)
    {
        return FALSE;
    }

    pvMember = FindGroupAnchor(pvObject);
    if (pvMember == NULL)
    {
        return FALSE;
    }

    pvMember->bAnchorIndex = (unsigned char)(iAnchorIndex | GROUP_ANCHOR_IN_USE_MARK);
    if (rgbGroupAnchorFlag1F6F3C[iGroupIndex] != pvMember->bAnchorIndex)
    {
        return TRUE;
    }

    pvMember->bAnchorIndex &= (unsigned char)~GROUP_ANCHOR_IN_USE_MARK;
    return FALSE;
}

// Address: 0x0009CB9C
intptr_t syncwithuser(ObjectRecord *pvObject, int iAnchorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iUserIndex = pvObject->pvFamily->Flags.bUserIndex;
    GroupMemberRecord *pvMember;
    GroupMemberRecord *pvChainMember;

    if (bGroupSystemOpen1A6221 == FALSE || iUserIndex == 0)
    {
        return FALSE;
    }

    pvMember = FindUserGroupAnchor(pvObject);
    if (pvMember == NULL)
    {
        return FALSE;
    }

    pvMember->bAnchorIndex = (unsigned char)(iAnchorIndex | GROUP_ANCHOR_IN_USE_MARK);

    for (pvChainMember = ppUserGroupAnchorChain1F663C[iUserIndex]; pvChainMember != NULL; pvChainMember = pvChainMember->pNext)
    {
        if (((ObjectRecord *)pvChainMember->pvObject)->pvFamily->Flags.bFlag2B == 0)
        {
            return TRUE;
        }
    }

    if ((unsigned char)rgbUserGroupAnchorFlag1F6A3C[iUserIndex] != iAnchorIndex)
    {
        return TRUE;
    }

    pvMember->bAnchorIndex &= (unsigned char)~GROUP_ANCHOR_IN_USE_MARK;
    return FALSE;
}

// Address: 0x0009CC7A
void resetgroupsync(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pvMember;

    if (bGroupSystemOpen1A6221 != FALSE && pvObject->pvFamily->Flags.bGroupIndex != 0)
    {
        pvMember = FindGroupAnchor(pvObject);
        if (pvMember != NULL)
        {
            pvMember->bAnchorIndex = 0;
        }
    }
}

// Address: 0x0009CCD0
void resetusersync(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pvMember;

    if (bGroupSystemOpen1A6221 != FALSE && pvObject->pvFamily->Flags.bUserIndex != 0)
    {
        pvMember = FindUserGroupAnchor(pvObject);
        if (pvMember != NULL)
        {
            pvMember->bAnchorIndex = 0;
        }
    }
}

// Address: 0x0009CD26
GroupMemberRecord *RunGroupAnchorCommand9CD26(unsigned char bGroupIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    GroupMemberRecord *pvMember;

    for (pvMember = ppGroupAnchorChain1F6B3C[bGroupIndex]; pvMember != NULL; pvMember = pvMember->pNext)
    {
        GetScriptName(pvMember->pvObject->pvScript);
    }

    return pvMember;
}
