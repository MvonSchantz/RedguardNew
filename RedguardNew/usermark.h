#ifndef USERMARK_H
#define USERMARK_H

#include "redguard.h"

#ifdef __cplusplus
extern "C" {
#endif


#define USER_MARKER_FILE_ID_SIZE 4

#define USER_MARKER_FILE_RECORD_SIZE 56

#define USER_MARKER_ERROR_FILE_ID 160
#define USER_MARKER_ERROR_SESSION_ID 161
#define USER_MARKER_ERROR_CREATE 162
#define USER_MARKER_ERROR_WRITE 163

#pragma pack(push, 1)
typedef struct UserMarkerRecord
{
    int iWorldNumber;  // 0x00
    int iMarkerNumber;  // 0x04
    IntPoint recPosition;  // 0x08
    IntPoint recAngle;  // 0x14
    IntPoint recCameraPosition;  // 0x20
    IntPoint recCameraAngle;  // 0x2C
} UserMarkerRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(UserMarkerRecordSizeCheck, UserMarkerRecord, 56, 56);

// Address: 0x001A6233
extern int iUserMarkerSessionId1A6233;

// Address: 0x001A6237
extern char *strDebugNetworkMarkerFile;

// Address: 0x0009CDE9
int ReadUserMarker(char *strFileName, int iMarkerNumber);

// Address: 0x0009CF79
int MovePlayerToMapMarker(int iMarker);

// Address: 0x0009D089
int FindUserMarkerOffset(char *strFileName, int iMarkerNumber);

// Address: 0x0009D1B3
int WriteUserMarker(char *strFileName, int iMarkerNumber);

// Address: 0x0009D351
int UserMarkerFileIsUsable(char *strFileName);

// Address: 0x0009D401
void CreateUserMarkerFile(char *strFileName);

#ifdef __cplusplus
}
#endif

#endif
