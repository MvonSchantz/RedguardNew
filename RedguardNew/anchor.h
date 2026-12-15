#ifndef ANCHOR_H
#define ANCHOR_H

#include "redguard.h"

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A6221
extern int bGroupSystemOpen1A6221;

// Address: 0x0009C365
void OpenGroupSystem();

// Address: 0x0009C389
#define GROUP_ANCHOR_COUNT 256

// Address: 0x0009C483
#pragma pack(push, 1)
typedef struct GroupMemberRecord
{
    struct GroupMemberRecord *pNext;  // 0x00
    struct GroupMemberRecord *pPrev;  // 0x04
    struct ObjectRecord *pvObject;  // 0x08
    unsigned char bAnchorIndex;  // 0x0C
} GroupMemberRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(GroupMemberRecordSizeCheck, GroupMemberRecord, 13, 25);

// Address: 0x001F663C
extern GroupMemberRecord *ppUserGroupAnchorChain1F663C[GROUP_ANCHOR_COUNT];

// Address: 0x001F6A3C
extern char rgbUserGroupAnchorFlag1F6A3C[GROUP_ANCHOR_COUNT];

// Address: 0x001F6B3C
extern GroupMemberRecord *ppGroupAnchorChain1F6B3C[GROUP_ANCHOR_COUNT];

// Address: 0x001F6F3C
extern char rgbGroupAnchorFlag1F6F3C[GROUP_ANCHOR_COUNT];

// Address: 0x0009C44B
void *FreeRecordChain(void *pvRecord);

// Address: 0x0009C389
void CloseGroupSystem();

// Address: 0x0009C5F6
GroupMemberRecord *FindGroupAnchor(ObjectRecord *pvObject);

// Address: 0x0009C675
GroupMemberRecord *FindUserGroupAnchor(ObjectRecord *pvObject);

// Address: 0x0009C483
GroupMemberRecord *AddGroupAnchor(ObjectRecord *pvObject);

// Address: 0x0009C544
GroupMemberRecord *AddUserGroupAnchor(ObjectRecord *pvObject);

// Address: 0x0009C8BB
#define GROUP_ANCHOR_IN_USE_MARK 0x80

// Address: 0x0009C8BB
#define GROUP_ANCHOR_SLOT_MASK 0x7F

// Address: 0x0009C878
void UpdateGroupSystem9C878();

// Address: 0x0009C8BB
void UpdateGroupAnchorFlag9C8BB(int iGroupIndex);

// Address: 0x0009CA0B
void UpdateUserGroupAnchorFlag9CA0B(int iUserIndex);

// Address: 0x0009C6F4
intptr_t changegroup(ObjectRecord *pvObject, int iNewGroupIndex);

// Address: 0x0009C7B6
intptr_t changeuser(ObjectRecord *pvObject, int iNewUserIndex);

// Address: 0x0009CB08
intptr_t syncwithgroup(ObjectRecord *pvObject, int iAnchorIndex);

// Address: 0x0009CB9C
intptr_t syncwithuser(ObjectRecord *pvObject, int iAnchorIndex);

// Address: 0x0009CC7A
void resetgroupsync(ObjectRecord *pvObject);

// Address: 0x0009CCD0
void resetusersync(ObjectRecord *pvObject);

// Address: 0x0009CD26
GroupMemberRecord *RunGroupAnchorCommand9CD26(unsigned char bGroupIndex);

// Address: 0x0009CD80

#ifdef __cplusplus
}
#endif

#endif
