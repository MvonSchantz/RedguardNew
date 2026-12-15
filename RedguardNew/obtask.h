#ifndef OBTASK_H
#define OBTASK_H

#include "redguard.h"
#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A5015
#pragma pack(push, 1)
typedef struct ObjectVariableRecord
{
    char *strName;  // 0x00
    int16_t wOffset;  // 0x04
    unsigned char rgbType[3];  // 0x06
    unsigned char bUnknown09;  // 0x09
    unsigned char bUnknown0A;  // 0x0A
} ObjectVariableRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(ObjectVariableRecordSizeCheck, ObjectVariableRecord, 11, 15);

#define OBJECT_VARIABLE_TYPE_COUNT 3
#define OBJECT_VARIABLE_WALK_STEP 'M'
#define OBJECT_VARIABLE_WALK_SIZE_RECORD 'Z'

#define OBJECT_VARIABLE_TABLE_RECORD_COUNT 227

// Address: 0x001A5015
extern ObjectVariableRecord rgObjectVariableTable1A5015[OBJECT_VARIABLE_TABLE_RECORD_COUNT];

#if defined(_DEBUG)
extern const char *strDebugVariableWalkName;
extern int iDebugVariableWalkType;
extern int iDebugVariableWalkAddress;
#endif

// Address: 0x0008206E
intptr_t ReadObjectVariableValue(ObjectRecord *pvObject, int iVariableIndex);

// Address: 0x0008227E
void WriteObjectVariableValue(ObjectRecord *pvObject, int iVariableIndex, intptr_t ptrValue);

// Address: 0x00082479
char *FormatObjectVariableReport(ObjectRecord *pvObject, int iVariableIndex);

#ifdef __cplusplus
}
#endif

#endif
