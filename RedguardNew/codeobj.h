#ifndef CODEOBJ_H
#define CODEOBJ_H

#include "redguard.h"
#include "map.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A5A22
extern int perhaps_bCodeObjectSoundStampFlag1A5A22;

// Address: 0x001A5A1E
extern CodeRecord *pvRunningCodeRecord1A5A1E;

// Address: 0x001A5A12
extern int dword_1A5A12;

// Address: 0x001A5A16
extern int dword_1A5A16;

// Address: 0x001A5A1A
extern int dword_1A5A1A;

// Address: 0x00083B99
void OpenCodeSystem();

// Address: 0x00083BB3
void CloseCodeSystem();

// Address: 0x00083D33
void InitializeCodeRecord(CodeRecord *pvCode);

// Address: 0x00083D7F
ObjectRecord *OpenCodeRecord(CodeRecord *pvCode);

// Address: 0x00083FD3
void CloseCodeRecord(ObjectRecord *pvObject, CodeRecord *pvCode);

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x00083BFA
struct CodeRecord *RunCodeChainRecords83BFA();

