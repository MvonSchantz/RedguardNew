
#include "redguard.h"
#include "pipes.h"

#include "map.h"
#include "mapfam.h"
#include "object.h"
#include "system.h"
#include "vector.h"

// Address: 0x001A5ABC
int iPipeObjectCount1A5ABC;

// Address: 0x001F3138
ObjectRecord *rgpvPipeObjectList1F3138[PIPE_OBJECT_COUNT];

// Address: 0x000868A0
// Address: 0x000868A0
ObjectRecord **pipemygroup(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    int iGroupIndex;
    int iPipeCount;

    pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
    iGroupIndex = pvObject->pvFamily->Flags.bGroupIndex;
    iPipeCount = 0;
    while (pvMapChainHead != NULL)
    {
        if (pvMapChainHead != pvObject && pvMapChainHead->pvFamily->Flags.bGroupIndex == iGroupIndex)
        {
            rgpvPipeObjectList1F3138[iPipeCount] = pvMapChainHead;
            iPipeCount++;
            if (iPipeCount >= PIPE_OBJECT_COUNT)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "pipes.c");
                SysExit(11);
            }
        }
        pvMapChainHead = pvMapChainHead->pLast;
    }
    rgpvPipeObjectList1F3138[iPipeCount] = NULL;
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086963
// Address: 0x00086963
ObjectRecord **pipegroup(ObjectRecord *pvObject, int iGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    int iPipeCount;

    pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
    iPipeCount = 0;
    while (pvMapChainHead != NULL)
    {
        if (pvMapChainHead != pvObject && pvMapChainHead->pvFamily->Flags.bGroupIndex == iGroup)
        {
            rgpvPipeObjectList1F3138[iPipeCount] = pvMapChainHead;
            iPipeCount++;
            if (iPipeCount >= PIPE_OBJECT_COUNT)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "pipes.c");
                SysExit(11);
            }
        }
        pvMapChainHead = pvMapChainHead->pLast;
    }
    rgpvPipeObjectList1F3138[iPipeCount] = NULL;
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086A16
// Address: 0x00086A16
ObjectRecord **pipeuser(ObjectRecord *pvObject, int iUserGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    int iPipeCount;

    pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
    iPipeCount = 0;
    while (pvMapChainHead != NULL)
    {
        if (pvMapChainHead != pvObject && pvMapChainHead->pvFamily->Flags.bUserIndex == iUserGroup)
        {
            rgpvPipeObjectList1F3138[iPipeCount] = pvMapChainHead;
            iPipeCount++;
            if (iPipeCount >= PIPE_OBJECT_COUNT)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "pipes.c");
                SysExit(11);
            }
        }
        pvMapChainHead = pvMapChainHead->pLast;
    }
    rgpvPipeObjectList1F3138[iPipeCount] = NULL;
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086AC9
// Address: 0x00086AC9
ObjectRecord **pipeslaves(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    iPipeObjectCount1A5ABC = 0;
    AppendFamilyObjectsToPipeList(pvObject);
    if (iPipeObjectCount1A5ABC >= PIPE_OBJECT_COUNT)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pipes.c");
        SysExit(11);
    }
    rgpvPipeObjectList1F3138[iPipeObjectCount1A5ABC] = NULL;
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086B3D
// Address: 0x00086B3D
void AppendFamilyObjectsToPipeList(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;
    FamilyMapperRecord *pvChildRecord;
    FamilyMapperRecord *pvNextChildRecord;
    FamilySlaveRecord *pvSlaveRecord;

    if (!IsMaster(pvObject))
    {
        return;
    }

    pvMasterRecord = FindFamilyMasterRecordOfObject(pvObject, pvFamilyMapperChain1A61D9);
    if (pvMasterRecord == NULL)
    {
        return;
    }

    for (pvSlaveRecord = pvMasterRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
    {
        if (iPipeObjectCount1A5ABC >= PIPE_OBJECT_COUNT)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "pipes.c");
            SysExit(11);
        }
        rgpvPipeObjectList1F3138[iPipeObjectCount1A5ABC++] = pvSlaveRecord->pvObject;
    }

    pvChildRecord = pvMasterRecord->pvChildChain;
    pvNextChildRecord = pvChildRecord->pNext;
    while (pvChildRecord != NULL)
    {
        if (iPipeObjectCount1A5ABC >= PIPE_OBJECT_COUNT)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "pipes.c");
            SysExit(11);
        }
        rgpvPipeObjectList1F3138[iPipeObjectCount1A5ABC++] = pvChildRecord->pvObject;
        for (pvSlaveRecord = pvChildRecord->pvSlaveChain; pvSlaveRecord != NULL; pvSlaveRecord = pvSlaveRecord->pNext)
        {
            if (iPipeObjectCount1A5ABC >= PIPE_OBJECT_COUNT)
            {
                SysExit(11);
            }
            rgpvPipeObjectList1F3138[iPipeObjectCount1A5ABC++] = pvSlaveRecord->pvObject;
        }
        pvChildRecord = pvChildRecord->pNext;
    }

    if (pvNextChildRecord != NULL)
    {
        AppendFamilyObjectsToPipeList(pvNextChildRecord->pvObject);
    }
}

// Address: 0x00086CA9
// Address: 0x00086CA9
ObjectRecord **pipemasters(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyMapperRecord *pvMasterRecord;

    iPipeObjectCount1A5ABC = 0;
    rgpvPipeObjectList1F3138[0] = NULL;
    while (IsSlave(pvObject))
    {
        if (FindFamilySlaveRecordOfObject(pvObject, pvFamilyMapperChain1A61D9) == NULL)
        {
            return rgpvPipeObjectList1F3138;
        }

        pvMasterRecord = pvFamilyMapperSearchRecord1A61E5;
        if (pvMasterRecord == NULL)
        {
            return rgpvPipeObjectList1F3138;
        }

        if (iPipeObjectCount1A5ABC >= PIPE_OBJECT_COUNT)
        {
            SysExit(11);
        }

        pvObject = pvMasterRecord->pvObject;
        rgpvPipeObjectList1F3138[iPipeObjectCount1A5ABC++] = pvObject;
    }
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086D62
// Address: 0x00086D62
ObjectRecord **pipearoundme(ObjectRecord *pvObject, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    int iPipeCount;

    pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
    iPipeCount = 0;
    while (pvMapChainHead != NULL)
    {
        if (pvMapChainHead != pvObject
            && Distance(pvMapChainHead->recPosition.iX - pvObject->recPosition.iX,
                        pvMapChainHead->recPosition.iY - pvObject->recPosition.iY,
                        pvMapChainHead->recPosition.iZ - pvObject->recPosition.iZ) <= iDistance)
        {
            rgpvPipeObjectList1F3138[iPipeCount] = pvMapChainHead;
            iPipeCount++;
            if (iPipeCount >= PIPE_OBJECT_COUNT)
            {
                SysExit(11);
            }
        }
        pvMapChainHead = pvMapChainHead->pLast;
    }
    rgpvPipeObjectList1F3138[iPipeCount] = NULL;
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086E33
// Address: 0x00086E33
ObjectRecord **pipearoundpos(ObjectRecord *pvObject, int iX, int iY, int iZ, int iDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    int iPipeCount;

    pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
    iPipeCount = 0;
    while (pvMapChainHead != NULL)
    {
        if (pvMapChainHead != pvObject
            && Distance(pvMapChainHead->recPosition.iX - iX,
                        pvMapChainHead->recPosition.iY - iY,
                        pvMapChainHead->recPosition.iZ - iZ) <= iDistance)
        {
            rgpvPipeObjectList1F3138[iPipeCount] = pvMapChainHead;
            iPipeCount++;
            if (iPipeCount >= PIPE_OBJECT_COUNT)
            {
                SysExit(11);
            }
        }
        pvMapChainHead = pvMapChainHead->pLast;
    }
    rgpvPipeObjectList1F3138[iPipeCount] = NULL;
    return rgpvPipeObjectList1F3138;
}

// Address: 0x00086EE9
// Address: 0x00086EE9
ObjectRecord **pipehidden(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    int iPipeCount;

    pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
    iPipeCount = 0;
    while (pvMapChainHead != NULL)
    {
        if (pvMapChainHead != pvObject && pvMapChainHead->bHidden != 0)
        {
            rgpvPipeObjectList1F3138[iPipeCount] = pvMapChainHead;
            iPipeCount++;
            if (iPipeCount >= PIPE_OBJECT_COUNT)
            {
                SysExit(11);
            }
        }
        pvMapChainHead = pvMapChainHead->pLast;
    }
    rgpvPipeObjectList1F3138[iPipeCount] = NULL;
    return rgpvPipeObjectList1F3138;
}
