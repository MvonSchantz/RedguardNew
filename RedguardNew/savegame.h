#ifndef SAVEGAME_H
#define SAVEGAME_H

#include <stdio.h>
#include <stdint.h>

#include "camera.h"

#ifdef __cplusplus
extern "C" {
#endif


#pragma pack(push, 1)
typedef struct SavedCameraModeRecord
{
    CameraPositionOffset pos;  // 0x00
    CameraAngleOffset angles;  // 0x0C
    CameraPositionOffset aimPos;  // 0x18
    int iLeftPosition;  // 0x24
    int iUnknown28;  // 0x28
    int iUnknown2C;  // 0x2C
    int iNegativeRightPosition;  // 0x30
    int iUnknown34;  // 0x34
    int iUnknown38;  // 0x38
    int32_t dwPositionX;  // 0x3C
    CameraPositionOffset playerPos;  // 0x40
    int32_t dwAim;  // 0x4C
    int32_t dwPlayerObject;  // 0x50
    CameraPositionOffset target;  // 0x54
    int iDistance;  // 0x60
    int iMinDistance;  // 0x64
    int iFlags;  // 0x68
    int iMaxVelocity;  // 0x6C
} SavedCameraModeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(SavedCameraModeRecordSizeCheck, SavedCameraModeRecord, 0x70, 112);

// Address: 0x0004DCC3
int SaveCameraModeChunk(FILE *file);

// Address: 0x0004DDF7
int LoadCameraModeChunk(FILE *file);


// Address: 0x0004F33B
int HasAutoSave(void);

// Address: 0x001A394F
extern char *strSaveGameVersion;

// Address: 0x001A3987
extern int iSavedGameSlot;

// Address: 0x001A398F
extern char *pvSavedGameText1A398F;

extern char *strPathSAVEGAME;  // Address: 0x001A3957
extern char *strSaveGamePath;  // Address: 0x001A395B

// Address: 0x0004D104
void LoadSavedGame(int iSlotNumber, int iFlags);

// Address: 0x0004D654
void LoadGame(char *strFileName, int iFlags);

typedef struct SaveDataBlock
{
    void * pvData;  // 0x00
    int iSize;  // 0x04
} SaveDataBlock;

// Address: 0x001A399F
extern SaveDataBlock rgSaveGameBlocks[];

// Address: 0x001A3EC7
extern SaveDataBlock rgSaveMapBlocks[];

// Address: 0x0004C9E6
void SaveGameINT(char *strFileName, char *strTitle);



// Address: 0x001F9C0C
extern int iSavedGameSlotToLoad;

// Address: 0x001F93BC
extern char strLoadGamePrompt[256];

// Address: 0x001E9EDC
extern int bLoadedSavedGame1E9EDC;

#define SAVEGAME_PREVIEW_WIDTH 256
#define SAVEGAME_PREVIEW_HEIGHT 192
#define SAVEGAME_PREVIEW_ROW_SIZE 512
#define SAVEGAME_PREVIEW_SIZE 0x18000
#define SAVEGAME_THUMBNAIL_WIDTH 640
#define SAVEGAME_THUMBNAIL_HEIGHT 480
#define SAVEGAME_THUMBNAIL_ROW_SIZE 1280
#define SAVEGAME_THUMBNAIL_SIZE 0x96000

#define SAVE_GAME_SLOT_SEARCH_LAST 300

#define SAVE_GAME_REQUIRED_FREE_BYTES 0xA00000

#define SAVE_GAME_BYTES_PER_MEGABYTE 9.5367431640625e-07f

#define SAVE_GAME_WARNING_COLOR_RED 50.0f
#define SAVE_GAME_WARNING_QUAD_DEPTH 255.0f
#define SAVE_GAME_WARNING_DELAY_MILLISECONDS 4000

#define SCREEN_MESSAGE_CENTER_X 320
#define SCREEN_MESSAGE_CENTER_Y 230
#define SCREEN_MESSAGE_LINE_COUNT 6

#pragma pack(push, 1)

// Address: 0x001A3963
typedef struct SaveGameRecord
{
    struct SaveGameRecord * pNext;  // 0x00
    int iSlotNumber;  // 0x04
    int iSavedGameValue;  // 0x08
    char * strText;  // 0x0C, 0x80
    char * pvThumbnail;  // 0x10
    unsigned int dwModifiedTime;  // 0x14
    int iSaveNumber;  // 0x18
} SaveGameRecord;

#pragma pack(pop)

RECORD_SIZE_CHECK(SaveGameRecordSizeCheck, SaveGameRecord, 0x1C, 40);

// Address: 0x001A3967
extern SaveGameRecord recSaveGamePreview1A3967;

// Address: 0x001A3963
extern SaveGameRecord *pvSaveGameRecordChain;

// Address: 0x001A3953
extern int iSaveGameCount;

// Address: 0x0004F1F7
SaveGameRecord *FindSaveGameRecord(int iSaveNumber);

// Address: 0x0004F177
void DeleteSaveGame(int iSaveNumber);

// Address: 0x0004EA26
int CountSaveGames();

// Address: 0x0004F2D1
void SaveAutoSave(void);

// Address: 0x0004C7C9
void SaveGame(int iSlotNumber, char *strName);

// Address: 0x0004EE55
void CreateSaveGame(int iSlotNumber);

// Address: 0x0004F7B7
void ShowScreenMessage(char *strText);

// Address: 0x0004EDFC
int DeleteSaveGameFile(int iSlotNumber);

// Address: 0x0004EDCE
void RemoveSaveGameRecord(SaveGameRecord *pvRecord);

// Address: 0x0004F0AB
void RenumberSaveGameRecords();

// Address: 0x0004ED84
void FreeSaveGameRecordBlocks(SaveGameRecord *pvRecord);

// Address: 0x0004ECC3
SaveGameRecord *AddSaveGameRecord(SaveGameRecord *pvRecord, int iSlotNumber);

// Address: 0x0004E7CA
int LoadSaveGameRecords(int iFlag);

// Address: 0x0004F583
void CaptureSaveGameThumbnail();

// Address: 0x0004F458
void CaptureSaveGamePreview();

// Address: 0x0004F70A
void FreeSaveGameThumbnail();

// Address: 0x0004E955
int AddNewSaveGame();

// Address: 0x0004F00D
char *GetSaveGamePath(int iSlot);

// Address: 0x0004F246
int FindFreeSaveGameSlot();

// Address: 0x0004EAA1
int ReadSaveGamePreview(char *strFileName, SaveGameRecord *precRecord);

// Address: 0x0004F914
void DoNothingWithCompressedThumbnail(char *pvSource, char *pvDest);



// Address: 0x001E0378
extern int16_t wUnknown1E0378;

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x0004F73C
int DebugRequest4F73C();

