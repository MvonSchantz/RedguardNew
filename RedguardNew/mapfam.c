
#include "redguard.h"
#include "mapfam.h"

#include "andyvid.h"
#include "combat.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "object.h"
#include "rope.h"
#include "task.h"
#include "vector.h"

#include "memory.h"

// Address: 0x001A61D9
FamilyMapperRecord *pvFamilyMapperChain1A61D9;

// Address: 0x001A61DD
int iFamilyMapperCount1A61DD;

// Address: 0x00099D17
intptr_t IsSlave(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bSlaveId != 0;
}

// Address: 0x001F6080
ObjectRecord *pvFamilyMasterTable1F6080[256];

// Address: 0x001F4880
FamilyMapPosition rgFamilyMapPosition1F4880[256];

// Address: 0x001F5480
FamilyMapFlags rgFamilyMapFlags1F5480[256];

// Address: 0x001A61ED
int bFamilySystemOpen1A61ED;

// Address: 0x001F64A8
unsigned char strFamilyLogIndent1F64A8[256];

// Address: 0x00099D53
intptr_t IsMaster(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObject->pvFamily->Flags.bMasterId != 0;
}

// Address: 0x00099D8F
IntPoint *GetAngleTripleOfObject(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsSlave(pvObject) != 0)
    {
        return &pvObject->recAngle2;
    }

    return &pvObject->recAngle;
}

// Address: 0x00098BA5
ObjectRecord *FindFamilyMaster(int iFamilyId)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;

    for (pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
    {
        if (!IsSlave(pvObject) && pvObject->pvFamily->Flags.bMasterId == iFamilyId)
        {
            return pvObject;
        }
    }

    return NULL;
}

// Address: 0x00098C0E
ObjectRecord *FindNextSlaveMaster(ObjectRecord *pvObject, int iFamilyId)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL)
    {
        return NULL;
    }

    while (pvObject != NULL)
    {
        if (IsMaster(pvObject) && pvObject->pvFamily->Flags.bSlaveId == iFamilyId)
        {
            return pvObject;
        }
        pvObject = pvObject->pLast;
    }

    return NULL;
}

// Address: 0x00098C7F
ObjectRecord *FindNextSlave(ObjectRecord *pvObject, int iFamilyId)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == NULL)
    {
        return NULL;
    }

    while (pvObject != NULL)
    {
        if (!IsMaster(pvObject) && pvObject->pvFamily->Flags.bSlaveId == iFamilyId)
        {
            return pvObject;
        }
        pvObject = pvObject->pLast;
    }

    return NULL;
}

// Address: 0x00098EBB
char *BuildFamilyLogIndent(int iIndentLevel)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pvCursor;
    int iSpaces;

    pvCursor = strFamilyLogIndent1F64A8;
    if (iIndentLevel > 0)
    {
        iSpaces = 4 * iIndentLevel;
        if (iSpaces >= 255)
        {
            iSpaces = 254;
        }
        while (--iSpaces != -1)
        {
            *pvCursor++ = ' ';
        }
    }
    *pvCursor = '\0';

    return strFamilyLogIndent1F64A8;
}

// Address: 0x00099046
FamilySlaveRecord *WriteFamilySlaveChainLog(FamilySlaveRecord *pvChain, int iIndentLevel)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilySlaveRecord *pvRecord = pvChain;

    for (; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        Log("FAMILY.LOG", "%sSlave %p at (%d,%d,%d) Next %p, Object %p",
            BuildFamilyLogIndent(iIndentLevel), pvRecord,
            pvRecord->pvObject->recPosition.iX, pvRecord->pvObject->recPosition.iY, pvRecord->pvObject->recPosition.iZ,
            pvRecord->pNext, pvRecord->pvObject);
    }

    return pvRecord;
}

// Address: 0x00098F1A
FamilyMapperRecord *WriteFamilyMapperChainLog(FamilyMapperRecord *pvChain)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvRecord = pvChain;

    if (pvChain != NULL)
    {
        while (pvRecord != NULL)
        {
            Log("FAMILY.LOG", "%sMaster %p, id %d at (%d,%d,%d)", BuildFamilyLogIndent(pvRecord->iIndentLevel), pvRecord,
                pvRecord->pvObject->pvFamily->Flags.bMasterId,
                pvRecord->pvObject->recPosition.iX, pvRecord->pvObject->recPosition.iY, pvRecord->pvObject->recPosition.iZ);
            Log("FAMILY.LOG", "%sNext %p, Object %p, Slave %p, Child %p", BuildFamilyLogIndent(pvRecord->iIndentLevel),
                pvRecord->pNext, pvRecord->pvObject, pvRecord->pvSlaveChain, pvRecord->pvChildChain);
            Log("FAMILY.LOG", "%s{", BuildFamilyLogIndent(pvRecord->iIndentLevel));
            WriteFamilySlaveChainLog(pvRecord->pvSlaveChain, pvRecord->iIndentLevel + 1);
            WriteFamilyMapperChainLog(pvRecord->pvChildChain);
            Log("FAMILY.LOG", "%s}", BuildFamilyLogIndent(pvRecord->iIndentLevel));
            pvRecord = pvRecord->pNext;
        }
    }

    return pvRecord;
}

// Address: 0x00099323
FamilySlaveRecord *MapSlaves(ObjectRecord *pvMaster)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSlave;
    FamilySlaveRecord *pvChain;
    FamilySlaveRecord *pvRecord;
    int iFamilyId;

    pvSlave = recMapSystemState1A37AE.pvMapChainHead;
    iFamilyId = pvMaster->pvFamily->Flags.bMasterId;
    pvChain = NULL;

    Log("GENERAL.LOG", "MapSlaves() Mapping slaves for master id %d", iFamilyId);

    if (iFamilyId == 0)
    {
        return NULL;
    }

    for (pvSlave = FindNextSlave(pvSlave, iFamilyId); pvSlave != NULL; pvSlave = FindNextSlave(pvSlave->pLast, iFamilyId))
    {
        pvRecord = AllocateMemory(sizeof(FamilySlaveRecord));
        pvRecord->pNext = pvChain;
        pvChain = pvRecord;
        pvRecord->pvObject = pvSlave;
        pvRecord->rgfRotationMatrix = &pvMaster->recAnimation.rgfltMatrix2C[0];

        pvSlave->recPosition.iX -= rgFamilyMapPosition1F4880[iFamilyId].recPosition.iX;
        pvSlave->recPosition.iY -= rgFamilyMapPosition1F4880[iFamilyId].recPosition.iY;
        pvSlave->recPosition.iZ -= rgFamilyMapPosition1F4880[iFamilyId].recPosition.iZ;

        if (pvMaster->pvFamily->Flags.bFlag21 == 0)
        {
            pvSlave->recAngle.iX = (pvSlave->recAngle.iX - rgFamilyMapFlags1F5480[iFamilyId].recAngle.iX) & 0x7FF;
            pvSlave->recAngle.iY = (pvSlave->recAngle.iY - rgFamilyMapFlags1F5480[iFamilyId].recAngle.iY) & 0x7FF;
            pvSlave->recAngle.iZ = (pvSlave->recAngle.iZ - rgFamilyMapFlags1F5480[iFamilyId].recAngle.iZ) & 0x7FF;
        }

        RotatePositionByMatrix(&pvSlave->recPosition.iX, &pvSlave->recPosition.iY, &pvSlave->recPosition.iZ, pvRecord->rgfRotationMatrix);

        pvSlave->iPositionX2 = pvSlave->recPosition.iX;
        pvSlave->iPositionY2 = pvSlave->recPosition.iY;
        pvSlave->iPositionZ2 = pvSlave->recPosition.iZ;
    }

    return pvChain;
}

// Address: 0x000990C1
FamilyMapperRecord *MapSlaveMasters(ObjectRecord *pvMaster)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSlaveMaster;
    FamilyMapperRecord *pvChain;
    FamilyMapperRecord *pvRecord;
    int iFamilyId;
    int iSlaveMasterId;

    pvSlaveMaster = recMapSystemState1A37AE.pvMapChainHead;
    iFamilyId = pvMaster->pvFamily->Flags.bMasterId;
    pvChain = NULL;

    if (iFamilyId == 0)
    {
        return NULL;
    }

    Log("GENERAL.LOG", "MapSlaveMasters() Mapping slave masters for master id %d", iFamilyId);

    iFamilyMapperCount1A61DD++;

    for (pvSlaveMaster = FindNextSlaveMaster(pvSlaveMaster, iFamilyId); pvSlaveMaster != NULL;
         pvSlaveMaster = FindNextSlaveMaster(pvSlaveMaster->pLast, iFamilyId))
    {
        Log("GENERAL.LOG", "MapSlaveMasters() Found slave master id %d", pvSlaveMaster->pvFamily->Flags.bMasterId);

        pvRecord = AllocateMemory(sizeof(FamilyMapperRecord));
        pvRecord->pNext = pvChain;
        pvChain = pvRecord;
        pvRecord->iIndentLevel = iFamilyMapperCount1A61DD;

        iSlaveMasterId = pvSlaveMaster->pvFamily->Flags.bMasterId;
        pvFamilyMasterTable1F6080[iSlaveMasterId] = pvSlaveMaster;
        rgFamilyMapPosition1F4880[iSlaveMasterId].recPosition.iX = pvSlaveMaster->recPosition.iX;
        rgFamilyMapPosition1F4880[iSlaveMasterId].recPosition.iY = pvSlaveMaster->recPosition.iY;
        rgFamilyMapPosition1F4880[iSlaveMasterId].recPosition.iZ = pvSlaveMaster->recPosition.iZ;
        rgFamilyMapFlags1F5480[iSlaveMasterId].recAngle.iX = pvSlaveMaster->recAngle.iX;
        rgFamilyMapFlags1F5480[iSlaveMasterId].recAngle.iY = pvSlaveMaster->recAngle.iY;
        rgFamilyMapFlags1F5480[iSlaveMasterId].recAngle.iZ = pvSlaveMaster->recAngle.iZ;

        pvRecord->pvObject = pvSlaveMaster;
        pvRecord->rgfRotationMatrix = &pvMaster->recAnimation.rgfltMatrix2C[0];
        pvRecord->pvChildChain = MapSlaveMasters(pvSlaveMaster);
        pvRecord->pvSlaveChain = MapSlaves(pvSlaveMaster);

        pvSlaveMaster->recPosition.iX -= rgFamilyMapPosition1F4880[iFamilyId].recPosition.iX;
        pvSlaveMaster->recPosition.iY -= rgFamilyMapPosition1F4880[iFamilyId].recPosition.iY;
        pvSlaveMaster->recPosition.iZ -= rgFamilyMapPosition1F4880[iFamilyId].recPosition.iZ;

        if (pvMaster->pvFamily->Flags.bFlag21 == 0)
        {
            pvSlaveMaster->recAngle.iX = (pvSlaveMaster->recAngle.iX - rgFamilyMapFlags1F5480[iFamilyId].recAngle.iX) & 0x7FF;
            pvSlaveMaster->recAngle.iY = (pvSlaveMaster->recAngle.iY - rgFamilyMapFlags1F5480[iFamilyId].recAngle.iY) & 0x7FF;
            pvSlaveMaster->recAngle.iZ = (pvSlaveMaster->recAngle.iZ - rgFamilyMapFlags1F5480[iFamilyId].recAngle.iZ) & 0x7FF;
        }

        RotatePositionByMatrix(&pvSlaveMaster->recPosition.iX, &pvSlaveMaster->recPosition.iY, &pvSlaveMaster->recPosition.iZ,
                               pvRecord->rgfRotationMatrix);

        pvSlaveMaster->iPositionX2 = pvSlaveMaster->recPosition.iX;
        pvSlaveMaster->iPositionY2 = pvSlaveMaster->recPosition.iY;
        pvSlaveMaster->iPositionZ2 = pvSlaveMaster->recPosition.iZ;
    }

    iFamilyMapperCount1A61DD--;

    return pvChain;
}

// Address: 0x00098CF0
// Address: 0x00098CF0
void MapFamily(void)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMaster;
    FamilyMapperRecord *pvRecord;
    int iFamilyId;
    int iMasterId;

    Log("GENERAL.LOG", "MapFamily() Entry, building entire map list");

    iFamilyFrameCount1F64A4 = 0;
    recMapSystemState1A37AE.bEntireMapBuilt = 0;
    BuildEntireMap();

    Log("GENERAL.LOG", "MapFamily() Scanning for masters");

    for (iFamilyId = 1; iFamilyId < 256; iFamilyId++)
    {
        pvMaster = FindFamilyMaster(iFamilyId);
        if (pvMaster != NULL)
        {
            Log("GENERAL.LOG", "MapFamily() Found top master id %d", iFamilyId);

            pvRecord = AllocateMemory(sizeof(FamilyMapperRecord));
            pvRecord->pNext = pvFamilyMapperChain1A61D9;
            pvFamilyMapperChain1A61D9 = pvRecord;
            iFamilyMapperCount1A61DD = 0;
            pvRecord->iIndentLevel = 0;

            iMasterId = pvMaster->pvFamily->Flags.bMasterId;
            pvFamilyMasterTable1F6080[iMasterId] = pvMaster;
            rgFamilyMapPosition1F4880[iMasterId].recPosition.iX = pvMaster->recPosition.iX;
            rgFamilyMapPosition1F4880[iMasterId].recPosition.iY = pvMaster->recPosition.iY;
            rgFamilyMapPosition1F4880[iMasterId].recPosition.iZ = pvMaster->recPosition.iZ;
            rgFamilyMapFlags1F5480[iMasterId].recAngle.iX = pvMaster->recAngle.iX;
            rgFamilyMapFlags1F5480[iMasterId].recAngle.iY = pvMaster->recAngle.iY;
            rgFamilyMapFlags1F5480[iMasterId].recAngle.iZ = pvMaster->recAngle.iZ;

            pvRecord->pvObject = pvMaster;
            pvRecord->rgfRotationMatrix = &pvMaster->recAnimation.rgfltMatrix2C[0];
            pvRecord->pvChildChain = MapSlaveMasters(pvMaster);
            pvRecord->pvSlaveChain = MapSlaves(pvMaster);
        }
    }

    Log("GENERAL.LOG", "MapFamily() Found all Masters");

    if (iDebugFamilyLog == 1)
    {
        Log("GENERAL.LOG", "MapFamily() Creating FAMILY.LOG");
        WriteLogHeader("FAMILY.LOG");
        Log("FAMILY.LOG", "Family system report");
        Log("FAMILY.LOG", "\n");
        WriteFamilyMapperChainLog(pvFamilyMapperChain1A61D9);
    }
}

// Address: 0x00098A85
void CloseFamilySystem()
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < 256; i++)
    {
        pvFamilyMasterTable1F6080[i] = NULL;
    }
    bFamilySystemOpen1A61ED = FALSE;
}

// Address: 0x00098A57
void OpenFamilySystem()
{
    LOG_INCOMPLETE_FUNCTION()

    CloseFamilySystem();

    bFamilySystemOpen1A61ED = TRUE;
    iFamilyFrameCount1F64A4 = 0;
}

// Address: 0x00098AD2
void OpenFamilyMapper()
{
    LOG_INCOMPLETE_FUNCTION()

    CloseFamilySystem();
}

// Address: 0x00098AEC
FamilyMapperRecord *CloseFamilyMapper()
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvResult;

    pvResult = FreeFamilyMapperChain(pvFamilyMapperChain1A61D9);
    pvFamilyMapperChain1A61D9 = NULL;
    iFamilyMapperCount1A61DD = 0;
    return pvResult;
}

// Address: 0x00098B1F
FamilyMapperRecord *FreeFamilyMapperChain(FamilyMapperRecord *pvChain)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvRecord;
    FamilyMapperRecord *pvNext;

    pvRecord = pvChain;
    while (pvRecord != NULL)
    {
        FreeFamilySlaveChain(pvRecord->pvSlaveChain);
        FreeFamilyMapperChain(pvRecord->pvChildChain);
        pvNext = pvRecord->pNext;
        FreeMemory(pvRecord);
        pvRecord = pvNext;
    }
    return pvRecord;
}

// Address: 0x00098B6D
FamilySlaveRecord *FreeFamilySlaveChain(FamilySlaveRecord *pvChain)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilySlaveRecord *pvRecord;
    FamilySlaveRecord *pvNext;

    pvRecord = pvChain;
    while (pvRecord != NULL)
    {
        pvNext = pvRecord->pNext;
        FreeMemory(pvRecord);
        pvRecord = pvNext;
    }
    return pvRecord;
}

// Address: 0x001A61E1
int iUnknown1A61E1;

// Address: 0x001F648C
IntPoint recFamilyAngleDelta1F648C;

// Address: 0x001F6498
IntPoint recFamilyPosition1F6498;

// Address: 0x001F64A4
int iFamilyFrameCount1F64A4;

// Address: 0x00099718
void MapFamilyMemberPosition(ObjectRecord *pvObject, float *rgfMatrix, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recAngleDelta;
    IntPoint recMemberPosition;
    int iFamilySlaveId;
    int iFamilyMasterId;

    recMemberPosition.iX = pvObject->recPosition.iX;
    recMemberPosition.iY = pvObject->recPosition.iY;
    recMemberPosition.iZ = pvObject->recPosition.iZ;

    recAngleDelta = *precAngleDelta;

    if (pvObject->pvFamily->Flags.bFlag21)
    {
        MapFamilyMemberPositionNoParentAngles(pvObject, rgfMatrix, iPositionX, iPositionY, iPositionZ, precAngleDelta);
        return;
    }

    RotateVectorByMatrix(&recMemberPosition.iX, &recMemberPosition.iY, &recMemberPosition.iZ, rgfMatrix);

    recMemberPosition.iX += iPositionX;
    recMemberPosition.iY += iPositionY;
    recMemberPosition.iZ += iPositionZ;

    pvObject->recTargetPosition.iX = pvObject->iPositionX2;
    pvObject->recTargetPosition.iY = pvObject->iPositionY2;
    pvObject->recTargetPosition.iZ = pvObject->iPositionZ2;
    pvObject->iPositionX2 = recMemberPosition.iX;
    pvObject->iPositionY2 = recMemberPosition.iY;
    pvObject->iPositionZ2 = recMemberPosition.iZ;

    pvObject->recAnimation.recPosition.fltX = (float)(recMemberPosition.iX >> 8);
    pvObject->recAnimation.recPosition.fltY = (float)(recMemberPosition.iY >> 8);
    pvObject->recAnimation.recPosition.fltZ = (float)(recMemberPosition.iZ >> 8);

    memcpy(&pvObject->recAnimation.rgfltMatrix2C[0], rgfMatrix, sizeof(pvObject->recAnimation.rgfltMatrix2C));

    RotateMatrixY(&pvObject->recAnimation.rgfltMatrix2C[0], (-(pvObject->recAngle.iY)) & 0x7FF);
    RotateMatrixX(&pvObject->recAnimation.rgfltMatrix2C[0], (-(pvObject->recAngle.iX)) & 0x7FF);
    RotateMatrixZ(&pvObject->recAnimation.rgfltMatrix2C[0], (-(pvObject->recAngle.iZ)) & 0x7FF);

    recFamilyPosition1F6498.iX = recMemberPosition.iX;
    recFamilyPosition1F6498.iY = recMemberPosition.iY;
    recFamilyPosition1F6498.iZ = recMemberPosition.iZ;

    iFamilySlaveId = pvObject->pvFamily->Flags.bSlaveId;

    if (IsMaster(pvObject))
    {
        iFamilyMasterId = pvObject->pvFamily->Flags.bMasterId;

        rgFamilyMapFlags1F5480[iFamilyMasterId].recAngle.iX = (pvObject->recAngle.iX + rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iX) & 0x7FF;
        rgFamilyMapFlags1F5480[iFamilyMasterId].recAngle.iY = (pvObject->recAngle.iY + rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iY) & 0x7FF;
        rgFamilyMapFlags1F5480[iFamilyMasterId].recAngle.iZ = (pvObject->recAngle.iZ + rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iZ) & 0x7FF;

        rgFamilyMapPosition1F4880[iFamilyMasterId].recPosition = recFamilyPosition1F6498;
    }

    pvObject->recAngle3 = pvObject->recAngle2;

    pvObject->recAngle2.iX = (pvObject->recAngle.iX + rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iX) & 0x7FF;
    pvObject->recAngle2.iY = (pvObject->recAngle.iY + rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iY) & 0x7FF;
    pvObject->recAngle2.iZ = (pvObject->recAngle.iZ + rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iZ) & 0x7FF;

    pvObject->recAppliedAngle.iX = (pvObject->recAngle.iX - pvObject->recAppliedAngle.iX + precAngleDelta->iX) & 0x7FF;
    pvObject->recAppliedAngle.iY = (pvObject->recAngle.iY - pvObject->recAppliedAngle.iY + precAngleDelta->iY) & 0x7FF;

    pvObject->wUnknown1A9 = pvObject->recAppliedAngle.iY;

    pvObject->recAppliedAngle.iZ = (pvObject->recAngle.iZ - pvObject->recAppliedAngle.iZ + precAngleDelta->iZ) & 0x7FF;

    recFamilyAngleDelta1F648C.iX = pvObject->recAppliedAngle.iX;
    recFamilyAngleDelta1F648C.iY = pvObject->recAppliedAngle.iY;
    recFamilyAngleDelta1F648C.iZ = pvObject->recAppliedAngle.iZ;
}

// Address: 0x00099A6B
void MapFamilyMemberPositionNoParentAngles(ObjectRecord *pvObject, float *rgfMatrix, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recAngleDelta;
    IntPoint recMemberPosition;
    int iFamilyMasterId;

    recMemberPosition.iX = pvObject->recPosition.iX;
    recMemberPosition.iY = pvObject->recPosition.iY;
    recMemberPosition.iZ = pvObject->recPosition.iZ;

    recAngleDelta = *precAngleDelta;

    RotateVectorByMatrix(&recMemberPosition.iX, &recMemberPosition.iY, &recMemberPosition.iZ, rgfMatrix);

    recMemberPosition.iX += iPositionX;
    recMemberPosition.iY += iPositionY;
    recMemberPosition.iZ += iPositionZ;

    pvObject->recTargetPosition.iX = pvObject->iPositionX2;
    pvObject->recTargetPosition.iY = pvObject->iPositionY2;
    pvObject->recTargetPosition.iZ = pvObject->iPositionZ2;
    pvObject->iPositionX2 = recMemberPosition.iX;
    pvObject->iPositionY2 = recMemberPosition.iY;
    pvObject->iPositionZ2 = recMemberPosition.iZ;

    pvObject->recAnimation.recPosition.fltX = (float)(recMemberPosition.iX >> 8);
    pvObject->recAnimation.recPosition.fltY = (float)(recMemberPosition.iY >> 8);
    pvObject->recAnimation.recPosition.fltZ = (float)(recMemberPosition.iZ >> 8);

    RotateMatrixY(&pvObject->recAnimation.rgfltMatrix2C[0], (-(pvObject->recAngle.iY - pvObject->recAppliedAngle.iY)) & 0x7FF);
    RotateMatrixX(&pvObject->recAnimation.rgfltMatrix2C[0], (-(pvObject->recAngle.iX - pvObject->recAppliedAngle.iX)) & 0x7FF);
    RotateMatrixZ(&pvObject->recAnimation.rgfltMatrix2C[0], (-(pvObject->recAngle.iZ - pvObject->recAppliedAngle.iZ)) & 0x7FF);

    recFamilyPosition1F6498.iX = recMemberPosition.iX;
    recFamilyPosition1F6498.iY = recMemberPosition.iY;
    recFamilyPosition1F6498.iZ = recMemberPosition.iZ;

    if (IsMaster(pvObject))
    {
        iFamilyMasterId = pvObject->pvFamily->Flags.bMasterId;

        rgFamilyMapFlags1F5480[iFamilyMasterId].recAngle.iX = pvObject->recAngle.iX & 0x7FF;
        rgFamilyMapFlags1F5480[iFamilyMasterId].recAngle.iY = pvObject->recAngle.iY & 0x7FF;
        rgFamilyMapFlags1F5480[iFamilyMasterId].recAngle.iZ = pvObject->recAngle.iZ & 0x7FF;

        rgFamilyMapPosition1F4880[iFamilyMasterId].recPosition = recFamilyPosition1F6498;
    }

    pvObject->recAngle3 = pvObject->recAngle2;

    pvObject->recAngle2.iX = pvObject->recAngle.iX & 0x7FF;
    pvObject->recAngle2.iY = pvObject->recAngle.iY & 0x7FF;
    pvObject->recAngle2.iZ = pvObject->recAngle.iZ & 0x7FF;

    recAngleDelta.iX = (pvObject->recAngle.iX - pvObject->recAppliedAngle.iX) & 0x7FF;
    recAngleDelta.iY = (pvObject->recAngle.iY - pvObject->recAppliedAngle.iY) & 0x7FF;
    recAngleDelta.iZ = (pvObject->recAngle.iZ - pvObject->recAppliedAngle.iZ) & 0x7FF;

    recFamilyAngleDelta1F648C.iX = pvObject->recAppliedAngle.iX;
    recFamilyAngleDelta1F648C.iY = pvObject->recAppliedAngle.iY;
    recFamilyAngleDelta1F648C.iZ = pvObject->recAppliedAngle.iZ;
}

// Address: 0x000996CA
void MapFamilySlaveChain(FamilySlaveRecord *pvChain, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilySlaveRecord *pvRecord;

    for (pvRecord = pvChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        MapFamilyMemberPosition(pvRecord->pvObject, pvRecord->rgfRotationMatrix, iPositionX, iPositionY, iPositionZ, precAngleDelta);
    }
}

// Address: 0x00099609
void MapFamilyChildChain(FamilyMapperRecord *pvChain, int iPositionX, int iPositionY, int iPositionZ, const IntPoint *precAngleDelta)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvRecord;
    IntPoint recAngleDelta;
    IntPoint recFramePosition;
    IntPoint recFrameAngleDelta;

    pvRecord = pvChain;
    recAngleDelta = *precAngleDelta;

    while (pvRecord != NULL)
    {
        MapFamilyMemberPosition(pvRecord->pvObject, pvRecord->rgfRotationMatrix, iPositionX, iPositionY, iPositionZ, &recAngleDelta);

        recFramePosition = recFamilyPosition1F6498;
        recFrameAngleDelta = recFamilyAngleDelta1F648C;

        if (pvRecord->pvChildChain != NULL)
        {
            MapFamilyChildChain(pvRecord->pvChildChain, recFamilyPosition1F6498.iX, recFamilyPosition1F6498.iY, recFamilyPosition1F6498.iZ, &recFamilyAngleDelta1F648C);
        }

        if (pvRecord->pvSlaveChain != NULL)
        {
            MapFamilySlaveChain(pvRecord->pvSlaveChain, recFramePosition.iX, recFramePosition.iY, recFramePosition.iZ, &recFrameAngleDelta);
        }

        pvRecord = pvRecord->pNext;
    }
}

// Address: 0x000994DB
void MapFamilyFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvRecord;
    ObjectRecord *pvObject;
    IntPoint recAngleDelta;

    pvRecord = pvFamilyMapperChain1A61D9;

    iFamilyFrameCount1F64A4++;

    while (pvRecord != NULL)
    {
        pvObject = pvRecord->pvObject;

        recAngleDelta.iX = pvObject->recAngle.iX - pvObject->recAppliedAngle.iX;
        recAngleDelta.iY = pvObject->recAngle.iY - pvObject->recAppliedAngle.iY;
        recAngleDelta.iZ = pvObject->recAngle.iZ - pvObject->recAppliedAngle.iZ;

        rgFamilyMapFlags1F5480[pvObject->pvFamily->Flags.bMasterId].recAngle = pvObject->recAngle;
        rgFamilyMapPosition1F4880[pvObject->pvFamily->Flags.bMasterId].recPosition = pvObject->recPosition;

        if (pvRecord->pvChildChain != NULL)
        {
            MapFamilyChildChain(pvRecord->pvChildChain, pvObject->recPosition.iX, pvObject->recPosition.iY, pvObject->recPosition.iZ, &recAngleDelta);
        }

        if (pvRecord->pvSlaveChain != NULL)
        {
            MapFamilySlaveChain(pvRecord->pvSlaveChain, pvObject->recPosition.iX, pvObject->recPosition.iY, pvObject->recPosition.iZ, &recAngleDelta);
        }

        pvRecord = pvRecord->pNext;
    }
}

// Address: 0x001A61E5
FamilyMapperRecord *pvFamilyMapperSearchRecord1A61E5;

// Address: 0x001A61E9
FamilySlaveRecord *pvFamilySlaveSearchPreviousRecord1A61E9;

// Address: 0x00099DD0
// Address: 0x00099DD0
intptr_t detachme(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsSlave(pvObject))
    {
        return 0;
    }

    if (IsMaster(pvObject))
    {
        pvObject->pvFamily->Flags.bSlaveId = 0;

        pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
        if (pvMasterRecord == NULL)
        {
            return 0;
        }

        if (pvFamilyMapperSearchRecord1A61E5 == NULL)
        {
            return 0;
        }

        pvFamilyMapperSearchRecord1A61E5->pvChildChain = NULL;
        pvMasterRecord->pNext = pvFamilyMapperChain1A61D9;
        pvFamilyMapperChain1A61D9 = pvMasterRecord;
    }
    else if (IsSlave(pvObject))
    {
        pvSlaveRecord = FindFamilySlaveRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
        if (pvSlaveRecord == NULL)
        {
            return 0;
        }

        if (pvFamilySlaveSearchPreviousRecord1A61E9 != NULL)
        {
            pvFamilySlaveSearchPreviousRecord1A61E9->pNext = pvSlaveRecord->pNext;
        }
        else
        {
            pvFamilyMapperSearchRecord1A61E5->pvSlaveChain = pvSlaveRecord->pNext;
        }

        pvObject->pvFamily->Flags.bSlaveId = 0;
    }

    pvObject->recPosition.iX = pvObject->iPositionX2;
    pvObject->recPosition.iY = pvObject->iPositionY2;
    pvObject->recPosition.iZ = pvObject->iPositionZ2;

    pvObject->recAngle = pvObject->recAngle2;

    reloadrotation(pvObject);

    return 0;
}

// Address: 0x00099F15
// Address: 0x00099F15
intptr_t attachme(ObjectRecord *pvObject, int iFamily)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilySlaveRecord *pvSlaveRecord;
    IntPoint recMapAngleDelta;

    if (pvObject->pvFamily->Flags.bSlaveId == iFamily || pvObject->pvFamily->Flags.bMasterId == iFamily || iFamily == 0)
    {
        return 0;
    }

    pvChildRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    pvSlaveRecord = FindFamilySlaveRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);

    detachme(pvObject);

    pvMasterRecord = FindFamilyMasterRecordOfFamily(iFamily, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    if (pvChildRecord != NULL)
    {
        pvChildRecord->pNext = pvMasterRecord->pvChildChain;
        pvMasterRecord->pvChildChain = pvChildRecord;
        pvChildRecord->rgfRotationMatrix = pvMasterRecord->pvObject->recAnimation.rgfltMatrix2C;
    }
    else
    {
        if (pvSlaveRecord == NULL)
        {
            pvSlaveRecord = AllocateMemory(sizeof(FamilySlaveRecord));
            memset(pvSlaveRecord, 0, sizeof(FamilySlaveRecord));
            pvSlaveRecord->pvObject = pvObject;
        }

        pvSlaveRecord->pNext = pvMasterRecord->pvSlaveChain;
        pvMasterRecord->pvSlaveChain = pvSlaveRecord;
        pvSlaveRecord->rgfRotationMatrix = pvMasterRecord->pvObject->recAnimation.rgfltMatrix2C;
    }

    pvObject->pvFamily->Flags.bSlaveId = iFamily;

    pvObject->iPositionX2 = pvObject->recPosition.iX;
    pvObject->iPositionY2 = pvObject->recPosition.iY;
    pvObject->iPositionZ2 = pvObject->recPosition.iZ;

    pvObject->recAngle2 = pvObject->recAngle;

    pvObject->recPosition.iX -= rgFamilyMapPosition1F4880[iFamily].recPosition.iX;
    pvObject->recPosition.iY -= rgFamilyMapPosition1F4880[iFamily].recPosition.iY;
    pvObject->recPosition.iZ -= rgFamilyMapPosition1F4880[iFamily].recPosition.iZ;

    if (pvObject->pvFamily->Flags.bFlag21 == 0)
    {
        recMapAngleDelta.iX = (pvObject->recAngle.iX - rgFamilyMapFlags1F5480[iFamily].recAngle.iX) & 0x7FF;
        recMapAngleDelta.iY = (pvObject->recAngle.iY - rgFamilyMapFlags1F5480[iFamily].recAngle.iY) & 0x7FF;
        recMapAngleDelta.iZ = (pvObject->recAngle.iZ - rgFamilyMapFlags1F5480[iFamily].recAngle.iZ) & 0x7FF;

        memcpy(&pvObject->recAnimation.rgfltMatrix2C[0], pvMasterRecord->rgfRotationMatrix, sizeof(pvObject->recAnimation.rgfltMatrix2C));

        RotateMatrixY(&pvObject->recAnimation.rgfltMatrix2C[0], (-recMapAngleDelta.iY) & 0x7FF);
        RotateMatrixX(&pvObject->recAnimation.rgfltMatrix2C[0], (-recMapAngleDelta.iX) & 0x7FF);
        RotateMatrixZ(&pvObject->recAnimation.rgfltMatrix2C[0], (-recMapAngleDelta.iZ) & 0x7FF);

        pvObject->recAppliedAngle = recMapAngleDelta;
        pvObject->recAngle = pvObject->recAppliedAngle;
    }

    RotatePositionByMatrix(&pvObject->recPosition.iX, &pvObject->recPosition.iY, &pvObject->recPosition.iZ, pvMasterRecord->rgfRotationMatrix);

    return 0;
}

// Address: 0x0009A1E6
// Address: 0x0009A1E6
intptr_t detachslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilySlaveRecord *pvSlaveRecord;
    FamilySlaveRecord *pvNextSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return 0;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    if (pvMasterRecord->pvChildChain != NULL)
    {
        detachme(pvMasterRecord->pvChildChain->pvObject);
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvNextSlaveRecord)
    {
        pvNextSlaveRecord = pvSlaveRecord->pNext;
        detachme(pvSlaveRecord->pvObject);
    }

    return 0;
}

// Address: 0x0009A280
// Address: 0x0009A280
intptr_t killslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilyMapperRecord *pvNextChildRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return 0;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
    {
        MarkObjectDead(pvSlaveRecord->pvObject);
    }

    pvChildRecord = pvMasterRecord->pvChildChain;
    pvNextChildRecord = pvChildRecord->pNext;

    while (pvChildRecord != NULL)
    {
        MarkObjectDead(pvChildRecord->pvObject);

        for (pvSlaveRecord = pvChildRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
        {
            MarkObjectDead(pvSlaveRecord->pvObject);
        }

        pvChildRecord = pvChildRecord->pNext;
    }

    if (pvNextChildRecord != NULL)
    {
        return killslaves(pvNextChildRecord->pvObject);
    }

    return 0;
}

// Address: 0x0009A369
// Address: 0x0009A369
intptr_t hideslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilyMapperRecord *pvNextChildRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return 0;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
    {
        pvSlaveRecord->pvObject->bHidden = TRUE;
    }

    pvChildRecord = pvMasterRecord->pvChildChain;
    pvNextChildRecord = pvChildRecord->pNext;

    while (pvChildRecord != NULL)
    {
        pvChildRecord->pvObject->bHidden = TRUE;

        for (pvSlaveRecord = pvChildRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
        {
            pvSlaveRecord->pvObject->bHidden = TRUE;
        }

        pvChildRecord = pvChildRecord->pNext;
    }

    if (pvNextChildRecord != NULL)
    {
        return hideslaves(pvNextChildRecord->pvObject);
    }

    return 0;
}

// Address: 0x0009A458
// Address: 0x0009A458
intptr_t showslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilyMapperRecord *pvNextChildRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return 0;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
    {
        pvSlaveRecord->pvObject->bHidden = FALSE;
    }

    pvChildRecord = pvMasterRecord->pvChildChain;
    pvNextChildRecord = pvChildRecord->pNext;

    while (pvChildRecord != NULL)
    {
        pvChildRecord->pvObject->bHidden = FALSE;

        for (pvSlaveRecord = pvChildRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
        {
            pvSlaveRecord->pvObject->bHidden = FALSE;
        }

        pvChildRecord = pvChildRecord->pNext;
    }

    if (pvNextChildRecord != NULL)
    {
        return hideslaves(pvNextChildRecord->pvObject);
    }

    return 0;
}

// Address: 0x0009A547
// Address: 0x0009A547
intptr_t disableslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilyMapperRecord *pvNextChildRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return 0;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
    {
        pvSlaveRecord->pvObject->bObjectFlags |= 0x1;
    }

    pvChildRecord = pvMasterRecord->pvChildChain;
    pvNextChildRecord = pvChildRecord->pNext;

    while (pvChildRecord != NULL)
    {
        pvChildRecord->pvObject->bObjectFlags |= 0x1;

        for (pvSlaveRecord = pvChildRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
        {
            pvSlaveRecord->pvObject->bObjectFlags |= 0x1;
        }

        pvChildRecord = pvChildRecord->pNext;
    }

    if (pvNextChildRecord != NULL)
    {
        return disableslaves(pvNextChildRecord->pvObject);
    }

    return 0;
}

// Address: 0x0009A660
// Address: 0x0009A660
intptr_t enableslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilyMapperRecord *pvNextChildRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return 0;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return 0;
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
    {
        pvSlaveRecord->pvObject->bObjectFlags &= 0xFE;
    }

    pvChildRecord = pvMasterRecord->pvChildChain;
    pvNextChildRecord = pvChildRecord->pNext;

    while (pvChildRecord != NULL)
    {
        pvChildRecord->pvObject->bObjectFlags &= 0xFE;

        for (pvSlaveRecord = pvChildRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
        {
            pvSlaveRecord->pvObject->bObjectFlags &= 0xFE;
        }

        pvChildRecord = pvChildRecord->pNext;
    }

    if (pvNextChildRecord != NULL)
    {
        return enableslaves(pvNextChildRecord->pvObject);
    }

    return 0;
}

// Address: 0x0009A779
// Address: 0x0009A779
FamilySlaveRecord *FindFamilySlaveRecordOfObject(ObjectRecord *pvObject, FamilyMapperRecord *pvChain)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilySlaveRecord *pvFoundRecord;
    FamilySlaveRecord *pvRecord;

    while (pvChain != NULL)
    {
        pvFamilyMapperSearchRecord1A61E5 = pvChain;
        pvFamilySlaveSearchPreviousRecord1A61E9 = NULL;

        if (pvChain->pvChildChain != NULL)
        {
            pvFoundRecord = FindFamilySlaveRecordOfObject(pvObject, pvChain->pvChildChain);
            if (pvFoundRecord != NULL)
            {
                return pvFoundRecord;
            }
        }

        pvFamilyMapperSearchRecord1A61E5 = pvChain;
        pvFamilySlaveSearchPreviousRecord1A61E9 = NULL;

        for (pvRecord = pvChain->pvSlaveChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
        {
            if (pvRecord->pvObject == pvObject)
            {
                return pvRecord;
            }

            pvFamilySlaveSearchPreviousRecord1A61E9 = pvRecord;
        }

        pvChain = pvChain->pNext;
    }

    return NULL;
}

// Address: 0x0009A837
// Address: 0x0009A837
FamilyMapperRecord *FindFamilyMasterRecordOfObject(ObjectRecord *pvObject, FamilyMapperRecord *pvChain)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvFoundRecord;

    while (pvChain != NULL)
    {
        pvFamilyMapperSearchRecord1A61E5 = pvChain;

        if (pvChain->pvChildChain != NULL)
        {
            pvFoundRecord = FindFamilyMasterRecordOfObject(pvObject, pvChain->pvChildChain);
            if (pvFoundRecord != NULL)
            {
                return pvFoundRecord;
            }
        }

        pvChain = pvChain->pNext;
    }

    return NULL;
}

// Address: 0x0009A89E
// Address: 0x0009A89E
FamilyMapperRecord *FindFamilyMasterRecordOfFamily(int iFamily, FamilyMapperRecord *pvChain)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvFoundRecord;

    while (pvChain != NULL)
    {
        if (pvChain->pvObject->pvFamily->Flags.bMasterId == iFamily)
        {
            return pvChain;
        }

        pvFamilyMapperSearchRecord1A61E5 = pvChain;

        if (pvChain->pvChildChain != NULL)
        {
            pvFoundRecord = FindFamilyMasterRecordOfFamily(iFamily, pvChain->pvChildChain);
            if (pvFoundRecord != NULL)
            {
                return pvFoundRecord;
            }
        }

        pvChain = pvChain->pNext;
    }

    return NULL;
}

// Address: 0x0009A9A5
// Address: 0x0009A9A5
intptr_t fixslaveangle(ObjectRecord *pvObject, int iAngleAxis, int iAngle)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFamilySlaveId;
    int *piAngle;
    int iFamilyAngle;

    if (!IsSlave(pvObject))
    {
        return 0;
    }

    iFamilySlaveId = pvObject->pvFamily->Flags.bSlaveId;

    if (iAngleAxis == 0)
    {
        piAngle = &pvObject->recAngle.iX;
        iFamilyAngle = rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iX;
    }
    else if (iAngleAxis == 1)
    {
        piAngle = &pvObject->recAngle.iY;
        iFamilyAngle = rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iY;
    }
    else
    {
        piAngle = &pvObject->recAngle.iZ;
        iFamilyAngle = rgFamilyMapFlags1F5480[iFamilySlaveId].recAngle.iZ;
    }

    *piAngle = (iAngle - iFamilyAngle) & 0x7FF;

    return 0;
}

