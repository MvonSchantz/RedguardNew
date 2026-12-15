#ifndef OBJ_LIST_H
#define OBJ_LIST_H

#ifdef __cplusplus
extern "C" {
#endif


typedef struct Link_List_Entry
{
    struct Link_List_Entry *pPrev;  // 0x00
    struct Link_List_Entry *pNext;  // 0x04
    int dwSize;  // 0x08
} Link_List_Entry;

#define HASH_LIST_EMPTY 12345

// Address: 0x00130801
void *RemoveListEntry(void *pvEntry, int bWalkRemoval);

// Address: 0x00130630
Link_List_Entry *CreateListHead(int dwSize);

// Address: 0x0013072A
Link_List_Entry *AddListEntry(Link_List_Entry *pvHead);

// Address: 0x00010932
extern short wListEndSentinel10932;

#ifdef __cplusplus
}
#endif

#endif
