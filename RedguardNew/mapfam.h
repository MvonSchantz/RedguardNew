#ifndef MAPFAM_H
#define MAPFAM_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


#pragma pack(push, 1)

typedef struct FamilyMapperRecord
{
    struct FamilyMapperRecord *pNext;  // 0x00
    struct FamilyMapperRecord *pvChildChain;  // 0x04
    ObjectRecord *pvObject;  // 0x08
    float *rgfRotationMatrix;  // 0x0C, 0x51
    struct FamilySlaveRecord *pvSlaveChain;  // 0x10
    int iIndentLevel;  // 0x14
} FamilyMapperRecord;

RECORD_SIZE_CHECK(FamilyMapperRecordSizeCheck, FamilyMapperRecord, 0x18, 44);

typedef struct FamilySlaveRecord
{
    struct FamilySlaveRecord *pNext;  // 0x00
    ObjectRecord *pvObject;  // 0x04
    float *rgfRotationMatrix;  // 0x08, 0x51
} FamilySlaveRecord;

RECORD_SIZE_CHECK(FamilySlaveRecordSizeCheck, FamilySlaveRecord, 0x0C, 24);

#pragma pack(pop)

// Address: 0x001A61D9
extern FamilyMapperRecord *pvFamilyMapperChain1A61D9;

// Address: 0x001A61DD
extern int iFamilyMapperCount1A61DD;

// Address: 0x00099D17
intptr_t IsSlave(ObjectRecord *pvObject);

// Address: 0x001F6080
extern ObjectRecord *pvFamilyMasterTable1F6080[256];

#pragma pack(push, 1)
typedef struct FamilyMapPosition
{
    IntPoint recPosition;  // 0x00
} FamilyMapPosition;
#pragma pack(pop)

RECORD_SIZE_CHECK(FamilyMapPositionSizeCheck, FamilyMapPosition, 0xC, 12);

#pragma pack(push, 1)
typedef struct FamilyMapFlags
{
    IntPoint recAngle;  // 0x00
} FamilyMapFlags;
#pragma pack(pop)

RECORD_SIZE_CHECK(FamilyMapFlagsSizeCheck, FamilyMapFlags, 0xC, 12);

extern FamilyMapPosition rgFamilyMapPosition1F4880[256];
extern FamilyMapFlags rgFamilyMapFlags1F5480[256];

// Address: 0x001A61ED
extern int bFamilySystemOpen1A61ED;

// Address: 0x00098A85
void CloseFamilySystem(void);

// Address: 0x00098A57
void OpenFamilySystem();

// Address: 0x00098AD2
void OpenFamilyMapper();

// Address: 0x00098CF0
void MapFamily(void);

// Address: 0x00099D53
intptr_t IsMaster(ObjectRecord *pvObject);

// Address: 0x00099D8F
IntPoint *GetAngleTripleOfObject(ObjectRecord *pvObject);

// Address: 0x00098BA5
ObjectRecord *FindFamilyMaster(int iFamilyId);

// Address: 0x00098C0E
ObjectRecord *FindNextSlaveMaster(ObjectRecord *pvObject, int iFamilyId);

// Address: 0x00098C7F
ObjectRecord *FindNextSlave(ObjectRecord *pvObject, int iFamilyId);

// Address: 0x00098EBB
char *BuildFamilyLogIndent(int iIndentLevel);

// Address: 0x00099046
FamilySlaveRecord *WriteFamilySlaveChainLog(FamilySlaveRecord *pvChain, int iIndentLevel);

// Address: 0x00098F1A
FamilyMapperRecord *WriteFamilyMapperChainLog(FamilyMapperRecord *pvChain);

// Address: 0x000990C1
FamilyMapperRecord *MapSlaveMasters(ObjectRecord *pvMaster);

// Address: 0x00099323
FamilySlaveRecord *MapSlaves(ObjectRecord *pvMaster);

// Address: 0x00098B6D
FamilySlaveRecord *FreeFamilySlaveChain(FamilySlaveRecord *pvChain);

// Address: 0x00098B1F
FamilyMapperRecord *FreeFamilyMapperChain(FamilyMapperRecord *pvChain);

// Address: 0x00098AEC
FamilyMapperRecord *CloseFamilyMapper(void);

// Address: 0x001A61E1
extern int iUnknown1A61E1;

// Address: 0x001F648C
extern IntPoint recFamilyAngleDelta1F648C;

// Address: 0x001F6498
extern IntPoint recFamilyPosition1F6498;

// Address: 0x001F64A4
extern int iFamilyFrameCount1F64A4;

// Address: 0x000994DB
void MapFamilyFrame();

// Address: 0x00099609
void MapFamilyChildChain(FamilyMapperRecord *pvChain, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta);

// Address: 0x000996CA
void MapFamilySlaveChain(FamilySlaveRecord *pvChain, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta);

// Address: 0x00099718
void MapFamilyMemberPosition(ObjectRecord *pvObject, float *rgfMatrix, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta);

// Address: 0x00099A6B
void MapFamilyMemberPositionNoParentAngles(ObjectRecord *pvObject, float *rgfMatrix, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta);

// Address: 0x001A61E5
extern FamilyMapperRecord *pvFamilyMapperSearchRecord1A61E5;

// Address: 0x001A61E9
extern FamilySlaveRecord *pvFamilySlaveSearchPreviousRecord1A61E9;

// Address: 0x0009A779
FamilySlaveRecord *FindFamilySlaveRecordOfObject(ObjectRecord *pvObject, FamilyMapperRecord *pvChain);

// Address: 0x0009A837
FamilyMapperRecord *FindFamilyMasterRecordOfObject(ObjectRecord *pvObject, FamilyMapperRecord *pvChain);

// Address: 0x0009A89E
FamilyMapperRecord *FindFamilyMasterRecordOfFamily(int iFamily, FamilyMapperRecord *pvChain);

// Address: 0x00099F15
intptr_t attachme(ObjectRecord *pvObject, int iFamily);

// Address: 0x00099DD0
intptr_t detachme(ObjectRecord *pvObject);

// Address: 0x0009A1E6
intptr_t detachslaves(ObjectRecord *pvObject);

// Address: 0x0009A280
intptr_t killslaves(ObjectRecord *pvObject);

// Address: 0x0009A369
intptr_t hideslaves(ObjectRecord *pvObject);

// Address: 0x0009A458
intptr_t showslaves(ObjectRecord *pvObject);

// Address: 0x0009A547
intptr_t disableslaves(ObjectRecord *pvObject);

// Address: 0x0009A660
intptr_t enableslaves(ObjectRecord *pvObject);

// Address: 0x0009A9A5
intptr_t fixslaveangle(ObjectRecord *pvObject, int iAngleAxis, int iAngle);

#ifdef __cplusplus
}
#endif

#endif
