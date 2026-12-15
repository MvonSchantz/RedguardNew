
#include "redguard.h"
#include "usermark.h"

#include "camera.h"
#include "fileio.h"
#include "player.h"
#include "rai.h"
#include "session.h"
#include "task.h"
#include "world.h"

#include <stdio.h>

#include <string.h>

#include <io.h>

// Address: 0x001A6233
int iUserMarkerSessionId1A6233;

// Address: 0x001A6237
static char strsDebugNetworkMarkerFileBuffer[128];
char *strDebugNetworkMarkerFile = strsDebugNetworkMarkerFileBuffer;

// Address: 0x0009CDE9
int ReadUserMarker(char *strFileName, int iMarkerNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    UserMarkerRecord recMarker;
    char strFileId[USER_MARKER_FILE_ID_SIZE + 1] = "UMRK";
    unsigned int iChunkSize;
    int iMarkerOffset;
    FILE *file;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return FALSE;
    }
    ReadBlock(strFileId, USER_MARKER_FILE_ID_SIZE, file);
    if (strcmp(strFileId, "UMRK") != 0)
    {
        CloseFile(file);
        unlink(strFileName);
        SysExit(USER_MARKER_ERROR_FILE_ID);
        return FALSE;
    }
    iChunkSize = ReadBigEndianInt(file);
    if (ReadFileInt(file) != iUserMarkerSessionId1A6233)
    {
        CloseFile(file);
        unlink(strFileName);
        SysExit(USER_MARKER_ERROR_SESSION_ID);
        return FALSE;
    }
    while (iChunkSize > USER_MARKER_FILE_RECORD_SIZE)
    {
        iChunkSize -= USER_MARKER_FILE_RECORD_SIZE;
        iMarkerOffset = ftell(file);
        ReadBlock((char *)&recMarker, USER_MARKER_FILE_RECORD_SIZE, file);
        if (recMarker.iWorldNumber == recWorldLoadState1A3F58.iWorldNumber && recMarker.iMarkerNumber == iMarkerNumber)
        {
            if (bSessionOpen1A4DEA == 1)
            {
                pvPlayerObject->recPosition = recMarker.recPosition;
                pvPlayerObject->iPositionX3 = recMarker.recPosition.iX;
                pvPlayerObject->iPositionY3 = recMarker.recPosition.iY;
                pvPlayerObject->iPositionZ3 = recMarker.recPosition.iZ;
                setrotation(pvPlayerObject, recMarker.recAngle.iX, recMarker.recAngle.iY, recMarker.recAngle.iZ);
                SetCameraScenePosition(recMarker.recCameraPosition.iX, recMarker.recCameraPosition.iY, recMarker.recCameraPosition.iZ);
                SetCameraSceneAngle(recMarker.recCameraAngle.iX, recMarker.recCameraAngle.iY, recMarker.recCameraAngle.iZ);
            }
            CloseFile(file);
            return iMarkerOffset;
        }
    }
    CloseFile(file);
    return FALSE;
}

// Address: 0x0009CF79
int MovePlayerToMapMarker(int iMarker)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvMarker;

    if (bRaiSystemOpen1A640A == FALSE)
    {
        if (iMarker < 0 || iMarker >= RAI_FALLBACK_MARKER_COUNT)
        {
            return FALSE;
        }
        if (rgbMarkerFlag1F7C0C[iMarker] == 0)
        {
            return FALSE;
        }
        pvMarker = (char *)&rgrecMarker1F7C8C[iMarker];
    }
    else
    {
        if (iMarker < 0 || iMarker >= pvRaiChain1A6406->iMarkerCount)
        {
            return FALSE;
        }
        if (pvRaiChain1A6406->pvMarkerFlagBlock[iMarker] != 1)
        {
            return FALSE;
        }
        pvMarker = pvRaiChain1A6406->pvMarkerBlock + 12 * iMarker;
    }

    pvPlayerObject->recPosition = ((MapMarkerRecord *)pvMarker)->recPosition;
    pvPlayerObject->recPosition.iX <<= 8;
    pvPlayerObject->recPosition.iY <<= 8;
    pvPlayerObject->recPosition.iZ <<= 8;
    pvPlayerObject->iPositionX3 = pvPlayerObject->recPosition.iX;
    pvPlayerObject->iPositionY3 = pvPlayerObject->recPosition.iY;
    pvPlayerObject->iPositionZ3 = pvPlayerObject->recPosition.iZ;
    ApplyCameraParameters();

    return TRUE;
}

// Address: 0x0009D089
int FindUserMarkerOffset(char *strFileName, int iMarkerNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    UserMarkerRecord recMarker;
    char strFileId[USER_MARKER_FILE_ID_SIZE + 1] = "UMRK";
    unsigned int iChunkSize;
    int iMarkerOffset;
    FILE *file;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return FALSE;
    }
    ReadBlock(strFileId, USER_MARKER_FILE_ID_SIZE, file);
    if (strcmp(strFileId, "UMRK") != 0)
    {
        CloseFile(file);
        unlink(strFileName);
        SysExit(USER_MARKER_ERROR_FILE_ID);
        return FALSE;
    }
    iChunkSize = ReadBigEndianInt(file);
    if (ReadFileInt(file) != iUserMarkerSessionId1A6233)
    {
        CloseFile(file);
        unlink(strFileName);
        SysExit(USER_MARKER_ERROR_SESSION_ID);
        return FALSE;
    }
    while (iChunkSize > USER_MARKER_FILE_RECORD_SIZE)
    {
        iChunkSize -= USER_MARKER_FILE_RECORD_SIZE;
        iMarkerOffset = ftell(file);
        ReadBlock((char *)&recMarker, USER_MARKER_FILE_RECORD_SIZE, file);
        if (recMarker.iWorldNumber == recWorldLoadState1A3F58.iWorldNumber && recMarker.iMarkerNumber == iMarkerNumber)
        {
            CloseFile(file);
            return iMarkerOffset;
        }
    }
    CloseFile(file);
    return FALSE;
}

// Address: 0x0009D1B3
int WriteUserMarker(char *strFileName, int iMarkerNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    UserMarkerRecord recMarker;
    int iChunkSize;
    int iMarkerOffset;
    FILE *file;

    if (bSessionOpen1A4DEA == FALSE)
    {
        return FALSE;
    }

    recMarker.iWorldNumber = recWorldLoadState1A3F58.iWorldNumber;
    recMarker.iMarkerNumber = iMarkerNumber;
    recMarker.recPosition = pvPlayerObject->recPosition;
    recMarker.recAngle = pvPlayerObject->recAngle;
    recMarker.recCameraPosition = recCameraState1DE95C.recSceneState.recPosition;
    recMarker.recCameraAngle = recCameraState1DE95C.recSceneState.recAngle;

    if (UserMarkerFileIsUsable(strFileName) == FALSE)
    {
        CreateUserMarkerFile(strFileName);
    }

    iMarkerOffset = FindUserMarkerOffset(strFileName, iMarkerNumber);

    if (iMarkerOffset == 0)
    {
        file = fopenRedguard(strFileName, "rb+");
        if (file == NULL)
        {
            SysExit(USER_MARKER_ERROR_WRITE);
        }
        fseek(file, -USER_MARKER_FILE_ID_SIZE, SEEK_END);
        WriteBlock((char *)&recMarker, USER_MARKER_FILE_RECORD_SIZE, file);
        fseek(file, USER_MARKER_FILE_ID_SIZE, SEEK_SET);
        iChunkSize = (int)ReadBigEndianInt(file);
        fseek(file, USER_MARKER_FILE_ID_SIZE, SEEK_SET);
        WriteChunkSize(iChunkSize + USER_MARKER_FILE_RECORD_SIZE, file);
        fseek(file, 0, SEEK_END);
        WriteBlock("END ", USER_MARKER_FILE_ID_SIZE, file);
        CloseFile(file);
        return TRUE;
    }

    file = fopenRedguard(strFileName, "rb+");
    if (file == NULL)
    {
        SysExit(USER_MARKER_ERROR_WRITE);
    }
    fseek(file, iMarkerOffset, SEEK_SET);
    WriteBlock((char *)&recMarker, USER_MARKER_FILE_RECORD_SIZE, file);
    CloseFile(file);

    return TRUE;
}

// Address: 0x0009D351
int UserMarkerFileIsUsable(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char strFileId[USER_MARKER_FILE_ID_SIZE + 1] = "UMRK";
    FILE *file;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return FALSE;
    }
    ReadBlock(strFileId, USER_MARKER_FILE_ID_SIZE, file);
    if (strcmp(strFileId, "UMRK") != 0)
    {
        CloseFile(file);
        return FALSE;
    }
    ReadFileInt(file);
    if (ReadFileInt(file) != iUserMarkerSessionId1A6233)
    {
        CloseFile(file);
        return FALSE;
    }
    CloseFile(file);
    return TRUE;
}

// Address: 0x0009D401
void CreateUserMarkerFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    file = fopenRedguard(strFileName, "wb");
    if (file == NULL)
    {
        SysExit(USER_MARKER_ERROR_CREATE);
        return;
    }
    WriteBlock("UMRK", USER_MARKER_FILE_ID_SIZE, file);
    WriteChunkSize(USER_MARKER_FILE_ID_SIZE, file);
    WriteFileInt(iUserMarkerSessionId1A6233, file);
    WriteBlock("END ", USER_MARKER_FILE_ID_SIZE, file);
    CloseFile(file);
}
