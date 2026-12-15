#ifndef LOGBOOK_H
#define LOGBOOK_H

#include "system.h"

#include "3dlib.h"

#ifdef __cplusplus
extern "C" {
#endif


#pragma pack(push, 1)

// Address: 0x00204FE4
typedef struct ScrollWindowState204FE4
{
    int iIndex;  // 0x00
    BitmapEntry * pvBitmaps;  // 0x04
    int iY;  // 0x08
    int iLineCount;  // 0x0C
    int iX;  // 0x10
} ScrollWindowState204FE4;

#pragma pack(pop)

RECORD_SIZE_CHECK(ScrollWindowStateSizeCheck, ScrollWindowState204FE4, 20, 24);

extern ScrollWindowState204FE4 recScrollWindowState204FE4;

#pragma pack(push, 1)
typedef struct LogBookEntry
{
    struct LogBookEntry *ptrNext;  // 0x00
    struct LogBookEntry *ptrPrev;  // 0x04
    char bCharacter;  // 0x08
    int iHeight;  // 0x09
    char *strText;  // 0x0D
} LogBookEntry;
#pragma pack(pop)

RECORD_SIZE_CHECK(LogBookEntrySizeCheck, LogBookEntry, 0x11, 29);

#pragma pack(push, 1)
typedef struct ScrollArtBlock
{
    char *strName;  // 0x00
    IntPoint recPosition;  // 0x04
    IntPoint recInitAngle;  // 0x10
    ResourceSubBlock *pvSubBlock;  // 0x1C
    AnimationRecord recAnimation;  // 0x20
    int iUnknownBC;  // 0xBC
    int iUnknownC0;  // 0xC0
    int iUnknownC4;  // 0xC4
    int iUnknownC8;  // 0xC8
    int iUnknownCC;  // 0xCC
    int iUnknownD0;  // 0xD0
    int iUnknownD4;  // 0xD4
    int iUnknownD8;  // 0xD8
    int iUnknownDC;  // 0xDC
    int iUnknownE0;  // 0xE0
    int iUnknownE4;  // 0xE4
    int iUnknownE8;  // 0xE8
    int iUnknownEC;  // 0xEC
    int iUnknownF0;  // 0xF0
    int iUnknownF4;  // 0xF4
    int iUnknownF8;  // 0xF8
    int iUnknownFC;  // 0xFC
    int iUnknown100;  // 0x100
    int iUnknown104;  // 0x104
} ScrollArtBlock;
#pragma pack(pop)

RECORD_SIZE_CHECK(ScrollArtBlockSizeCheck, ScrollArtBlock, 264, 296);

// Address: 0x001A746F
extern ScrollArtBlock rgScrollArtBlocks1A746F[2];

// Address: 0x001A746E
extern char bLogBookCharacter1A746E;

// Address: 0x00194DFF
extern char strLogEntry194DFF[0xA];

#define LOGBOOK_LOGGED_LABEL_COUNT 400

// Address: 0x00204994
extern int rgiLogBookLabelTable204994[LOGBOOK_LOGGED_LABEL_COUNT];

// Address: 0x00204FD4
extern LogBookEntry *ptrLogBookFirstEntry204FD4;

// Address: 0x00204FD8
extern int iScrollHeight204FD8;

// Address: 0x00204FDC
extern LogBookEntry *ptrFirstVisible204FDC;

// Address: 0x00204FE0
extern int iScrollOffset204FE0;

#define CHUNK_FILE_TAG "RNAV"

#define CHUNK_TAG_LENGTH 4

#define CHUNK_INDEX_LENGTH 12

#define CHUNK_TAG_BUFFER_LENGTH 8

#pragma pack(push, 1)
typedef struct RtxChunk
{
    struct RtxChunk * pNext;  // 0x00
    char strTag[5];  // 0x04
    int iPosition09;  // 0x09
    int iValue0D;  // 0x0D
} RtxChunk;
#pragma pack(pop)

RECORD_SIZE_CHECK(RtxChunkSizeCheck, RtxChunk, 0x11, 0x15);

// Address: 0x000C6CF6
int OpenScrollWindow(void);

// Address: 0x000C6D51
void CloseScrollWindow(void);

// Address: 0x000C7035
void ScrollWindowFrame();

// Address: 0x000C6F2F
int DeleteLogBookFile(void);

// Address: 0x000C6F4E
int CopyLogBookToSaveGame(char *strSaveGamePath);

// Address: 0x000C6FC2
int CopyLogBookFromSaveGame(char *strSaveGamePath);

// Address: 0x000CAC70
int ReadChunkFileIndex(FILE *file);

// Address: 0x000CADA0
RtxChunk *ReadChunkFile(char *strFileName);

// Address: 0x000C70AF
int ReadLogBookEntries();

// Address: 0x000C6E52
void WriteLogBookEntry(char *strText);

// Address: 0x000C6DFB
intptr_t addlog(struct ObjectRecord *pvObject, int iLabel);

// Address: 0x000C72CE
void FreeLogBookEntries();

// Address: 0x000C7332
LogBookEntry *CalculateLogBookScrollHeight();

// Address: 0x000C73ED
void ShowLogBookScreen();


#ifdef __cplusplus
}
#endif

#endif
