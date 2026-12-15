#ifndef DISK_H
#define DISK_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000D7B6D
typedef struct tFileBlock
{
    struct tFileBlock *pNext;
    FILE *file;
    void *pvBuffer;
    char chIndex;
} tFileBlock;

// Address: 0x000D7C27
typedef struct tRegistryBlock
{
    struct tRegistryBlock *pNext;
    char *strFileSpec;  // 0x04
    char *strArchivePath;  // 0x08
} tRegistryBlock;

// Address: 0x000E9F23
typedef struct tArchiveEntryData
{
    char *strName;  // 0x00
    int iHours;  // 0x04
    int iMinutes;  // 0x08
    int iMonth;  // 0x0C
    int iDay;  // 0x10
    int iYear;  // 0x14
    int iSize;  // 0x18
    int iAttributes;  // 0x1C
} tArchiveEntryData;

// Address: 0x000E9F2E
typedef struct tArchiveEntry
{
    void *pvUnknown0;  // 0x00
    tArchiveEntryData *pEntryData;  // 0x04
    int iChunkId;  // 0x08
    int iCompressed;  // 0x0C
} tArchiveEntry;

// Address: 0x000D7AE0
int OpenDiskSystem(int iFlags);

// Address: 0x000D7BE0
void CloseDiskSystem(void);



extern tFileBlock *pvFileChain;  // Address: 0x001A79B8
extern int i32BitBufferCount;  // Address: 0x001A79BC
extern int i32BitBufferHits;  // Address: 0x001A79C0
extern char *pvDiskPath;  // Address: 0x001A79C4
extern int iDiskSystemFlags;  // Address: 0x001A79C8
extern tRegistryBlock *pvRegistryChain;  // Address: 0x001A79CC
extern int iRegistryHits;  // Address: 0x001A79D0
extern int bDiskSystemActive;  // Address: 0x001A79D4

// Address: 0x00162E00
typedef struct DiskWindowTable162E00
{
    unsigned short rgwSelector[16];  // 0x00
    unsigned int rgdwLinear[16];  // 0x20
} DiskWindowTable162E00;

#define DISK_WINDOW_SIZE 0xFFFF

#define LINEAR_LOCK_COUNT 256

// Address: 0x00162A00
typedef struct LinearLockRecord162A00
{
    void *pvLinear;  // 0x00
    int iSize;  // 0x04
} LinearLockRecord162A00;

RECORD_SIZE_CHECK(LinearLockRecordSizeCheck, LinearLockRecord162A00, 8, 16);

int LockDiskWindow(void *pvWindow, int iSize);
int UnlockDiskWindow(void *pvWindow);

// Address: 0x000D7D88
FILE *OpenDiskFile(char *strFileName, char *strMode);

// Address: 0x000D7E70
tRegistryBlock *FindRegistryRecord(char *strFileName);

// Address: 0x000D7F7C
FILE *OpenArchiveFile(char *strFileName);

#ifdef __cplusplus
}
#endif

#endif
