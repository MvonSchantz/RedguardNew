#ifndef SCRIPT_H
#define SCRIPT_H

#include "redguard.h"
#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


#define SCRIPT_REPORT_BUFFER_SIZE 0x2000

#define SCRIPT_LABEL_NAME_BUFFER_SIZE 0x80

// Address: 0x001A32C1
#pragma pack(push, 1)
typedef struct ScriptLabelRecord
{
    struct ScriptLabelRecord *pNext;  // 0x00
    int iUnknown04;  // 0x04
    int bDefined;  // 0x08
    char *pScript;  // 0x0C
    int iLabelIndex;  // 0x10
} ScriptLabelRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(ScriptLabelRecordSizeCheck, ScriptLabelRecord, 20, 28);

// Address: 0x001A32C1
extern ScriptLabelRecord *pvScriptLabelList1A32C1;

// Address: 0x001A32C5
extern char *strScriptReportBuffer1A32C5;

// Address: 0x001A32C9
extern ObjectRecord *pvScriptDisassembleObject1A32C9;

// Address: 0x001A32CD
extern int iScriptPipeDepth1A32CD;

// Address: 0x001A32D1
extern char *strScriptLabelBuffer1A32D1;

// Address: 0x001A32D5
extern int iScriptLabelCount1A32D5;

// Address: 0x001A32D9
extern int bScriptDisassembleDone1A32D9;

// Address: 0x0002D353
char *DisassembleScriptStatements(ObjectRecord *pvObject, char *pScript);

// Address: 0x0002D42E
char *DisassembleScriptStatement(char *pScript);

#ifdef __cplusplus
}
#endif

#endif
