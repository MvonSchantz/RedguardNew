#ifndef LIBRARY_H
#define LIBRARY_H

struct ObjectRecord;

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x00097EA3
#pragma pack(push, 1)
typedef struct LibraryRecord
{
    struct LibraryRecord *pNext;  // 0x00
    struct ObjectRecord *pvObject;  // 0x04
    char *strName;  // 0x08
    short wSortKey;  // 0x0C
} LibraryRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(LibraryRecordSizeCheck, LibraryRecord, 14, 26);

// Address: 0x001A6196
extern LibraryRecord *pLibraryRecord1A6196;

// Address: 0x001A619A
extern int iLibraryObjectCount1A619A;

// Address: 0x001A619E
extern int bLibraryOpen1A619E;

// Address: 0x001A61A2
extern int iLibraryUnknown1A61A2;

// Address: 0x00097EA3
void CloseObjectLibrary();

// Address: 0x00097E61
void OpenObjectLibrary();

// Address: 0x00097F27
void AddLibraryRecord(struct ObjectRecord *pvObject, char *strName);

// Address: 0x0009809C
struct ObjectRecord *FindObjectByName(char *strName);

#ifdef __cplusplus
}
#endif

#endif
