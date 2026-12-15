
#include "redguard.h"
#include "nodeput.h"

#include "andyvid.h"
#include "object.h"
#include "fileio.h"
#include "log.h"
#include "memory.h"
#include "vector.h"

// Address: 0x001880A8
char rgbNodePutFileNameBuffer[NODE_PUT_FILE_NAME_SIZE];

// Address: 0x001A5A46
int iNodePutMode1A5A46;

// Address: 0x001A5A4A
char *pvNodePutFileName = rgbNodePutFileNameBuffer;

// Address: 0x001F3028
int iNodeMarkerIndex1F3028;

// Address: 0x001F302C
IntPoint recWalkMapCentre1F302C;

// Address: 0x001A5A3E
NodeMarkerRecord *pvNodeMarkerList1A5A3E;

// Address: 0x001A5A42
int iNodeMarkerCount1A5A42;

// Address: 0x00084975
void OpenPutNode(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    NodeMarkerRecord *pvMarkerBlock;

    Log("WALK.LOG", "OpenPutNode( %s ) Entry", strFileName);
    ClosePutNode();

    if (strFileName != NULL)
    {
        file = fopenRedguard(strFileName, "rb");
        if (file != NULL)
        {
            iNodeMarkerCount1A5A42 = ReadFileInt(file);
            Log("WALK.LOG", "OpenPutNode( %s ) Total of %d nodes", strFileName, iNodeMarkerCount1A5A42);
            recWalkMapCentre1F302C.iX = ReadFileInt(file) << 8;
            recWalkMapCentre1F302C.iY = ReadFileInt(file) << 8;
            recWalkMapCentre1F302C.iZ = ReadFileInt(file) << 8;
            Log("WALK.LOG", "OpenPutNode( %s ) Centre at (%d,%d,%d)", strFileName,
                recWalkMapCentre1F302C.iX >> 8, recWalkMapCentre1F302C.iY >> 8, recWalkMapCentre1F302C.iZ >> 8);
            ReadFileInt(file);
            pvMarkerBlock = (NodeMarkerRecord *)AllocateMemory(NODE_MARKER_RECORD_SIZE * iNodeMarkerCount1A5A42);
            pvNodeMarkerList1A5A3E = pvMarkerBlock;
            ReadBlock((char *)pvMarkerBlock, NODE_MARKER_RECORD_SIZE * iNodeMarkerCount1A5A42, file);
            CloseFile(file);
        }
    }

    iNodePutMode1A5A46 = 1;
    strcpy(pvNodePutFileName, strFileName);
    Log("WALK.LOG", "OpenPutNode( %s ) Finished", strFileName);
}

// Address: 0x00084AC5
void ClosePutNode()
{
    LOG_INCOMPLETE_FUNCTION()

    Log("WALK.LOG", "ClosePutNode() Entry");

    if (iNodePutMode1A5A46 != 0 && pvNodeMarkerList1A5A3E != NULL)
    {
        FreeMemory((char *)pvNodeMarkerList1A5A3E);
    }

    iNodePutMode1A5A46 = 0;
    iNodeMarkerCount1A5A42 = 0;
    pvNodeMarkerList1A5A3E = NULL;
    memset(pvNodePutFileName, 0, NODE_PUT_FILE_NAME_SIZE);
    Log("WALK.LOG", "ClosePutNode() Finished");
}

// Address: 0x00084B4F
int SavePutNode(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMarkerRecord *pvMarker;
    FILE *file;
    int iMarker;

    pvMarker = pvNodeMarkerList1A5A3E;

    if (iNodePutMode1A5A46 == FALSE)
    {
        return FALSE;
    }

    if (strFileName != NULL)
    {
        strcpy(pvNodePutFileName, strFileName);
    }
    else
    {
        if (pvNodePutFileName == NULL)
        {
            return FALSE;
        }
        strFileName = pvNodePutFileName;
    }

    file = fopenRedguard(strFileName, "wb");
    if (file == NULL)
    {
        return FALSE;
    }

    WriteFileInt(iNodeMarkerCount1A5A42, file);
    WriteFileInt(recWalkMapCentre1F302C.iX >> 8, file);
    WriteFileInt(recWalkMapCentre1F302C.iY >> 8, file);
    WriteFileInt(recWalkMapCentre1F302C.iZ >> 8, file);
    WriteFileInt(0xFFFF, file);

    for (iMarker = 0; iMarker < iNodeMarkerCount1A5A42; ++iMarker)
    {
        WriteFileInt(pvMarker->recPosition.iX, file);
        WriteFileInt(pvMarker->recPosition.iY, file);
        WriteFileInt(pvMarker->recPosition.iZ, file);
        ++pvMarker;
    }

    CloseFile(file);

    return TRUE;
}

// Address: 0x00084C84
void AddDebugNodeMarker84C84(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMarkerRecord *pvMarkerList;
    IntPoint recMarkerPosition;

    recMarkerPosition = pvObject->recPosition;
    recMarkerPosition.iY += pvObject->recSize.recMax.iY << 8;

    if (FindNearestDebugNodeMarker84E2E(pvObject, DEBUG_NODE_MARKER_DISTANCE) == NULL)
    {
        if (iNodeMarkerCount1A5A42 != 0)
        {
            pvMarkerList = (NodeMarkerRecord *)AllocateMemory(NODE_MARKER_RECORD_SIZE * (iNodeMarkerCount1A5A42 + 1));

            memcpy((char *)pvMarkerList + NODE_MARKER_RECORD_SIZE, pvNodeMarkerList1A5A3E, NODE_MARKER_RECORD_SIZE * iNodeMarkerCount1A5A42);
            FreeMemory((char *)pvNodeMarkerList1A5A3E);
        }
        else
        {
            pvMarkerList = (NodeMarkerRecord *)AllocateMemory(NODE_MARKER_RECORD_SIZE);
            recWalkMapCentre1F302C = recMarkerPosition;
        }

        pvMarkerList->recPosition = recMarkerPosition;
        pvNodeMarkerList1A5A3E = pvMarkerList;
        ++iNodeMarkerCount1A5A42;
    }
}

// Address: 0x00084D4F
void RemoveDebugNodeMarker84D4F(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMarkerRecord *pvMarkerList;
    int iTailCount;

    if (FindNearestDebugNodeMarker84E2E(pvObject, DEBUG_NODE_MARKER_DISTANCE) != NULL)
    {
        if (iNodeMarkerCount1A5A42 == 1)
        {
            FreeMemory((char *)pvNodeMarkerList1A5A3E);
            pvNodeMarkerList1A5A3E = NULL;
            iNodeMarkerCount1A5A42 = 0;
        }
        else
        {
            pvMarkerList = (NodeMarkerRecord *)AllocateMemory(NODE_MARKER_RECORD_SIZE * (iNodeMarkerCount1A5A42 - 1));

            if (iNodeMarkerIndex1F3028 > 0)
            {
                memcpy(pvMarkerList, pvNodeMarkerList1A5A3E, NODE_MARKER_RECORD_SIZE * iNodeMarkerIndex1F3028);
            }

            if (iNodeMarkerIndex1F3028 < iNodeMarkerCount1A5A42)
            {
                iTailCount = iNodeMarkerCount1A5A42 - iNodeMarkerIndex1F3028 - 1;
                memcpy((char *)pvMarkerList + NODE_MARKER_RECORD_SIZE * iNodeMarkerIndex1F3028,
                       (char *)pvNodeMarkerList1A5A3E + NODE_MARKER_RECORD_SIZE * (iNodeMarkerIndex1F3028 + 1),
                       NODE_MARKER_RECORD_SIZE * iTailCount);
            }

            FreeMemory((char *)pvNodeMarkerList1A5A3E);
            pvNodeMarkerList1A5A3E = pvMarkerList;
            --iNodeMarkerCount1A5A42;
        }
    }
}

// Address: 0x00084E2E
NodeMarkerRecord *FindNearestDebugNodeMarker84E2E(ObjectRecord *pvObject, int iMaxDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recMarkerPosition;
    NodeMarkerRecord *pvMarker;
    int iMarker;

    pvMarker = pvNodeMarkerList1A5A3E;

    recMarkerPosition = pvObject->recPosition;
    recMarkerPosition.iY += pvObject->recSize.recMax.iY << 8;

    for (iMarker = 0; iMarker < iNodeMarkerCount1A5A42; ++iMarker)
    {
        iNodeMarkerIndex1F3028 = iMarker;

        if (Distance(pvMarker->recPosition.iX - recMarkerPosition.iX, pvMarker->recPosition.iY - recMarkerPosition.iY,
                     pvMarker->recPosition.iZ - recMarkerPosition.iZ) <= iMaxDistance)
        {
            return pvMarker;
        }

        ++pvMarker;
    }

    iNodeMarkerIndex1F3028 = -1;
    return NULL;
}

// Address: 0x00084EDC
int ShowDebugNodeMarkers84EDC()
{
    LOG_INCOMPLETE_FUNCTION()

    NodeMarkerRecord *pvMarker = pvNodeMarkerList1A5A3E;
    int iMarker;

    if (iNodePutMode1A5A46 != 0)
    {
        for (iMarker = 0; iMarker < iNodeMarkerCount1A5A42; ++iMarker)
        {
            ShowMarkerB829A(pvMarker->recPosition.iX >> 8, (pvMarker->recPosition.iY >> 8) - 16, DEBUG_NODE_MARKER_MODE, pvMarker->recPosition.iZ >> 8, -1, 1, 256);
            pvMarker++;
        }

        return iMarker;
    }

    return (int)(intptr_t)pvMarker;
}
