#ifndef SHELL_H
#define SHELL_H

#ifdef __cplusplus
extern "C" {
#endif


#include "object.h"

// Address: 0x001A6448
extern int bShellOpen1A6448;

// Address: 0x001A6440
extern intptr_t ptrShellSoundOwner1A6440;

// Address: 0x001A640A

#pragma pack(push, 1)
typedef struct ShellRecord
{
    char strName[8];  // 0x00
    struct ShellRecord *pNext;  // 0x08
    char bFinished;  // 0x0C
    char bObjectFlags;  // 0x0D
    char *pvScriptHookBlock;  // 0x0E
    char *pvScriptStart;  // 0x12
    char *pvScriptPosition;  // 0x16
    char *pvScriptExit;  // 0x1A
    char *pvScriptReturnPosition;  // 0x1E
    char bScriptRunState;  // 0x22
    char bScriptRunStateSaved;  // 0x23
    char *pvScript;  // 0x24
    int iScriptWordCount;  // 0x28
    int iRecordStackOffset;  // 0x2C
    unsigned char *pvScriptStringBlock[SCRIPT_RUN_SLOT_COUNT];  // 0x30
    intptr_t rgiScriptRunHandle[SCRIPT_RUN_SLOT_COUNT];  // 0x48
    unsigned char rgbScriptRunFrames[SCRIPT_RUN_SLOT_COUNT];  // 0x60
    int16_t rgwScriptRunCounter[SCRIPT_RUN_SLOT_COUNT];  // 0x66
    int rgiScriptRunState72[SCRIPT_RUN_SLOT_COUNT];  // 0x72, 0x2C7
    int rgiScriptRunState8A[SCRIPT_RUN_SLOT_COUNT];  // 0x8A, 0x2DF
    int rgiScriptRunStateA2[SCRIPT_RUN_SLOT_COUNT];  // 0xA2, 0x2F7
} ShellRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(ShellRecordSizeCheck, ShellRecord, 0xBA, 262);

// Address: 0x001A643C
extern ShellRecord *pvShellChain1A643C;

// Address: 0x001A6444
extern int bShellSystemEnabled1A6444;

extern void *pvShellSavedScriptStack1A6464;
extern int iShellSavedScriptStackCount1A6468;
extern int iShellSavedScriptStackOffset1A6478;

// Address: 0x000A9880
int CloseShellSystem(void);

// Address: 0x000A9F8F
int CloseShell(void);

// Address: 0x000A9FE8
void FreeShellRecord(ShellRecord *pvRecord);

// Address: 0x000A985C
int OpenShellSystem();

// Address: 0x000A9E38
ShellRecord *OpenShell(void *pvObject, char *strName);

// Address: 0x000A7405
ShellRecord *OpenShellRecord(char *strName);

// Address: 0x000A9ED4
ShellRecord *BuildShellRecord(const char *strPath);

// Address: 0x000A9F40
void OpenShellSession();

// Address: 0x000A98E1
void ShellSystem();

// Address: 0x000A9A7A
void RunShell(ShellRecord *pvRecord);

// Address: 0x000AA0F4
int CountShellsMatchingPath(char *strPath);

// Address: 0x000AA1C8
intptr_t findaishell(struct ObjectRecord *pvObject, char *strPath);

// Address: 0x000AA29A
intptr_t countaishells(struct ObjectRecord *pvObject, char *strPath);

#ifdef __cplusplus
}
#endif

#endif


